cmake_minimum_required(VERSION 3.16)
project(HofText VERSION 0.1.2 LANGUAGES CXX)

set(CMAKE_CXX_STANDARD 17)
set(CMAKE_CXX_STANDARD_REQUIRED ON)
set(CMAKE_AUTOMOC ON)
set(CMAKE_AUTORCC ON)

find_package(Qt6 REQUIRED COMPONENTS Widgets)

add_executable(hoftext
    src/main.cpp
    src/MainWindow.cpp
    src/MainWindow.h
    src/CodeEditor.cpp
    src/CodeEditor.h
    src/SettingsDialog.cpp
    src/SettingsDialog.h
    src/WelcomeWidget.cpp
    src/WelcomeWidget.h
    resources/resources.qrc
)

target_link_libraries(hoftext PRIVATE Qt6::Widgets)
