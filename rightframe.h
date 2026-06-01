#ifndef RIGHTFRAME_H
#define RIGHTFRAME_H

#include <QFrame>
#include <QWidget>
#include <QVBoxLayout>

class RightFrame : public QWidget
{
    Q_OBJECT

    QVBoxLayout *layout;

    class InternalFrame : public QFrame
    {
    public:
        InternalFrame();
    } *internalFrame;

public:
    explicit RightFrame(QWidget * = nullptr);
};

#endif // RIGHTFRAME_H
