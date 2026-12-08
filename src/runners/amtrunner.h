#ifndef AMTRUNNER_H
#define AMTRUNNER_H

#include <QObject>
#include <QImage>
#include <QString>
#include <QVector>

class AmtRunner : public QObject
{
    Q_OBJECT

public:
    explicit AmtRunner(QObject *parent = nullptr);

    void start(const QImage &startFrame, const QImage &endFrame, int multiplier);

    bool isRunning() const;

signals:
    void started();
    void finished(const QVector<QImage> &frames);
    void failed(const QString &message);

private:
    bool running = false;
};

#endif // AMTRUNNER_H
