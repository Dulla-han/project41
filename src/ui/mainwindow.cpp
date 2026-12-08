#include "mainwindow.h"
#include "ui_mainwindow.h"
#include "blendinterpolator.h"
#include "algorithmpreviewrow.h"
#include "runners/riferunner.h"
#include "videoinputdialog.h"
#include "algorithmbenchmarkcolumn.h"
#include "imagemetrics.h"
#include "runners/amtrunner.h"

#include <QFileDialog>
#include <QMessageBox>
#include <QPixmap>
#include <QAction>
#include <QSlider>
#include <algorithm>
#include <QVBoxLayout>
#include <QFutureWatcher>
#include <QtConcurrentRun>
#include <QCheckBox>
#include <cmath>
#include <QHBoxLayout>

MainWindow::MainWindow(QWidget *parent)
    : QMainWindow(parent)
    //makes class able to access the UI objects
    , ui(new Ui::MainWindow)
{
    ui->setupUi(this);

    //BENCHMARK PAGE SETUP
    auto *benchmarkLayout = new QHBoxLayout(ui->benchmarkPage);

    blendBenchmark = new AlgorithmBenchmarkColumn(ui->benchmarkPage);
    rifeBenchmark = new AlgorithmBenchmarkColumn(ui->benchmarkPage);
    amtBenchmark = new AlgorithmBenchmarkColumn(ui->benchmarkPage);

    benchmarkLayout->addWidget(blendBenchmark);
    benchmarkLayout->addWidget(rifeBenchmark);
    benchmarkLayout->addWidget(amtBenchmark);

    blendBenchmark->setResults("Blend", -1.0, 0);
    rifeBenchmark->setResults("RIFE", -1.0, 0);
    amtBenchmark->setResults("AMT", -1.0, 0);

    auto algorithmStarted = [this]() {
        updateExperimentControls();
        ui->statusbar->showMessage("INTERPOLATION running...");
    };

    auto algorithmFailed = [this](const QString &message) {
        updateExperimentControls();

        QMessageBox::warning(this, "Intepolation error :(", message);
    };

    //RIFE SETUP
    rifeRunner = new RifeRunner(this);

    connect(rifeRunner, &RifeRunner::started,
            this, algorithmStarted);

    connect(rifeRunner, &RifeRunner::finished,
            this, [this](const QVector<QImage> &frames) {
                const int offset = rifePairIndex * runMultiplier;

                for (int step = 1; step < runMultiplier; ++step) {
                    rifePreviewFrames[offset + step].frame = frames[step];
                }

                rifeRow->setFrames(rifePreviewFrames);
                updateBenchmarkResults();
                updateVisibleFrames();

                ++rifePairIndex;

                if (rifePairIndex + 1 < rifeInputs.size()) {
                    rifeRunner->start(
                        rifeInputs[rifePairIndex],
                        rifeInputs[rifePairIndex + 1],
                        runMultiplier);
                    return;
                }

                updateExperimentControls();
                ui->statusbar->showMessage("RIFE finished", 5000);
            });

    connect(rifeRunner, &RifeRunner::failed,
            this, algorithmFailed);

    //AMT SETUP
    amtRunner = new AmtRunner(this);

    connect(amtRunner, &AmtRunner::started,
            this, algorithmStarted);

    connect(amtRunner, &AmtRunner::finished,
            this, [this](const QVector<QImage> &frames) {
        const int offset = amtPairIndex * runMultiplier;

        for (int step = 1; step < runMultiplier; ++step) {
            amtPreviewFrames[offset + step].frame = frames[step];
        }

        amtRow->setFrames(amtPreviewFrames);
        updateBenchmarkResults();
        updateVisibleFrames();

        ++amtPairIndex;

        if (amtPairIndex + 1 < rifeInputs.size()) {
            amtRunner->start(
                rifeInputs[amtPairIndex],
                rifeInputs[amtPairIndex + 1],
                runMultiplier);
            return;
        }

        updateExperimentControls();
        ui->statusbar->showMessage("AMT finished", 5000);
    });

    connect(amtRunner, &AmtRunner::failed,
            this, algorithmFailed);

    ui->algorithmPreview1->hide();

    //ALGORITHM ROWS SETUP
    blendRow = new AlgorithmPreviewRow(ui->previewRowsContainer);
    blendRow->setAlgorithmName("Blend");
    blendRow->setMinimumHeight(130);

    auto *rowsLayout = qobject_cast<QVBoxLayout *>(
        ui->previewRowsContainer->layout()
    );

    rifeRow = new AlgorithmPreviewRow(ui->previewRowsContainer);
    rifeRow->setAlgorithmName("RIFE");
    rifeRow->setMinimumHeight(130);

    amtRow = new AlgorithmPreviewRow(ui->previewRowsContainer);
    amtRow->setAlgorithmName("AMT");
    amtRow->setMinimumHeight(130);
    amtRow->setCaptionVisible(false);

    if (rowsLayout) {
        //inserts a new algorithm row to the beginning of the list
        rowsLayout->insertWidget(0, blendRow);
        blendRow->setCaptionVisible(true);
        rowsLayout->insertWidget(1, rifeRow);
        rifeRow->setCaptionVisible(false);
        rowsLayout->insertWidget(2, amtRow);
        amtRow->setCaptionVisible(false);
    }

    //SETUP INTERPOLATION MULTIPLIER COMBOBOX
    ui->interpolationMulComboBox->setItemData(0, 2);
    ui->interpolationMulComboBox->setItemData(1, 4);
    ui->interpolationMulComboBox->setItemData(2, 8);
    ui->interpolationMulComboBox->setItemData(3, 16);

    //SLIDER SETUP
    ui->frameSlider->setRange(0, 0);
    ui->frameSlider->setSingleStep(1);
    ui->frameSlider->setPageStep(1);
    ui->frameSlider->setEnabled(false);

    connect(ui->frameSlider, &QSlider::valueChanged,
            this, [this](int) {
        updateVisibleFrames();
    });

    //BUTTON AND MENU SETUP
    ui->runButton->setEnabled(false);
    //VIDEO DIALOG INPUT SETUP
    ui->actionLoadVideo->setEnabled(true);
    connect(ui->actionLoadVideo, &QAction::triggered,
            this, [this] () {
        if (videoLoading || rifeRunner->isRunning() || amtRunner->isRunning()) {
            return;
        }

        VideoInputDialog dialog(this);

        //cancel leaves the previously stored selection unchanged
        if (dialog.exec() != QDialog::Accepted) {
            return;
        }

        loadVideoSelection(dialog.selection());
    });

    //FRAME SETUP
    //LOAD
    connect(ui->actionLoadFrames, &QAction::triggered,
            this, &MainWindow::loadFrames);

    //PREVIEW PAGE SWITCH
    connect(ui->previewButton, &QPushButton::clicked,
            this, [this](){
        ui->contentStack->setCurrentWidget(ui->previewPage);
    });

    //BENCHMARK PAGE BUTTON
    connect(ui->benchmarkButton, &QPushButton::clicked,
            this, [this](){
        ui->contentStack->setCurrentWidget(ui->benchmarkPage);
    });

    //ALGORITHM RUN SETUP
    connect(ui->runButton, &QPushButton::clicked,
            this, &MainWindow::runExperiment);

    //ONION SKIN SETUP
    auto updateOnionSkin = [this]() {
        const bool enabled = ui->onionSkinCheckBox->isChecked();
        const double balance = ui->onionSkinSlider->value() / 100.0;

        ui->onionSkinSlider->setEnabled(enabled);
        blendRow->setOnionSkinEnabled(enabled, balance);
        rifeRow->setOnionSkinEnabled(enabled, balance);
        amtRow->setOnionSkinEnabled(enabled, balance);
    };

    connect(ui->onionSkinCheckBox, &QCheckBox::toggled,
            this, updateOnionSkin);

    connect(ui->onionSkinSlider, &QSlider::valueChanged,
            this, updateOnionSkin);

    updateOnionSkin();

    //DIFFERENCE MAP SETUP
    connect(ui->differenceMapCheckBox, &QCheckBox::toggled,
            this, &MainWindow::applyDifferenceMapSettings);

    connect(ui->differenceGainSlider, &QSlider::valueChanged,
            this, &MainWindow::applyDifferenceMapSettings);

    applyDifferenceMapSettings();

    //REFERENCE TRANSITION SETUP
    auto updateReferenceTransition = [this]() {
        const bool enabled = ui->referenceTransitionCheckBox->isChecked();
        const double opacity = ui->referenceOpacitySlider->value() / 100.0;

        ui->referenceOpacitySlider->setEnabled(enabled);

        blendRow->setReferenceEnabled(enabled, opacity);
        rifeRow->setReferenceEnabled(enabled, opacity);
        amtRow->setReferenceEnabled(enabled, opacity);
    };

    connect(ui->referenceTransitionCheckBox, &QCheckBox::toggled,
            this, updateReferenceTransition);

    connect(ui->referenceOpacitySlider, &QSlider::valueChanged,
            this, updateReferenceTransition);

    updateReferenceTransition();
}

