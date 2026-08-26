#ifndef ACCOUNTPAGE_H
#define ACCOUNTPAGE_H

#include <QWidget>

namespace Ui { class AccountPage; }

// 账户页：登录后展示/管理用户信息（阶段 9 实现主体，此处仅占位壳）
class AccountPage : public QWidget
{
    Q_OBJECT

public:
    explicit AccountPage(QWidget *parent = nullptr);
    ~AccountPage();

private:
    Ui::AccountPage *ui;
};

#endif // ACCOUNTPAGE_H
