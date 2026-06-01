#ifndef MACROS_H
#define MACROS_H

#include <QScreen>
#include <QGuiApplication>

#define SCREEN_HEIGHT QGuiApplication::primaryScreen()->size().height()
#define SCREEN_WIDTH QGuiApplication::primaryScreen()->size().width()

#endif // MACROS_H