MainWindow::~MainWindow()
{
    delete ui;
}

//opens 2 dialogs and loads 2 frames
void MainWindow::loadFrames(){
    const QString filter = "Images (*.png *.jpg *.jpeg *.bmp)";
    const QString startPath = QFileDialog::getOpenFileName(this, "Choose the starting frame", QString(), filter);

    if (startPath.isEmpty()){
        return;
    }

    const QString endPath = QFileDialog::getOpenFileName(this, "Choose the ending frame", QString(), filter);

    if (endPath.isEmpty()){
        return;
    }

    blendBenchmark->setResults("Blend", -1.0, 0);
    rifeBenchmark->setResults("RIFE", -1.0, 0);
    amtBenchmark->setResults("AMT", -1.0, 0);

    PreviewFrame newStart{};
    newStart.frame = QImage(startPath);
    newStart.isOriginal = true;
    PreviewFrame newEnd{};
    newEnd.frame = QImage(endPath);
    newEnd.isOriginal = true;

    if(newStart.frame.isNull() || newEnd.frame.isNull()) {
        QMessageBox::warning(this, "Error", "One of the frames could not be loaded");
        return;
    }


    if(newStart.frame.size() != newEnd.frame.size()) {
        QMessageBox::warning(this, "Error", "Sizes of images does not match");
        return;
    }

    videoSequence = VideoSequence{};
    videoSelection = VideoSelection{};

    startFrame = newStart;
    endFrame = newEnd;

    ui->contentStack->setCurrentWidget(ui->previewPage);

    //adding 3 Images to the previewFrames
    previewFrames = {
        startFrame,
        PreviewFrame{},
        endFrame
    };

    blendRow->setFrames(previewFrames);
    rifeRow->setFrames(previewFrames);
    amtRow->setFrames(previewFrames);

    configurePreviewSlider();

    ui->runButton->setEnabled(true);
}

