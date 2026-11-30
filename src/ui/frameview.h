#ifndef FRAMEVIEW_H
#define FRAMEVIEW_H

#include <QLabel>
#include <QImage>

class FrameView : public QLabel {
public:
    explicit FrameView(QWidget *parent = nullptr);

    void setImage(const QImage &image,
                  const QImage &previous = QImage{}, const QImage &next = QImage{},
                  double balance = 0.5);

protected:
    void paintEvent(QPaintEvent *event) override;

private:
    QImage image;
    QImage previousImage;
    QImage nextImage;

    double onionBalance = 0.5;
};


#endif // FRAMEVIEW_H

