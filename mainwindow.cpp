#include "mainwindow.h"
#include "ui_mainwindow.h"
#include <QtEndian>
#include <QMessageBox>

MainWindow::MainWindow(QWidget *parent) :
    QMainWindow(parent),
    ui(new Ui::MainWindow)
{
    ui->setupUi(this);

    isSerialOpen = false;
    dataValid = false;
    totalBytesReceived = 0;
    validFramesReceived = 0;
    invalidFramesReceived = 0;
    actualFrequency = 0;
    totalSaveSeconds = 0;
    remainingSeconds = 0;
    isSaving = false;
    isLongTimeMode = false;
    uiFrameCounter = 0;
    chartSampleCounter = 0;

    memset(lastMeanAccel, 0, sizeof(lastMeanAccel));
    memset(lastMeanGyro, 0, sizeof(lastMeanGyro));

    autoStopTimer = new QTimer(this);
    connect(autoStopTimer, &QTimer::timeout, this, &MainWindow::onAutoStopTimeout);

    countdownTimer = new QTimer(this);
    connect(countdownTimer, &QTimer::timeout, this, &MainWindow::updateCountdownDisplay);

    workerThread = new QThread(this);
    worker = new SerialWorker();
    worker->moveToThread(workerThread);

    qRegisterMetaType<QVector<IMUData>>("QVector<IMUData>");

    connect(worker, &SerialWorker::dataParsed, this, &MainWindow::onChartDataReady, Qt::QueuedConnection);
    connect(worker, &SerialWorker::parseStatistics, this, &MainWindow::onParseStatistics, Qt::QueuedConnection);
    connect(worker, &SerialWorker::portOpened, this, &MainWindow::onPortOpened, Qt::QueuedConnection);
    connect(worker, &SerialWorker::portClosed, this, &MainWindow::onPortClosed, Qt::QueuedConnection);
    connect(worker, &SerialWorker::saveStarted, this, &MainWindow::onSaveStarted, Qt::QueuedConnection);
    connect(worker, &SerialWorker::saveStopped, this, &MainWindow::onSaveStopped, Qt::QueuedConnection);
    connect(worker, &SerialWorker::errorOccurred, this, &MainWindow::onWorkerError, Qt::QueuedConnection);

    connect(workerThread, &QThread::finished, worker, &QObject::deleteLater);
    workerThread->start();

    initUI();
    initCharts();

    scanTimer = new QTimer(this);
    connect(scanTimer, &QTimer::timeout, this, &MainWindow::scanSerialPorts);
    scanTimer->start(2000);

    QTimer *displayTimer = new QTimer(this);
    connect(displayTimer, &QTimer::timeout, this, &MainWindow::updateDisplay);
    displayTimer->start(100);

    scanSerialPorts();

    connect(ui->checkBox_longtime, &QCheckBox::stateChanged, this, [this](int state){
        isLongTimeMode = (state == Qt::Checked);
        QMetaObject::invokeMethod(worker, "setLongTimeMode",
                                  Qt::QueuedConnection,
                                  Q_ARG(bool, isLongTimeMode));
        if (isLongTimeMode) {
            clearCharts();
            chart->setVisible(false);
            ui->receiveTextEdit->clear();
            displayTextBuffer.clear();
            ui->receiveTextEdit_str->setPlainText("长时间模式已启用");
        } else {
            chart->setVisible(true);
            startTime = QDateTime::currentDateTime();
        }
    });
}

MainWindow::~MainWindow()
{
    workerThread->quit();
    workerThread->wait();
    delete ui;
}

void MainWindow::initUI()
{
    ui->serial_port_switch->setIcon(QIcon(":/img/close.png"));
    setWindowIcon(QIcon(":/img/3D_IMUArray.png"));

    ui->serial_port_bund->addItem("9600", 9600);
    ui->serial_port_bund->addItem("115200", 115200);
    ui->serial_port_bund->addItem("460800", 460800);
    ui->serial_port_bund->setCurrentIndex(2);

    ui->serial_port_switch->setText("打开串口");
    ui->receiveTextEdit->clear();
    ui->receiveTextEdit_str->clear();
    ui->savedata->setText("开始保存");
    ui->savedata->setEnabled(false);
    ui->checkBox_times->setChecked(false);
    ui->save_total_times->setText("0");
    ui->clear_data->setText("清除接收");
}

