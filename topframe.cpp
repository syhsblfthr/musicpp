#include "topframe.h"
#include "leftframe.h"
#include "rightframe.h"

TopFrame::TopFrame(QWidget *parent)
    : QWidget{parent}
{
    layout = new QHBoxLayout;
    this->setLayout(layout);

    left = new LeftFrame;
    right = new RightFrame;

    layout->addWidget(left);
    layout->addWidget(right);
}
