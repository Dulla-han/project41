/********************************************************************************
** Form generated from reading UI file 'mainwindow.ui'
**
** Created by: Qt User Interface Compiler version 6.11.2
**
** WARNING! All changes made in this file will be lost when recompiling UI file!
********************************************************************************/

#ifndef UI_MAINWINDOW_H
#define UI_MAINWINDOW_H

#include <QtCore/QVariant>
#include <QtGui/QAction>
#include <QtWidgets/QApplication>
#include <QtWidgets/QCheckBox>
#include <QtWidgets/QComboBox>
#include <QtWidgets/QGridLayout>
#include <QtWidgets/QHBoxLayout>
#include <QtWidgets/QLabel>
#include <QtWidgets/QMainWindow>
#include <QtWidgets/QMenu>
#include <QtWidgets/QMenuBar>
#include <QtWidgets/QPushButton>
#include <QtWidgets/QScrollArea>
#include <QtWidgets/QSlider>
#include <QtWidgets/QSpacerItem>
#include <QtWidgets/QStackedWidget>
#include <QtWidgets/QStatusBar>
#include <QtWidgets/QVBoxLayout>
#include <QtWidgets/QWidget>
#include "frameview.h"

QT_BEGIN_NAMESPACE

class Ui_MainWindow
{
public:
    QAction *actionLoadVideo;
    QAction *actionLoadFrames;
    QWidget *centralwidget;
    QGridLayout *gridLayout;
    QWidget *settingsPanel;
    QPushButton *runButton;
    QWidget *layoutWidget;
    QHBoxLayout *horizontalLayout_3;
    QHBoxLayout *horizontalLayout_2;
    QLabel *interpolationMulLabel;
    QComboBox *interpolationMulComboBox;
    QVBoxLayout *verticalLayout_2;
    QCheckBox *onionSkinCheckBox;
    QSlider *onionSkinSlider;
    QVBoxLayout *verticalLayout_5;
    QCheckBox *differenceMapCheckBox;
    QSlider *differenceGainSlider;
    QVBoxLayout *verticalLayout_6;
    QCheckBox *referenceTransitionCheckBox;
    QSlider *referenceOpacitySlider;
    QWidget *resultsPanel;
    QVBoxLayout *verticalLayout;
    QHBoxLayout *ButtonHorizontalLayout;
    QPushButton *previewButton;
    QPushButton *benchmarkButton;
    QStackedWidget *contentStack;
    QWidget *previewPage;
    QVBoxLayout *verticalLayout_3;
    QScrollArea *previewScrollArea;
    QWidget *previewRowsContainer;
    QVBoxLayout *verticalLayout_4;
    QWidget *algorithmPreview1;
    QHBoxLayout *horizontalLayout;
    QLabel *algorithmNameLabel;
    FrameView *startFrameLabel;
    FrameView *generatedFrameLabel;
    FrameView *endFrameLabel;
    QSpacerItem *verticalSpacer_2;
    QSlider *frameSlider;
    QWidget *benchmarkPage;
    QMenuBar *menubar;
    QMenu *menuFile;
    QMenu *menuLoad_Input;
    QMenu *menuSettings;
    QStatusBar *statusbar;

