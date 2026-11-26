#include "patienteditview.h"
#include "ui_patienteditview.h"
#include <QShortcut>
#include "idatabase.h"

#include <QDataWidgetMapper>
#include <QMessageBox>
#include <QSqlTableModel>
#include <QSqlRecord>
#include <QSqlError>
#include <QDebug>

PatientEditView::PatientEditView(QWidget *parent, int index)
    : QWidget(parent)
    , ui(new Ui::PatientEditView)
{
    ui->setupUi(this);

    IDatabase &db = IDatabase::getInstance();
    QSqlTableModel *tabModel = db.patientModel;

    // ---- QDataWidgetMapper：界面控件与数据模型双向映射（View/Model 核心）----
    dataMapper = new QDataWidgetMapper(this);
    dataMapper->setModel(tabModel);
    dataMapper->setSubmitPolicy(QDataWidgetMapper::AutoSubmit);

    dataMapper->addMapping(ui->dbEditID,        tabModel->fieldIndex("ID"));
    dataMapper->addMapping(ui->dbEditName,      tabModel->fieldIndex("NAME"));
    dataMapper->addMapping(ui->dbEditIDCard,    tabModel->fieldIndex("ID_CARD"));
    dataMapper->addMapping(ui->dbDateEditDOB,   tabModel->fieldIndex("DOB"));
    dataMapper->addMapping(ui->dbSpinHeight,    tabModel->fieldIndex("HEIGHT"));
    dataMapper->addMapping(ui->dbSpinWeight,    tabModel->fieldIndex("WEIGHT"));
    dataMapper->addMapping(ui->dbEditMobile,    tabModel->fieldIndex("MOBILEPHONE"));
    dataMapper->addMapping(ui->dbSpinAge,       tabModel->fieldIndex("AGE"));
    dataMapper->addMapping(ui->dbEditCreatedTimeStamp, tabModel->fieldIndex("CREATEDTIMESTAMP"));

    dataMapper->setCurrentIndex(index);

    // 注意：QComboBox 的 userProperty 是 currentText（字符串），
    // 无法把 SEX(0/1) 直接映射进下拉框，因此这里手动同步选中项
    const QSqlRecord rec = tabModel->record(index);
    ui->dbComboSex->setCurrentIndex(rec.value("SEX").toInt() == 1 ? 1 : 0);

    // ID 与创建时间只读，不允许用户修改
    ui->dbEditID->setEnabled(false);
    ui->dbEditCreatedTimeStamp->setReadOnly(true);

    // 标准快捷键：Ctrl+S 保存 / Esc 取消
    new QShortcut(QKeySequence("Ctrl+S"), this, SLOT(on_btnSave_clicked()));
    new QShortcut(QKeySequence(Qt::Key_Escape), this, SLOT(on_btnCancel_clicked()));
}

PatientEditView::~PatientEditView()
{
    delete ui;
}

// 保存：必填校验 → 映射提交 → 写库 → 返回列表
void PatientEditView::on_btnSave_clicked()
{
    IDatabase &db = IDatabase::getInstance();

    // 必填字段校验（模板要求：新增记录应检查必要字段）
    const QString name = ui->dbEditName->text().trimmed();
    if (name.isEmpty()) {
        QMessageBox::warning(this, QStringLiteral("校验失败"),
                             QStringLiteral("姓名不能为空，请填写后再保存。"));
        ui->dbEditName->setFocus();      // 弹窗关闭后把焦点交还输入框
        ui->dbEditName->selectAll();
        return;
    }

    const QString mobile = ui->dbEditMobile->text().trimmed();
    if (!mobile.isEmpty() && (mobile.length() != 11 || mobile.toLongLong() == 0)) {
        QMessageBox::warning(this, QStringLiteral("校验失败"),
                             QStringLiteral("手机号应为 11 位数字。"));
        ui->dbEditMobile->setFocus();
        return;
    }

    // 把界面值写回模型（性别单独写回：下拉框索引即 SEX 值）
    QSqlTableModel *tabModel = db.patientModel;
    dataMapper->submit();
    tabModel->setData(tabModel->index(dataMapper->currentIndex(),
                                      tabModel->fieldIndex("SEX")),
                      ui->dbComboSex->currentIndex());

    if (!db.submitPatientEdit()) {
        QMessageBox::warning(this, QStringLiteral("保存失败"),
            QStringLiteral("写入数据库失败：%1").arg(db.patientModel->lastError().text()));
        return;
    }

    db.logEvent(QStringLiteral("保存患者信息：%1").arg(name));
    QMessageBox::information(this, QStringLiteral("保存成功"),
                             QStringLiteral("患者 \"%1\" 的信息已保存。").arg(name));
    emit goPreviousView();
}

// 取消：回滚未提交的修改并返回
void PatientEditView::on_btnCancel_clicked()
{
    IDatabase::getInstance().revertPatientEdit();
    emit goPreviousView();
}
