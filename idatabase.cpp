#include "idatabase.h"

#include <QCoreApplication>
#include <QDir>
#include <QFile>
#include <QSqlError>
#include <QSqlQuery>
#include <QSqlRecord>
#include <QUuid>
#include <QDateTime>
#include <QDebug>

// ======================================================================
// 构造 / 连接
// ======================================================================
IDatabase::IDatabase(QObject *parent)
    : QObject(parent)
{
}

QString IDatabase::lastError() const
{
    return database.isOpen() ? database.lastError().text() : database.lastError().text();
}

// 打开数据库：SQLite 单文件，路径相对程序目录 data/lab4a.db
bool IDatabase::openDatabase()
{
    // 数据库定位：优先程序目录/data，其次上级目录（兼容 release 与构建目录两种运行位置）
    const QString appDir = QCoreApplication::applicationDirPath();
    QString dir = appDir + "/data";
    // 优先使用「项目根目录/data」这一份（与 Navicat 中查看的是同一文件），
    // 部署到别处、上级没有 data 目录时再退回程序目录/data
    const QStringList candidates = {appDir + "/../data", appDir + "/../../data", appDir + "/data"};
    for (const QString &cand : candidates) {
        if (QFile::exists(cand + "/lab4a.db")) {
            dir = cand;
            break;
        }
    }
    QDir().mkpath(dir);                       // 目录不存在则创建
    const QString dbFile = dir + "/lab4a.db";

    database = QSqlDatabase::addDatabase("QSQLITE");
    database.setDatabaseName(dbFile);
    if (!database.open()) {
        qDebug() << "failed to open database:" << database.lastError().text();
        emit databaseOpened(false);
        return false;
    }
    qDebug() << "open database is ok:" << dbFile;

    if (!createTablesIfNeeded()) {            // 首次运行建表兜底
        emit databaseOpened(false);
        return false;
    }
    emit databaseOpened(true);
    return true;
}

// 表不存在时自动建表（与 schema.sql 一致），保证首次运行可用
bool IDatabase::createTablesIfNeeded()
{
    const QStringList ddl = {
        "CREATE TABLE IF NOT EXISTS User ("
        " ID TEXT PRIMARY KEY NOT NULL, FULLNAME TEXT NOT NULL,"
        " USERNAME TEXT NOT NULL UNIQUE, PASSWORD TEXT NOT NULL)",
        "CREATE TABLE IF NOT EXISTS Patient ("
        " ID TEXT PRIMARY KEY NOT NULL, ID_CARD TEXT(20), NAME TEXT NOT NULL,"
        " SEX INTEGER DEFAULT 0, DOB TEXT, HEIGHT REAL, WEIGHT REAL,"
        " MOBILEPHONE TEXT(11), AGE INTEGER, CREATEDTIMESTAMP TEXT)",
        "CREATE TABLE IF NOT EXISTS Department ("
        " ID TEXT PRIMARY KEY NOT NULL, NAME TEXT NOT NULL)",
        "CREATE TABLE IF NOT EXISTS Doctor ("
        " ID TEXT PRIMARY KEY NOT NULL, EMPLOYEENO TEXT, NAME TEXT NOT NULL,"
        " DEPARTMENT_ID TEXT REFERENCES Department(ID))",
        "CREATE TABLE IF NOT EXISTS History ("
        " ID TEXT PRIMARY KEY NOT NULL, USER_ID TEXT REFERENCES User(ID),"
        " EVENT TEXT, TIMESTAMP TEXT)"
    };

    QSqlQuery q(database);
    for (const QString &sql : ddl) {
        if (!q.exec(sql)) {
            qDebug() << "create table failed:" << sql << q.lastError().text();
            return false;
        }
    }

    // 没有任何用户时插入默认管理员（首次运行）
    q.exec("SELECT COUNT(*) FROM User");
    if (q.next() && q.value(0).toInt() == 0) {
        QSqlQuery ins(database);
        ins.prepare("INSERT INTO User (ID, FULLNAME, USERNAME, PASSWORD)"
                    " VALUES (:id, :fn, :un, :pw)");
        ins.bindValue(":id", "U0000000000000000000000000000001");
        ins.bindValue(":fn", "系统管理员");
        ins.bindValue(":un", "admin");
        ins.bindValue(":pw", "123456");
        ins.exec();
    }
    return true;
}

