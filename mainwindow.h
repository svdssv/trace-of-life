#ifndef MAINWINDOW_H
#define MAINWINDOW_H

#include <QMainWindow>
#include <QImage>
#include <QStackedWidget>

#include <QPixmap>
#include <QStatusBar>
#include <QCloseEvent>

#include "src/Camera.h"
#include "registerdialog.h"
#include "accountpage.h"

class Camera;

namespace Ui { class MainWindow; }

class MainWindow : public QMainWindow
{
    Q_OBJECT

public:
    explicit MainWindow(QWidget *parent = nullptr);
    ~MainWindow();

protected:
    void closeEvent(QCloseEvent *event) override;   // 关窗口时释放摄像头

private slots:
    void onFrame(const QImage &frame);              // 显示一帧
    void onCameraError(const QString &msg);         // 摄像头出错提示

    void on_m_registerButton_clicked();

    void on_m_loginButton_clicked();

private:
    Ui::MainWindow *ui;   // 全部控件/布局/样式由 mainwindow.ui 生成（uic）
    Camera *m_camera;

    AccountPage* m_accountPage;

};

#endif // MAINWINDOW_H
