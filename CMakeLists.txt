cmake_minimum_required(VERSION 3.16)
project(Converter)

set(CMAKE_CXX_STANDARD 17)
set(CMAKE_AUTOMOC ON)

find_package(Qt6 REQUIRED COMPONENTS Widgets)

add_executable(Converter
    main.cpp
    mainwindow.cpp
    mainwindow.h
    mainwindow.ui
    converter.cpp
    converter.h
)


target_link_libraries(Converter Qt6::Widgets)
