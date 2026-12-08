#include "amtrunner.h"

#include <QCoreApplication>
#include <QDir>
#include <QFileInfo>
#include <QProcess>
#include <QTemporaryDir>
#include <memory>

AmtRunner::AmtRunner(QObject *parent)
    : QObject(parent)
{
}

bool AmtRunner::isRunning() const
{
    return running;
}

void AmtRunner::start(const QImage &startFrame,const QImage &endFrame, int multiplier)
{
    if (running)
        return;

    if (startFrame.isNull() || endFrame.isNull() ||
        startFrame.size() != endFrame.size()) {
        emit failed("Incorrect inputs of frames");
        return;
    }

    QDir projectDir(QCoreApplication::applicationDirPath());

    while (!projectDir.exists("algorithms/AMT-main/demos/demo_2x.py")) {
        if (!projectDir.cdUp()) {
            emit failed("Unable to find the AMT script.");
            return;
        }
    }

    const QString pythonPath = projectDir.filePath(".venv-rife/bin/python");
    const QString algorithmPath = projectDir.filePath("algorithms/AMT-main");
    const QString scriptPath = projectDir.filePath("algorithms/AMT-main/demos/demo_2x.py");
    const QString configPath = projectDir.filePath("algorithms/AMT-main/cfgs/AMT-S.yaml");
    const QString modelPath = projectDir.filePath("algorithms/AMT-main/pretrained/amt-s.pth");

    if (!QFileInfo::exists(pythonPath)) {
        emit failed("Unable to find Python in .venv-rife");
        return;
    }

    auto workDir = std::make_shared<QTemporaryDir>();

    if (!workDir->isValid()) {
        emit failed("Unable to make a work folder");
        return;
    }

    const QString firstPath = workDir->filePath("img0.png");
    const QString lastPath = workDir->filePath("img1.png");

    if (!startFrame.convertToFormat(QImage::Format_RGB888).save(firstPath)
        || !endFrame.convertToFormat(QImage::Format_RGB888).save(lastPath)) {
        emit failed("Unable to save the inputs");
        return;
    }

    int exponent = 0;
    for (int value = multiplier; value > 1; value /= 2)
        ++exponent;

    const QSize expectedSize = startFrame.size();

    //makes a new process to run AMT on
    auto *process = new QProcess(this);
    //meging the message and error outputs
    process->setProcessChannelMode(QProcess::MergedChannels);

    //sets the working folder of the running program
    process->setWorkingDirectory(algorithmPath);

    //a small function for cleanup at the end or the error occurrences
    auto cleanup = [this, process, workDir]() {
        running = false;
        process->deleteLater();
    };

    connect(process, &QProcess::errorOccurred,
            this, [this, process, cleanup](QProcess::ProcessError error) {
                //did it even start
                if (error == QProcess::FailedToStart) {
                    const QString message = process->errorString();
                    cleanup();
                    emit failed(message);
                }
            });

    connect(process, &QProcess::finished,
            this, [this, process, workDir, multiplier, expectedSize, cleanup]
            (int exitCode, QProcess::ExitStatus status) {
                //print logs for unsuccessful program completion
                if (status != QProcess::NormalExit || exitCode != 0) {
                    const QString log = QString::fromLocal8Bit(process->readAll());
                    cleanup();
                    emit failed("AMT calculation failed:\n" + log);
                    return;
                }

                QVector<QImage> results;

                for (int i = 0; i <= multiplier; ++i) {
                    const QString path = workDir->filePath(
                        QString("output/samples/sample_%1.png").arg(i, 4, 10, QChar('0')));

                    QImage frame(path);

                    if (frame.isNull() || frame.size() != expectedSize) {
                        cleanup();
                        emit failed("Incorrect output of AMT:\n" + path);
                        return;
                    }

                    results.append(frame);
                }

                cleanup();
                emit finished(results);
            });

    running = true;
    emit started();

    process->start(pythonPath, QStringList{
                                   scriptPath,
                                   "-c", configPath,
                                   "-p", modelPath,
                                    "-n", QString::number(exponent),
                                   "-i", firstPath, lastPath,
                                    "-o", workDir->filePath("output"),
                                   "--save_images"
                               }
                                    );
}

