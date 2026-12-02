cmake_minimum_required(VERSION 3.20)
project(engq LANGUAGES CXX C)

add_library(${PROJECT_NAME} STATIC 
    dum.cpp
    m_script.cpp
    m_file.cpp
    m_err.cpp
)

target_include_directories(${PROJECT_NAME} PRIVATE .)
