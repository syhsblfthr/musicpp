#ifndef MAINWIDGET_H
#define MAINWIDGET_H

#include "topframe.h"
#include "bottomframe.h"

#include <QWidget>
#include <QHBoxLayout>

class MainWidget : public QWidget
{
    Q_OBJECT

    QVBoxLayout *layout;
    QWidget *top, *bottom;

public:
    explicit MainWidget(QWidget *parent = nullptr);

signals:
};

#endif // MAINWIDGET_H
