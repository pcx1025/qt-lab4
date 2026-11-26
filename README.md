# Lab4 —— 医院诊疗系统用户信息管理（实验三：QtSQL 与 View/Model）

东莞理工学院《Qt应用程序开发》实验三作业。采用 **MVC** 结构：View 只负责界面，
所有数据库访问集中在 `IDatabase` 单例中；患者列表使用 **QSqlTableModel + QItemSelectionModel**，
编辑页用 **QDataWidgetMapper** 做界面与模型的双向绑定，性别列使用**自定义代理**（QComboBox）。

## 功能

- 登录：QSqlQuery 预处理语句校验用户名/密码，区分「账号不存在」「密码错误」「数据库未连接」；支持注册新用户
- 页面导航：MasterView + QStackedWidget 栈式切换（登录 → 欢迎 → 各管理页 → 返回销毁）
- 患者管理：列表显示（中文表头、性别代理、列宽优化）、按姓名/身份证模糊查询（无结果提示）、
  新增（UUID + 创建时间自动生成、必填校验）、修改（QDataWidgetMapper）、删除（确认对话框）
- 状态栏/工具栏：顶部工具栏代码化添加控件，右侧显示开发者学号姓名
- 选做：医生管理（查询）、科室管理、操作记录查询（History 表记录登录与增删改操作）

## 数据库

SQLite 单文件：`data/lab4a.db`（程序首次运行若不存在会自动建表并写入默认管理员）。
建表脚本见 `schema.sql`（可在 Navicat 中直接执行）。

5 张表：`User` / `Patient` / `Department` / `Doctor` / `History`（外键：Doctor→Department、History→User）。

默认账号：`admin / 123456`

## 快捷键

| 快捷键 | 功能 |
| --- | --- |
| Enter（密码框） | 登录 |
| Ctrl+1 / Ctrl+2 / Ctrl+3 | 科室 / 医生 / 患者管理 |
| Ctrl+H | 操作记录查询 |
| Ctrl+F / Ctrl+N / Delete / Ctrl+E | 患者：查找 / 添加 / 删除 / 修改 |
| Ctrl+S / Esc | 编辑页：保存 / 取消 |
| Alt+← | 返回上一页 |

## 编译

Qt 5.15.2 + MinGW 8.1（教学视频使用 Qt 5.12.11，API 兼容）：

```
qmake Lab4.pro
mingw32-make release
```

运行前请保证 `release/data/lab4a.db` 存在（或让程序自动创建）。