// ======================================================================
// 登录
// ======================================================================
QString IDatabase::userLogin(const QString &userName, const QString &password)
{
    if (!database.isOpen())
        return QStringLiteral("数据库未连接");

    // 预处理语句：防止 SQL 注入（QSqlQuery 的通用查询用法）
    QSqlQuery query(database);
    query.prepare("SELECT ID, username, password FROM User WHERE username = :USER");
    query.bindValue(":USER", userName);
    if (!query.exec()) {
        qDebug() << "login query failed:" << query.lastError().text();
        return QStringLiteral("查询失败");
    }
    if (!query.first())
        return QStringLiteral("账号不存在");

    const QString dbPwd = query.value("password").toString();
    if (dbPwd != password)
        return QStringLiteral("密码错误");

    m_currentUserId = query.value("ID").toString();
    qDebug() << "login ok, user =" << userName;
    return QStringLiteral("OK");
}

bool IDatabase::registerUser(const QString &userName, const QString &password,
                             const QString &fullName, QString *errMsg)
{
    if (!database.isOpen()) { if (errMsg) *errMsg = QStringLiteral("数据库未连接"); return false; }
    if (userName.isEmpty() || password.isEmpty() || fullName.isEmpty()) {
        if (errMsg) *errMsg = QStringLiteral("用户名、密码、姓名都不能为空");
        return false;
    }

    QSqlQuery check(database);
    check.prepare("SELECT COUNT(*) FROM User WHERE username = :u");
    check.bindValue(":u", userName);
    check.exec();
    if (check.next() && check.value(0).toInt() > 0) {
        if (errMsg) *errMsg = QStringLiteral("用户名已存在");
        return false;
    }

    QSqlQuery ins(database);
    ins.prepare("INSERT INTO User (ID, FULLNAME, USERNAME, PASSWORD)"
                " VALUES (:id, :fn, :un, :pw)");
    const QString uuid = QUuid::createUuid().toString()
                             .remove('{').remove('}').remove('-');
    ins.bindValue(":id", "U" + uuid);
    ins.bindValue(":fn", fullName);
    ins.bindValue(":un", userName);
    ins.bindValue(":pw", password);
    if (!ins.exec()) {
        if (errMsg) *errMsg = QStringLiteral("注册失败：%1").arg(ins.lastError().text());
        return false;
    }
    logEvent(QStringLiteral("注册新用户：%1").arg(userName));
    return true;
}

// ======================================================================
// 患者模型
// ======================================================================
bool IDatabase::initPatientModel()
{
    if (!database.isOpen())
        return false;

    if (!patientModel) {
        patientModel = new QSqlTableModel(this, database);
        patientModel->setTable("patient");
        patientModel->setEditStrategy(QSqlTableModel::OnManualSubmit);
        patientModel->setSort(patientModel->fieldIndex("name"), Qt::AscendingOrder);
    }
    if (!patientModel->select()) {
        qDebug() << "select patient failed:" << patientModel->lastError().text();
        return false;
    }

    // 中文表头
    patientModel->setHeaderData(patientModel->fieldIndex("ID"), Qt::Horizontal, "ID");
    patientModel->setHeaderData(patientModel->fieldIndex("ID_CARD"), Qt::Horizontal, "身份证");
    patientModel->setHeaderData(patientModel->fieldIndex("NAME"), Qt::Horizontal, "姓名");
    patientModel->setHeaderData(patientModel->fieldIndex("SEX"), Qt::Horizontal, "性别");
    patientModel->setHeaderData(patientModel->fieldIndex("DOB"), Qt::Horizontal, "出生日期");
    patientModel->setHeaderData(patientModel->fieldIndex("HEIGHT"), Qt::Horizontal, "身高");
    patientModel->setHeaderData(patientModel->fieldIndex("WEIGHT"), Qt::Horizontal, "体重");
    patientModel->setHeaderData(patientModel->fieldIndex("MOBILEPHONE"), Qt::Horizontal, "手机号");
    patientModel->setHeaderData(patientModel->fieldIndex("AGE"), Qt::Horizontal, "年龄");
    patientModel->setHeaderData(patientModel->fieldIndex("CREATEDTIMESTAMP"), Qt::Horizontal, "创建时间");

    if (!patientSelection)
        patientSelection = new QItemSelectionModel(patientModel, this);
    return true;
}

