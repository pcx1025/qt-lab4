#include "masterview.h"
#include "idatabase.h"

#include <QApplication>
#include <QMessageBox>

int main(int argc, char *argv[])
{
    QApplication a(argc, argv);

    // 数据库连接失败 → 明确提示并退出（模板要求）
    if (!IDatabase::getInstance().openDatabase()) {
        QMessageBox::critical(nullptr, QStringLiteral("数据库连接失败"),
            QStringLiteral("无法打开数据库文件 data/lab4a.db。\n"
                           "请确认程序目录下 data 文件夹可写，数据库文件未被占用或损坏。"));
        return 1;
    }

    MasterView w;
    w.show();
    return a.exec();
}