void MainWindow::initCharts()
{
    chart = new QChart();
    chart->setTitle("IMU Mean Data (Last 10 Seconds)");
    chart->setAnimationOptions(QChart::NoAnimation);
    chart->setMargins(QMargins(0, 0, 0, 0));

    QString accelNames[3] = {"Accel X", "Accel Y", "Accel Z"};
    QString gyroNames[3] = {"Gyro X", "Gyro Y", "Gyro Z"};
    QColor accelColors[3] = {Qt::red, Qt::green, Qt::blue};
    QColor gyroColors[3] = {Qt::darkRed, Qt::darkGreen, Qt::darkBlue};

    for (int i = 0; i < 3; i++) {
        accelSeries[i] = new QLineSeries();
        accelSeries[i]->setName(accelNames[i]);
        accelSeries[i]->setColor(accelColors[i]);
        accelSeries[i]->setPen(QPen(accelColors[i], 2, Qt::SolidLine));
        chart->addSeries(accelSeries[i]);

        gyroSeries[i] = new QLineSeries();
        gyroSeries[i]->setName(gyroNames[i]);
        gyroSeries[i]->setColor(gyroColors[i]);
        gyroSeries[i]->setPen(QPen(gyroColors[i], 2, Qt::DashLine));
        chart->addSeries(gyroSeries[i]);
    }

    QValueAxis *axisX = new QValueAxis();
    axisX->setTitleText("Time (s)");
    axisX->setRange(0, MAX_DISPLAY_SECONDS);
    axisX->setTickCount(11);
    axisX->setLabelFormat("%.1f");
    chart->addAxis(axisX, Qt::AlignBottom);
    this->axisX = axisX;

    QValueAxis *axisYAccel = new QValueAxis();
    axisYAccel->setTitleText("Accel (g)");
    axisYAccel->setRange(-2, 2);
    chart->addAxis(axisYAccel, Qt::AlignLeft);

    QValueAxis *axisYGyro = new QValueAxis();
    axisYGyro->setTitleText("Gyro (dps)");
    axisYGyro->setRange(-500, 500);
    chart->addAxis(axisYGyro, Qt::AlignRight);

    for (int i = 0; i < 3; i++) {
        accelSeries[i]->attachAxis(axisX);
        accelSeries[i]->attachAxis(axisYAccel);
        gyroSeries[i]->attachAxis(axisX);
        gyroSeries[i]->attachAxis(axisYGyro);
    }

    chartView = new QChartView(chart);
    chartView->setRenderHint(QPainter::Antialiasing, false);

    QVBoxLayout *layout = new QVBoxLayout(ui->graphicsView);
    layout->setContentsMargins(0, 0, 0, 0);
    layout->addWidget(chartView);

    startTime = QDateTime::currentDateTime();

    for (int i = 0; i < 3; i++) {
        accelPoints[i].reserve(MAX_CHART_POINTS + 10);
        gyroPoints[i].reserve(MAX_CHART_POINTS + 10);
    }

    chartDisplayTimer = new QTimer(this);
    connect(chartDisplayTimer, &QTimer::timeout, this, &MainWindow::updateChartDisplay);
    chartDisplayTimer->start(CHART_DISPLAY_INTERVAL_MS);
}

