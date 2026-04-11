/********************************************************************************
** Form generated from reading UI file 'mainwindow.ui'
**
** Created by: Qt User Interface Compiler version 5.12.0
**
** WARNING! All changes made in this file will be lost when recompiling UI file!
********************************************************************************/

#ifndef UI_MAINWINDOW_H
#define UI_MAINWINDOW_H

#include <QtCore/QVariant>
#include <QtWidgets/QApplication>
#include <QtWidgets/QCheckBox>
#include <QtWidgets/QComboBox>
#include <QtWidgets/QFrame>
#include <QtWidgets/QGridLayout>
#include <QtWidgets/QGroupBox>
#include <QtWidgets/QHBoxLayout>
#include <QtWidgets/QLabel>
#include <QtWidgets/QMainWindow>
#include <QtWidgets/QMenuBar>
#include <QtWidgets/QPushButton>
#include <QtWidgets/QStatusBar>
#include <QtWidgets/QTextEdit>
#include <QtWidgets/QToolBar>
#include <QtWidgets/QVBoxLayout>
#include <QtWidgets/QWidget>
#include <qchartview.h>

QT_BEGIN_NAMESPACE

class Ui_MainWindow
{
public:
    QWidget *centralWidget;
    QGridLayout *gridLayout;
    QGroupBox *groupBox;
    QHBoxLayout *horizontalLayout;
    QFrame *frame;
    QHBoxLayout *horizontalLayout_4;
    QLabel *label;
    QComboBox *serial_port_com;
    QFrame *frame_2;
    QHBoxLayout *horizontalLayout_5;
    QLabel *label_2;
    QComboBox *serial_port_bund;
    QPushButton *serial_port_switch;
    QGroupBox *groupBox_2;
    QGridLayout *gridLayout_2;
    QChartView *graphicsView;
    QTextEdit *textEdit_display;
    QGroupBox *groupBox_3;
    QVBoxLayout *verticalLayout;
    QTextEdit *receiveTextEdit;
    QTextEdit *receiveTextEdit_str;
    QGroupBox *groupBox_4;
    QHBoxLayout *horizontalLayout_3;
    QPushButton *savedata;
    QFrame *frame_3;
    QHBoxLayout *horizontalLayout_6;
    QCheckBox *checkBox_times;
    QTextEdit *save_total_times;
    QLabel *label_3;
    QCheckBox *checkBox_longtime;
    QPushButton *clear_data;
    QMenuBar *menuBar;
    QToolBar *mainToolBar;
    QStatusBar *statusBar;

