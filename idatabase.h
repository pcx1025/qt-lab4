#ifndef IDATABASE_H
#define IDATABASE_H

#include <QObject>
#include <QSqlDatabase>
#include <QSqlTableModel>
#include <QItemSelectionModel>

// 数据访问层（单例）：所有数据库操作集中在此，View 不直接写 SQL（MVC 分离）
class IDatabase : public QObject
{
    Q_OBJECT

public:
    static IDatabase &getInstance()
    {
        static IDatabase instance;
        return instance;
    }

    // 打开数据库（失败返回 false，由 main 给出明确提示）
    bool openDatabase();
    bool isOpen() const { return database.isOpen(); }
    QString lastError() const;

    // ---- 登录与用户 ----
    // 返回 "OK" / "账号不存在" / "密码错误" / "数据库未连接"
    QString userLogin(const QString &userName, const QString &password);
    bool registerUser(const QString &userName, const QString &password,
                      const QString &fullName, QString *errMsg = nullptr);
    QString currentUserId() const { return m_currentUserId; }

    // ---- 患者 ----
    bool initPatientModel();
    bool searchPatient(const QString &keyword);            // 按姓名/身份证模糊查询
    bool resetPatientFilter();                             // 清除筛选
    int  addNewPatient();                                  // 返回新行号，-1 失败
    bool deleteCurrentPatient();
    bool submitPatientEdit();
    void revertPatientEdit();
    int  patientCount() const;                             // QSqlQuery 统计（通用查询）

    // ---- 医生 / 科室（选做） ----
    bool initDoctorModel();
    bool initDepartmentModel();
    bool searchDoctor(const QString &keyword);
    bool resetDoctorFilter();

    // ---- 操作记录（选做） ----
    void logEvent(const QString &event);
    QSqlTableModel *historyModel();

    QSqlTableModel *patientModel = nullptr;
    QItemSelectionModel *patientSelection = nullptr;
    QSqlTableModel *doctorModel = nullptr;
    QSqlTableModel *departmentModel = nullptr;

signals:
    void databaseOpened(bool ok);

private:
    explicit IDatabase(QObject *parent = nullptr);
    IDatabase(IDatabase const &) = delete;
    void operator=(IDatabase const &) = delete;

    bool createTablesIfNeeded();

    QSqlDatabase database;
    QString m_currentUserId;
};

#endif // IDATABASE_H
