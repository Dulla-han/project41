#include "imagemetrics.h"

#include <cmath>
#include <algorithm>
#include <limits>

double calculateMAE(const QImage &reference, const QImage &generated) {
    if (generated.isNull() || reference.isNull() || (generated.size() != reference.size())) {
        return -1.0;
    }

    const QImage first = generated.convertToFormat(QImage::Format_RGB32);
    const QImage second = reference.convertToFormat(QImage::Format_RGB32);

    double totalError = 0.0;

    for (int y = 0; y < first.height(); ++y) {
        const QRgb *a = reinterpret_cast<const QRgb *> (first.constScanLine(y));
        const QRgb *b = reinterpret_cast<const QRgb *> (second.constScanLine(y));

        for (int x = 0; x < first.width(); ++x) {
            totalError += std::abs(qRed(a[x]) - qRed(b[x]))
                          + std::abs(qGreen(a[x]) - qGreen(b[x]))
                          + std::abs(qBlue(a[x]) - qBlue(b[x]));
        }
    }

    const double channelCount = static_cast<double>(first.width()) * first.height() * 3.0;

    return totalError / channelCount;
}


double calculateMaxPixelError(const QImage &reference, const QImage &generated) {
    if (generated.isNull() || reference.isNull() || (generated.size() != reference.size())) {
        return -1.0;
    }

    const QImage first = generated.convertToFormat(QImage::Format_RGB32);
    const QImage second = reference.convertToFormat(QImage::Format_RGB32);

    int maximumSum = 0;
    for (int y = 0; y < first.height(); ++y) {
        const QRgb *a = reinterpret_cast<const QRgb *> (first.constScanLine(y));
        const QRgb *b = reinterpret_cast<const QRgb *> (second.constScanLine(y));

        for (int x = 0; x < first.width(); ++x) {
            const int sum = std::abs(qRed(a[x]) - qRed(b[x]))
            + std::abs(qGreen(a[x]) - qGreen(b[x]))
                + std::abs(qBlue(a[x]) - qBlue(b[x]));

            maximumSum = std::max(maximumSum, sum);
        }
    }

    return maximumSum / 3.0;
}


double calculateMSE(const QImage &reference, const QImage &generated) {
    if (generated.isNull() || reference.isNull() || (generated.size() != reference.size())) {
        return -1.0;
    }

    const QImage first = generated.convertToFormat(QImage::Format_RGB32);
    const QImage second = reference.convertToFormat(QImage::Format_RGB32);

    double totalSquaredError = 0.0;

    for (int y = 0; y < first.height(); ++y) {
        const QRgb *a = reinterpret_cast<const QRgb *> (first.constScanLine(y));
        const QRgb *b = reinterpret_cast<const QRgb *> (second.constScanLine(y));

        for (int x = 0; x < first.width(); ++x) {
            const double red = qRed(a[x]) - qRed(b[x]);
            const double green = qGreen(a[x]) - qGreen(b[x]);
            const double blue = qBlue(a[x]) - qBlue(b[x]);

            totalSquaredError += red * red + green * green + blue * blue;

        }
    }

    const double channelCount = static_cast<double>(first.width()) * first.height() * 3.0;

    return totalSquaredError / channelCount;
}

double calculatePSNR(double mse) {
    if (mse < 0.0) {
        return -1.0;
    }

    if (mse == 0.0) {
        return std::numeric_limits<double>::infinity();
    }

    return 10.0 * std::log10((255.0 * 255.0) / mse);
}