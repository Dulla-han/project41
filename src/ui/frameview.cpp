#include "frameview.h"

#include <QPainter>

FrameView::FrameView(QWidget *parent) : QLabel(parent) {
    setMinimumSize(120, 90);
}

void FrameView::paintEvent(QPaintEvent *) {
    QPainter painter(this);
    painter.setRenderHint(QPainter::SmoothPixmapTransform);

    //default ratio to prevent deformation
    int frameWidth = width();
    int frameHeight = frameWidth * 9 / 16;

    if (frameHeight > height()) {
        frameHeight = height();
        frameWidth = frameHeight * 16 / 9;
    }

    const QRect frameRect(
        (width() - frameWidth) / 2,
        (height() - frameHeight) / 2,
        frameWidth,
        frameHeight);

    painter.fillRect(frameRect, Qt::black);

    if (image.isNull()) {
        painter.setPen(Qt::white);
        painter.drawText(frameRect, Qt::AlignCenter, text());
    } else {
        const QSize imageSize = image.size().scaled(frameRect.size(), Qt::KeepAspectRatio);

        const QRect imageRect(
            frameRect.x() + (frameRect.width() - imageSize.width()) / 2,
            frameRect.y() + (frameRect.height() - imageSize.height()) / 2,
            imageSize.width(),
            imageSize.height());

        painter.drawImage(imageRect, image);

        auto drawGhost = [&](const QImage &source, const QColor &color, double opacity) {
            if (source.isNull() || opacity <= 0.0) {
                return;
            }

            QImage ghost = source.scaled(
                imageRect.size(),
                Qt::IgnoreAspectRatio,
                Qt::SmoothTransformation)
            .convertToFormat(QImage::Format_Grayscale8)
            .convertToFormat(QImage::Format_RGB32);

            {
                QPainter tintPainter(&ghost);

                tintPainter.setCompositionMode(QPainter::CompositionMode_Multiply);

                tintPainter.fillRect(ghost.rect(), color);
            }

            painter.save();
            painter.setOpacity(opacity);
            painter.drawImage(imageRect, ghost);
            painter.restore();
        };

        drawGhost(previousImage, QColor(0, 255, 0), 0.5 * (1.0 - onionBalance));
        drawGhost(nextImage, QColor(255, 0, 0), 0.5 * onionBalance);
    }

    painter.setPen(Qt::gray);
    painter.drawRect(frameRect.adjusted(0,0,-1,-1));
}

void FrameView::setImage(const QImage &newImage,
                         const QImage &previous, const QImage &next,
                         double balance)
{
    image = newImage;
    previousImage = previous;
    nextImage = next;

    onionBalance = qBound(0.0, balance, 1.0);

    update();
}