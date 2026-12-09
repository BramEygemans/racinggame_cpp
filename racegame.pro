<<<<<<< HEAD
QT += widgets

CONFIG += c++17

# You can make your code fail to compile if it uses deprecated APIs.
# In order to do so, uncomment the following line.
#DEFINES += QT_DISABLE_DEPRECATED_BEFORE=0x060000    # disables all the APIs deprecated before Qt 6.0.0

SOURCES += \
    caritem.cpp \
    gameview.cpp \
    main.cpp \
    mainwindow.cpp \
    vehicletypes.cpp

HEADERS += \
    caritem.h \
    gameview.h \
    mainwindow.h \
    vehicletypes.h

FORMS += \
    mainwindow.ui

# Default rules for deployment.
qnx: target.path = /tmp/$${TARGET}/bin
else: unix:!android: target.path = /opt/$${TARGET}/bin
!isEmpty(target.path): INSTALLS += target

DISTFILES += \
    ../../../Users/bramo/Downloads/RacingGame_Stap2-4.zip
=======
QT += widgets

CONFIG += c++17

# You can make your code fail to compile if it uses deprecated APIs.
# In order to do so, uncomment the following line.
#DEFINES += QT_DISABLE_DEPRECATED_BEFORE=0x060000    # disables all the APIs deprecated before Qt 6.0.0

SOURCES += \
    caritem.cpp \
    gameview.cpp \
    main.cpp \
    mainwindow.cpp

HEADERS += \
    caritem.h \
    gameview.h \
    mainwindow.h

FORMS += \
    mainwindow.ui

# Default rules for deployment.
qnx: target.path = /tmp/$${TARGET}/bin
else: unix:!android: target.path = /opt/$${TARGET}/bin
!isEmpty(target.path): INSTALLS += target
>>>>>>> 4cbbe190c5b4b669096a8def83975e1a7181c9d2
