#include "masterview.h"
#include "ui_masterview.h"
#include <QShortcut>

#include "loginview.h"
#include "welcomeview.h"
#include "patientview.h"
#include "patienteditview.h"
#include "doctorview.h"
#include "departmentview.h"

#include <QLabel>
#include <QSizePolicy>
#include <QDebug>

MasterView::MasterView(QWidget *parent)
    : QWidget(parent)
    , ui(new Ui::MasterView)
{
    ui->setupUi(this);

    // 工具栏代码化添加控件：右侧显示开发者学号姓名
    QWidget *spacer = new QWidget(this);
    spacer->setSizePolicy(QSizePolicy::Expanding, QSizePolicy::Preferred);
    ui->toolBar->addWidget(spacer);

    QLabel *labelDeveloper = new QLabel(QStringLiteral("2024414290133  肖志宇"), this);
    labelDeveloper->setStyleSheet("color:#1565c0; font-weight:bold; padding-right:8px;");
    ui->toolBar->addWidget(labelDeveloper);

    // 工具栏“返回”按钮：QAction 的 triggered 信号需显式连接
    // （槽名 on_btBack_clicked 不符合 on_<对象名>_<信号> 的自动连接规则，必须手动 connect）
    connect(ui->actionBack, &QAction::triggered, this, &MasterView::on_btBack_clicked);

    // Alt+Left 返回上一页
    new QShortcut(QKeySequence("Alt+Left"), this, SLOT(on_btBack_clicked()));

    goLoginView();
}

MasterView::~MasterView()
{
    delete ui;
}

// ======================================================================
// 页面切换（栈式导航，参照老师教学的 push/pop 实现）
// ======================================================================
void MasterView::goLoginView()
{
    qDebug() << "goLoginView";
    LoginView *loginView = new LoginView(this);
    connect(loginView, SIGNAL(loginSuccess()), this, SLOT(goWelcomeView()));
    pushWidgetToStackView(loginView);
}

void MasterView::goWelcomeView()
{
    qDebug() << "goWelcomeView";
    WelcomeView *welcomeView = new WelcomeView(this);
    connect(welcomeView, &WelcomeView::goPatient,  this, &MasterView::goPatientView);
    connect(welcomeView, &WelcomeView::goDoctor,   this, &MasterView::goDoctorView);
    connect(welcomeView, &WelcomeView::goDepartment, this, &MasterView::goDepartmentView);
    pushWidgetToStackView(welcomeView);
}

void MasterView::goPatientView()
{
    qDebug() << "goPatientView";
    PatientView *patientView = new PatientView(this);
    connect(patientView, SIGNAL(goPatientEdit(int)), this, SLOT(goPatientEditView(int)));
    pushWidgetToStackView(patientView);
}

void MasterView::goPatientEditView(int rowNo)
{
    qDebug() << "goPatientEditView row =" << rowNo;
    PatientEditView *patientEditView = new PatientEditView(this, rowNo);
    connect(patientEditView, &PatientEditView::goPreviousView,
            this, &MasterView::goPreviousView);
    pushWidgetToStackView(patientEditView);
}

void MasterView::goDoctorView()
{
    qDebug() << "goDoctorView";
    DepartmentView *dummy = nullptr; Q_UNUSED(dummy);
    DoctorView *doctorView = new DoctorView(this);
    pushWidgetToStackView(doctorView);
}

void MasterView::goDepartmentView()
{
    qDebug() << "goDepartmentView";
    DepartmentView *departmentView = new DepartmentView(this);
    pushWidgetToStackView(departmentView);
}

void MasterView::pushWidgetToStackView(QWidget *widget)
{
    ui->stackedWidget->addWidget(widget);
    const int count = ui->stackedWidget->count();
    ui->stackedWidget->setCurrentIndex(count - 1);   // 总是显示最新加入的 View
    ui->labelTitle->setText(widget->windowTitle());
}

// 返回上一页：销毁当前页，恢复标题
void MasterView::goPreviousView()
{
    const int count = ui->stackedWidget->count();
    if (count <= 1)
        return;

    ui->stackedWidget->setCurrentIndex(count - 2);
    ui->labelTitle->setText(ui->stackedWidget->currentWidget()->windowTitle());

    QWidget *widget = ui->stackedWidget->widget(count - 1);
    ui->stackedWidget->removeWidget(widget);
    delete widget;
    qDebug() << "goPreviousView";
}

void MasterView::on_btBack_clicked()
{
    goPreviousView();
}
