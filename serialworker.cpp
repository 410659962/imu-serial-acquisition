#include "serialworker.h"
#include <QDebug>
#include <QStandardPaths>

const char SerialWorker::HEAD_PATTERN[2] = {static_cast<char>(0xAA), static_cast<char>(0x55)};
const char SerialWorker::TAIL_PATTERN[4] = {0x00, 0x00, static_cast<char>(0x80), 0x7f};

SerialWorker::SerialWorker(QObject *parent)
    : QObject(parent)
    , serial(new QSerialPort(this))
    , isSerialOpen(false)
    , dataValid(false)
    , totalBytesReceived(0)
    , validFramesReceived(0)
    , invalidFramesReceived(0)
    , actualFrequency(0)
    , framesSinceLastStat(0)
    , saveFile(nullptr)
    , fileStream(nullptr)
    , isSaving(false)
    , isLongTimeMode(false)
    , fileHourCounter(0)
{
    connect(serial, &QSerialPort::readyRead, this, &SerialWorker::onDataReceived);
    connect(serial, &QSerialPort::errorOccurred, this, [this](QSerialPort::SerialPortError error){
        if (error != QSerialPort::NoError && isSerialOpen) {
            emit errorOccurred(QString("串口错误: %1").arg(serial->errorString()));
        }
    });
}

SerialWorker::~SerialWorker()
{
    if (isSaving) stopSaving();
    if (serial->isOpen()) serial->close();
}

void SerialWorker::openSerialPort(const QString &portName, qint32 baudRate)
{
    serial->setPortName(portName);
    serial->setBaudRate(baudRate);
    serial->setDataBits(QSerialPort::Data8);
    serial->setStopBits(QSerialPort::OneStop);
    serial->setParity(QSerialPort::NoParity);
    serial->setFlowControl(QSerialPort::NoFlowControl);

    if (serial->open(QIODevice::ReadWrite)) {
        isSerialOpen = true;
        receiveBuffer.clear();
        receiveBuffer.reserve(FRAME_SIZE * 3);
        totalBytesReceived = 0;
        validFramesReceived = 0;
        invalidFramesReceived = 0;
        actualFrequency = 0;
        framesSinceLastStat = 0;
        emit portOpened(true, QString("已连接 %1 @ %2").arg(portName).arg(baudRate));
    } else {
        emit portOpened(false, QString("无法打开串口: %1").arg(serial->errorString()));
    }
}

void SerialWorker::closeSerialPort()
{
    if (serial->isOpen()) {
        serial->close();
    }
    isSerialOpen = false;
    dataValid = false;
    if (isSaving) stopSaving();
    emit portClosed();
}

void SerialWorker::onDataReceived()
{
    QByteArray newData = serial->readAll();
    totalBytesReceived += newData.size();
    receiveBuffer.append(newData);

    if (receiveBuffer.size() > FRAME_SIZE * 5) {
        qDebug() << "警告：接收缓冲区异常增长，丢弃" << receiveBuffer.size() << "字节";
        receiveBuffer.clear();
        invalidFramesReceived++;
        return;
    }

    int parseCount = 0;
    const int MAX_PARSE_PER_CALL = 20;

    while (receiveBuffer.size() >= FRAME_SIZE && parseCount < MAX_PARSE_PER_CALL) {
        int result = parseReceivedData();
        if (result == 0) {
            validFramesReceived++;
            parseCount++;
        } else {
            break;
        }
        if (receiveBuffer.size() > FRAME_SIZE * 3) {
            qDebug() << "缓冲区溢出，丢弃" << receiveBuffer.size() << "字节";
            receiveBuffer.clear();
            invalidFramesReceived++;
            break;
        }
    }

    framesSinceLastStat += parseCount;
    if (framesSinceLastStat >= 50) {
        emit parseStatistics(totalBytesReceived, validFramesReceived,
                             invalidFramesReceived, actualFrequency);
        framesSinceLastStat = 0;
    }
}

