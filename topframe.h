#ifndef TOPFRAME_H
#define TOPFRAME_H

#include <QWidget>
#include <QHBoxLayout>

class TopFrame : public QWidget
{
    Q_OBJECT

    QHBoxLayout *layout;
    QWidget *left, *right;

public:
    explicit TopFrame(QWidget *parent = nullptr);

signals:
};

#endif // TOPFRAME_H
