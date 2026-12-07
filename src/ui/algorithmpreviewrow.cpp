#include "algorithmpreviewrow.h"
#include "ui_algorithmpreviewrow.h"
#include "blendinterpolator.h"

#include <QResizeEvent>
#include <algorithm>
#include <QColor>
#include <cmath>

AlgorithmPreviewRow::AlgorithmPreviewRow(QWidget *parent)
    : QWidget(parent)
    , ui(new Ui::AlgorithmPreviewRow)
{
    ui->setupUi(this);
}

namespace {

    //calculates mean absolute RGB error at the original image resolution
    //zero error is black, incresing error moves from blue towards red
QImage makeDifferenceMap(const QImage &generated,
                         const QImage &reference,
                         double gain,
                         double maximumError)
{

    if (generated.isNull() || reference.isNull() ||
        generated.size() != reference.size()) {
        return QImage{};
    }

    const QImage first = generated.convertToFormat(QImage::Format_RGB32);
    const QImage second = reference.convertToFormat(QImage::Format_RGB32);

    QImage result(first.size(), QImage::Format_RGB32);

    if (result.isNull()) {
        return QImage{};
    }

    for (int y = 0; y < first.height(); y++) {
        const QRgb *a = reinterpret_cast<const QRgb *> (first.constScanLine(y));
        const QRgb *b = reinterpret_cast<const QRgb *> (second.constScanLine(y));

        QRgb *output = reinterpret_cast<QRgb *> (result.scanLine(y));

        for (int x = 0; x < first.width(); ++x) {
            const double error = (
                std::abs(qRed(a[x]) - qRed(b[x])) +
                std::abs(qGreen(a[x]) - qGreen(b[x])) +
                std::abs(qBlue(a[x]) - qBlue(b[x]))
                ) / 3.0;

            const double level = maximumError > 0.0
                ? std::clamp(error / maximumError * gain, 0.0, 1.0)
                                     : 0.0;

            const QColor color = QColor::fromHsvF(
                (1.0 - level) * 2.0 / 3.0,
                1.0,
                std::min(1.0, level * 4.0));

            output[x] = color.rgb();
        }
    }

    return result;
}

QImage makeReferenceTransition(
    const QImage &generated,
    const QImage &reference,
    double opacity) {

    return interpolateBlend(generated, reference, std::clamp(opacity, 0.0, 1.0));
}
}


AlgorithmPreviewRow::~AlgorithmPreviewRow()
{
    delete ui;
}

void AlgorithmPreviewRow::setAlgorithmName(const QString &name) {
    ui->algorithmNameLabel->setText(name);
}

void AlgorithmPreviewRow::setFrames(const QVector<PreviewFrame> &newFrames) {
    frames = newFrames;
    firstVisibleFrame = 0;
    updateFrames();
}

void AlgorithmPreviewRow::setFirstVisibleFrame(int index) {
    firstVisibleFrame = qMax(0, index);
    updateFrames();
}

void AlgorithmPreviewRow::updateFrames() {
    //creates an accessible array of UI objects
    FrameView *views[] = {
        ui->frameView1,
        ui->frameView2,
        ui->frameView3
    };

    QLabel *captions[] = {
        ui->frame1Label,
        ui->frame2Label,
        ui->frame3Label
    };

    for (int slot = 0; slot < 3; slot++) {
        const int index = firstVisibleFrame + slot;
        //accessing the array objects one at a time
        FrameView *view = views[slot];
        QLabel *caption = captions[slot];

        if (index >= frames.size()) {
            view->setImage(QImage());
            view->setText("Unknown");
            caption->setText("Unknown");
            continue;
        }

        const PreviewFrame &item = frames[index];

        QImage previous;
        QImage next;

        if (onionSkinEnabled && !item.isOriginal && !item.frame.isNull()) {
            for (int i = index - 1; i >= 0; --i) {
                if (frames[i].isOriginal) {
                    previous = frames[i].frame;
                    break;
                }
            }

            for (int i = index + 1; i < frames.size(); ++i) {
                if (frames[i].isOriginal) {
                    next = frames[i].frame;
                    break;
                }
            }
        }

        view->setImage(item.frame, previous, next, onionBalance);

        if (item.frame.isNull()) {
            caption->setText("Pending");
            view->setText("Waiting for next step");
            continue;
        }

        if ((differenceMapEnabled || referenceTransitionEnabled) && !item.isOriginal) {
            if (item.reference.isNull()) {
                view->setImage(QImage{});
                view->setText("No reference frame");
                caption->setText("Interpolated | No reference");
                continue;
            }

            const QImage comparison = differenceMapEnabled
                                          ?
                                          makeDifferenceMap(
                                                item.frame, item.reference, differenceGain, differenceMaximum)
                                          :
                                          makeReferenceTransition(
                                                item.frame, item.reference, referenceOpacity);

            view->setImage(comparison);

            if (comparison.isNull()) {
                view->setText("Unable to compare frames");
                caption->setText("Comparison unavailable");
            } else {
                caption->setText(differenceMapEnabled ?
                "Difference Map" : "Reference Transition");
            }

            continue;
        }

        if (index == 0) {
            caption->setText("Start Frame");
        } else if (index == frames.size() - 1) {
            caption->setText("Ending Frame");
        } else {
            QString textFrame = item.isOriginal ?
                QString("Original | Frame %1").arg(index + 1) :
                QString("Interpolated | Frame %1").arg(index + 1);
            caption->setText(textFrame);
        }
    }
}

//Resizing the window, the previous function did not work
void AlgorithmPreviewRow::resizeEvent(QResizeEvent *event) {
    QWidget::resizeEvent(event);

    const auto margins = ui->horizontalLayout->contentsMargins();
    const int spacing = ui->horizontalLayout->spacing();

    //Name of the algorithm has width of 80
    //There are 3 spaces
    const int availableWidth = width() - margins.left() - margins.right() - 80 - 3 * spacing;

    //compute the remaining amount of space
    const int imageWidth = std::max(120, availableWidth / 3);
    //depending on width we compute height to fit the 16:9 ratio
    const int imageHeight = std::max(90, (imageWidth * 9 + 15) / 16);

    const auto columnMargins = ui->verticalLayout->contentsMargins();
    const bool captionVisible = !ui->frame1Label->isHidden();
    const int captionHeight = captionVisible ? ui->frame1Label->height() : 0;
    const int columnSpacing = captionVisible ? ui->verticalLayout->spacing() : 0;

    const int rowHeight = margins.top() + margins.bottom()
    + columnMargins.top() + columnMargins.bottom()
                          + captionHeight + columnSpacing + imageHeight;

    if (height() != rowHeight) {
        setFixedHeight(rowHeight);
    }
}

void AlgorithmPreviewRow::setCaptionVisible(bool visible) {
    ui->frame1Label->setVisible(visible);
    ui->frame2Label->setVisible(visible);
    ui->frame3Label->setVisible(visible);
}

void AlgorithmPreviewRow::setOnionSkinEnabled(bool enabled, double balance) {
    onionSkinEnabled = enabled;
    onionBalance = balance;
    updateFrames();
}

void AlgorithmPreviewRow::setDifferenceMapEnabled(bool enabled, double gain, double maximumError) {
    differenceMapEnabled = enabled;
    differenceGain = gain;
    differenceMaximum = maximumError;

    updateFrames();
}

void AlgorithmPreviewRow::setReferenceEnabled(bool enabled, double opacity) {
    referenceTransitionEnabled = enabled;
    referenceOpacity = opacity;

    updateFrames();
}