    void setupUi(QMainWindow *MainWindow)
    {
        if (MainWindow->objectName().isEmpty())
            MainWindow->setObjectName("MainWindow");
        MainWindow->resize(1085, 708);
        MainWindow->setAutoFillBackground(false);
        actionLoadVideo = new QAction(MainWindow);
        actionLoadVideo->setObjectName("actionLoadVideo");
        actionLoadVideo->setEnabled(false);
        actionLoadFrames = new QAction(MainWindow);
        actionLoadFrames->setObjectName("actionLoadFrames");
        centralwidget = new QWidget(MainWindow);
        centralwidget->setObjectName("centralwidget");
        gridLayout = new QGridLayout(centralwidget);
        gridLayout->setObjectName("gridLayout");
        settingsPanel = new QWidget(centralwidget);
        settingsPanel->setObjectName("settingsPanel");
        settingsPanel->setEnabled(true);
        settingsPanel->setMinimumSize(QSize(50, 50));
        settingsPanel->setStyleSheet(QString::fromUtf8("QWidget#settingsPanel {\n"
"	background-color: rgb(192, 28, 40);\n"
"}"));
        runButton = new QPushButton(settingsPanel);
        runButton->setObjectName("runButton");
        runButton->setGeometry(QRect(940, 0, 121, 50));
        QSizePolicy sizePolicy(QSizePolicy::Policy::Maximum, QSizePolicy::Policy::Fixed);
        sizePolicy.setHorizontalStretch(0);
        sizePolicy.setVerticalStretch(0);
        sizePolicy.setHeightForWidth(runButton->sizePolicy().hasHeightForWidth());
        runButton->setSizePolicy(sizePolicy);
        runButton->setMinimumSize(QSize(50, 50));
        runButton->setLayoutDirection(Qt::LayoutDirection::LeftToRight);
        layoutWidget = new QWidget(settingsPanel);
        layoutWidget->setObjectName("layoutWidget");
        layoutWidget->setGeometry(QRect(14, 0, 650, 51));
        horizontalLayout_3 = new QHBoxLayout(layoutWidget);
        horizontalLayout_3->setObjectName("horizontalLayout_3");
        horizontalLayout_3->setContentsMargins(0, 0, 0, 0);
        horizontalLayout_2 = new QHBoxLayout();
        horizontalLayout_2->setObjectName("horizontalLayout_2");
        interpolationMulLabel = new QLabel(layoutWidget);
        interpolationMulLabel->setObjectName("interpolationMulLabel");

        horizontalLayout_2->addWidget(interpolationMulLabel);

        interpolationMulComboBox = new QComboBox(layoutWidget);
        interpolationMulComboBox->addItem(QString());
        interpolationMulComboBox->addItem(QString());
        interpolationMulComboBox->addItem(QString());
        interpolationMulComboBox->addItem(QString());
        interpolationMulComboBox->setObjectName("interpolationMulComboBox");

        horizontalLayout_2->addWidget(interpolationMulComboBox);


        horizontalLayout_3->addLayout(horizontalLayout_2);

        verticalLayout_2 = new QVBoxLayout();
        verticalLayout_2->setObjectName("verticalLayout_2");
        onionSkinCheckBox = new QCheckBox(layoutWidget);
        onionSkinCheckBox->setObjectName("onionSkinCheckBox");

        verticalLayout_2->addWidget(onionSkinCheckBox);

        onionSkinSlider = new QSlider(layoutWidget);
        onionSkinSlider->setObjectName("onionSkinSlider");
        onionSkinSlider->setMaximum(100);
        onionSkinSlider->setValue(50);
        onionSkinSlider->setOrientation(Qt::Orientation::Horizontal);

        verticalLayout_2->addWidget(onionSkinSlider);


        horizontalLayout_3->addLayout(verticalLayout_2);

        verticalLayout_5 = new QVBoxLayout();
        verticalLayout_5->setObjectName("verticalLayout_5");
        differenceMapCheckBox = new QCheckBox(layoutWidget);
        differenceMapCheckBox->setObjectName("differenceMapCheckBox");

        verticalLayout_5->addWidget(differenceMapCheckBox);

        differenceGainSlider = new QSlider(layoutWidget);
        differenceGainSlider->setObjectName("differenceGainSlider");
        differenceGainSlider->setMinimum(1);
        differenceGainSlider->setMaximum(20);
        differenceGainSlider->setValue(4);
        differenceGainSlider->setOrientation(Qt::Orientation::Horizontal);

        verticalLayout_5->addWidget(differenceGainSlider);


        horizontalLayout_3->addLayout(verticalLayout_5);

        verticalLayout_6 = new QVBoxLayout();
        verticalLayout_6->setObjectName("verticalLayout_6");
        referenceTransitionCheckBox = new QCheckBox(layoutWidget);
        referenceTransitionCheckBox->setObjectName("referenceTransitionCheckBox");

        verticalLayout_6->addWidget(referenceTransitionCheckBox);

        referenceOpacitySlider = new QSlider(layoutWidget);
        referenceOpacitySlider->setObjectName("referenceOpacitySlider");
        referenceOpacitySlider->setMaximum(100);
        referenceOpacitySlider->setValue(50);
        referenceOpacitySlider->setOrientation(Qt::Orientation::Horizontal);

        verticalLayout_6->addWidget(referenceOpacitySlider);


        horizontalLayout_3->addLayout(verticalLayout_6);


        gridLayout->addWidget(settingsPanel, 1, 0, 1, 1);

        resultsPanel = new QWidget(centralwidget);
        resultsPanel->setObjectName("resultsPanel");
        resultsPanel->setMinimumSize(QSize(50, 50));
        resultsPanel->setMaximumSize(QSize(16777215, 16777215));
        resultsPanel->setStyleSheet(QString::fromUtf8("QWidget#resultsPanel {\n"
"    background-color: #e5efdf;\n"
"    border: 1px solid #779966;\n"
"}"));
        verticalLayout = new QVBoxLayout(resultsPanel);
        verticalLayout->setObjectName("verticalLayout");
        ButtonHorizontalLayout = new QHBoxLayout();
        ButtonHorizontalLayout->setObjectName("ButtonHorizontalLayout");
        previewButton = new QPushButton(resultsPanel);
        previewButton->setObjectName("previewButton");

        ButtonHorizontalLayout->addWidget(previewButton);

        benchmarkButton = new QPushButton(resultsPanel);
        benchmarkButton->setObjectName("benchmarkButton");

        ButtonHorizontalLayout->addWidget(benchmarkButton);


        verticalLayout->addLayout(ButtonHorizontalLayout);

        contentStack = new QStackedWidget(resultsPanel);
        contentStack->setObjectName("contentStack");
        contentStack->setStyleSheet(QString::fromUtf8("QStackedWidget#contentStack {\n"
"	background-color: rgb(255, 255, 255);\n"
"}"));
        previewPage = new QWidget();
        previewPage->setObjectName("previewPage");
        previewPage->setStyleSheet(QString::fromUtf8(""));
        verticalLayout_3 = new QVBoxLayout(previewPage);
        verticalLayout_3->setObjectName("verticalLayout_3");
        previewScrollArea = new QScrollArea(previewPage);
        previewScrollArea->setObjectName("previewScrollArea");
        previewScrollArea->setStyleSheet(QString::fromUtf8(""));
        previewScrollArea->setWidgetResizable(true);
        previewRowsContainer = new QWidget();
        previewRowsContainer->setObjectName("previewRowsContainer");
        previewRowsContainer->setGeometry(QRect(0, 0, 1029, 487));
        verticalLayout_4 = new QVBoxLayout(previewRowsContainer);
        verticalLayout_4->setObjectName("verticalLayout_4");
        algorithmPreview1 = new QWidget(previewRowsContainer);
        algorithmPreview1->setObjectName("algorithmPreview1");
        QSizePolicy sizePolicy1(QSizePolicy::Policy::Preferred, QSizePolicy::Policy::Expanding);
        sizePolicy1.setHorizontalStretch(0);
        sizePolicy1.setVerticalStretch(0);
        sizePolicy1.setHeightForWidth(algorithmPreview1->sizePolicy().hasHeightForWidth());
        algorithmPreview1->setSizePolicy(sizePolicy1);
        algorithmPreview1->setMinimumSize(QSize(0, 130));
        algorithmPreview1->setMaximumSize(QSize(16777215, 16777215));
        horizontalLayout = new QHBoxLayout(algorithmPreview1);
        horizontalLayout->setObjectName("horizontalLayout");
        algorithmNameLabel = new QLabel(algorithmPreview1);
        algorithmNameLabel->setObjectName("algorithmNameLabel");
        algorithmNameLabel->setMinimumSize(QSize(80, 0));
        algorithmNameLabel->setMaximumSize(QSize(80, 16777215));
        algorithmNameLabel->setFrameShape(QFrame::Shape::Box);

        horizontalLayout->addWidget(algorithmNameLabel);

        startFrameLabel = new FrameView(algorithmPreview1);
        startFrameLabel->setObjectName("startFrameLabel");
        startFrameLabel->setMinimumSize(QSize(120, 90));
        startFrameLabel->setFrameShape(QFrame::Shape::Box);
        startFrameLabel->setAlignment(Qt::AlignmentFlag::AlignHCenter|Qt::AlignmentFlag::AlignTop);

        horizontalLayout->addWidget(startFrameLabel);

        generatedFrameLabel = new FrameView(algorithmPreview1);
        generatedFrameLabel->setObjectName("generatedFrameLabel");
        generatedFrameLabel->setMinimumSize(QSize(120, 90));
        generatedFrameLabel->setFrameShape(QFrame::Shape::Box);
        generatedFrameLabel->setAlignment(Qt::AlignmentFlag::AlignHCenter|Qt::AlignmentFlag::AlignTop);

        horizontalLayout->addWidget(generatedFrameLabel);

        endFrameLabel = new FrameView(algorithmPreview1);
        endFrameLabel->setObjectName("endFrameLabel");
        endFrameLabel->setMinimumSize(QSize(120, 90));
        endFrameLabel->setFrameShape(QFrame::Shape::Box);
        endFrameLabel->setAlignment(Qt::AlignmentFlag::AlignHCenter|Qt::AlignmentFlag::AlignTop);

        horizontalLayout->addWidget(endFrameLabel);

        horizontalLayout->setStretch(1, 1);
        horizontalLayout->setStretch(2, 1);
        horizontalLayout->setStretch(3, 1);

        verticalLayout_4->addWidget(algorithmPreview1);

        verticalSpacer_2 = new QSpacerItem(20, 40, QSizePolicy::Policy::Minimum, QSizePolicy::Policy::Expanding);

        verticalLayout_4->addItem(verticalSpacer_2);

        previewScrollArea->setWidget(previewRowsContainer);

        verticalLayout_3->addWidget(previewScrollArea);

        frameSlider = new QSlider(previewPage);
        frameSlider->setObjectName("frameSlider");
        frameSlider->setOrientation(Qt::Orientation::Horizontal);

        verticalLayout_3->addWidget(frameSlider);

        contentStack->addWidget(previewPage);
        benchmarkPage = new QWidget();
        benchmarkPage->setObjectName("benchmarkPage");
        contentStack->addWidget(benchmarkPage);

        verticalLayout->addWidget(contentStack);


        gridLayout->addWidget(resultsPanel, 0, 0, 1, 1);

        MainWindow->setCentralWidget(centralwidget);
        menubar = new QMenuBar(MainWindow);
        menubar->setObjectName("menubar");
        menubar->setGeometry(QRect(0, 0, 1085, 26));
        menuFile = new QMenu(menubar);
        menuFile->setObjectName("menuFile");
        menuLoad_Input = new QMenu(menuFile);
        menuLoad_Input->setObjectName("menuLoad_Input");
        menuSettings = new QMenu(menubar);
        menuSettings->setObjectName("menuSettings");
        MainWindow->setMenuBar(menubar);
        statusbar = new QStatusBar(MainWindow);
        statusbar->setObjectName("statusbar");
        MainWindow->setStatusBar(statusbar);

        menubar->addAction(menuFile->menuAction());
        menubar->addAction(menuSettings->menuAction());
        menuFile->addAction(menuLoad_Input->menuAction());
        menuLoad_Input->addAction(actionLoadVideo);
        menuLoad_Input->addAction(actionLoadFrames);

        retranslateUi(MainWindow);

        contentStack->setCurrentIndex(0);


        QMetaObject::connectSlotsByName(MainWindow);
    } // setupUi

