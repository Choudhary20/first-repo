cmake_minimum_required(VERSION 3.16)
project(QtSnakeGame LANGUAGES CXX)

set(CMAKE_CXX_STANDARD 17)
set(CMAKE_CXX_STANDARD_REQUIRED ON)
set(CMAKE_AUTOMOC ON)

find_package(Qt6 REQUIRED COMPONENTS Widgets)

add_executable(QtSnakeGame
    main.cpp
    snakegame.cpp
    snakegame.h
)

target_link_libraries(QtSnakeGame PRIVATE Qt6::Widgets)