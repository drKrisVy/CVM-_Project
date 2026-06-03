cmake_minimum_required(VERSION 3.10)
project(CVM_Plus_Plus)

set(CMAKE_CXX_STANDARD 17)
set(CMAKE_CXX_STANDARD_REQUIRED True)

add_executable(cvm 
    src/main.cpp 
    src/Lexer.cpp 
    src/Parser.cpp 
    src/Compiler.cpp 
    src/VM.cpp
    src/Debug.cpp 
)

target_include_directories(cvm PRIVATE include)