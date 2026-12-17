
QT += widgets

CONFIG += c++17
TEMPLATE = app
TARGET = racegame

SOURCES += \
    src/main.cpp \
    src/mainwindow.cpp \
    src/gameview.cpp \
    src/caritem.cpp \
    src/vehicletypes.cpp

HEADERS += \
    src/mainwindow.h \
    src/gameview.h \
    src/caritem.h \
    src/vehicletypes.h

FORMS += \
    src/mainwindow.ui
