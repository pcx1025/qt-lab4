#include "patientview.h"
#include "ui_patientview.h"
#include <QShortcut>
#include "idatabase.h"
#include "sexdelegate.h"

#include <QMessageBox>
#include <QSqlRecord>
#include <QSqlError>
#include <QDebug>

PatientView::PatientView(QWidget *parent)
    : QWidget(parent)
    , ui(new Ui::PatientView)
{
    ui->setupUi(this);

    IDatabase &db = IDatabase::getInstance();
    if (!db.initPatientModel()) {
        QMessageBox::critical(this, QStringLiteral("错误"),
            QStringLiteral("患者数据表加载失败：%1").arg(db.patientModel->lastError().text()));
    }

    ui->tableView->setModel(db.patientModel);
    ui->tableView->setSelectionModel(db.patientSelection);
    ui->tableView->setSelectionBehavior(QAbstractItemView::SelectRows);
    ui->tableView->setSelectionMode(QAbstractItemView::SingleSelection);

    // 性别列使用自定义代理（QComboBox 下拉，显示 男/女）
    const int sexCol = db.patientModel->fieldIndex("SEX");
    ui->tableView->setItemDelegateForColumn(sexCol, new SexDelegate(this));

    // 隐藏过长的 ID 列，优化列宽
    ui->tableView->setColumnHidden(db.patientModel->fieldIndex("ID"), true);
    ui->tableView->resizeColumnsToContents();
    ui->tableView->horizontalHeader()->setStretchLastSection(true);

    // 标准快捷键：Ctrl+F 查找 / Ctrl+N 添加 / Delete 删除 / Ctrl+E 修改
    new QShortcut(QKeySequence("Ctrl+F"), this, SLOT(on_btnSearch_clicked()));
    new QShortcut(QKeySequence("Ctrl+N"), this, SLOT(on_btnAdd_clicked()));
    new QShortcut(QKeySequence(Qt::Key_Delete), this, SLOT(on_btnDelete_clicked()));
    new QShortcut(QKeySequence("Ctrl+E"), this, SLOT(on_btnEdit_clicked()));

    refreshCount();
}

PatientView::~PatientView()
{
    delete ui;
}

void PatientView::refreshCount()
{
    IDatabase &db = IDatabase::getInstance();
    const int rows = db.patientModel ? db.patientModel->rowCount() : 0;
    ui->labelCount->setText(QStringLiteral("共 %1 条（数据库共 %2 人）")
                                .arg(rows).arg(db.patientCount()));
}

// 查找：按姓名/身份证模糊匹配；无结果给出提示（模板要求）
void PatientView::on_btnSearch_clicked()
{
    IDatabase &db = IDatabase::getInstance();
    const QString kw = ui->editSearch->text();
    db.searchPatient(kw);
    refreshCount();

    if (db.patientModel->rowCount() == 0) {
        QMessageBox::information(this, QStringLiteral("查询结果"),
            QStringLiteral("没有找到与 \"%1\" 匹配的患者记录。").arg(kw.trimmed()));
    }
}

void PatientView::on_btnAdd_clicked()
{
    IDatabase &db = IDatabase::getInstance();
    const int row = db.addNewPatient();
    if (row < 0) {
        QMessageBox::warning(this, QStringLiteral("提示"), QStringLiteral("新增记录失败。"));
        return;
    }
    emit goPatientEdit(row);
}

int PatientView::currentRow() const
{
    const QModelIndex idx = IDatabase::getInstance().patientSelection->currentIndex();
    return idx.isValid() ? idx.row() : -1;
}

void PatientView::on_btnEdit_clicked()
{
    const int row = currentRow();
    if (row < 0) {
        QMessageBox::information(this, QStringLiteral("提示"),
                                 QStringLiteral("请先选择一行患者记录。"));
        return;
    }
    emit goPatientEdit(row);
}

void PatientView::on_tableView_doubleClicked(const QModelIndex &index)
{
    if (index.isValid())
        emit goPatientEdit(index.row());
}

// 删除：先确认，再删除并刷新（模板重点检查项）
void PatientView::on_btnDelete_clicked()
{
    IDatabase &db = IDatabase::getInstance();
    const int row = currentRow();
    if (row < 0) {
        QMessageBox::information(this, QStringLiteral("提示"),
                                 QStringLiteral("请先选择要删除的患者记录。"));
        return;
    }

    const QString name = db.patientModel->record(row).value("NAME").toString();
    const auto ret = QMessageBox::question(this, QStringLiteral("删除确认"),
        QStringLiteral("确定要删除患者 \"%1\" 吗？此操作不可恢复。").arg(name),
        QMessageBox::Yes | QMessageBox::No, QMessageBox::No);
    if (ret != QMessageBox::Yes)
        return;                                  // 用户取消：不删除

    if (db.deleteCurrentPatient()) {
        db.patientModel->select();
        refreshCount();
        QMessageBox::information(this, QStringLiteral("删除成功"),
                                 QStringLiteral("患者 \"%1\" 已删除。").arg(name));
    } else {
        QMessageBox::warning(this, QStringLiteral("删除失败"),
                             QStringLiteral("删除操作未能写入数据库。"));
    }
}
