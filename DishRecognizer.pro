QT += core gui widgets network

CONFIG += c++17
TEMPLATE = app
TARGET = DishRecognizer

# 源码中包含中文注释和中文界面文案；MSVC 下显式使用 UTF-8 编译。
msvc: QMAKE_CXXFLAGS += /utf-8

INCLUDEPATH += \
    $$PWD/src \
    $$PWD/src/app \
    $$PWD/src/config \
    $$PWD/src/models \
    $$PWD/src/recognition \
    $$PWD/src/ui

SOURCES += \
    src/main.cpp \
    src/app/appcontroller.cpp \
    src/app/recognitionservice.cpp \
    src/config/appconfig.cpp \
    src/models/imagedata.cpp \
    src/models/recognitionresult.cpp \
    src/recognition/httprecognizer.cpp \
    src/recognition/localmodelrecognizer.cpp \
    src/recognition/recognizerfactory.cpp \
    src/ui/mainwindow.cpp

HEADERS += \
    src/app/appcontroller.h \
    src/app/recognitionservice.h \
    src/config/appconfig.h \
    src/models/imagedata.h \
    src/models/recognitionresult.h \
    src/recognition/httprecognizer.h \
    src/recognition/irecognizer.h \
    src/recognition/localmodelrecognizer.h \
    src/recognition/recognizerfactory.h \
    src/ui/mainwindow.h
