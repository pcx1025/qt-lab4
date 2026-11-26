-- =============================================================
-- 实验三：医院诊疗系统 用户信息管理应用  数据库建表脚本（SQLite 3）
-- 字段取自实验报告模板 ER 图，长度按实际使用调整
-- 用法（Navicat）：新建 SQLite 连接 → 新建数据库 lab4a.db → 打开查询窗口 → 粘贴执行
-- =============================================================

PRAGMA foreign_keys = ON;

-- 1. 登录用户表
DROP TABLE IF EXISTS User;
CREATE TABLE User (
    ID        TEXT PRIMARY KEY NOT NULL,
    FULLNAME  TEXT NOT NULL,
    USERNAME  TEXT NOT NULL UNIQUE,
    PASSWORD  TEXT NOT NULL
);

-- 2. 患者表（主表）
DROP TABLE IF EXISTS Patient;
CREATE TABLE Patient (
    ID               TEXT PRIMARY KEY NOT NULL,   -- UUID（32 位）
    ID_CARD          TEXT(20),                    -- 身份证号
    NAME             TEXT NOT NULL,               -- 姓名（必填）
    SEX              INTEGER DEFAULT 0,           -- 0=女 1=男（界面用代理显示）
    DOB              TEXT,                        -- 出生日期 yyyy-MM-dd
    HEIGHT           REAL,                        -- 身高 cm
    WEIGHT           REAL,                        -- 体重 kg
    MOBILEPHONE      TEXT(11),                    -- 手机号
    AGE              INTEGER,                     -- 年龄
    CREATEDTIMESTAMP TEXT                         -- 创建时间 yyyy-MM-dd HH:mm:ss
);

-- 3. 科室表
DROP TABLE IF EXISTS Department;
CREATE TABLE Department (
    ID   TEXT PRIMARY KEY NOT NULL,
    NAME TEXT NOT NULL
);

-- 4. 医生表（外键 → Department）
DROP TABLE IF EXISTS Doctor;
CREATE TABLE Doctor (
    ID            TEXT PRIMARY KEY NOT NULL,
    EMPLOYEENO    TEXT,                           -- 工号
    NAME          TEXT NOT NULL,
    DEPARTMENT_ID TEXT REFERENCES Department(ID)  -- 外键
);

-- 5. 操作记录表（外键 → User）
DROP TABLE IF EXISTS History;
CREATE TABLE History (
    ID        TEXT PRIMARY KEY NOT NULL,
    USER_ID   TEXT REFERENCES User(ID),           -- 外键
    EVENT     TEXT,                               -- 操作描述
    TIMESTAMP TEXT                                -- 操作时间
);

CREATE INDEX idx_patient_name ON Patient(NAME);
CREATE INDEX idx_doctor_dept  ON Doctor(DEPARTMENT_ID);
CREATE INDEX idx_history_user ON History(USER_ID);

-- =============================================================
-- 初始数据（种子数据）
-- =============================================================
-- 登录账号：admin / 123456 ，doctor01 / 123456
INSERT INTO User (ID, FULLNAME, USERNAME, PASSWORD) VALUES
 ('U0000000000000000000000000000001', '系统管理员', 'admin',    '123456'),
 ('U0000000000000000000000000000002', '李医生',     'doctor01', '123456');

-- 科室
INSERT INTO Department (ID, NAME) VALUES
 ('D0000000000000000000000000000001', '内科'),
 ('D0000000000000000000000000000002', '外科');

-- 医生
INSERT INTO Doctor (ID, EMPLOYEENO, NAME, DEPARTMENT_ID) VALUES
 ('DR00000000000000000000000000001', 'E1001', '张医生', 'D0000000000000000000000000000001'),
 ('DR00000000000000000000000000002', 'E1002', '王医生', 'D0000000000000000000000000000002');

-- 患者（4 条，便于列表/查询/删除演示）
INSERT INTO Patient (ID, ID_CARD, NAME, SEX, DOB, HEIGHT, WEIGHT, MOBILEPHONE, AGE, CREATEDTIMESTAMP) VALUES
 ('P0000000000000000000000000000001', '441900199001011234', '陈志强', 1, '1990-01-01', 175.5, 70.0, '13800138001', 36, '2026-11-26 10:00:00'),
 ('P0000000000000000000000000000002', '441900199205052345', '林晓芳', 0, '1992-05-05', 162.0, 52.5, '13800138002', 34, '2026-11-26 10:05:00'),
 ('P0000000000000000000000000000003', '441900198808083456', '黄建国', 1, '1988-08-08', 172.0, 78.0, '13800138003', 38, '2026-11-26 10:10:00'),
 ('P0000000000000000000000000000004', '441900200011114567', '周小敏', 0, '2000-11-11', 158.5, 48.0, '13800138004', 26, '2026-11-26 10:15:00');

-- 操作记录（示例）
INSERT INTO History (ID, USER_ID, EVENT, TIMESTAMP) VALUES
 ('H0000000000000000000000000000001', 'U0000000000000000000000000000001', '登录系统', '2026-11-26 10:00:00');
