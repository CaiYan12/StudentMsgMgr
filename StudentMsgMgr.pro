QT       += core gui

greaterThan(QT_MAJOR_VERSION, 4): QT += widgets

CONFIG += c++17

# 中间文件输出到 .obj 目录，不污染 release/debug
OBJECTS_DIR = .obj
MOC_DIR = .obj
UI_DIR = .obj
RCC_DIR = .obj

SOURCES += \
    main.cpp \
    mainwindow.cpp \
    student.cpp \
    studentmanager.cpp

HEADERS += \
    mainwindow.h \
    student.h \
    studentmanager.h

FORMS += \
    mainwindow.ui

# Default rules for deployment.
qnx: target.path = /tmp/$${TARGET}/bin
else: unix:!android: target.path = /opt/$${TARGET}/bin
!isEmpty(target.path): INSTALLS += target
