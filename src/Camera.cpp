#include "Camera.h"

#include <QCamera>
#include <QCameraInfo>
#include <QVideoProbe>
#include <QVideoFrame>
#include <QAbstractVideoBuffer>
#include <QRgb>

// ---------------------------------------------------------------------------
// 工具：YUYV(YUV422) 手动转 RGB32
// 每 4 字节 = 2 像素（Y0 U Y1 V），BT.601 全范围公式
// ---------------------------------------------------------------------------
static inline uchar clamp(int v)
{
    return v < 0 ? 0 : (v > 255 ? 255 : static_cast<uchar>(v));
}

static QImage yuyvToRgb32(const QVideoFrame &f)
{
    const uchar *src = f.bits();
    const int w = f.width();
    const int h = f.height();
    const int bpl = f.bytesPerLine();
    QImage out(w, h, QImage::Format_RGB32);

    for (int y = 0; y < h; ++y) {
        const uchar *line = src + y * bpl;
        QRgb *dst = reinterpret_cast<QRgb *>(out.scanLine(y));
        for (int x = 0; x + 1 < w; x += 2) {
            const int y0 = line[2 * x + 0];
            const int u  = line[2 * x + 1] - 128;
            const int y1 = line[2 * x + 2];
            const int v  = line[2 * x + 3] - 128;
            dst[x]     = qRgb(clamp((298 * (y0 - 16) + 409 * v + 128) >> 8),
                              clamp((298 * (y0 - 16) - 100 * u - 208 * v + 128) >> 8),
                              clamp((298 * (y0 - 16) + 516 * u + 128) >> 8));
            dst[x + 1] = qRgb(clamp((298 * (y1 - 16) + 409 * v + 128) >> 8),
                              clamp((298 * (y1 - 16) - 100 * u - 208 * v + 128) >> 8),
                              clamp((298 * (y1 - 16) + 516 * u + 128) >> 8));
        }
    }
    return out;
}

// ---------------------------------------------------------------------------
// Camera
// ---------------------------------------------------------------------------
Camera::Camera(QObject *parent)
    : QObject(parent)
{
}

Camera::~Camera()
{
    stop();
}

bool Camera::start(QString *errOut)
{
    if (m_running)
        return true;                       // 已开则幂等返回

    QCameraInfo info = QCameraInfo::defaultCamera();
    if (info.isNull()) {                   // 没摄像头 / 被占用 / 隐私开关关着
        if (errOut) *errOut = QStringLiteral("未找到可用摄像头（检查占用与隐私开关）");
        return false;
    }

    QCamera *cam = new QCamera(info, this);
    QVideoProbe *probe = new QVideoProbe(this);

    // 先挂 probe 再 start，否则开头几帧收不到
    if (!probe->setSource(cam)) {
        if (errOut) *errOut = QStringLiteral("无法挂载视频采集器");
        cam->deleteLater();
        probe->deleteLater();
        return false;
    }

    connect(probe, &QVideoProbe::videoFrameProbed,
            this,  &Camera::onFrame);

    m_camera  = cam;
    m_probe   = probe;
    m_running = true;
    cam->start();                          // 异步启动
    return true;
}

void Camera::stop()
{
    if (m_camera)
        m_camera->stop();
    m_running = false;
}

bool Camera::isRunning() const
{
    return m_running;
}

void Camera::onFrame(const QVideoFrame &frame)
{
    QVideoFrame f = frame;                 // 拷贝才能 map（map 是修改操作）
    if (!f.map(QAbstractVideoBuffer::ReadOnly)) {
        emit errorOccurred(QStringLiteral("无法读取视频帧"));
        return;
    }

    QImage img;
    switch (f.pixelFormat()) {
    case QVideoFrame::Format_RGB32:
    case QVideoFrame::Format_ARGB32:
        img = QImage(f.bits(), f.width(), f.height(),
                     f.bytesPerLine(), QImage::Format_RGB32).copy();
        break;
    case QVideoFrame::Format_RGB24:
        img = QImage(f.bits(), f.width(), f.height(),
                     f.bytesPerLine(), QImage::Format_RGB888).copy();
        break;
    case QVideoFrame::Format_BGR24:
        // BGR 顺序 → 先按 RGB888 包，再 rgbSwapped() 交换 B/R
        img = QImage(f.bits(), f.width(), f.height(),
                     f.bytesPerLine(), QImage::Format_RGB888)
                  .copy()
                  .rgbSwapped();
        break;
    case QVideoFrame::Format_YUYV:
        img = yuyvToRgb32(f);
        break;
    default:
        emit errorOccurred(QStringLiteral("不支持的像素格式：%1")
                               .arg(int(f.pixelFormat())));
        break;
    }

    f.unmap();                             // 用完必须 unmap，否则锁着缓冲区

    if (img.isNull())
        return;

    // 很多内置摄像头传感器输出上下颠倒，这里统一垂直翻转；
    img = img.mirrored(false, true);

    emit frameReady(img);
}
