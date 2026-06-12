# 学生信息管理系统 Qt/CMake/MySQL8

这是一个 Qt Widgets 示例工程，用一个 `CMakeLists.txt` 同时兼容 Qt5 和 Qt6。功能包括：

- 连接 MySQL8
- 自动创建 `students` 表
- 学生信息新增、编辑、删除、刷新
- 按学号、姓名、专业、电话搜索

## 1. 安装和检查环境

你需要安装：

- Qt 5.15 或 Qt 6.x，安装时选择一个桌面编译套件，例如 MinGW 或 MSVC
- CMake
- Ninja 或对应编译器工具链
- MySQL Server 8.0

在 PowerShell 里检查：

```powershell
cmake --version
mysql --version
```

如果 `cmake` 找不到，可以在 Qt Online Installer 里安装 CMake，也可以把 CMake 的 `bin` 目录加入 PATH。

我在你当前电脑上已经找到这些可用路径：

```text
Qt Kit:   D:\Qt\6.10.1\mingw_64
CMake:    D:\Qt\Tools\CMake_64\bin\cmake.exe
Ninja:    D:\Qt\Tools\Ninja\ninja.exe
MinGW:    D:\Qt\Tools\mingw1310_64\bin
MySQL:    D:\MySQL\install\MySQL Server 8.0\bin\mysql.exe
QMYSQL:   D:\Qt\6.10.1\mingw_64\plugins\sqldrivers\qsqlmysql.dll
libmysql: D:\MySQL\install\MySQL Server 8.0\lib\libmysql.dll
```

## 2. 初始化 MySQL 数据库

当前工程自带脚本：

```text
sql/init.sql
```

在工程目录运行：

```powershell
cd C:\Users\ASUS\StudentManagerQt
& "D:\MySQL\install\MySQL Server 8.0\bin\mysql.exe" -u root -p < .\sql\init.sql
```

这个命令会要求你输入 MySQL 的 root 密码。脚本会创建：

- 数据库：`student_manager`
- 用户：`student_app`
- 密码：`Student@123456`
- 表：`students`
- 两条示例学生数据

初始化完成后可以验证：

```powershell
& "D:\MySQL\install\MySQL Server 8.0\bin\mysql.exe" -h 127.0.0.1 -u student_app -pStudent@123456 -e "SELECT COUNT(*) FROM student_manager.students;"
```

## 3. 确认 Qt MySQL 驱动

这个项目使用 Qt SQL 的 `QMYSQL` 驱动。你当前 Qt6 已经有：

```text
D:\Qt\6.10.1\mingw_64\plugins\sqldrivers\qsqlmysql.dll
```

还要确保 MySQL 客户端 DLL 能被程序找到。你当前电脑上的路径是：

```text
D:\MySQL\install\MySQL Server 8.0\lib\libmysql.dll
```

构建完成后，把它复制到可执行文件目录：

```powershell
Copy-Item "D:\MySQL\install\MySQL Server 8.0\lib\libmysql.dll" .\build\
```

注意：Qt、编译器、MySQL 客户端 DLL 的位数要一致，通常都用 64 位。

## 4. 用 Qt Creator 打开

最简单的方式：

1. 打开 Qt Creator
2. 选择 `File -> Open File or Project`
3. 打开 `C:\Users\ASUS\StudentManagerQt\CMakeLists.txt`
4. 选择 `D:\Qt\6.10.1\mingw_64` 对应的 Desktop Kit
5. 点击 Configure Project
6. 运行项目

如果你以后安装了 Qt5，也可以选择 Qt5 的 Desktop Kit。这个工程的 `CMakeLists.txt` 会自动找 Qt6，找不到 Qt6 时再找 Qt5。

## 5. 命令行构建

你当前电脑可以直接用这一组命令：

```powershell
cd C:\Users\ASUS\StudentManagerQt
$env:Path="D:\Qt\Tools\CMake_64\bin;D:\Qt\Tools\Ninja;D:\Qt\Tools\mingw1310_64\bin;D:\Qt\6.10.1\mingw_64\bin;$env:Path"
cmake -S . -B build -G Ninja -DCMAKE_PREFIX_PATH="D:\Qt\6.10.1\mingw_64"
cmake --build build
Copy-Item "D:\MySQL\install\MySQL Server 8.0\lib\libmysql.dll" .\build\
.\build\StudentManagerQt.exe
```

通用 Qt6 示例：

```powershell
cmake -S . -B build -G Ninja -DCMAKE_PREFIX_PATH="C:\Qt\6.7.3\mingw_64"
cmake --build build
```

通用 Qt5 示例：

```powershell
cmake -S . -B build -G Ninja -DCMAKE_PREFIX_PATH="C:\Qt\5.15.2\mingw81_64"
cmake --build build
```

把 `CMAKE_PREFIX_PATH` 改成你机器上的真实 Qt Kit 路径。

## 6. 让 exe 能双击运行

如果你想脱离 Qt Creator 或命令行环境双击运行，需要部署 Qt DLL：

```powershell
cd C:\Users\ASUS\StudentManagerQt
$env:Path="D:\Qt\6.10.1\mingw_64\bin;$env:Path"
& "D:\Qt\6.10.1\mingw_64\bin\windeployqt.exe" .\build\StudentManagerQt.exe
Copy-Item "D:\MySQL\install\MySQL Server 8.0\lib\libmysql.dll" .\build\
```

`windeployqt` 会复制 Qt 运行库和 `sqldrivers\qsqlmysql.dll`。`libmysql.dll` 通常需要你单独复制。

## 7. 项目结构

```text
StudentManagerQt
|-- CMakeLists.txt
|-- README.md
|-- sql
|   `-- init.sql
`-- src
    |-- main.cpp
    |-- mainwindow.h / mainwindow.cpp
    |-- studentdialog.h / studentdialog.cpp
    |-- databasemanager.h / databasemanager.cpp
    |-- studentrepository.h / studentrepository.cpp
    |-- dbconfig.h
    `-- student.h
```

推荐学习顺序：

1. 看 `CMakeLists.txt`：理解 Qt5/Qt6 如何共用一份 CMake 配置。
2. 看 `sql/init.sql`：理解数据库、用户、表结构。
3. 看 `DatabaseManager`：理解 `QMYSQL` 驱动和数据库连接。
4. 看 `StudentRepository`：理解 prepared statement 增删改查。
5. 看 `StudentDialog`：理解新增/编辑弹窗。
6. 看 `MainWindow`：理解主界面、表格刷新、按钮事件。

## 8. 默认连接信息

程序启动后默认填入：

```text
主机：127.0.0.1
端口：3306
数据库：student_manager
用户：student_app
密码：Student@123456
```

确认 MySQL 服务启动，并执行过 `sql/init.sql` 后，点击“连接”即可。

## 9. 常见问题

### 找不到 QMYSQL

说明 Qt SQL 的 MySQL 驱动插件没有被当前 Qt Kit 找到。确认：

- `qsqlmysql.dll` 是否在 Qt 的 `plugins\sqldrivers` 下
- `libmysql.dll` 是否能被程序加载
- Qt Kit、编译器、MySQL DLL 是否同为 64 位或同为 32 位

### Access denied

说明用户名、密码、host 或权限不匹配。重新执行 `sql/init.sql`，并确认程序里填的是：

```text
127.0.0.1
student_app
Student@123456
```

### CMake 找不到 Qt

给 CMake 指定 `CMAKE_PREFIX_PATH`，路径要指向 Qt Kit 目录，例如：

```powershell
-DCMAKE_PREFIX_PATH="D:\Qt\6.10.1\mingw_64"
```