void MainWindow::updateVisibleFrames() {
    const int index = ui->frameSlider->value();

    blendRow->setFirstVisibleFrame(index);
    rifeRow->setFirstVisibleFrame(index);
    amtRow->setFirstVisibleFrame(index);
}

void MainWindow::updateBenchmarkResults() {
    auto evaluate = [](const QVector<PreviewFrame> &frames, AlgorithmBenchmarkColumn *column, const QString &name) {
        double totalMAE = 0.0;
        double totalSquaredError = 0.0;
        double totalChannels = 0.0;
        int count = 0;

        for (const PreviewFrame &item : frames) {
            if (item.isOriginal) {
                continue;
            }

            const double mae = calculateMAE(item.reference, item.frame);

            if (mae < 0.0) {
                continue;
            }

            const double mse = calculateMSE(item.reference, item.frame);
            const double channelCount = static_cast<double>(item.frame.width()) * item.frame.height() * 3.0;

            totalMAE += mae;

            //weight by image size to obtain MSE across all
            //evaluated RGB channel values is the sequence
            totalSquaredError += mse * channelCount;
            totalChannels += channelCount;

            count++;
        }

        const double sequenceMSE = totalChannels > 0.0
                                                   ? totalSquaredError / totalChannels
                                       : -1.0;

        column->setResults(name, count > 0 ? totalMAE / count : -1.0, count, calculatePSNR(sequenceMSE));
    };

    evaluate(previewFrames, blendBenchmark, "Blend");
    evaluate(rifePreviewFrames, rifeBenchmark, "RIFE");
    evaluate(amtPreviewFrames, amtBenchmark, "AMT");

    //recalculate the common scale whenever either algorithm delivers results
    sharedDifferenceMaximum = 0.0;

    for (const auto *sequence : {&previewFrames, &rifePreviewFrames, &amtPreviewFrames}) {
        for (const PreviewFrame &item : *sequence) {
            if (item.isOriginal) {
                continue;
            }

            sharedDifferenceMaximum = std::max(
                sharedDifferenceMaximum,
                calculateMaxPixelError(item.reference, item.frame));
        }
    }

    applyDifferenceMapSettings();
}

