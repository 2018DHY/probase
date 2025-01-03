QT       += core gui network sql printsupport

greaterThan(QT_MAJOR_VERSION, 4): QT += widgets

CONFIG += c++17
msvc {
    QMAKE_CXXFLAGS += /utf-8
}

# You can make your code fail to compile if it uses deprecated APIs.
# In order to do so, uncomment the following line.
#DEFINES += QT_DISABLE_DEPRECATED_BEFORE=0x060000    # disables all the APIs deprecated before Qt 6.0.0
include($$PWD/ThirdPart/pq_spdlog/pq_spdlog.pri)
include($$PWD/ThirdPart/codec/codec.pri)

SOURCES += \
    Business/sort_simple/controlmanage.cpp \
    Business/sort_simple/dbasist.cpp \
    Business/sort_simple/devsp.cpp \
    Business/sort_simple/udprec.cpp \
    Core/db/dbctl.cpp \
    Core/log/logctl.cpp \
    Core/utility/appinfo.cpp \
    Core/utility/utility.cpp \
    UI/combination/dialog/hexeditdialog.cpp \
    UI/widget/formchraw.cpp \
    UI/widget/hexedit/chunks.cpp \
    UI/widget/hexedit/commands.cpp \
    UI/widget/hexedit/qhexedit.cpp \
    UI/widget/qcustomplot.cpp \
    main.cpp \
    mainwindow.cpp

HEADERS += \
    Business/sort_simple/controlmanage.h \
    Business/sort_simple/dbasist.h \
    Business/sort_simple/dbobject.h \
    Business/sort_simple/devsp.h \
    Business/sort_simple/protocol.h \
    Business/sort_simple/udprec.h \
    Core/db/dbctl.h \
    Core/log/logctl.h \
    Core/utility/appinfo.h \
    Core/utility/utility.h \
    UI/combination/dialog/hexeditdialog.h \
    UI/widget/formchraw.h \
    UI/widget/hexedit/chunks.h \
    UI/widget/hexedit/commands.h \
    UI/widget/hexedit/qhexedit.h \
    UI/widget/qcustomplot.h \
    mainwindow.h

FORMS += \
    UI/combination/dialog/hexeditdialog.ui \
    UI/widget/formchraw.ui \
    mainwindow.ui

# Default rules for deployment.
qnx: target.path = /tmp/$${TARGET}/bin
else: unix:!android: target.path = /opt/$${TARGET}/bin
!isEmpty(target.path): INSTALLS += target
