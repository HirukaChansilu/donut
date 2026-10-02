cmake_minimum_required(VERSION 3.10.0)
project(donut VERSION 0.1.0 LANGUAGES C CXX)

find_package(SDL3 CONFIG REQUIRED)

add_executable(donut main.cpp)

target_link_libraries(donut PRIVATE SDL3::SDL3)