    void setupUi(QMainWindow *MainWindow)
    {
        if (MainWindow->objectName().isEmpty())
            MainWindow->setObjectName(QString::fromUtf8("MainWindow"));
        MainWindow->resize(688, 482);
        centralWidget = new QWidget(MainWindow);
        centralWidget->setObjectName(QString::fromUtf8("centralWidget"));
        gridLayout = new QGridLayout(centralWidget);
        gridLayout->setSpacing(6);
        gridLayout->setContentsMargins(11, 11, 11, 11);
        gridLayout->setObjectName(QString::fromUtf8("gridLayout"));
        groupBox = new QGroupBox(centralWidget);
        groupBox->setObjectName(QString::fromUtf8("groupBox"));
        horizontalLayout = new QHBoxLayout(groupBox);
        horizontalLayout->setSpacing(6);
        horizontalLayout->setContentsMargins(11, 11, 11, 11);
        horizontalLayout->setObjectName(QString::fromUtf8("horizontalLayout"));
        frame = new QFrame(groupBox);
        frame->setObjectName(QString::fromUtf8("frame"));
        frame->setMaximumSize(QSize(200, 16777215));
        frame->setFrameShape(QFrame::StyledPanel);
        frame->setFrameShadow(QFrame::Raised);
        horizontalLayout_4 = new QHBoxLayout(frame);
        horizontalLayout_4->setSpacing(6);
        horizontalLayout_4->setContentsMargins(11, 11, 11, 11);
        horizontalLayout_4->setObjectName(QString::fromUtf8("horizontalLayout_4"));
        label = new QLabel(frame);
        label->setObjectName(QString::fromUtf8("label"));
        label->setMaximumSize(QSize(100, 16777215));
        label->setLayoutDirection(Qt::LeftToRight);
        label->setAlignment(Qt::AlignRight|Qt::AlignTrailing|Qt::AlignVCenter);

        horizontalLayout_4->addWidget(label);

        serial_port_com = new QComboBox(frame);
        serial_port_com->setObjectName(QString::fromUtf8("serial_port_com"));
        serial_port_com->setMaximumSize(QSize(200, 30));

        horizontalLayout_4->addWidget(serial_port_com);


        horizontalLayout->addWidget(frame);

        frame_2 = new QFrame(groupBox);
        frame_2->setObjectName(QString::fromUtf8("frame_2"));
        frame_2->setMaximumSize(QSize(200, 16777215));
        frame_2->setFrameShape(QFrame::StyledPanel);
        frame_2->setFrameShadow(QFrame::Raised);
        horizontalLayout_5 = new QHBoxLayout(frame_2);
        horizontalLayout_5->setSpacing(6);
        horizontalLayout_5->setContentsMargins(11, 11, 11, 11);
        horizontalLayout_5->setObjectName(QString::fromUtf8("horizontalLayout_5"));
        label_2 = new QLabel(frame_2);
        label_2->setObjectName(QString::fromUtf8("label_2"));
        label_2->setMaximumSize(QSize(100, 16777215));
        label_2->setAlignment(Qt::AlignRight|Qt::AlignTrailing|Qt::AlignVCenter);

        horizontalLayout_5->addWidget(label_2);

        serial_port_bund = new QComboBox(frame_2);
        serial_port_bund->setObjectName(QString::fromUtf8("serial_port_bund"));
        serial_port_bund->setMaximumSize(QSize(200, 16777215));

        horizontalLayout_5->addWidget(serial_port_bund);


        horizontalLayout->addWidget(frame_2);

        serial_port_switch = new QPushButton(groupBox);
        serial_port_switch->setObjectName(QString::fromUtf8("serial_port_switch"));
        serial_port_switch->setMaximumSize(QSize(150, 16777215));

        horizontalLayout->addWidget(serial_port_switch);


        gridLayout->addWidget(groupBox, 0, 0, 1, 1);

        groupBox_2 = new QGroupBox(centralWidget);
        groupBox_2->setObjectName(QString::fromUtf8("groupBox_2"));
        gridLayout_2 = new QGridLayout(groupBox_2);
        gridLayout_2->setSpacing(6);
        gridLayout_2->setContentsMargins(11, 11, 11, 11);
        gridLayout_2->setObjectName(QString::fromUtf8("gridLayout_2"));
        graphicsView = new QChartView(groupBox_2);
        graphicsView->setObjectName(QString::fromUtf8("graphicsView"));

        gridLayout_2->addWidget(graphicsView, 1, 1, 1, 1);

        textEdit_display = new QTextEdit(groupBox_2);
        textEdit_display->setObjectName(QString::fromUtf8("textEdit_display"));

        gridLayout_2->addWidget(textEdit_display, 0, 1, 1, 1);

        groupBox_3 = new QGroupBox(groupBox_2);
        groupBox_3->setObjectName(QString::fromUtf8("groupBox_3"));
        verticalLayout = new QVBoxLayout(groupBox_3);
        verticalLayout->setSpacing(6);
        verticalLayout->setContentsMargins(11, 11, 11, 11);
        verticalLayout->setObjectName(QString::fromUtf8("verticalLayout"));
        receiveTextEdit = new QTextEdit(groupBox_3);
        receiveTextEdit->setObjectName(QString::fromUtf8("receiveTextEdit"));

        verticalLayout->addWidget(receiveTextEdit);

        receiveTextEdit_str = new QTextEdit(groupBox_3);
        receiveTextEdit_str->setObjectName(QString::fromUtf8("receiveTextEdit_str"));

        verticalLayout->addWidget(receiveTextEdit_str);

        verticalLayout->setStretch(0, 3);
        verticalLayout->setStretch(1, 1);

        gridLayout_2->addWidget(groupBox_3, 0, 2, 2, 1);

        gridLayout_2->setRowStretch(0, 1);
        gridLayout_2->setRowStretch(1, 3);

        gridLayout->addWidget(groupBox_2, 1, 0, 1, 1);

        groupBox_4 = new QGroupBox(centralWidget);
        groupBox_4->setObjectName(QString::fromUtf8("groupBox_4"));
        horizontalLayout_3 = new QHBoxLayout(groupBox_4);
        horizontalLayout_3->setSpacing(6);
        horizontalLayout_3->setContentsMargins(11, 11, 11, 11);
        horizontalLayout_3->setObjectName(QString::fromUtf8("horizontalLayout_3"));
        savedata = new QPushButton(groupBox_4);
        savedata->setObjectName(QString::fromUtf8("savedata"));
        savedata->setMaximumSize(QSize(100, 16777215));

        horizontalLayout_3->addWidget(savedata);

        frame_3 = new QFrame(groupBox_4);
        frame_3->setObjectName(QString::fromUtf8("frame_3"));
        frame_3->setMaximumSize(QSize(450, 16777215));
        frame_3->setLayoutDirection(Qt::LeftToRight);
        frame_3->setFrameShape(QFrame::StyledPanel);
        frame_3->setFrameShadow(QFrame::Raised);
        horizontalLayout_6 = new QHBoxLayout(frame_3);
        horizontalLayout_6->setSpacing(6);
        horizontalLayout_6->setContentsMargins(11, 11, 11, 11);
        horizontalLayout_6->setObjectName(QString::fromUtf8("horizontalLayout_6"));
        checkBox_times = new QCheckBox(frame_3);
        checkBox_times->setObjectName(QString::fromUtf8("checkBox_times"));

        horizontalLayout_6->addWidget(checkBox_times);

        save_total_times = new QTextEdit(frame_3);
        save_total_times->setObjectName(QString::fromUtf8("save_total_times"));
        save_total_times->setMinimumSize(QSize(45, 0));
        save_total_times->setMaximumSize(QSize(90, 22));

        horizontalLayout_6->addWidget(save_total_times);

        label_3 = new QLabel(frame_3);
        label_3->setObjectName(QString::fromUtf8("label_3"));

        horizontalLayout_6->addWidget(label_3);

        checkBox_longtime = new QCheckBox(frame_3);
        checkBox_longtime->setObjectName(QString::fromUtf8("checkBox_longtime"));

        horizontalLayout_6->addWidget(checkBox_longtime);


        horizontalLayout_3->addWidget(frame_3);

        clear_data = new QPushButton(groupBox_4);
        clear_data->setObjectName(QString::fromUtf8("clear_data"));
        clear_data->setMaximumSize(QSize(100, 16777215));

        horizontalLayout_3->addWidget(clear_data);

        horizontalLayout_3->setStretch(0, 1);
        horizontalLayout_3->setStretch(1, 1);
        horizontalLayout_3->setStretch(2, 1);

        gridLayout->addWidget(groupBox_4, 2, 0, 1, 1);

        gridLayout->setRowStretch(0, 1);
        gridLayout->setRowStretch(1, 6);
        gridLayout->setRowStretch(2, 1);
        MainWindow->setCentralWidget(centralWidget);
        menuBar = new QMenuBar(MainWindow);
        menuBar->setObjectName(QString::fromUtf8("menuBar"));
        menuBar->setGeometry(QRect(0, 0, 688, 17));
        MainWindow->setMenuBar(menuBar);
        mainToolBar = new QToolBar(MainWindow);
        mainToolBar->setObjectName(QString::fromUtf8("mainToolBar"));
        MainWindow->addToolBar(Qt::TopToolBarArea, mainToolBar);
        statusBar = new QStatusBar(MainWindow);
        statusBar->setObjectName(QString::fromUtf8("statusBar"));
        MainWindow->setStatusBar(statusBar);

        retranslateUi(MainWindow);

        QMetaObject::connectSlotsByName(MainWindow);
    } // setupUi

