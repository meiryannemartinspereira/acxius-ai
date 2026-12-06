cmake_minimum_required(VERSION 3.20)

project(acxius-ai LANGUAGES CXX)

set(CMAKE_CXX_STANDARD 20)
set(CMAKE_CXX_STANDARD_REQUIRED ON)
set(CMAKE_CXX_EXTENSIONS OFF)

add_executable(acxius-ai
    src/main.cpp
    src/command/command_interface.cpp
    src/command/command_parser.cpp
    src/definitions/definition_registry.cpp
    src/executor/command_executor.cpp
    src/resources/resource_builder.cpp
)

add_executable(command-parser-test
    tests/command_parser_test.cpp
    src/command/command_parser.cpp
)

target_include_directories(command-parser-test PRIVATE src)

enable_testing()

add_test(
    NAME command-parser
    COMMAND command-parser-test
)