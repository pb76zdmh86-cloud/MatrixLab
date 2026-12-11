cmake_minimum_required(VERSION 3.21)
project(MatrixLab LANGUAGES CXX)

set(CMAKE_CXX_STANDARD 17)
set(CMAKE_CXX_STANDARD_REQUIRED ON)

find_package(Qt6 REQUIRED COMPONENTS Widgets)

add_executable(MatrixLab main.cpp)
target_link_libraries(MatrixLab PRIVATE Qt6::Widgets)

add_library(MatrixCore STATIC Matrix.cpp LinearSystemSolver.cpp)
target_include_directories(MatrixCore PUBLIC "${CMAKE_CURRENT_SOURCE_DIR}")

add_executable(MatrixTests tests/MatrixTests.cpp)

target_link_libraries(MatrixTests PRIVATE MatrixCore)
