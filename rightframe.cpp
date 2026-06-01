#include "rightframe.h"

#include <iostream>

#include <QColor>
#include <QPalette>
#include <QScreen>
#include <QGuiApplication>

RightFrame::InternalFrame::InternalFrame()
{
    QPalette currentPalette = palette();
    currentPalette.setColor(QPalette::Window, QColor(255, 255, 255));
    setPalette(currentPalette);
}

RightFrame::RightFrame(QWidget *parent)
    : QWidget(parent)
{
    layout = new QVBoxLayout;
    internalFrame = new InternalFrame;

    setLayout(layout);
    layout->addWidget(internalFrame);
}