bool IDatabase::searchPatient(const QString &keyword)
{
    if (!patientModel || !database.isOpen())
        return false;

    if (keyword.trimmed().isEmpty())
        return resetPatientFilter();

    const QString kw = keyword.trimmed();
    // setFilter 的字符串需要转义单引号，防止语法错误
    QString safe = kw;
    safe.replace("'", "''");
    patientModel->setFilter(QString("name LIKE '%%1%' OR id_card LIKE '%%1%'").arg(safe));
    const bool ok = patientModel->select();
    qDebug() << "search patient:" << kw << "rows =" << patientModel->rowCount();
    return ok;
}

bool IDatabase::resetPatientFilter()
{
    if (!patientModel)
        return false;
    patientModel->setFilter(QString());
    return patientModel->select();
}

int IDatabase::addNewPatient()
{
    if (!patientModel)
        return -1;

    const int row = patientModel->rowCount();
    if (!patientModel->insertRow(row)) {
        qDebug() << "insert row failed:" << patientModel->lastError().text();
        return -1;
    }

    // 新记录填充默认值：UUID 主键 + 创建时间
    QSqlRecord rec = patientModel->record(row);
    rec.setValue("ID", "P" + QUuid::createUuid().toString()
                              .remove('{').remove('}').remove('-'));
    rec.setValue("CREATEDTIMESTAMP",
                 QDateTime::currentDateTime().toString("yyyy-MM-dd HH:mm:ss"));
    rec.setValue("SEX", 0);
    rec.setValue("AGE", 0);
    rec.setValue("HEIGHT", 0.0);
    rec.setValue("WEIGHT", 0.0);
    if (!patientModel->setRecord(row, rec)) {
        qDebug() << "set record failed:" << patientModel->lastError().text();
        return -1;
    }
    logEvent(QStringLiteral("新增患者（待保存）"));
    return row;
}

bool IDatabase::deleteCurrentPatient()
{
    if (!patientModel || !patientSelection)
        return false;

    const QModelIndex idx = patientSelection->currentIndex();
    if (!idx.isValid()) {
        qDebug() << "no row selected";
        return false;
    }
    const QString name = patientModel->record(idx.row()).value("NAME").toString();
    if (!patientModel->removeRow(idx.row())) {
        qDebug() << "remove row failed:" << patientModel->lastError().text();
        return false;
    }
    if (!patientModel->submitAll()) {
        qDebug() << "submit delete failed:" << patientModel->lastError().text();
        patientModel->revertAll();
        return false;
    }
    patientModel->select();
    logEvent(QStringLiteral("删除患者：%1").arg(name));
    return true;
}

bool IDatabase::submitPatientEdit()
{
    if (!patientModel)
        return false;
    const bool ok = patientModel->submitAll();
    if (!ok)
        qDebug() << "submit patient edit failed:" << patientModel->lastError().text();
    else
        patientModel->select();
    return ok;
}

void IDatabase::revertPatientEdit()
{
    if (!patientModel)
        return;
    patientModel->revertAll();
    patientModel->select();
}

