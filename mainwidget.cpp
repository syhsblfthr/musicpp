#include "mainwidget.h"

#include <QLabel>

MainWidget::MainWidget(QWidget *parent)
    : QWidget{parent}
{
    constexpr int topSize = 9, bottomSize = 1;

    layout = new QVBoxLayout;
    this->setLayout(layout);

    top = new TopFrame;
    bottom = new BottomFrame;

    layout->addWidget(top, topSize);
    layout->addWidget(bottom, bottomSize);
}
