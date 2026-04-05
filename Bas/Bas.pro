QT       += core gui

greaterThan(QT_MAJOR_VERSION, 4): QT += widgets charts

CONFIG += c++11

# You can make your code fail to compile if it uses deprecated APIs.
# In order to do so, uncomment the following line.
#DEFINES += QT_DISABLE_DEPRECATED_BEFORE=0x060000    # disables all the APIs deprecated before Qt 6.0.0

SOURCES += \
    bas.cpp \
    bascountmodel.cpp \
    basresultwindow.cpp \
    comparisonchart.cpp \
    computationcontroller.cpp \
    costmodel.cpp \
    main.cpp \
    mainwindow.cpp \
    mountain.cpp \
    mountainloaderservice.cpp \
    probabilitymodel.cpp \
    reportgenerator.cpp \
    timemodel.cpp

HEADERS += \
    Mountain.h \
    ThresholdSettings.h \
    bas.h \
    bascountmodel.h \
    basresultwindow.h \
    comparisonchart.h \
    computationcontroller.h \
    costmodel.h \
    mainwindow.h \
    mountainloaderservice.h \
    probabilitymodel.h \
    reportgenerator.h \
    timemodel.h

FORMS += \
    mainwindow.ui

# Default rules for deployment.
qnx: target.path = /tmp/$${TARGET}/bin
else: unix:!android: target.path = /opt/$${TARGET}/bin
!isEmpty(target.path): INSTALLS += target
