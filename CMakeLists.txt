cmake_minimum_required(VERSION 3.20)
project(CPP_HTTP_Server LANGUAGES CXX)

set(CMAKE_CXX_STANDARD 20)
set(CMAKE_CXX_STANDARD_REQUIRED ON)

set(CMAKE_EXPORT_COMPILE_COMMANDS ON)
add_executable(http_server src/main.cpp)
