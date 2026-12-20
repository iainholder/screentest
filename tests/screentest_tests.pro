QT += core gui widgets dbus testlib

CONFIG += c++17 testcase
TARGET = screentest_tests
TEMPLATE = app

LIBS += -lLayerShellQtInterface
INCLUDEPATH += ../src

HEADERS += ../src/controller.h ../src/surface.h
SOURCES += screentest_tests.cpp ../src/controller.cpp ../src/surface.cpp
