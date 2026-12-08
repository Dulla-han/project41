#ifndef VIDEOINPUTDIALOG_H
#define VIDEOINPUTDIALOG_H

#include <QDialog>

#include "input/videoreader.h"
#include "input/videoselection.h"

namespace Ui {
class VideoInputDialog;
}

class VideoInputDialog : public QDialog
{
    Q_OBJECT

public:
    explicit VideoInputDialog(QWidget *parent = nullptr);
    ~VideoInputDialog();
    //returns the selected video path and frame range
    VideoSelection selection() const;

private:
    Ui::VideoInputDialog *ui;

    void displayFrame(const VideoFrame &frame);
    //loads the frame at the requested time and refreshes the preview
    void showFrameAtTime(double seconds);
    void updateSelection();

    VideoReader videoReader;

    qint64 startFrameIndex = -1;
    qint64 endFrameIndex = -1;

    QString videoPath;

    VideoFrame currentFrame;

    //used to estimate selection memory
    qint64 frameBytes = 0;
};

#endif // VIDEOINPUTDIALOG_H