int SerialWorker::parseReceivedData()
{
    if (receiveBuffer.size() < FRAME_SIZE) {
        return 1;
    }

    int searchLimit = receiveBuffer.size() - HEAD_SIZE;

    for (int i = 0; i <= searchLimit; ++i) {
        if (memcmp(receiveBuffer.constData() + i, HEAD_PATTERN, HEAD_SIZE) != 0)
            continue;

        if (i + FRAME_SIZE > receiveBuffer.size()) {
            if (i > 0) receiveBuffer.remove(0, i);
            return 1;
        }

        int tailPos = i + HEAD_SIZE + DATA_SIZE;
        if (memcmp(receiveBuffer.constData() + tailPos, TAIL_PATTERN, TAIL_SIZE) != 0)
            continue;

        int dataStart = i + HEAD_SIZE;
        float floatData[IMU_COUNT * DATA_PER_IMU];
        memcpy(floatData, receiveBuffer.constData() + dataStart, sizeof(floatData));

        float meanAccel[3] = {0.0f, 0.0f, 0.0f};
        float meanGyro[3] = {0.0f, 0.0f, 0.0f};

        for (int k = 0; k < IMU_COUNT; ++k) {
            imuData[k].accel[0] = floatData[k * 6 + 0];
            imuData[k].accel[1] = floatData[k * 6 + 1];
            imuData[k].accel[2] = floatData[k * 6 + 2];
            imuData[k].gyro[0]  = floatData[k * 6 + 3];
            imuData[k].gyro[1]  = floatData[k * 6 + 4];
            imuData[k].gyro[2]  = floatData[k * 6 + 5];

            meanAccel[0] += imuData[k].accel[0];
            meanAccel[1] += imuData[k].accel[1];
            meanAccel[2] += imuData[k].accel[2];
            meanGyro[0]  += imuData[k].gyro[0];
            meanGyro[1]  += imuData[k].gyro[1];
            meanGyro[2]  += imuData[k].gyro[2];
        }
        for (int j = 0; j < 3; ++j) {
            meanAccel[j] /= IMU_COUNT;
            meanGyro[j]  /= IMU_COUNT;
        }
        dataValid = true;

        QDateTime now = QDateTime::currentDateTime();
        if (lastFrameTime.isValid()) {
            double delta = lastFrameTime.msecsTo(now);
            if (delta > 0) actualFrequency = 1000.0 / delta;
        }
        lastFrameTime = now;

        QVector<IMUData> imuDataVec(IMU_COUNT);
        memcpy(imuDataVec.data(), imuData, sizeof(IMUData) * IMU_COUNT);

        emit dataParsed(imuDataVec, meanAccel[0], meanAccel[1], meanAccel[2],
                        meanGyro[0], meanGyro[1], meanGyro[2]);

        if (isSaving) {
            saveDataToFile();
        }

        receiveBuffer.remove(0, i + FRAME_SIZE);
        return 0;
    }

    if (receiveBuffer.size() > FRAME_SIZE - 1) {
        int keep = FRAME_SIZE - 1;
        QByteArray temp = receiveBuffer.right(keep);
        receiveBuffer = temp;
    }
    return 1;
}

void SerialWorker::setLongTimeMode(bool enabled)
{
    isLongTimeMode = enabled;
    if (enabled) {
        fileHourCounter = 0;
        currentFileStartTime = QDateTime::currentDateTime();
    }
}

void SerialWorker::startSaving(const QString &fileName, bool longTimeMode)
{
    isLongTimeMode = longTimeMode;
    if (longTimeMode) {
        fileHourCounter = 0;
        currentFileStartTime = QDateTime::currentDateTime();
    }

    saveFile = new QFile(fileName);
    if (!saveFile->open(QIODevice::WriteOnly | QIODevice::Text)) {
        emit errorOccurred(QString("无法创建文件: %1").arg(saveFile->errorString()));
        delete saveFile;
        saveFile = nullptr;
        return;
    }

    fileStream = new QTextStream(saveFile);
    fileStream->setCodec(QTextCodec::codecForName("UTF-8"));
    isSaving = true;
    emit saveStarted(fileName);
}

