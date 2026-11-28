# 🫀 STM32 心电采集系统（硬件 + 固件 + 上位机 + 安卓 App）

**STM32 ECG Acquisition System (2015 Guangdong EDC Archive)**

![MCU](https://img.shields.io/badge/MCU-STM32F103-blue)
![Signal](https://img.shields.io/badge/Signal-ECG-red)
![PC](https://img.shields.io/badge/PC-MFC%20%2B%20TeeChart-green)
![Android](https://img.shields.io/badge/Android-Eclipse-orange)

> **归档说明**：本项目为 **2015 年广东省大学生电子设计竞赛**参考设计的整理归档，原作者未知，仅用于学习交流，**不提供 MIT 许可**。详见 [NOTICE.md](NOTICE.md)。

一套完整的心电（ECG）采集系统：模拟前端放大滤波 → STM32 ADC 采集 → 串口上传 → PC 端 MFC 实时波形 / 安卓 App 显示。仓库包含 Altium 硬件工程、STM32 固件、IIR/SG 数字滤波研究、PC 上位机、安卓源码和设计报告。

```mermaid
flowchart LR
    A[心电电极] --> B[INA332 仪表放大]
    B --> C[OPA2604 滤波]
    C --> D[STM32 ADC]
    D -->|UART| E[PC 上位机 MFC]
    D -->|蓝牙/串口| F[安卓 App]
    D --> G[IIR 50Hz 陷波 + SG 平滑]
```

## 目录结构

```
stm32-ecg-monitor/
├── firmware/
│   ├── mcu/                 # STM32F103 采集固件（Keil）
│   ├── IIR filter/          # 50Hz 工频陷波：MATLAB 仿真 + 参考文档
│   └── SG filter/           # Savitzky-Golay 平滑：MATLAB + VS2010
├── hardware/                # Altium 原理图/PCB（AMP、ECG、ADCDriver、BAT、STM32）
├── pc-host/                 # MFC + TeeChart 实时波形上位机
├── android/ECG/             # Eclipse 安卓工程
└── docs/                    # 2015 广东省电赛设计报告
```

## 硬件

| 模块 | 说明 |
|---|---|
| 模拟前端 | INA332 仪表放大器 + OPA2604 运放滤波 |
| ADC 驱动 | ADCDriver 板，STM32 ADC 采集 |
| 主控 | STM32F103 最小系统（STM32mini） |
| 电源 | BAT 锂电池供电板 |
| 工程 | `hardware/*.PrjPCB`，Altium Designer 打开 |

原理图截图见 `hardware/屏幕截图(12-14).png`。

## 固件

- 工程：`firmware/mcu/USER/STM32-DEMO.uvproj`（Keil MDK 4/5）
- 功能：ADC 定时采样、串口打包上传、IIR/SG 滤波
- 预编译：`firmware/prebuilt/firmware.hex`

## 数字滤波

| 目录 | 内容 |
|---|---|
| `firmware/IIR filter/program/IIR_simulation.m` | MATLAB IIR 仿真 |
| `firmware/IIR filter/参考文档/` | IIR 工频陷波设计文档 |
| `firmware/SG filter/SG post filter(matlab源代码)/` | SG 平滑 MATLAB |
| `firmware/SG filter/SG post filter(vs2010源代码)/` | VS2010 C++ 实现 |

## PC 上位机

- `pc-host/HServ.dsp`：Visual Studio 6 / VC++ 工程
- 基于 MFC + TeeChart，实时绘制心电波形，支持缩放、XLS 导出
- 串口参数与固件一致（默认 115200 8N1）

## 安卓端

- `android/ECG/AndroidManifest.xml`：Eclipse ADT 工程
- 通过串口/蓝牙接收心电数据并绘图

## 编译说明

1. **固件**：Keil 打开 `firmware/mcu/USER/STM32-DEMO.uvproj`，选择 STM32F103，编译烧录。
2. **上位机**：VC++ 6.0 或 VS2010 打开 `pc-host/HServ.dsp`，需安装 TeeChart 控件。
3. **安卓**：Eclipse + ADT 导入 `android/ECG`。
4. **硬件**：Altium Designer 打开 `hardware/PCB_ECG.PrjPCB` 等工程。

## 免责声明

本项目为学习归档，原作者与权利归属不明；如权利人要求，可删除相关内容。请勿用于商业或医疗用途。

## English Summary

An archived 2015 Guangdong provincial electronic design contest ECG acquisition system: analog front end (INA332/OPA2604), STM32F103 ADC sampling, UART streaming, an MFC + TeeChart PC waveform viewer, an Eclipse Android app, Altium hardware projects, and IIR/SG digital filter studies. For learning only; original authorship unknown.

## License

No license granted. See [NOTICE.md](NOTICE.md).
