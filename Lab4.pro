QT       += core gui sql widgets

CONFIG   += c++17

TARGET = Lab4
TEMPLATE = app

SOURCES += main.cpp \
    masterview.cpp \
    loginview.cpp \
    welcomeview.cpp \
    patientview.cpp \
    patienteditview.cpp \
    doctorview.cpp \
    departmentview.cpp \
    idatabase.cpp \
    sexdelegate.cpp \
    historydialog.cpp

HEADERS += masterview.h \
    loginview.h \
    welcomeview.h \
    patientview.h \
    patienteditview.h \
    doctorview.h \
    departmentview.h \
    idatabase.h \
    sexdelegate.h \
    historydialog.h

FORMS += masterview.ui \
    loginview.ui \
    welcomeview.ui \
    patientview.ui \
    patienteditview.ui \
    doctorview.ui \
    departmentview.ui \
    historydialog.ui