// QSqlQuery 通用查询：统计患者人数
int IDatabase::patientCount() const
{
    if (!database.isOpen())
        return -1;
    QSqlQuery q(database);
    if (q.exec("SELECT COUNT(*) FROM Patient") && q.next())
        return q.value(0).toInt();
    return -1;
}

// ======================================================================
// 医生 / 科室（选做）
// ======================================================================
bool IDatabase::initDoctorModel()
{
    if (!database.isOpen())
        return false;
    if (!doctorModel) {
        doctorModel = new QSqlTableModel(this, database);
        doctorModel->setTable("doctor");
        doctorModel->setEditStrategy(QSqlTableModel::OnManualSubmit);
    }
    if (!doctorModel->select())
        return false;

    doctorModel->setHeaderData(doctorModel->fieldIndex("ID"), Qt::Horizontal, "ID");
    doctorModel->setHeaderData(doctorModel->fieldIndex("EMPLOYEENO"), Qt::Horizontal, "工号");
    doctorModel->setHeaderData(doctorModel->fieldIndex("NAME"), Qt::Horizontal, "姓名");
    doctorModel->setHeaderData(doctorModel->fieldIndex("DEPARTMENT_ID"), Qt::Horizontal, "科室ID");
    return true;
}

bool IDatabase::initDepartmentModel()
{
    if (!database.isOpen())
        return false;
    if (!departmentModel) {
        departmentModel = new QSqlTableModel(this, database);
        departmentModel->setTable("department");
        departmentModel->setEditStrategy(QSqlTableModel::OnManualSubmit);
    }
    if (!departmentModel->select())
        return false;
    departmentModel->setHeaderData(departmentModel->fieldIndex("ID"), Qt::Horizontal, "ID");
    departmentModel->setHeaderData(departmentModel->fieldIndex("NAME"), Qt::Horizontal, "科室名称");
    return true;
}

bool IDatabase::searchDoctor(const QString &keyword)
{
    if (!doctorModel)
        return false;
    if (keyword.trimmed().isEmpty())
        return resetDoctorFilter();
    QString safe = keyword.trimmed();
    safe.replace("'", "''");
    doctorModel->setFilter(QString("name LIKE '%%1%' OR employeeno LIKE '%%1%'").arg(safe));
    return doctorModel->select();
}

bool IDatabase::resetDoctorFilter()
{
    if (!doctorModel)
        return false;
    doctorModel->setFilter(QString());
    return doctorModel->select();
}

// ======================================================================
// 操作记录（选做）
// ======================================================================
void IDatabase::logEvent(const QString &event)
{
    if (!database.isOpen())
        return;
    QSqlQuery q(database);
    q.prepare("INSERT INTO History (ID, USER_ID, EVENT, TIMESTAMP)"
              " VALUES (:id, :uid, :ev, :ts)");
    q.bindValue(":id", "H" + QUuid::createUuid().toString()
                             .remove('{').remove('}').remove('-'));
    q.bindValue(":uid", m_currentUserId.isEmpty()
                            ? QVariant(QVariant::String) : m_currentUserId);
    q.bindValue(":ev", event);
    q.bindValue(":ts", QDateTime::currentDateTime().toString("yyyy-MM-dd HH:mm:ss"));
    if (!q.exec())
        qDebug() << "log event failed:" << q.lastError().text();
}

QSqlTableModel *IDatabase::historyModel()
{
    static QSqlTableModel *model = nullptr;
    if (!model) {
        model = new QSqlTableModel(this, database);
        model->setTable("history");
        model->setEditStrategy(QSqlTableModel::OnManualSubmit);
        model->select();
        model->setHeaderData(model->fieldIndex("ID"), Qt::Horizontal, "ID");
        model->setHeaderData(model->fieldIndex("USER_ID"), Qt::Horizontal, "用户ID");
        model->setHeaderData(model->fieldIndex("EVENT"), Qt::Horizontal, "操作内容");
        model->setHeaderData(model->fieldIndex("TIMESTAMP"), Qt::Horizontal, "时间");
    }
    return model;
}
