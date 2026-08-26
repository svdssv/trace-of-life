#include "mainwindow.h"
#include "ui_mainwindow.h"

MainWindow::MainWindow(QWidget *parent)
    : QMainWindow(parent)
    , ui(new Ui::MainWindow)
    , m_camera(new Camera(this))
    ,m_accountPage(new AccountPage(this))//父对象=主窗口，随主窗口一起销毁
{
    // 控件、布局、深色主题全部在 mainwindow.ui 里，setupUi 一次性构建
    ui->setupUi(this);

    m_accountPage->setWindowFlag(Qt::Window);//声明它要当独立窗口，而不是嵌入式控件

    // 预览区吃掉所有剩余空间（右面板固定 240 宽）
    ui->mainRow->setStretch(0, 1);
    ui->mainRow->setStretch(1, 0);

    // 接线：摄像头 → 界面
    connect(m_camera, &Camera::frameReady,    this, &MainWindow::onFrame);
    connect(m_camera, &Camera::errorOccurred, this, &MainWindow::onCameraError);

    QString err;
    if (!m_camera->start(&err))
        ui->m_statusLabel->setText(QStringLiteral("摄像头启动失败：") + err);
}

MainWindow::~MainWindow()
{
    delete ui;
}

void MainWindow::onFrame(const QImage &frame)
{
    // 缩放适应预览区，KeepAspectRatio 不变形
    const QPixmap pm = QPixmap::fromImage(frame).scaled(
        ui->m_previewLabel->size(), Qt::KeepAspectRatio, Qt::SmoothTransformation);
    ui->m_previewLabel->setPixmap(pm);
}

void MainWindow::onCameraError(const QString &msg)
{
    ui->m_statusLabel->setText(QStringLiteral("错误：") + msg);
}

void MainWindow::closeEvent(QCloseEvent *event)
{
    m_camera->stop();                        // 先关摄像头，不释放会占设备
    QMainWindow::closeEvent(event);
}


//连接要在exec()之前建立，先接好线再让事件循环转起来，不然收不到帧
//&dlg是接收者。dlg是栈上对象，exec()返回时函数还没结束、dlg还活着；等函数返回、dlg析构,
//Qt检测到接收者销毁，自动把这条连接移除。所以不用手动disconnect，也不会在对话框关闭后还收到帧
//主窗口的预览label和对话框同时收同一帧，互不影响---信号可以连接任意多个槽
void MainWindow::on_m_registerButton_clicked()
{
    RegisterDialog dlg(this);
    //对话框打开的这段生命周期里，摄像头帧同时发送给对话框
    connect(m_camera,&Camera::frameReady,&dlg,&RegisterDialog::onCameraFrame);
    dlg.exec();
}

void MainWindow::on_m_loginButton_clicked()
{
    m_accountPage->show();//显示窗口
    //m_accountPage->raise();//置顶
    //m_accountPage->activateWindow();//抢焦点
}
