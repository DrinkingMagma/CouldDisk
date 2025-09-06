QT       += core gui network

greaterThan(QT_MAJOR_VERSION, 4): QT += widgets

CONFIG += c++17

# You can make your code fail to compile if it uses deprecated APIs.
# In order to do so, uncomment the following line.
#DEFINES += QT_DISABLE_DEPRECATED_BEFORE=0x060000    # disables all the APIs deprecated before Qt 6.0.0

SOURCES += \
    Protocol.cpp \
    filesystem.cpp \
    friend.cpp \
    main.cpp \
    onlineuser.cpp \
    operatewidget.cpp \
    privatechat.cpp \
    sharedfilefriendlist.cpp \
    tcpclient.cpp

HEADERS += \
    filesystem.h \
    friend.h \
    onlineuser.h \
    operatewidget.h \
    privatechat.h \
    protocol.h \
    sharedfilefriendlist.h \
    tcpclient.h

FORMS += \
    onlineuser.ui \
    privatechat.ui \
    tcpclient.ui

# Default rules for deployment.
qnx: target.path = /tmp/$${TARGET}/bin
else: unix:!android: target.path = /opt/$${TARGET}/bin
!isEmpty(target.path): INSTALLS += target

RESOURCES += \
    config.qrc
