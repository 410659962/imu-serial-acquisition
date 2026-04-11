# MIMU阵列数据采集工具

[![Language](https://img.shields.io/badge/Language-C++/QT-green?logo=github&logoColor=white)](https://github.com/410659962/imu-serial-acquisition)
[![Platform](https://img.shields.io/badge/Platform-Windows-green?logo=github&logoColor=white)](https://github.com/410659962/imu-serial-acquisition)

一款基于 Qt 的串口上位机程序，用于实时采集、可视化展示和存储MIMU Array的数据。

## 功能特点

**多MIMU支持:** 同时处理来自 9 个惯性测量单元传感器的数据

**实时可视化:**
- 图表展示平均加速度（g）和陀螺仪（度/秒）
- 10 秒滚动窗口，滚动流畅
- 用颜色标注的坐标轴（加速度：实线，陀螺仪：虚线）

**数据记录:**
- 在桌面端自动生成 CSV 文件（IMU_Data_YYYYMMDD_hhmm.csv）
- 毫秒级精度的时间戳（协调世界时）
- 浮点数值（6 位小数）
- 可选的自动停止计时器，用于定时录制功能
- 长时间采集模式（每10分钟自动切换文件）

**串行通信:**
- 自动串行端口扫描（每 2 秒进行一次）
- 帧同步与头部/尾部检测
- 缓冲区溢出保护与错误恢复

**性能优化（多线程架构）:**
- 数据接收与解析在独立工作线程中执行，避免UI阻塞导致的数据丢失
- 图表刷新与数据解析解耦，使用独立定时器驱动（5Hz）
- 图表数据降采样（100Hz→10Hz），减少渲染开销
- UI文本刷新使用环形缓冲区，避免频繁的DOM操作
- 关闭抗锯齿渲染，进一步提升性能

## 数据帧格式

该应用程序要求使用严格的二进制协议：

| 组件 | 大小 | 值/描述 |
|----|----|----|
| 帧头 | 2 bytes | 0xAA 0x55 |
| 数据 | 216 bytes | 9 IMUs × 6 floats (3 accel + 3 gyro) × 4 bytes |
| 帧尾 | 4 bytes | 0x00 0x00 0x80 0x7F |
| 总数 | 222 bytes ||

每个浮点数值都遵循 IEEE 754 小端格式。

## 快速开始

**环境要求**
- Qt 5.12.0
- Qt SerialPort 模块
- Qt Charts 模块

**构建项目**
```
# 使用Qt Creator
# 1. 打开 IMUarray_SP_V2.pro
# 2. 配置工具套件（桌面版 Qt）
# 3. 构建 → 运行
```

**使用方法**
1. 通过 USB/串行适配器将MIMU阵列设备连接到电脑
2. 启动应用程序
3. 从下拉菜单中选择已检测到的串行端口
4. 选择波特率（默认460800）
5. 点击"打开串口"
6. 查看数据接收情况
7. 可选择开启"长时间采集"复选框进行长时间记录
8. 点击"开始保存"将数据保存到CSV文件

## 数据输出格式 (CSV)

保存的文件格式如下：

```
Timestamp,IMU1_Ax,IMU1_Ay,IMU1_Az,IMU1_Gx,IMU1_Gy,IMU1_Gz,...,IMU9_Ax,...,IMU9_Gz
1707234567890,0.012345,-0.023456,0.987654,1.234567,-2.345678,3.456789
```

- **Timestamp:** 自 Unix 纪元以来的毫秒数（UTC）
- **Ax/Ay/Az:** 加速度（g，重力单位）
- **Gx/Gy/Gz:** 陀螺仪（度/秒）
- 文件默认保存到用户桌面

## 配置参数

| 参数 | 值 | 描述 |
| ------------------- | --------- | ------------ |
| IMU_COUNT | 9 | IMU数量 |
| FRAME_SIZE | 222 bytes | 单帧数据大小 |
| UI_UPDATE_INTERVAL | 100 | UI刷新间隔（帧数）|
| MAX_DISPLAY_SECONDS | 10 s | 图表历史窗口 |
| CHART_DISPLAY_INTERVAL_MS | 200 | 图表刷新间隔（ms）|
| CHART_SAMPLE_INTERVAL | 10 | 图表降采样间隔 |
| Default Baud Rate | 460800 | 默认波特率 |

## 性能指标

- 理论数据传输速率：100 赫兹（22.2 千字节/秒，波特率 460800）
- 实际频率：动态计算并显示
- 内存使用情况：恒定（具有固定历史记录的滚动缓冲区）
- 长时间模式支持：可持续运行，每10分钟自动切换文件

## 定制化

可以修改 mainwindow.h 中的常量来适应不同的传感器配置：

```cpp
static const int IMU_COUNT = 9;           // 传感器数量
static const int DATA_PER_IMU = 6;        // 每个IMU的数据通道数
```

在 initCharts 函数中调整图表的坐标范围：

```cpp
axisYAccel->setRange(-2, 2);      // 加速度范围 (g)
axisYGyro->setRange(-500, 500);   // 陀螺仪范围 (dps)
```

## 相关项目

👉 [9-IMU Array Data Acquisition (STM32F103C8T6)](https://github.com/410659962/9-IMU-Array-Data-Acquisition.git)

## 技术框架

- Qt 框架 - 跨平台应用程序开发
- Qt 串口模块 - 串行通信
- Qt Charts 模块 - 数据可视化

## 更新日志

### v2.0 (2026)
- 引入多线程架构，数据接收与解析在独立线程中执行
- 解决UI阻塞导致的数据丢失和解析失败问题
- 优化图表渲染性能
- 添加文本自动滚动功能
- 修复图表曲线显示范围问题
