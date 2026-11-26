#ifndef LOGINVIEW_H
#define LOGINVIEW_H

#include <QWidget>

namespace Ui { class LoginView; }

class LoginView : public QWidget
{
    Q_OBJECT

public:
    explicit LoginView(QWidget *parent = nullptr);
    ~LoginView();

signals:
    void loginSuccess();

private slots:
    void on_btnSignIn_clicked();
    void on_btnSignUp_clicked();

private:
    Ui::LoginView *ui;
};

#endif // LOGINVIEW_H
