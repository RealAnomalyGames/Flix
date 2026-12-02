cmake_minimum_required(VERSION 3.16)

project(Flix
    VERSION 0.1.0
    DESCRIPTION "Flix Programming Language"
    LANGUAGES CXX
)

set(CMAKE_CXX_STANDARD 17)
set(CMAKE_CXX_STANDARD_REQUIRED ON)
set(CMAKE_CXX_EXTENSIONS OFF)

# --------------------------------------------------
# Flix Core
# --------------------------------------------------

add_library(flix_core STATIC
    src/core/version.cpp
    src/lexer/lexer.cpp
    src/parser/parser.cpp
    src/interpreter/interpreter.cpp
    src/compiler/code_generator.cpp
)

target_include_directories(flix_core
    PUBLIC
        ${CMAKE_CURRENT_SOURCE_DIR}/include
)

# --------------------------------------------------
# Flix Interpreter
# --------------------------------------------------

add_executable(flix
    src/interpreter/main.cpp
)

target_link_libraries(flix PRIVATE flix_core)

# --------------------------------------------------
# Flix Compiler
# --------------------------------------------------

add_executable(flixc
    src/compiler/main.cpp
)

target_link_libraries(flixc PRIVATE flix_core)

target_compile_definitions(flixc PRIVATE
    "FLIX_HOST_CXX_COMPILER=\"${CMAKE_CXX_COMPILER}\""
)

if(MSVC)
    target_compile_definitions(flixc PRIVATE
        FLIX_HOST_COMPILER_MSVC=1
    )
else()
    target_compile_definitions(flixc PRIVATE
        FLIX_HOST_COMPILER_MSVC=0
    )
endif()

# --------------------------------------------------
# Compiler Warnings
# --------------------------------------------------

if(MSVC)
    target_compile_options(flix_core PRIVATE /W4)
    target_compile_options(flix PRIVATE /W4)
    target_compile_options(flixc PRIVATE /W4)
else()
    target_compile_options(flix_core PRIVATE -Wall -Wextra -Wpedantic)
    target_compile_options(flix PRIVATE -Wall -Wextra -Wpedantic)
    target_compile_options(flixc PRIVATE -Wall -Wextra -Wpedantic)
endif()

# --------------------------------------------------
# Testing
# --------------------------------------------------

include(CTest)

if(BUILD_TESTING)
    add_executable(flix_lexer_tests
        tests/lexer_tests.cpp
    )

    target_link_libraries(flix_lexer_tests PRIVATE flix_core)

    add_test(
        NAME flix_version
        COMMAND flix --version
    )

    add_test(
        NAME flixc_version
        COMMAND flixc --version
    )

    add_test(
        NAME flix_lexer_tests
        COMMAND flix_lexer_tests
    )

    add_executable(flix_parser_tests
        tests/parser_tests.cpp
    )

    target_link_libraries(flix_parser_tests PRIVATE flix_core)

    add_test(
        NAME flix_parser_tests
        COMMAND flix_parser_tests
    )

    add_executable(flix_interpreter_tests
        tests/interpreter_tests.cpp
    )

    target_link_libraries(flix_interpreter_tests PRIVATE flix_core)

    add_test(
        NAME flix_interpreter_tests
        COMMAND flix_interpreter_tests
    )

    add_executable(flix_compiler_tests
        tests/compiler_tests.cpp
    )

    target_link_libraries(flix_compiler_tests PRIVATE flix_core)

    add_test(
        NAME flix_compiler_tests
        COMMAND flix_compiler_tests
    )
endif()

# --------------------------------------------------
# Installation
# --------------------------------------------------

install(TARGETS flix flixc
    RUNTIME DESTINATION bin
)
