cmake_minimum_required(VERSION 3.10)

project(OatParser)

set(CMAKE_CXX_STANDARD 11)

include_directories(include)

set(SOURCES
    main.cpp
    src/grammar_table_builder.cpp
    src/parser.cpp
)

add_executable(OatParser ${SOURCES})