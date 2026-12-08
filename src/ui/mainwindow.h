#ifndef MAINWINDOW_H
#define MAINWINDOW_H

#include <QMainWindow>
#include <QImage>
#include <QVector>
#include <QString>

#include "input/videoselection.h"
#include "algorithmpreviewrow.h"

class AlgorithmPreviewRow;
class AlgorithmBenchmarkColumn;
class RifeRunner;
class AmtRunner;

namespace Ui {
class MainWindow;
}

class MainWindow : public QMainWindow
{
    Q_OBJECT

public:
    explicit MainWindow(QWidget *parent = nullptr);
    ~MainWindow();

private:
    void loadFrames();
    void updateVisibleFrames();
    void runExperiment();
    //the currently loaded input is replaced only after successful loading
    void loadVideoSelection(const VideoSelection &selection);
    //loads the retained original inputs into each row, configures the navigation
    void showVideoSequence();
    //configures scrolling for three visible frames and returs to the start
    void configurePreviewSlider();
    //calculates the mean of per-frame MAE values for each algorithm
    void updateBenchmarkResults();
    //applies the checkbox, gain adn shared scale to preview rows
    void applyDifferenceMapSettings();
    //enables input changes only when neither runner nor video loading is active
    void updateExperimentControls();

    QVector<PreviewFrame> previewFrames;

    PreviewFrame startFrame;
    PreviewFrame endFrame;

    Ui::MainWindow *ui;

    AlgorithmPreviewRow *blendRow = nullptr;
    AlgorithmBenchmarkColumn *blendBenchmark = nullptr;

    AlgorithmPreviewRow *rifeRow = nullptr;
    AlgorithmBenchmarkColumn *rifeBenchmark = nullptr;
    RifeRunner *rifeRunner = nullptr;
    QVector<QImage> rifeInputs;
    QVector<PreviewFrame> rifePreviewFrames;

    AlgorithmPreviewRow *amtRow = nullptr;
    AlgorithmBenchmarkColumn *amtBenchmark = nullptr;
    AmtRunner *amtRunner = nullptr;
    QVector<PreviewFrame> amtPreviewFrames;
    int amtPairIndex = 0;

    int rifePairIndex = 0;

    int runMultiplier = 2;

    //uses the full 0-255 range until experiment finishes
    //afterwards contains the worst pixel error across both algorithms
    double sharedDifferenceMaximum = 255.0;

    VideoSelection videoSelection;
    VideoSequence videoSequence;
    bool videoLoading = false;

    bool algorithmIntepolated = false;

};

#endif // MAINWINDOW_H
