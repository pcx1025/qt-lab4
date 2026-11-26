#include "departmentview.h"
#include "ui_departmentview.h"
#include "idatabase.h"

#include <QMessageBox>

DepartmentView::DepartmentView(QWidget *parent)
    : QWidget(parent)
    , ui(new Ui::DepartmentView)
{
    ui->setupUi(this);

    IDatabase &db = IDatabase::getInstance();
    if (!db.initDepartmentModel()) {
        QMessageBox::warning(this, QStringLiteral("提示"),
                             QStringLiteral("科室数据表加载失败。"));
        return;
    }
    ui->tableView->setModel(db.departmentModel);
    ui->tableView->resizeColumnsToContents();
    ui->tableView->horizontalHeader()->setStretchLastSection(true);
    ui->labelCount->setText(QStringLiteral("共 %1 个科室").arg(db.departmentModel->rowCount()));
}

DepartmentView::~DepartmentView()
{
    delete ui;
}
