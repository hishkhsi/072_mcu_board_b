# 072_mcu_board_b：单片机综合任务 B 板

目标为练习用的 STM32F103C8T6 蓝板（8 MHz HSE，72 MHz 系统时钟），外围为 128×64 I2C SSD1306、两颗外接 LED、一只 SG90 舵机。本工程负责 B 板，按 [对接协议 v1](https://github.com/CuminCom/072_mcu_board_a/blob/main/PROTOCOL.md) 与 A 板配合。

## B 板做什么

只做三件事，不含任何本地决策：

1. 收 A 板的 12 字节状态帧，驱动 D3/D4 与舵机；
2. 收到合法帧后 **5 ms 内**回 7 字节应答（RESET→READY、RUN→READY）；
3. 400 ms 收不到合法帧就回初始状态并把 `Comm` 显示为 N。

呼吸/闪烁的时序、挡位与计数、舵机轨迹全部由 A 板计算，B 只按帧里的数值输出。

## 接线

先断电，按排针丝印接线。

| 部件 | B 板接法 |
| --- | --- |
| D3 | `PB0 → 330Ω → LED 正极`，负极接 `GND`（CubeMX 标签 `BLUE_LED`） |
| D4 | `PB1 → 330Ω → LED 正极`，负极接 `GND`（标签 `YELLOW_LED`） |
| 舵机 | 信号 → `PA0`（TIM2_CH1）；红线 → **独立 5V**；棕线 → 独立电源负极 **且** 接 B 板 `GND` |
| OLED | `VCC → 3V3`，`GND → GND`，`SCL → PB6`，`SDA → PB7`（模块未带上拉时两根线各加 4.7 kΩ 到 3V3） |
| A/B 串口 | `B PA2/TX → A PA10`，`B PA3/RX ← A PA9`，`B GND ↔ A GND` |
| DAPLink | `SWDIO → PA13`，`SWCLK → PA14`，`GND → GND` |

两板分别供电，不互接 3V3/5V。舵机不要从板载 3V3/5V 取电——堵转 700 mA 会把 LDO 拉垮，现象是"舵机一动板子重启"。

## 构建与烧录

ARM GCC 与 `mingw32-make` 需在 `PATH` 上（本机为 `D:\14.3_rel1\bin` 与 `D:\C Environment\ucrt64\bin`）。

```bash
mingw32-make -j8          # 生成 build/final1.elf / .hex / .bin
mingw32-make clean
```

VS Code 里按 **F5** 会先跑 `build task` 再进调试（Cortex-Debug + OpenOCD + CMSIS-DAP）。配置见 `.vscode/`，OpenOCD 目标配置见 `openocd_dap.cfg`（`target/stm32f1x.cfg`）。命令行烧录也可用 OpenOCD 或直接拖 `.hex`。

固件不随仓库提交，由本机构建生成。

## 代码结构

协议层不是自己写的，直接来自 A 板仓库的 `App/board_link.c/.h`（纯 C、不依赖 HAL，`PROTOCOL.md` 要求 B 端编译这两个文件），一行未改——两边协议在物理上只有一份源码。

| 路径 | 作用 |
| --- | --- |
| `application/link/board_link.c/.h` | 协议状态机 + CRC-16/CCITT-FALSE + 六行文本（**A 板仓库原件**） |
| `application/link/link.c/.h` | USART2 适配：中断收字节 → 64 字节环 → 喂状态机 → 合法帧立刻应答 |
| `application/app/app.c/.h` | `LinkState` → 两路占空比 + 舵机角 |
| `application/led/` `srv/` `ui/` | D3/D4、舵机、六行 OLED |
| `application/bus/` | 静态链表数据总线（4 个在用槽） |
| `application/common/app_types.h` | `LedCmd_t` / `SrvCmd_t` |
| `Core/Src/oled.c` `font.c` | OLED 驱动（培训包原件） |

`application/` 下所有文件级变量都是 `static`，无 `extern` 变量；跨模块只经 `BusWrite`/`BusRead`。

## 首次上板检查

1. B 单独上电：OLED 显示 `Gear: 0`、`Angle: 90`、`Ctrl: K1`、`Act: LED`、`Cycles: 0`、`Comm: N`；两灯灭、舵机 90°。这是失联保护，不是烧录失败。
2. 接上 A 板并通电：A 发 RESET，B 回 READY，A 再发 RUN，两屏变 `Comm: Y`。
3. 若 A 显示 Y 而 B 显示 N：说明 B 的应答没发出去，查 `LinkService()` 是否在主循环第一行、`PA2` 有没有波形、TX/RX 是否交叉、是否共地。
4. 分别断开 A、B 的电源：仍供电的一侧应显示 N 并在 400 ms 内回初始状态；恢复后计数归 0、舵机回 90°、灯灭。

做断电测试时，调试器和其他连接也不能继续给被断电的板供电。

## 协议要点

- 串口 115200 8N1，A 每 20 ms 一帧，B 收到合法帧后 5 ms 内应答，不主动发心跳。
- A→B 12 字节：`A5`、版本 `01`、seq、flags、挡位、角度、计数、D3%、D4%、CRC 低、CRC 高、`5A`。
- B→A 7 字节：`B5`、`01`、回传 seq、`0` 要求重新同步 / `1` 已同步、CRC 低、CRC 高、`5A`。
- CRC-16/CCITT-FALSE（poly `0x1021`，init `0xFFFF`，不反射），从帧头覆盖到最后一个业务字节，线上低字节在前。
- 没收到过 RESET 时收到 RUN 不执行，只回 `0` 请求重新同步。

完整定义见 A 板仓库的 `PROTOCOL.md`。
