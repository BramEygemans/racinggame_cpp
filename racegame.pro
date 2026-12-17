
QT += core gui

greaterThan(QT_MAJOR_VERSION, 4): QT += widgets

CONFIG += c++17

TEMPLATE = app
TARGET = racegame

SOURCES += \
    src/main.cpp \
    src/mainwindow.cpp \
    src/gameview.cpp \
    src/caritem.cpp \
    src/vehicletypes.cpp \
    src/RaceResult.cpp \
    src/Leaderboard.cpp

HEADERS += \
    src/mainwindow.h \
    src/gameview.h \
    src/caritem.h \
    src/vehicletypes.h \
    src/RaceResult.h \
    src/Leaderboard.h

FORMS += \
    src/mainwindow.ui