    void retranslateUi(QMainWindow *MainWindow)
    {
        MainWindow->setWindowTitle(QCoreApplication::translate("MainWindow", "MainWindow", nullptr));
        actionLoadVideo->setText(QCoreApplication::translate("MainWindow", "Load Video (mp4, gif)", nullptr));
#if QT_CONFIG(shortcut)
        actionLoadVideo->setShortcut(QCoreApplication::translate("MainWindow", "Ctrl+O", nullptr));
#endif // QT_CONFIG(shortcut)
        actionLoadFrames->setText(QCoreApplication::translate("MainWindow", "Load Frames (png, jpg)", nullptr));
#if QT_CONFIG(shortcut)
        actionLoadFrames->setShortcut(QCoreApplication::translate("MainWindow", "Ctrl+I", nullptr));
#endif // QT_CONFIG(shortcut)
        runButton->setText(QCoreApplication::translate("MainWindow", "Run", nullptr));
        interpolationMulLabel->setText(QCoreApplication::translate("MainWindow", "Interpolation Multiplier", nullptr));
        interpolationMulComboBox->setItemText(0, QCoreApplication::translate("MainWindow", "2x", nullptr));
        interpolationMulComboBox->setItemText(1, QCoreApplication::translate("MainWindow", "4x", nullptr));
        interpolationMulComboBox->setItemText(2, QCoreApplication::translate("MainWindow", "8x", nullptr));
        interpolationMulComboBox->setItemText(3, QCoreApplication::translate("MainWindow", "16x", nullptr));

        onionSkinCheckBox->setText(QCoreApplication::translate("MainWindow", "Onion skin", nullptr));
        differenceMapCheckBox->setText(QCoreApplication::translate("MainWindow", "Difference Map", nullptr));
        referenceTransitionCheckBox->setText(QCoreApplication::translate("MainWindow", "Reference Transition", nullptr));
        previewButton->setText(QCoreApplication::translate("MainWindow", "Preview", nullptr));
        benchmarkButton->setText(QCoreApplication::translate("MainWindow", "Benchmark", nullptr));
        algorithmNameLabel->setText(QCoreApplication::translate("MainWindow", "Blend", nullptr));
        startFrameLabel->setText(QCoreApplication::translate("MainWindow", "Start Frame", nullptr));
        generatedFrameLabel->setText(QCoreApplication::translate("MainWindow", "Generated Frame", nullptr));
        endFrameLabel->setText(QCoreApplication::translate("MainWindow", "End Frame", nullptr));
        menuFile->setTitle(QCoreApplication::translate("MainWindow", "File", nullptr));
        menuLoad_Input->setTitle(QCoreApplication::translate("MainWindow", "Load Input", nullptr));
        menuSettings->setTitle(QCoreApplication::translate("MainWindow", "Settings", nullptr));
    } // retranslateUi

};

namespace Ui {
    class MainWindow: public Ui_MainWindow {};
} // namespace Ui

QT_END_NAMESPACE

#endif // UI_MAINWINDOW_H
