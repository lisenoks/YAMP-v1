cmake_minimum_required(VERSION 3.16)
project(YAMP_Variant1 LANGUAGES CXX)

add_executable(variant1
    src/main.cpp
    src/LexemeTable.cpp
    src/Lexer.cpp
    src/ParseTree.cpp
    src/Parser.cpp
    src/SemanticAnalyzer.cpp
)
set_target_properties(variant1 PROPERTIES
    CXX_STANDARD 17
    CXX_STANDARD_REQUIRED YES
    CXX_EXTENSIONS NO
)

if(MSVC)
    target_compile_options(variant1 PRIVATE /W4 /utf-8 /permissive-)
else()
    target_compile_options(variant1 PRIVATE -Wall -Wextra -Wpedantic)
endif()

if(MINGW)
    target_link_options(variant1 PRIVATE -municode)
endif()
