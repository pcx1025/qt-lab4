#ifndef WELCOMEVIEW_H
#define WELCOMEVIEW_H

#include <QWidget>

namespace Ui { class WelcomeView; }

class WelcomeView : public QWidget
{
    Q_OBJECT

public:
    explicit WelcomeView(QWidget *parent = nullptr);
    ~WelcomeView();

signals:
    void goPatient();
    void goDoctor();
    void goDepartment();

private slots:
    void on_btnPatient_clicked();
    void on_btnDoctor_clicked();
    void on_btnDepartment_clicked();
    void on_btnHistory_clicked();

private:
    Ui::WelcomeView *ui;
};

#endif // WELCOMEVIEW_H
