CREATE DATABASE IF NOT EXISTS student_manager
    DEFAULT CHARACTER SET utf8mb4
    DEFAULT COLLATE utf8mb4_0900_ai_ci;

CREATE USER IF NOT EXISTS 'student_app'@'localhost'
    IDENTIFIED BY 'Student@123456';

CREATE USER IF NOT EXISTS 'student_app'@'127.0.0.1'
    IDENTIFIED BY 'Student@123456';

GRANT SELECT, INSERT, UPDATE, DELETE, CREATE, ALTER, INDEX
    ON student_manager.*
    TO 'student_app'@'localhost';

GRANT SELECT, INSERT, UPDATE, DELETE, CREATE, ALTER, INDEX
    ON student_manager.*
    TO 'student_app'@'127.0.0.1';

USE student_manager;

CREATE TABLE IF NOT EXISTS students (
    id BIGINT UNSIGNED NOT NULL AUTO_INCREMENT,
    student_no VARCHAR(32) NOT NULL,
    name VARCHAR(64) NOT NULL,
    gender VARCHAR(16) NOT NULL,
    age INT NOT NULL,
    major VARCHAR(128) NULL,
    phone VARCHAR(32) NULL,
    email VARCHAR(128) NULL,
    address VARCHAR(255) NULL,
    created_at TIMESTAMP NOT NULL DEFAULT CURRENT_TIMESTAMP,
    updated_at TIMESTAMP NOT NULL DEFAULT CURRENT_TIMESTAMP ON UPDATE CURRENT_TIMESTAMP,
    PRIMARY KEY (id),
    UNIQUE KEY uk_students_student_no (student_no),
    KEY idx_students_name (name),
    KEY idx_students_major (major)
) ENGINE=InnoDB DEFAULT CHARSET=utf8mb4 COLLATE=utf8mb4_0900_ai_ci;

INSERT INTO students (student_no, name, gender, age, major, phone, email, address)
VALUES
    ('20260001', '张三', '男', 20, '计算机科学与技术', '13800000001', 'zhangsan@example.com', '一号宿舍楼'),
    ('20260002', '李四', '女', 19, '软件工程', '13800000002', 'lisi@example.com', '二号宿舍楼')
ON DUPLICATE KEY UPDATE
    name = VALUES(name),
    gender = VALUES(gender),
    age = VALUES(age),
    major = VALUES(major),
    phone = VALUES(phone),
    email = VALUES(email),
    address = VALUES(address);
