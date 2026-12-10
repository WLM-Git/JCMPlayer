QT += widgets

CONFIG += c++11

TARGET = JCMPlayer
TEMPLATE = app

win32 {
    FFMPEG_DIR = D:/Dev/msys64/usr/local/ffmpeg

    CONFIG(debug, debug|release) {
        FFMPEG_RUNTIME_DIR = $$OUT_PWD/debug
    } else {
        FFMPEG_RUNTIME_DIR = $$OUT_PWD/release
    }

    INCLUDEPATH += $$FFMPEG_DIR/include
    LIBS += -L$$FFMPEG_DIR/lib \
            -lavformat \
            -lavcodec \
            -lavutil \
            -lswscale \
            -lswresample \
            -lavfilter \

    QMAKE_POST_LINK += copy /Y "$$FFMPEG_DIR/bin/*.dll" "$$FFMPEG_RUNTIME_DIR/"
}


SOURCES += \
    jcavcodechandler.cpp \
    main.cpp \
    jcmainwindow.cpp

HEADERS += \
    jcavcodechandler.h \
    jcmainwindow.h

FORMS += \
    jcmainwindow.ui
