#include "historydialog.h"
#include "ui_historydialog.h"
#include "idatabase.h"

#include <QSqlTableModel>

HistoryDialog::HistoryDialog(QWidget *parent)
    : QDialog(parent)
    , ui(new Ui::HistoryDialog)
{
    ui->setupUi(this);

    QSqlTableModel *model = IDatabase::getInstance().historyModel();
    model->select();
    ui->tableView->setModel(model);
    ui->tableView->resizeColumnsToContents();
    ui->tableView->horizontalHeader()->setStretchLastSection(true);
    ui->labelInfo->setText(QStringLiteral("用户操作记录（共 %1 条）").arg(model->rowCount()));
}

HistoryDialog::~HistoryDialog()
{
    delete ui;
}

void HistoryDialog::on_btnClose_clicked()
{
    accept();
}
