#include "loginview.h"
#include "ui_loginview.h"
#include "idatabase.h"

#include <QMessageBox>
#include <QInputDialog>

LoginView::LoginView(QWidget *parent)
    : QWidget(parent)
    , ui(new Ui::LoginView)
{
    ui->setupUi(this);
    ui->leUsername->setFocus();

    // 用户名/密码框回车即登录（QWidget 页面需手动连接，QDialog 才有默认按钮）
    connect(ui->leUsername, &QLineEdit::returnPressed,
            this, &LoginView::on_btnSignIn_clicked);
    connect(ui->lePassword, &QLineEdit::returnPressed,
            this, &LoginView::on_btnSignIn_clicked);
}

LoginView::~LoginView()
{
    delete ui;
}

// 登录：区分“账号不存在 / 密码错误 / 数据库未连接”，成功发 loginSuccess()
void LoginView::on_btnSignIn_clicked()
{
    const QString userName = ui->leUsername->text().trimmed();
    const QString password = ui->lePassword->text();

    if (userName.isEmpty() || password.isEmpty()) {
        QMessageBox::warning(this, QStringLiteral("提示"),
                             QStringLiteral("请输入用户名和密码。"));
        return;
    }

    const QString result = IDatabase::getInstance().userLogin(userName, password);
    if (result == QStringLiteral("OK")) {
        IDatabase::getInstance().logEvent(QStringLiteral("用户登录：%1").arg(userName));
        emit loginSuccess();
    } else {
        QMessageBox::warning(this, QStringLiteral("登录失败"), result);
    }
}

// 注册新用户（选做增强：完整的三字段校验 + 重名检查）
void LoginView::on_btnSignUp_clicked()
{
    bool ok = false;
    const QString userName = QInputDialog::getText(
        this, QStringLiteral("注册"), QStringLiteral("用户名:"), QLineEdit::Normal,
        QString(), &ok).trimmed();
    if (!ok || userName.isEmpty())
        return;

    const QString fullName = QInputDialog::getText(
        this, QStringLiteral("注册"), QStringLiteral("姓名:"), QLineEdit::Normal,
        QString(), &ok).trimmed();
    if (!ok || fullName.isEmpty())
        return;

    const QString password = QInputDialog::getText(
        this, QStringLiteral("注册"), QStringLiteral("密码:"), QLineEdit::Password,
        QString(), &ok);
    if (!ok || password.isEmpty())
        return;

    QString errMsg;
    if (IDatabase::getInstance().registerUser(userName, password, fullName, &errMsg)) {
        QMessageBox::information(this, QStringLiteral("注册成功"),
                                 QStringLiteral("账号 %1 已创建，请登录。").arg(userName));
        ui->leUsername->setText(userName);
        ui->lePassword->setFocus();
    } else {
        QMessageBox::warning(this, QStringLiteral("注册失败"), errMsg);
    }
}