void MainWindow::scanSerialPorts()
{
    QList<QSerialPortInfo> portList = QSerialPortInfo::availablePorts();
    QString currentSelection = ui->serial_port_com->currentText();

    QStringList existingPorts;
    for(int i=0; i<ui->serial_port_com->count(); ++i) {
        existingPorts << ui->serial_port_com->itemText(i);
    }
    QStringList newPorts;
    foreach (const QSerialPortInfo &info, portList) {
        newPorts << info.portName();
    }
    if (existingPorts == newPorts && !currentSelection.isEmpty() && checkPortAvailable(currentSelection)) {
        return;
    }
    ui->serial_port_com->clear();
    foreach (const QSerialPortInfo &info, portList) {
        ui->serial_port_com->addItem(info.portName());
    }
    int index = ui->serial_port_com->findText(currentSelection);
    if (index >= 0) {
        ui->serial_port_com->setCurrentIndex(index);
    }
}

bool MainWindow::checkPortAvailable(const QString &portName)
{
    QList<QSerialPortInfo> portList = QSerialPortInfo::availablePorts();
    foreach (const QSerialPortInfo &info, portList) {
        if (info.portName() == portName) return true;
    }
    return false;
}

void MainWindow::on_serial_port_switch_clicked()
{
    if (isSerialOpen) {
        QMetaObject::invokeMethod(worker, "closeSerialPort", Qt::BlockingQueuedConnection);
        isSerialOpen = false;
        dataValid = false;
        ui->serial_port_switch->setText("打开串口");
        ui->serial_port_switch->setIcon(QIcon(":/img/close.png"));
        ui->serial_port_com->setEnabled(true);
        ui->serial_port_bund->setEnabled(true);
        if (isSaving) {
            isSaving = false;
            ui->savedata->setText("开始保存");
        }
        ui->savedata->setEnabled(false);
        qDebug() << "串口已关闭";
    } else {
        QString portName = ui->serial_port_com->currentText();
        qint32 baudRate = ui->serial_port_bund->currentData().toInt();
        QMetaObject::invokeMethod(worker, "openSerialPort",
                                  Qt::BlockingQueuedConnection,
                                  Q_ARG(QString, portName),
                                  Q_ARG(qint32, baudRate));
    }
}

void MainWindow::onPortOpened(bool success, const QString &msg)
{
    if (success) {
        isSerialOpen = true;
        ui->serial_port_switch->setText("关闭串口");
        ui->serial_port_switch->setIcon(QIcon(":/img/open.png"));
        ui->serial_port_com->setEnabled(false);
        ui->serial_port_bund->setEnabled(false);
        ui->savedata->setEnabled(true);
        qDebug() << msg;
    } else {
        QMessageBox::critical(this, "错误", msg);
    }
}

void MainWindow::onPortClosed()
{
    isSerialOpen = false;
    dataValid = false;
}

