QT       += core gui

greaterThan(QT_MAJOR_VERSION, 4): QT += widgets

CONFIG += c++17

# You can make your code fail to compile if it uses deprecated APIs.
# In order to do so, uncomment the following line.
#DEFINES += QT_DISABLE_DEPRECATED_BEFORE=0x060000    # disables all the APIs deprecated before Qt 6.0.0

SOURCES += \
    demo1.cpp \
    demo1_creative.cpp \
    demo2.cpp \
    demo2_creative.cpp \
    demo3.cpp \
    demo4.cpp \
    demo5.cpp \
    main.cpp \
    mainwindow.cpp

HEADERS += \
    demo1.h \
    demo1_creative.h \
    demo2.h \
    demo2_creative.h \
    demo3.h \
    demo4.h \
    demo5.h \
    mainwindow.h

FORMS += \
    demo1.ui \
    demo1_creative.ui \
    demo2.ui \
    demo2_creative.ui \
    demo3.ui \
    demo4.ui \
    demo5.ui \
    mainwindow.ui

# Default rules for deployment.
qnx: target.path = /tmp/$${TARGET}/bin
else: unix:!android: target.path = /opt/$${TARGET}/bin
!isEmpty(target.path): INSTALLS += target
