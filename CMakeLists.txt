cmake_minimum_required(VERSION 3.16)

project(StudentManagerQt VERSION 1.0.0 LANGUAGES CXX)

set(CMAKE_CXX_STANDARD 17)
set(CMAKE_CXX_STANDARD_REQUIRED ON)
set(CMAKE_AUTOMOC ON)

if(MSVC)
    add_compile_options(/utf-8)
endif()

find_package(QT NAMES Qt6 Qt5 REQUIRED COMPONENTS Widgets Sql)
find_package(Qt${QT_VERSION_MAJOR} REQUIRED COMPONENTS Widgets Sql)

add_executable(StudentManagerQt
    src/main.cpp
    src/dbconfig.h
    src/databasemanager.cpp
    src/databasemanager.h
    src/mainwindow.cpp
    src/mainwindow.h
    src/student.h
    src/studentdialog.cpp
    src/studentdialog.h
    src/studentrepository.cpp
    src/studentrepository.h
)

target_link_libraries(StudentManagerQt PRIVATE
    Qt${QT_VERSION_MAJOR}::Widgets
    Qt${QT_VERSION_MAJOR}::Sql
)

set_target_properties(StudentManagerQt PROPERTIES
    WIN32_EXECUTABLE ON
    MACOSX_BUNDLE ON
)

if(QT_VERSION_MAJOR EQUAL 6 AND COMMAND qt_finalize_executable)
    qt_finalize_executable(StudentManagerQt)
endif()
