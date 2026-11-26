#ifndef MASTERVIEW_H
#define MASTERVIEW_H

#include <QWidget>

class LoginView;
class WelcomeView;
class PatientView;
class PatientEditView;
class DoctorView;
class DepartmentView;

QT_BEGIN_NAMESPACE
namespace Ui { class MasterView; }
QT_END_NAMESPACE

// 页面容器：工具栏 + 标题 + QStackedWidget，栈式导航（参照老师教学实现）
class MasterView : public QWidget
{
    Q_OBJECT

public:
    explicit MasterView(QWidget *parent = nullptr);
    ~MasterView();

public slots:
    void goLoginView();
    void goWelcomeView();
    void goDoctorView();
    void goDepartmentView();
    void goPatientView();
    void goPatientEditView(int rowNo);
    void goPreviousView();

private slots:
    void on_btBack_clicked();

private:
    void pushWidgetToStackView(QWidget *widget);

    Ui::MasterView *ui;
    LoginView *loginView = nullptr;
    WelcomeView *welcomeView = nullptr;
    PatientView *patientView = nullptr;
    PatientEditView *patientEditView = nullptr;
    DoctorView *doctorView = nullptr;
    DepartmentView *departmentView = nullptr;
};

#endif // MASTERVIEW_H
