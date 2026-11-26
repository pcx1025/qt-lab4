#include "doctorview.h"
#include "ui_doctorview.h"
#include "idatabase.h"

#include <QMessageBox>

DoctorView::DoctorView(QWidget *parent)
    : QWidget(parent)
    , ui(new Ui::DoctorView)
{
    ui->setupUi(this);

    IDatabase &db = IDatabase::getInstance();
    if (!db.initDoctorModel()) {
        QMessageBox::warning(this, QStringLiteral("提示"),
                             QStringLiteral("医生数据表加载失败。"));
        return;
    }
    ui->tableView->setModel(db.doctorModel);
    ui->tableView->resizeColumnsToContents();
    ui->tableView->horizontalHeader()->setStretchLastSection(true);
    ui->labelCount->setText(QStringLiteral("共 %1 条").arg(db.doctorModel->rowCount()));
}

DoctorView::~DoctorView()
{
    delete ui;
}

void DoctorView::on_btnSearch_clicked()
{
    IDatabase &db = IDatabase::getInstance();
    const QString kw = ui->editSearch->text();
    db.searchDoctor(kw);
    ui->labelCount->setText(QStringLiteral("共 %1 条").arg(db.doctorModel->rowCount()));
    if (db.doctorModel->rowCount() == 0) {
        QMessageBox::information(this, QStringLiteral("查询结果"),
            QStringLiteral("没有找到与 \"%1\" 匹配的医生。").arg(kw.trimmed()));
    }
}