    void retranslateUi(QMainWindow *MainWindow)
    {
        MainWindow->setWindowTitle(QApplication::translate("MainWindow", "MainWindow", nullptr));
        groupBox->setTitle(QApplication::translate("MainWindow", "\346\216\247\345\210\266\346\240\217", nullptr));
        label->setText(QApplication::translate("MainWindow", "\344\270\262\345\217\243\345\217\267", nullptr));
        label_2->setText(QApplication::translate("MainWindow", "\346\263\242\347\211\271\347\216\207", nullptr));
        serial_port_switch->setText(QApplication::translate("MainWindow", "\346\211\223\345\274\200\344\270\262\345\217\243", nullptr));
        groupBox_2->setTitle(QApplication::translate("MainWindow", "\346\225\260\346\215\256\350\247\243\346\236\220", nullptr));
        groupBox_3->setTitle(QString());
        groupBox_4->setTitle(QApplication::translate("MainWindow", "\346\223\215\344\275\234\346\240\217", nullptr));
        savedata->setText(QApplication::translate("MainWindow", "\345\274\200\345\247\213\344\277\235\345\255\230", nullptr));
        checkBox_times->setText(QApplication::translate("MainWindow", "\345\256\232\346\227\266\345\201\234\346\255\242", nullptr));
        label_3->setText(QApplication::translate("MainWindow", "s", nullptr));
        checkBox_longtime->setText(QApplication::translate("MainWindow", "\351\225\277\346\227\266\351\207\207\351\233\206", nullptr));
        clear_data->setText(QApplication::translate("MainWindow", "\346\270\205\351\231\244\346\216\245\346\224\266", nullptr));
    } // retranslateUi

};

namespace Ui {
    class MainWindow: public Ui_MainWindow {};
} // namespace Ui

QT_END_NAMESPACE

#endif // UI_MAINWINDOW_H
