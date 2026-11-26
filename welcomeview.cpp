#include "welcomeview.h"
#include "ui_welcomeview.h"
#include <QShortcut>
#include "idatabase.h"
#include "historydialog.h"

WelcomeView::WelcomeView(QWidget *parent)
    : QWidget(parent)
    , ui(new Ui::WelcomeView)
{
    ui->setupUi(this);

    // 快捷键：Ctrl+1 科室 / Ctrl+2 医生 / Ctrl+3 患者 / Ctrl+H 操作记录
    new QShortcut(QKeySequence("Ctrl+1"), this, SLOT(on_btnDepartment_clicked()));
    new QShortcut(QKeySequence("Ctrl+2"), this, SLOT(on_btnDoctor_clicked()));
    new QShortcut(QKeySequence("Ctrl+3"), this, SLOT(on_btnPatient_clicked()));
    new QShortcut(QKeySequence("Ctrl+H"), this, SLOT(on_btnHistory_clicked()));
}

WelcomeView::~WelcomeView()
{
    delete ui;
}

void WelcomeView::on_btnPatient_clicked()    { emit goPatient(); }
void WelcomeView::on_btnDoctor_clicked()     { emit goDoctor(); }
void WelcomeView::on_btnDepartment_clicked() { emit goDepartment(); }

void WelcomeView::on_btnHistory_clicked()
{
    HistoryDialog dlg(this);
    dlg.exec();
}
