cmake_minimum_required(VERSION 3.20)
project(misclibq LANGUAGES CXX C)

add_library(${PROJECT_NAME} STATIC 
    dummy.cpp
    l_socker.cpp
    l_res.cpp
)

target_compile_definitions(${PROJECT_NAME} PRIVATE _CRT_SECURE_NO_WARNINGS)
target_include_directories(${PROJECT_NAME} PRIVATE C:/SDL3/include)
target_include_directories(${PROJECT_NAME} PRIVATE ../engq)
target_include_directories(${PROJECT_NAME} PRIVATE ../misclibq)