void MainWindow::onChartDataReady(QVector<IMUData> parsedData, float meanAccel0, float meanAccel1, float meanAccel2,
                                  float meanGyro0, float meanGyro1, float meanGyro2)
{
    if (parsedData.size() >= 9) {
        memcpy(imuData, parsedData.constData(), sizeof(IMUData) * 9);
    }
    lastMeanAccel[0] = meanAccel0;
    lastMeanAccel[1] = meanAccel1;
    lastMeanAccel[2] = meanAccel2;
    lastMeanGyro[0] = meanGyro0;
    lastMeanGyro[1] = meanGyro1;
    lastMeanGyro[2] = meanGyro2;
    dataValid = true;

    if (!isLongTimeMode) {
        chartSampleCounter++;
        if (chartSampleCounter >= CHART_SAMPLE_INTERVAL) {
            qreal currentTime = startTime.msecsTo(QDateTime::currentDateTime()) / 1000.0;
            for (int i = 0; i < 3; i++) {
                accelPoints[i].append(QPointF(currentTime, lastMeanAccel[i]));
                gyroPoints[i].append(QPointF(currentTime, lastMeanGyro[i]));
                if (accelPoints[i].size() > MAX_CHART_POINTS) {
                    accelPoints[i].removeFirst();
                }
                if (gyroPoints[i].size() > MAX_CHART_POINTS) {
                    gyroPoints[i].removeFirst();
                }
            }
            chartSampleCounter = 0;
        }

        uiFrameCounter++;
        if (uiFrameCounter >= UI_UPDATE_INTERVAL) {
            QString frameData;
            for (int idx = 0; idx < 9; ++idx) {
                frameData += QString("IMU%1:%2,%3,%4,%5,%6,%7;")
                            .arg(idx + 1)
                            .arg(imuData[idx].accel[0], 0, 'f', 4)
                            .arg(imuData[idx].accel[1], 0, 'f', 4)
                            .arg(imuData[idx].accel[2], 0, 'f', 4)
                            .arg(imuData[idx].gyro[0], 0, 'f', 4)
                            .arg(imuData[idx].gyro[1], 0, 'f', 4)
                            .arg(imuData[idx].gyro[2], 0, 'f', 4);
            }

            displayTextBuffer.append(frameData);
            while (displayTextBuffer.size() > MAX_DISPLAY_LINES) {
                displayTextBuffer.removeFirst();
            }
            ui->receiveTextEdit->setPlainText(displayTextBuffer.join("\n"));
            ui->receiveTextEdit->moveCursor(QTextCursor::End);
            ui->receiveTextEdit->ensureCursorVisible();

            QString meanData = QString("Mean:%1,%2,%3,%4,%5,%6")
                        .arg(meanAccel0, 0, 'f', 4)
                        .arg(meanAccel1, 0, 'f', 4)
                        .arg(meanAccel2, 0, 'f', 4)
                        .arg(meanGyro0, 0, 'f', 4)
                        .arg(meanGyro1, 0, 'f', 4)
                        .arg(meanGyro2, 0, 'f', 4);
            ui->receiveTextEdit_str->setPlainText(meanData);

            uiFrameCounter = 0;
        }
    } else {
        uiFrameCounter++;
        if (uiFrameCounter >= 100) {
            QString meanData = QString("Mean:%1,%2,%3,%4,%5,%6")
                        .arg(meanAccel0, 0, 'f', 4)
                        .arg(meanAccel1, 0, 'f', 4)
                        .arg(meanAccel2, 0, 'f', 4)
                        .arg(meanGyro0, 0, 'f', 4)
                        .arg(meanGyro1, 0, 'f', 4)
                        .arg(meanGyro2, 0, 'f', 4);
            ui->receiveTextEdit_str->setPlainText(meanData);
            uiFrameCounter = 0;
        }
    }
}

void MainWindow::onParseStatistics(qint64 totalBytes, qint64 validFrames, qint64 invalidFrames, float frequency)
{
    totalBytesReceived = totalBytes;
    validFramesReceived = validFrames;
    invalidFramesReceived = invalidFrames;
    actualFrequency = frequency;
}

void MainWindow::updateChartDisplay()
{
    if (isLongTimeMode || !dataValid) return;

    if (accelPoints[0].isEmpty()) return;

    for (int i = 0; i < 3; i++) {
        accelSeries[i]->replace(accelPoints[i].toList());
        gyroSeries[i]->replace(gyroPoints[i].toList());
    }

    qreal latestTime = accelPoints[0].last().x();
    if (latestTime > MAX_DISPLAY_SECONDS) {
        axisX->setRange(latestTime - MAX_DISPLAY_SECONDS, latestTime);
    } else {
        axisX->setRange(0, MAX_DISPLAY_SECONDS);
    }
}

void MainWindow::clearCharts()
{
    for (int i = 0; i < 3; i++) {
        accelSeries[i]->clear();
        gyroSeries[i]->clear();
        accelPoints[i].clear();
        gyroPoints[i].clear();
    }
    axisX->setRange(0, MAX_DISPLAY_SECONDS);
    startTime = QDateTime::currentDateTime();
    chartSampleCounter = 0;
    qDebug() << "图表已清除";
}

