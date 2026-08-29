cmake_minimum_required(VERSION 3.16)

project(screen_panel)

set(CMAKE_CXX_STANDARD 17)
set(CMAKE_CXX_STANDARD_REQUIRED ON)

set(CMAKE_AUTOMOC ON)

find_package(Qt6 REQUIRED COMPONENTS Widgets)

add_executable(screen_panel
    main.cpp
    ui/main_window.cpp
    ui/main_window.h
    monitor/monitor_control.cpp
    monitor/monitor_control.h
)

target_link_libraries(screen_panel
    Qt6::Widgets
)