void MainWindow::runExperiment() {
    if (rifeRunner->isRunning() || amtRunner->isRunning() || videoLoading) return;

    runMultiplier = ui->interpolationMulComboBox->currentData().toInt();

    if (runMultiplier != 2 && runMultiplier != 4 && runMultiplier!= 8 && runMultiplier!= 16 ) {
        return;
    }

    rifeInputs.clear();

    if (!videoSequence.inputPositions.isEmpty()) {
        for (const qint64 position : videoSequence.inputPositions) {
            rifeInputs.append(videoSequence.originals[position].image);
        }
    } else {
        if (startFrame.frame.isNull() || endFrame.frame.isNull()) {
            return;
        }

        rifeInputs.append(startFrame.frame);
        rifeInputs.append(endFrame.frame);
    }

    if (rifeInputs.size() < 2) {
        return;
    }

    blendBenchmark->setResults("Blend", -1.0, 0);
    rifeBenchmark->setResults("RIFE", -1.0, 0);
    amtBenchmark->setResults("AMT", -1.0, 0);

    sharedDifferenceMaximum = 255.0;
    applyDifferenceMapSettings();

    previewFrames.clear();
    rifePreviewFrames.clear();
    rifePairIndex = 0;
    amtPairIndex = 0;

    for (qsizetype pair = 0; pair + 1 < rifeInputs.size(); ++pair) {
        const QImage &first = rifeInputs[pair];
        const QImage &last = rifeInputs[pair + 1];

        //each interval contributes its starting original
        //and intermediate positions
        //its ending original belongs to the following interval
        //so its not duplicated
        previewFrames.append(PreviewFrame{first, QImage{}, true});
        rifePreviewFrames.append(PreviewFrame{first, QImage{}, true});

        for (int step = 1; step < runMultiplier; ++step) {
            const double t = static_cast<double>(step) / runMultiplier;

            QImage reference;

            //matching the reference images based on timestamps
            if(!videoSequence.inputPositions.isEmpty()) {
                const qint64 firstPosition = videoSequence.inputPositions[pair];
                const qint64 lastPosition = videoSequence.inputPositions[pair + 1];

                const double firstTime = videoSequence.originals[firstPosition].timeSeconds;
                const double lastTime = videoSequence.originals[lastPosition].timeSeconds;

                if (firstTime >= 0.0 && lastTime > firstTime) {
                    const double targetTime = firstTime + t * (lastTime - firstTime);

                    for (qint64 pos = firstPosition + 1; pos < lastPosition; ++pos) {
                        const VideoFrame &original = videoSequence.originals[pos];

                        if (original.timeSeconds >= 0.0 && std::abs(original.timeSeconds - targetTime) <= 0.000001) {
                            reference = original.image;
                            break;
                        }
                    }
                }
            }

            previewFrames.append(
                PreviewFrame {
                    interpolateBlend(first, last, t),
                    reference,
                    false
                });

            rifePreviewFrames.append(
                PreviewFrame {
                    QImage{},
                    reference,
                    false
                });
        }
    }

    previewFrames.append(PreviewFrame{rifeInputs.last(), QImage{}, true});
    rifePreviewFrames.append(PreviewFrame{rifeInputs.last(), QImage{}, true});
    amtPreviewFrames = rifePreviewFrames;
    blendRow->setFrames(previewFrames);
    rifeRow->setFrames(rifePreviewFrames);
    amtRow->setFrames(amtPreviewFrames);

    ui->contentStack->setCurrentWidget(ui->previewPage);
    configurePreviewSlider();
    updateBenchmarkResults();

    rifeRunner->start(rifeInputs[0], rifeInputs[1], runMultiplier);
    amtRunner->start(rifeInputs[0], rifeInputs[1], runMultiplier);
}

