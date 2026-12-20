QT += core gui widgets dbus

CONFIG += c++17 release
TARGET = screentest
TEMPLATE = app

LIBS += -lLayerShellQtInterface

HEADERS += src/controller.h src/surface.h
SOURCES += src/main.cpp src/controller.cpp src/surface.cpp
