#include "macros.h"
#include "bottomframe.h"

#include <QLabel>

#include <iostream>

BottomFrame::BottomFrame(QWidget *parent)
    : QWidget{parent}
{
    QLabel *label = new QLabel("Hello, World!", this);

    // setMinimumHeight(SCREEN_HEIGHT * 0.1);

    std::cout << "Minimum height of widget: " << (this->minimumHeight()) << std::endl;
    std::cout << "Minimum height of text: " << (label->minimumHeight()) << std::endl;

    std::cout << "Maximum height of widget: " << (this->maximumHeight()) << std::endl;
    std::cout << "Maximum height of text: " << (label->maximumHeight()) << std::endl;
}
