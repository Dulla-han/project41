#ifndef ALGORITHMPREVIEWROW_H
#define ALGORITHMPREVIEWROW_H

#include <QWidget>
#include <QVector>
#include <QString>
#include <QImage>

//stores the image and whether it comes from original input
struct PreviewFrame {
    QImage frame;
    QImage reference;
    bool isOriginal=false;
};

namespace Ui {
class AlgorithmPreviewRow;
}

class AlgorithmPreviewRow : public QWidget
{
    Q_OBJECT

public:
    explicit AlgorithmPreviewRow(QWidget *parent = nullptr);
    ~AlgorithmPreviewRow();
    void setAlgorithmName(const QString &name);
    void setFrames(const QVector<PreviewFrame> &frames);
    void setFirstVisibleFrame(int index);
    void setCaptionVisible(bool visible);
    void setOnionSkinEnabled(bool enabled, double balance = 0.5);
    void setDifferenceMapEnabled(bool enabled, double gain = 4.0, double maximumError = 255.0);
    void setReferenceEnabled(bool enabled, double opacity = 0.5);

protected:
    void resizeEvent(QResizeEvent *event) override;

private:
    void updateFrames();

    QVector<PreviewFrame> frames;
    int firstVisibleFrame = 0;

    Ui::AlgorithmPreviewRow *ui;

    bool onionSkinEnabled = false;
    double onionBalance = 0.5;

    bool differenceMapEnabled = false;
    double differenceGain = 4.0;
    double differenceMaximum = 255.0;

    bool referenceTransitionEnabled = false;
    double referenceOpacity = 0.5;
};

#endif // ALGORITHMPREVIEWROW_H
