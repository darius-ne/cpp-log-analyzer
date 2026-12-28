cmake_minimum_required(VERSION 3.16)
project(cpp_log_analyzer LANGUAGES CXX)

set(CMAKE_CXX_STANDARD 20)
set(CMAKE_CXX_STANDARD_REQUIRED ON)

add_executable(log_analyzer
    src/main.cpp
    src/LogParser.cpp
    src/DetectionRule.cpp
    src/Analyzer.cpp
)

target_include_directories(log_analyzer PRIVATE include)
target_compile_options(log_analyzer PRIVATE -Wall -Wextra -Wpedantic)