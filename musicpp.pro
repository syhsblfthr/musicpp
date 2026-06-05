PACKAGECONFIG += "static"
QT += widgets multimedia

CONFIG += c++17

# You can make your code fail to compile if it uses deprecated APIs.
# In order to do so, uncomment the following line.
#DEFINES += QT_DISABLE_DEPRECATED_BEFORE=0x060000    # disables all the APIs deprecated before Qt 6.0.0

SOURCES += \
    bottomframe.cpp \
    leftframe.cpp \
    main.cpp \
    mainwidget.cpp \
    rightframe.cpp \
    topframe.cpp

HEADERS += \
    bottomframe.h \
    leftframe.h \
    macros.h \
    mainwidget.h \
    rightframe.h \
    topframe.h

# Default rules for deployment.
qnx: target.path = /tmp/$${TARGET}/bin
else: unix:!android: target.path = /opt/$${TARGET}/bin
!isEmpty(target.path): INSTALLS += target

FORMS +=

RESOURCES +=
