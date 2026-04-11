#ifndef SERIALWORKER_H
#define SERIALWORKER_H

#include <QObject>
#include <QSerialPort>
#include <QSerialPortInfo>
#include <QByteArray>
#include <QDateTime>
#include <QFile>
#include <QTextStream>
#include <QTextCodec>
#include <QVector>

struct IMUData {
    float accel[3];
    float gyro[3];
};

Q_DECLARE_METATYPE(IMUData)

class SerialWorker : public QObject
{
    Q_OBJECT

public:
    explicit SerialWorker(QObject *parent = nullptr);
    ~SerialWorker();

    static const int IMU_COUNT = 9;
    static const int DATA_PER_IMU = 6;
    static const int FLOAT_SIZE = 4;
    static const int HEAD_SIZE = 2;
    static const int TAIL_SIZE = 4;
    static const int DATA_SIZE = IMU_COUNT * DATA_PER_IMU * FLOAT_SIZE;
    static const int FRAME_SIZE = HEAD_SIZE + DATA_SIZE + TAIL_SIZE;
    static const char HEAD_PATTERN[2];
    static const char TAIL_PATTERN[4];

signals:
    void dataParsed(QVector<IMUData> imuData, float meanAccel0, float meanAccel1, float meanAccel2,
                    float meanGyro0, float meanGyro1, float meanGyro2);
    void parseStatistics(qint64 totalBytes, qint64 validFrames, qint64 invalidFrames, float frequency);
    void portOpened(bool success, const QString &msg);
    void portClosed();
    void saveStarted(const QString &fileName);
    void saveStopped();
    void errorOccurred(const QString &msg);

public slots:
    void setLongTimeMode(bool enabled);
    void openSerialPort(const QString &portName, qint32 baudRate);
    void closeSerialPort();
    void startSaving(const QString &fileName, bool longTimeMode);
    void stopSaving();

private slots:
    void onDataReceived();

private:
    int parseReceivedData();

    QSerialPort *serial;
    QByteArray receiveBuffer;
    bool isSerialOpen;

    IMUData imuData[9];
    bool dataValid;
    qint64 totalBytesReceived;
    qint64 validFramesReceived;
    qint64 invalidFramesReceived;
    QDateTime lastFrameTime;
    float actualFrequency;
    int framesSinceLastStat;

    QFile *saveFile;
    QTextStream *fileStream;
    bool isSaving;
    bool isLongTimeMode;
    int fileHourCounter;
    QDateTime currentFileStartTime;

    static const int LONGTIME_FILE_FLUSH_INTERVAL = 5000;
    static const int LONGTIME_ROTATE_INTERVAL_MINUTES = 10;

    void checkAndRotateFile();
    void saveDataToFile();
    QString generateFileName();
};

#endif // SERIALWORKER_H