void SerialWorker::stopSaving()
{
    if (fileStream) {
        fileStream->flush();
        delete fileStream;
        fileStream = nullptr;
    }
    if (saveFile) {
        saveFile->close();
        delete saveFile;
        saveFile = nullptr;
    }
    isSaving = false;
    isLongTimeMode = false;
    emit saveStopped();
}

void SerialWorker::saveDataToFile()
{
    if (!isSaving || !fileStream) return;

    if (isLongTimeMode) checkAndRotateFile();

    qint64 timestamp = QDateTime::currentDateTimeUtc().toMSecsSinceEpoch();

    QString line;
    line.reserve(1024);
    line.append(QString::number(timestamp));
    for (int i = 0; i < IMU_COUNT; ++i) {
        line += QString(",%1,%2,%3,%4,%5,%6")
                .arg(imuData[i].accel[0], 0, 'f', 6)
                .arg(imuData[i].accel[1], 0, 'f', 6)
                .arg(imuData[i].accel[2], 0, 'f', 6)
                .arg(imuData[i].gyro[0], 0, 'f', 6)
                .arg(imuData[i].gyro[1], 0, 'f', 6)
                .arg(imuData[i].gyro[2], 0, 'f', 6);
    }
    line.append('\n');
    *fileStream << line;

    int flushInterval = isLongTimeMode ? LONGTIME_FILE_FLUSH_INTERVAL : 100;
    if (validFramesReceived % flushInterval == 0) {
        fileStream->flush();
        if (isLongTimeMode && saveFile) saveFile->flush();
    }
}

void SerialWorker::checkAndRotateFile()
{
    QDateTime now = QDateTime::currentDateTime();
    int minutesElapsed = currentFileStartTime.secsTo(now) / 60;
    if (minutesElapsed > LONGTIME_ROTATE_INTERVAL_MINUTES) {
        fileHourCounter++;
        if (fileStream) {
            fileStream->flush();
            delete fileStream;
            fileStream = nullptr;
        }
        if (saveFile) {
            saveFile->close();
            delete saveFile;
            saveFile = nullptr;
        }
        saveFile = nullptr;
        QString fileName = generateFileName();
        saveFile = new QFile(fileName);
        if (saveFile->open(QIODevice::WriteOnly | QIODevice::Text)) {
            fileStream = new QTextStream(saveFile);
            fileStream->setCodec(QTextCodec::codecForName("UTF-8"));
            fileStream->setGenerateByteOrderMark(false);
            currentFileStartTime = now;
            qDebug() << "切换到新文件:" << fileName;
        } else {
            qDebug() << "创建新文件失败:" << fileName;
            isSaving = false;
            stopSaving();
        }
    }
}

QString SerialWorker::generateFileName()
{
    QString desktopPath = QStandardPaths::writableLocation(QStandardPaths::DesktopLocation);
    QString dateTimeStr = QDateTime::currentDateTime().toString("yyyyMMdd_hhmm");
    if (isLongTimeMode && fileHourCounter > 0)
        dateTimeStr += QString("_part%1").arg(fileHourCounter);
    QString fileName = QString("%1/IMU_Data_%2.csv").arg(desktopPath).arg(dateTimeStr);
    if (QFile::exists(fileName)) {
        dateTimeStr = QDateTime::currentDateTime().toString("yyyyMMdd_hhmmss");
        if (isLongTimeMode && fileHourCounter > 0)
            dateTimeStr += QString("_part%1").arg(fileHourCounter);
        fileName = QString("%1/IMU_Data_%2.csv").arg(desktopPath).arg(dateTimeStr);
    }
    return fileName;
}
