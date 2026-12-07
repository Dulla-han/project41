#include "algorithmbenchmarkcolumn.h"
#include "ui_algorithmbenchmarkcolumn.h"

#include <cmath>

AlgorithmBenchmarkColumn::AlgorithmBenchmarkColumn(QWidget *parent)
    : QWidget(parent)
    , ui(new Ui::AlgorithmBenchmarkColumn)
{
    ui->setupUi(this);
}

AlgorithmBenchmarkColumn::~AlgorithmBenchmarkColumn()
{
    delete ui;
}

void AlgorithmBenchmarkColumn::setResults(const QString &algorithmName, double mae, int evaluatedFrames, double psnr) {
    ui->algorithmNameLabel->setText(algorithmName);

    ui->maeValueLabel->setText(mae < 0.0 ? QString("N/A"): QString::number(mae, 'f', 3));

    ui->evaluatedFramesValueLabel->setText(QString("%1").arg(evaluatedFrames));

    if (psnr < 0.0) {
        ui->psnrValueLabel->setText("N/A");
    } else if (std::isinf(psnr)) {
        ui->psnrValueLabel->setText("Inf dB");
    } else {
        ui->psnrValueLabel->setText(QString("%1 dB").arg(psnr, 0, 'f', 2));
    }
}
