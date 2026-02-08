# MIMU阵列数据采集工具

[![Language](https://img.shields.io/badge/Language-C++/QT-green?logo=github&logoColor=white)](https://github.com/410659962/imu-serial-acquisition)
[![Platform](https://img.shields.io/badge/Platform-Windows-green?logo=github&logoColor=white)](https://github.com/410659962/imu-serial-acquisition)

一款基于 Qt 的串口上位机程序，用于实时采集、可视化展示和存储MIMU Array的数据。

## 📌 Overview

该应用程序旨在通过串行端口接收并处理来自一个 9 个MIMU（每个MIMU提供 3 个轴的加速度和 3 个轴的陀螺仪数据）的传感器阵列的数据。它具有实时数据可视化、统计分析、CSV 数据记录以及自动端口检测等功能。

## ✨ Key Features

**多MIMU支持:** 同时处理来自 9 个惯性测量单元传感器的数据
**实时可视化:**

- 图表展示平均加速度（g ）和陀螺仪（度/秒）
- 10 秒滚动窗口，滚动流畅
- 用颜色标注的坐标轴（加速度：实线，陀螺仪：虚线）
  **数据记录:**
- 在桌面端自动生成 CSV 文件（IMU_Data_YYYYMMDD_hhmm.csv）
- 毫秒级精度的时间戳（协调世界时）
- 浮点数值（6 位小数）
- 可选的自动停止计时器，用于定时录制功能
  **串行通信:**
- 自动串行端口扫描（每 2 秒进行一次）
- 帧同步与头部/尾部检测
- 缓冲区溢出保护与错误恢复
  **性能优化:**
- 用户界面更新与数据接收相分离（以每秒 10 帧的速度进行显示刷新）
- 图表更新速率限制以避免用户界面出现卡顿现象
- 持续运行的高效内存管理

## 🔌 数据帧格式

该应用程序要求使用严格的二进制协议。:
|组件|大小|值/描述|
|----|----|----|
|帧头|2 bytes|0xAA 0x55|
|数据|216 bytes|9 IMUs × 6 floats (3 accel + 3 gyro) × 4 bytes|
|帧尾|4 bytes|0x00 0x00 0x80 0x7F|
|总数|222 bytes||
每个浮点数值都遵循 IEEE 754 小端格式。

## 🚀 快速开始

**条件**

- Qt 5.12.0
- QSerialPort module

**构建文件**

```
# Clone repository
git clone https://github.com/410659962/imu-serial-acquisition.git
cd IMU-Array-Acquisition

# 使用Qt Creator (推荐)
# 1. 打开IMU_Acquisition.pro
# 2. 配置工具包（桌面版 Qt 等）
# 3. 构建 →运行
```

**用法**
1、通过 USB/串行适配器将您的惯性测量单元阵列设备连接起来
2、启动该应用程序
3、从下拉菜单中选择已检测到的串行端口
4、打开串口
5、检查显示屏上的数据接收情况
6、开始保存
7、清除接收 清除目前显示的数据

## 💾 数据输出格式 (CSV)

保存的文件中包含以以下格式记录的时间戳数据。:

```
Timestamp,IMU1_Ax,IMU1_Ay,IMU1_Az,IMU1_Gx,IMU1_Gy,IMU1_Gz,...,IMU9_Ax,...,IMU9_Gz
如：1707234567890,0.012345,-0.023456,0.987654,1.234567,-2.345678,3.456789,...,...
```

- **时间戳:** 自 Unix 开始以来的毫秒数（协调世界时）
- **Ax/Ay/Az:** 加速度（g，重力单位）
- **Gx/Gy/Gz:** 每秒度数（度/秒）的陀螺仪
- 默认情况下，文件会保存到用户的桌面。

## ⚙️ 配置参数

| 参数           | 值     | 描述                   |
| ------------------- | --------- | ----------------------------- |
| IMU_COUNT           | 9         | IMU数量         |
| FRAME_SIZE          | 222 bytes | 总帧数              |
| DATA_INTERVAL_MS    | 100 ms    | UI更新间隔            |
| MAX_DISPLAY_SECONDS | 10 s      | 图表历史窗口          |
| Chart_FPS           | 10 Hz     | 图表刷新率            |
| Default Baud Rate   | 460800    | 默认波特率 |

## 📊 指标

- 理论数据传输速率：100 赫兹（22.2 千字节/秒，波特率 460800）
- 实际频率：动态计算并显示
- 内存使用情况：恒定（具有固定历史记录的滚动缓冲区）

## 🛠️ 定制化

以适应不同的传感器配置:

- 修改 mainwindow.h 文件中的常量值:

```
static const int IMU_COUNT = 9;           // Change sensor count
static const int DATA_PER_IMU = 6;        // Change data channels per IMU
```

- 在“initCharts”函数中调整图表的坐标范围():

```
axisYAccel->setRange(-2, 2);      // Acceleration range (g)
axisYGyro->setRange(-250, 250);   // Gyroscope range (dps)
```

**与硬件相结合**
👉 [9-IMU Array Data Acquisition (STM32F103C8T6)](https://github.com/410659962/9-IMU-Array-Data-Acquisition.git)

## 🙏 致谢

- Qt 框架 - 跨平台应用程序开发
- Qt 串口模块 - 串行通信抽象
- Qt 图表模块 - 数据可视化组件
- 受到工业惯性测量单元阵列监测需求的启发

## 📬 支持与贡献

- 除了开启多线程之外，请告知是否还有其他性能优化策略可供使用。

