cmake_minimum_required(VERSION 3.20)

project(acxius-ai LANGUAGES CXX)

set(CMAKE_CXX_STANDARD 20)
set(CMAKE_CXX_STANDARD_REQUIRED ON)
set(CMAKE_CXX_EXTENSIONS OFF)

add_executable(acxius-ai
    src/main.cpp
    src/command/command_parser.cpp
)