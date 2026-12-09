cmake_minimum_required(VERSION 3.10)

project(OatScanner)

set(CMAKE_CXX_STANDARD 11)

include_directories(include)

# Add source files
set(SOURCES
    main.cpp
    src/scanner.cpp
    src/tokens.cpp
)

add_executable(OatScanner ${SOURCES})

find_package(FLEX REQUIRED)
FLEX_TARGET(Lexer src/lexer.l ${CMAKE_BINARY_DIR}/lexer.cpp)
add_executable(lexer ${FLEX_Lexer_OUTPUTS})

