#ifndef CAMERA_H
#define CAMERA_H

#include <QObject>
#include <QImage>

class QCamera;
class QVideoProbe;
class QVideoFrame;

// 摄像头采集：封装 QCamera + QVideoProbe，每帧发 QImage。
// UI 与引擎都只认 frameReady(QImage)，不关心底层是 DirectShow 还是别的。
class Camera : public QObject
{
    Q_OBJECT

public:
    explicit Camera(QObject *parent = nullptr);
    ~Camera();

    bool start(QString *errOut = nullptr);   // 打开摄像头，失败写 errOut
    void stop();                              // 关闭
    bool isRunning() const;

signals:
    void frameReady(const QImage &frame);     // 每来一帧发出去（GUI 线程）
    void errorOccurred(const QString &message);

private:
    void onFrame(const QVideoFrame &frame);   // 原始帧 → QImage

    QCamera     *m_camera = nullptr;
    QVideoProbe *m_probe  = nullptr;
    bool         m_running = false;
};

#endif // CAMERA_H
