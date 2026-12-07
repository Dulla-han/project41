#ifndef ALGORITHMBENCHMARKCOLUMN_H
#define ALGORITHMBENCHMARKCOLUMN_H

#include <QWidget>

namespace Ui {
class AlgorithmBenchmarkColumn;
}

class AlgorithmBenchmarkColumn : public QWidget
{
    Q_OBJECT

public:
    explicit AlgorithmBenchmarkColumn(QWidget *parent = nullptr);
    ~AlgorithmBenchmarkColumn();

    void setResults(const QString &algorithmName, double mae, int evaluatedFrames, double psnr = -1.0);

private:
    Ui::AlgorithmBenchmarkColumn *ui;
};

#endif // ALGORITHMBENCHMARKCOLUMN_H
