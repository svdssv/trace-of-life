#include "registerdialog.h"
#include "ui_registerdialog.h"

RegisterDialog::RegisterDialog(QWidget *parent)
    : QDialog(parent)
    , ui(new Ui::RegisterDialog)
{
    ui->setupUi(this);
}

RegisterDialog::~RegisterDialog()
{
    delete ui;
}

void RegisterDialog::onCameraFrame(const QImage &frame)
{
    //阶段四才真正"检测人脸/录入",现在只负责显示
    //这段和 MainWindow::onFrame 一模一样——缩放适应标签、KeepAspectRatio 不变形、setPixmap显示。
    const QPixmap pm = QPixmap::fromImage(frame).scaled(
                ui->m_previewLabel->size(),Qt::KeepAspectRatio,Qt::SmoothTransformation);
    ui->m_previewLabel->setPixmap(pm);
}
