 <img width="4080" height="3060" alt="IMG_20261209_022613" src="https://github.com/user-attachments/assets/a6fcd2f1-ff49-4705-ad2d-126473c3a684" />

# MGC3130 Sensor Based on STM32F103 (隔空手势控制电脑)

Are you still bothered by oily fingers when using your computer? This project uses the MGC3130 chip as a gesture sensor to detect mid-air gestures, with the STM32F103C8T6 as the main controller. The detected gesture signals are sent via a Bluetooth serial port to upper-computer software running on the host PC, enabling control of the computer's up, down, left, and right keys—no touching required, so your screen stays clean and your workflow stays smooth.

你还在为刷电脑时手指上的油污烦恼吗？本项目采用 MGC3130 芯片作为传感器检测隔空手势，STM32F103C8T6 为主控，通过蓝牙串口发送到主机的上位机软件，以实现控制电脑上下左右键。

## ✨ 功能特性 (Features)
- **非接触式控制**：利用 MGC3130 进行 3D 手势识别，无需接触屏幕。
- **低功耗主控**：采用 STM32F103C8T6 核心板，稳定可靠。
- **无线传输**：通过蓝牙串口模块（HC-05）与电脑通信，摆脱线缆束缚。
- **上位机控制**：配合 Python 上位机软件，实现模拟键盘方向键。

 
## 🔌 接线说明 (Wiring)
| MGC3130 引脚 | STM32F103 引脚 | 说明 |
| :--- | :--- | :--- |
| VCC | 3.3V | 供电 |
| GND | GND | 共地 |
| SDA | PB7 | I2C SDA |
| SCL | PB6 | I2C SCL |
| TS/EIO0 | PA3 | 触摸/唤醒引脚 |
| MCLR | PA4 | 主复位芯片 |
## 💻 软件说明 (Software Architecture)
1. **STM32 固件**：使用 C 语言编写（HAL 库），读取 MGC3130 的 I2C 数据，解析手势，通过 UART1 串口发送给蓝牙模块。
2. **上位机软件**：使用 Python 编写。运行test_code.py后，链接设备名为HC-05d的设备监听蓝牙串口，收到特定字符后模拟键盘上下左右键。

## 🚀 快速上手 (Getting Started)
1. 克隆仓库到本地：
   ```bash
   git clone https://github.com/caohongshengtech/MGC3130-sensor-based-on-STM32F103.git
