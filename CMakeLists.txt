cmake_minimum_required(VERSION 3.21)
project(MatrixLab LANGUAGES CXX)

set(CMAKE_CXX_STANDARD 17)
set(CMAKE_CXX_STANDARD_REQUIRED ON)

find_package(Qt6 REQUIRED COMPONENTS Widgets)

add_executable(MatrixLab main.cpp)
target_link_libraries(MatrixLab PRIVATE Qt6::Widgets)