void MainWindow::updateDisplay()
{
    if (!dataValid) return;

    QString displayText;
    displayText += QString("=== 接收统计 ===\n");
    displayText += QString("总字节数: %1  有效帧: %2  无效帧: %3\n")
            .arg(totalBytesReceived).arg(validFramesReceived).arg(invalidFramesReceived);
    if (actualFrequency <= 0 || qIsNaN(actualFrequency)) {
        displayText += QString("实际频率: 计算中... (理论100Hz)\n\n");
    } else {
        displayText += QString("实际频率: %1 Hz (理论100Hz)\n\n")
                        .arg(actualFrequency, 0, 'f', 1);
    }

    if (ui->receiveTextEdit) {
        ui->textEdit_display->setPlainText(displayText);
    }
}

void MainWindow::on_savedata_clicked()
{
    if (isSaving) {
        QMetaObject::invokeMethod(worker, "stopSaving", Qt::BlockingQueuedConnection);
    } else {
        QString fileName;
        QString desktopPath = QStandardPaths::writableLocation(QStandardPaths::DesktopLocation);
        QString dateTimeStr = QDateTime::currentDateTime().toString("yyyyMMdd_hhmm");
        fileName = QString("%1/IMU_Data_%2.csv").arg(desktopPath).arg(dateTimeStr);
        if (QFile::exists(fileName)) {
            dateTimeStr = QDateTime::currentDateTime().toString("yyyyMMdd_hhmmss");
            fileName = QString("%1/IMU_Data_%2.csv").arg(desktopPath).arg(dateTimeStr);
        }

        bool longTimeMode = ui->checkBox_longtime->isChecked();
        QMetaObject::invokeMethod(worker, "startSaving",
                                  Qt::BlockingQueuedConnection,
                                  Q_ARG(QString, fileName),
                                  Q_ARG(bool, longTimeMode));
    }
}

void MainWindow::onSaveStarted(const QString &fileName)
{
    isSaving = true;
    ui->savedata->setText("停止保存");

    if (ui->checkBox_times->isChecked()) {
        bool ok;
        int seconds = ui->save_total_times->toPlainText().toInt(&ok);
        if (ok && seconds > 0) {
            totalSaveSeconds = seconds;
            remainingSeconds = seconds;
            autoStopTimer->start(seconds * 1000);
            countdownTimer->start(1000);
            ui->save_total_times->setText(QString("%1").arg(remainingSeconds));
            qDebug() << "将在" << seconds << "秒后自动停止保存";
        }
    }
    qDebug() << "开始保存数据到:" << fileName;
}

void MainWindow::onSaveStopped()
{
    isSaving = false;
    ui->savedata->setText("开始保存");

    if (countdownTimer->isActive()) countdownTimer->stop();
    if (autoStopTimer->isActive()) autoStopTimer->stop();
    if (totalSaveSeconds > 0) {
        ui->save_total_times->setText(QString::number(totalSaveSeconds));
        totalSaveSeconds = 0;
    }

    if (isLongTimeMode) {
        isLongTimeMode = false;
        if (ui->checkBox_longtime->isChecked())
            ui->checkBox_longtime->setChecked(false);
    }

    qDebug() << "停止保存数据";
}

void MainWindow::onWorkerError(const QString &msg)
{
    QMessageBox::critical(this, "错误", msg);
}

void MainWindow::onAutoStopTimeout()
{
    if (isSaving) {
        QMetaObject::invokeMethod(worker, "stopSaving", Qt::BlockingQueuedConnection);
        qDebug() << "到达设定时间，自动停止保存";
    }
}

void MainWindow::updateCountdownDisplay()
{
    remainingSeconds--;
    if (remainingSeconds > 0) {
        ui->save_total_times->setText(QString("%1").arg(remainingSeconds));
    } else {
        countdownTimer->stop();
    }
}

void MainWindow::on_clear_data_clicked()
{
    ui->textEdit_display->clear();
    ui->receiveTextEdit->clear();
    ui->receiveTextEdit_str->clear();
    displayTextBuffer.clear();
    clearCharts();
}
