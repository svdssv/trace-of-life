#ifndef REGISTERDIALOG_H
#define REGISTERDIALOG_H

#include <QDialog>
#include <QImage>//槽的参数用到QImage
#include <QPixmap>

namespace Ui { class RegisterDialog; }

// 注册对话框：姓名 + 3 秒稳定采集（阶段 4 实现主体，此处仅占位壳）
class RegisterDialog : public QDialog
{
    Q_OBJECT

public:
    explicit RegisterDialog(QWidget *parent = nullptr);
    ~RegisterDialog();

public slots:
    void onCameraFrame(const QImage &frame);//接收主窗口摄像头的帧

private:
    Ui::RegisterDialog *ui;
};

#endif // REGISTERDIALOG_H