void MainWindow::loadVideoSelection(const VideoSelection &selection) {
    if (videoLoading || rifeRunner->isRunning() || amtRunner->isRunning()) {
        return;
    }

    videoLoading = true;

    ui->runButton->setEnabled(false);
    ui->actionLoadFrames->setEnabled(false);
    ui->actionLoadVideo->setEnabled(false);
    ui->statusbar->showMessage("Loading video frames...");

    //watches the result and is automatically destroyed with the window
    auto *watcher = new QFutureWatcher<VideoSequence>(this);

    connect(watcher, &QFutureWatcher<VideoSequence>::finished,
            this, [this, watcher, selection]() {
        const VideoSequence result = watcher->result();
        watcher->deleteLater();

        videoLoading = false;

        ui->actionLoadFrames->setEnabled(true);
        ui->actionLoadVideo->setEnabled(true);

        if (!result.error.isEmpty()) {
            ui->runButton->setEnabled(videoSequence.inputPositions.size() >= 2 ||
                                    (!startFrame.frame.isNull() &&
                                    !endFrame.frame.isNull()));

            ui->statusbar->showMessage("Video loading failed", 5000);

            QMessageBox::warning(this, "Video Error", result.error);

            return;
        }

        videoSelection = selection;
        videoSequence = result;

        startFrame.frame = QImage{};
        startFrame.isOriginal = false;
        endFrame.frame = QImage{};
        endFrame.isOriginal= false;

        blendBenchmark->setResults("Blend", -1.0, 0);
        rifeBenchmark->setResults("RIFE", -1.0, 0);
        amtBenchmark->setResults("AMT", -1.0, 0);

        showVideoSequence();

        ui->runButton->setEnabled(
            videoSequence.inputPositions.size() >= 2 ||
            (!startFrame.frame.isNull() && !endFrame.frame.isNull()));

        ui->statusbar->showMessage(QString("Loaded %1 original frames | %2 algorithm input frames")
                                       .arg(videoSequence.originals.size())
                                       .arg(videoSequence.inputPositions.size()));
    });

    //capture only selection by value
    //the worker doesn't depend on the main window remaining alive
    watcher->setFuture(QtConcurrent::run([selection](){
        return loadVideoSequence(selection);
        })
    );
}

void MainWindow::showVideoSequence() {
    previewFrames.clear();
    previewFrames.reserve(videoSequence.inputPositions.size());

    for (const qint64 position : videoSequence.inputPositions) {
        previewFrames.append(PreviewFrame{videoSequence.originals[position].image, QImage{}, true});
    }

    blendRow->setFrames(previewFrames);
    rifeRow->setFrames(previewFrames);
    amtRow->setFrames(previewFrames);

    configurePreviewSlider();
}

void MainWindow::configurePreviewSlider() {
    const int maximumIndex = std::max(0, static_cast<int>(previewFrames.size()) - 3);

    ui->frameSlider->setRange(0, maximumIndex);
    ui->frameSlider->setValue(0);
    ui->frameSlider->setEnabled(maximumIndex > 0);

    updateVisibleFrames();
}

void MainWindow::applyDifferenceMapSettings() {
    const bool enabled = ui->differenceMapCheckBox->isChecked();
    const double gain = ui->differenceGainSlider->value();

    ui->differenceGainSlider->setEnabled(enabled);

    blendRow->setDifferenceMapEnabled(enabled, gain, sharedDifferenceMaximum);
    rifeRow->setDifferenceMapEnabled(enabled, gain, sharedDifferenceMaximum);
    amtRow->setDifferenceMapEnabled(enabled, gain, sharedDifferenceMaximum);

    ui->differenceMapCheckBox->setToolTip(QString("Shared maximum pixel error: %1 / 255")
                                              .arg(sharedDifferenceMaximum, 0, 'f', 3));
}

void MainWindow::updateExperimentControls(){
    const bool busy = videoLoading || rifeRunner->isRunning() || amtRunner->isRunning();
    const bool hasInput = videoSequence.inputPositions.size() >= 2
                          || (!startFrame.frame.isNull()
                              && !endFrame.frame.isNull());

    ui->runButton->setEnabled(!busy && hasInput);
    ui->actionLoadFrames->setEnabled(!busy);
    ui->actionLoadVideo->setEnabled(!busy);
    ui->interpolationMulComboBox->setEnabled(!busy);
}