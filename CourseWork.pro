QT       += core gui sql widgets network

greaterThan(QT_MAJOR_VERSION, 4): QT += widgets

CONFIG += c++17

# You can make your code fail to compile if it uses deprecated APIs.
# In order to do so, uncomment the following line.
#DEFINES += QT_DISABLE_DEPRECATED_BEFORE=0x060000    # disables all the APIs deprecated before Qt 6.0.0

SOURCES += \
    database.cpp \
    goal.cpp \
    goaleditor.cpp \
    main.cpp \
    mainwindow.cpp \
    note.cpp \
    noteeditor.cpp \
    notificationmanager.cpp \
    textgenerator.cpp

HEADERS += \
    database.h \
    goal.h \
    goaleditor.h \
    mainwindow.h \
    note.h \
    noteeditor.h \
    notificationmanager.h \
    styles.h \
    textgenerator.h

FORMS += \
    mainwindow.ui


# Default rules for deployment.
qnx: target.path = /tmp/$${TARGET}/bin
else: unix:!android: target.path = /opt/$${TARGET}/bin
!isEmpty(target.path): INSTALLS += target

RESOURCES += \
    resources.qrc

LIBS += -lsqlcipher
