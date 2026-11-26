QT += core gui widgets

CONFIG += c++17

TARGET = chatapp
TEMPLATE = app

SOURCES += \
    main.cpp \
    core/messagemodel.cpp \
    core/chatmanager.cpp \
    core/contact.cpp \
    ui/mainwindow.cpp \
    ui/contactlistwidget.cpp \
    ui/contactitem.cpp \
    ui/chatwidget.cpp \
    ui/messageitem.cpp \
    ui/thememanager.cpp \
    ui/themeswitcher.cpp

HEADERS += \
    core/messagemodel.h \
    core/chatmanager.h \
    core/contact.h \
    ui/mainwindow.h \
    ui/contactlistwidget.h \
    ui/contactitem.h \
    ui/chatwidget.h \
    ui/messageitem.h \
    ui/thememanager.h \
    ui/themeswitcher.h
