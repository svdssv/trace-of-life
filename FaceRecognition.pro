#-------------------------------------------------
#
# Project created by QtCreator 2026-08-26T09:25:58
#
#-------------------------------------------------

QT       += core gui multimedia sql network

greaterThan(QT_MAJOR_VERSION, 4): QT += widgets

TARGET = FaceRecognition
TEMPLATE = app

# The following define makes your compiler emit warnings if you use
# any feature of Qt which has been marked as deprecated (the exact warnings
# depend on your compiler). Please consult the documentation of the
# deprecated API in order to know how to port your code away from it.
DEFINES += QT_DEPRECATED_WARNINGS

# You can also make your code fail to compile if you use deprecated APIs.
# In order to do so, uncomment the following line.
# You can also select to disable deprecated APIs only up to a certain version of Qt.
#DEFINES += QT_DISABLE_DEPRECATED_BEFORE=0x060000    # disables all the APIs deprecated before Qt 6.0.0

CONFIG += c++11

SOURCES += \
        main.cpp \
        mainwindow.cpp \
        registerdialog.cpp \
        accountpage.cpp \
        src/Camera.cpp

HEADERS += \
        mainwindow.h \
        registerdialog.h \
        accountpage.h \
        src/Camera.h

FORMS += \
        mainwindow.ui \
        registerdialog.ui \
        accountpage.ui

#-------------------------------------------------
# ONNX Runtime 配置（MinGW 动态加载，不链接 MSVC .lib）
#-------------------------------------------------

# 依赖在工程根目录：
#   third_party/onnxruntime/include                <- 头文件（编译期）
#   third_party/onnxruntime/lib/onnxruntime*.dll   <- 运行期，拷到 exe 旁
#   models/*.onnx                                  <- ONNX 模型，拷到 exe 旁 models/
INCLUDEPATH += $$PWD/third_party/onnxruntime/include

# exe 所在目录（debug/release 各自）
CONFIG(debug, debug|release) {
    DEPLOYDIR = $$OUT_PWD/debug
} else {
    DEPLOYDIR = $$OUT_PWD/release
}

# 构建后自动拷贝运行依赖到 exe 旁（程序用 applicationDirPath() 查找）
QMAKE_POST_LINK += $$QMAKE_COPY $$shell_path($$PWD/third_party/onnxruntime/lib/onnxruntime.dll) $$shell_path($$DEPLOYDIR) && \
    $$QMAKE_COPY $$shell_path($$PWD/third_party/onnxruntime/lib/onnxruntime_providers_shared.dll) $$shell_path($$DEPLOYDIR) && \
    $$QMAKE_COPY_DIR $$shell_path($$PWD/models) $$shell_path($$DEPLOYDIR/models)

# Default rules for deployment.
qnx: target.path = /tmp/$${TARGET}/bin
else: unix:!android: target.path = /opt/$${TARGET}/bin
!isEmpty(target.path): INSTALLS += target
