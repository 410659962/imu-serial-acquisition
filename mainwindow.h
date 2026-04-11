#ifndef MAINWINDOW_H
#define MAINWINDOW_H

#include <QMainWindow>
#include <QtCharts/QChartView>
#include <QtCharts/QLineSeries>
#include <QtCharts/QChart>
#include <QVBoxLayout>
#include <QSerialPort>
#include <QSerialPortInfo>
#include <QComboBox>
#include <QDebug>
#include <QTimer>
#include <QLabel>
#include <QDateTime>
#include <QtEndian>
#include <QMessageBox>
#include <QFile>
#include <QTextStream>
#include <QStandardPaths>
#include <QTextCodec>
#include <QScrollBar>
#include <QValueAxis>
#include <QThread>
#include "serialworker.h"

QT_CHARTS_USE_NAMESPACE
namespace Ui {
class MainWindow;
}

class MainWindow : public QMainWindow
{
    Q_OBJECT

public:
    explicit MainWindow(QWidget *parent = nullptr);
    ~MainWindow();

private slots:
    void scanSerialPorts();
    void on_serial_port_switch_clicked();
    void updateDisplay();
    void on_savedata_clicked();
    void onAutoStopTimeout();
    void on_clear_data_clicked();
    void onChartDataReady(QVector<IMUData> imuData, float meanAccel0, float meanAccel1, float meanAccel2,
                          float meanGyro0, float meanGyro1, float meanGyro2);
    void onParseStatistics(qint64 totalBytes, qint64 validFrames, qint64 invalidFrames, float frequency);
    void onPortOpened(bool success, const QString &msg);
    void onPortClosed();
    void onSaveStarted(const QString &fileName);
    void onSaveStopped();
    void onWorkerError(const QString &msg);
    void updateChartDisplay();

private:
    Ui::MainWindow *ui;
    void initUI();
    void initCharts();
    bool checkPortAvailable(const QString &portName);

    QTimer *scanTimer;
    bool isSerialOpen;

    QThread *workerThread;
    SerialWorker *worker;

    IMUData imuData[9];
    bool dataValid;

    qint64 totalBytesReceived;
    qint64 validFramesReceived;
    qint64 invalidFramesReceived;
    float actualFrequency;

    static const int UI_UPDATE_INTERVAL = 100;

    bool isSaving;
    QTimer *autoStopTimer;
    int totalSaveSeconds;
    int remainingSeconds;
    QTimer *countdownTimer;
    void updateCountdownDisplay();

    bool isLongTimeMode;

    QChart *chart;
    QChartView *chartView;
    QLineSeries *accelSeries[3];
    QLineSeries *gyroSeries[3];
    QValueAxis *axisX;
    QDateTime startTime;
    static const int MAX_DISPLAY_SECONDS = 10;
    static const int CHART_DISPLAY_INTERVAL_MS = 200;
    static const int MAX_CHART_POINTS = 100;
    static const int CHART_SAMPLE_INTERVAL = 10;

    QVector<QPointF> accelPoints[3];
    QVector<QPointF> gyroPoints[3];
    QTimer *chartDisplayTimer;
    int chartSampleCounter;

    float lastMeanAccel[3];
    float lastMeanGyro[3];
    void clearCharts();

    QStringList displayTextBuffer;
    static const int MAX_DISPLAY_LINES = 50;
    int uiFrameCounter;
};

#endif // MAINWINDOW_H
