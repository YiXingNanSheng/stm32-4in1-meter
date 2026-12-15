# 四合一便携仪表（STM32F103 + FreeRTOS）

一块 STM32F103 上做的“示波器 + 万用表 + 信号发生器 + 电源监测”四合一仪表，
320×240 SPI 屏，6 个按键，FreeRTOS 多任务 + 事件组驱动。

> 个人学习项目，基于课程框架重写/改造并完成调试与精度验证。

---

## 功能

| 子系统 | 说明 |
|---|---|
| **示波器** | 1024 点/帧，最高 500 kSa/s；外部边沿触发（EXTI3）+ 100 ms 超时强制触发；支持 Auto / One-Shot |
| **数字万用表** | 7 档（50V / 10V / 2V / 1k / 10k / 100k / 1M），10 Hz 后台刷新，用内部 Vrefint 反算供电电压 |
| **信号发生器** | 4 种波形（OFF / 正弦 / 三角 / 方波），9 档频率（50 Hz–50 kHz），DAC + 定时器 + 循环 DMA |
| **电源监测** | 1/13 分压输入，实时显示 |

界面：右侧 4 个面板（Run Mode / Scale / Cursor / Signal），底部 DMM、Pwr 标签，左上角量程与游标读数。

## 硬件连接

| 功能 | 引脚 |
|---|---|
| LCD SPI1 | SCK `PB3` / MOSI `PB5` / NSS `PD2` / RS `PC12` / RST `PB4` / BL `PB6` |
| 按键 | KEY1 `PC9`、KEY2 `PA8`、KEY3 `PC15`、KEY4 `PC0`、UP `PC13`、DOWN `PC14` |
| 示波器输入 | `PA1`（ADC1_IN1，规则组） |
| 万用表输入 | `PB1`（ADC1_IN9，注入组） |
| 电源监测 | `PB0`（ADC1_IN8） |
| 触发电压 | `PA0`（ADC1_IN0） |
| 触发输入 | `PA3`（EXTI3 上升沿） |
| 信号输出 | `PA4`（DAC1_OUT1） |
| 蜂鸣器 / LED | `PC8` / `PC3`、`PC1` |

## 软件结构

```
Core/                  CubeMX 生成的初始化（时钟、GPIO、ADC、SPI、TIM/DAC/DMA）
Drivers/               HAL 库、lcd 驱动（闭源 lcd.a + 头文件）
FreeRTOS/              FreeRTOS 内核（heap 8 KB，tick 1 kHz）
User/
  dmm.c                万用表：注入组采样、Vrefint 校准、挡位/换算、邮箱
  waveform_capture.c   示波器：触发、DMA 采集、动态采样率、One-Shot 冻结
  waveform_generator.c 信号源：查表、DAC 循环 DMA、采样率换算
  GUI/                 面板与标签（run_mode / scale / cursor / signal / dmm_label / pwr_label）
  Keys/                6 个按键回调
  Task/                lcd_task（事件组分发 + SPI DMA）、key_task、buzzer_task
```

### 任务与事件

| 任务 | 优先级 | 栈(字) | 职责 |
|---|---|---|---|
| KeyTask | 3 | 128 | 10 ms 轮询 6 个按键，调用面板状态机 |
| vLCDTask | 2 | 512 | 等事件组 → 按位分发 10 个重绘函数 |
| vBuzzerTask | 1 | 32 | 按键提示音（当前已静音） |
| vLED1Task | 1 | 32 | 心跳灯 |

- 数据通路：ADC 注入中断(10 Hz) → 邮箱 → 定时器守护任务置事件位 → LCD 任务重绘
- 示波器：EXTI3 → ADC 规则组 + DMA(1024) → 采集完成回调 → 置位 → 重绘
- 显示：SPI 18 MHz + DMA，DMA 完成中断给信号量，任务阻塞等待

## 编译 / 烧录

- 用 **STM32CubeIDE** 打开工程（`Project.ioc` 可重新生成代码），`Build` → `Debug/Project.elf`
- ST-Link SWD 下载；或命令行：
  `STM32_Programmer_CLI -c port=SWD -w Debug/Project.elf -v -rst`
- 工程配置：STM32F103RCT6，SYSCLK 72 MHz，HSE 8 MHz

## 实测精度（正点原子万用表为基准）

完整测量步骤与记录见 [docs/精度验证记录.md](docs/精度验证记录.md)。

| 项目 | 量程 | 参考 | 本表 | 相对误差 |
|---|---|---|---|---|
| 零点（短接） | 2V | — | −1.3 mV | — |
| 干电池 | 2V | 1.5696 V | 1.557 V | −0.80% |
| USB 5V | 10V | 5.244 V | 5.216 V | −0.53% |
| 12V 适配器 | 50V | 12.553 V | 12.53 V | −0.18% |
| 5V 排针 | 50V | 5.244 V | 5.24 V | −0.08% |
| 电位器 0.8k | 1k | 803.3 Ω | 780 Ω | −2.90% |
| 电位器 8k | 10k | 8011 Ω | 7.8 kΩ | −2.63% |

- 电压挡 ≤ 0.8%，电阻挡 ≤ 2.9%（未做软件校准）
- 100 kΩ / 1 MΩ 两挡未测（手头无对应电阻）
- 现象记录：读数对 USB 供电敏感（4.9 V 时 12V 读成 11.36 V，5.2 V 时恢复 12.53 V）

## 已知限制

1. 未做软件校准（零点/增益）；电阻挡误差主要来自前端几 mV 偏置 — 电阻公式在 V≈2.0 V 处斜率大，5 mV 就放大成 ~3%
2. Vrefint 用的是标称 1.20 V，未用芯片出厂校准值（0x1FFFF7BA）
3. 万用表/电源/触发通道采样时间仍是 1.5 周期（高阻源时偏低）
4. 注入组（10 Hz）会打断规则组（示波器），高采样率下可能丢点
5. 波形区颜色由闭源 `lcd.a` 固定，无法随主题变化
6. 蜂鸣器开关在 `buzzer_task.c` 的 `BUZZER_MUTE`（当前 0 = 正常，改 1 静音）

## 许可

本仓库中**自己写的代码**（`User/`、`Core/Src/main.c` 等）采用 [MIT License](LICENSE)。

第三方组件遵循各自的许可：

| 目录 | 许可 |
|---|---|
| `Drivers/STM32F1xx_HAL_Driver` | STMicroelectronics BSD-3-Clause |
| `Drivers/CMSIS` | ARM Apache-2.0 |
| `FreeRTOS/` | MIT |
| `Drivers/lcd.a` | 课程提供的闭源库，不在本 MIT 许可范围内 |
