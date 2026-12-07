#ifndef IMAGEMETRICS_H
#define IMAGEMETRICS_H

#include <QImage>

double calculateMAE(const QImage &reference, const QImage &generated);

double calculateMaxPixelError(const QImage &reference, const QImage &generated);

double calculateMSE(const QImage &reference, const QImage &generated);

double calculatePSNR(double mse);

#endif // IMAGEMETRICS_H
