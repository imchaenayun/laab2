cmake_minimum_required(VERSION 3.16)
project(Lab2 LANGUAGES CXX)
set(CMAKE_CXX_STANDARD 17)
set(CMAKE_CXX_STANDARD_REQUIRED ON)
set(CMAKE_CXX_EXTENSIONS OFF)
if(MSVC)
    add_compile_options(/W4 /utf-8 /permissive-)
    set(CMAKE_MSVC_RUNTIME_LIBRARY "MultiThreaded$<$<CONFIG:Debug>:Debug>")
else()
    add_compile_options(-Wall -Wextra -Wpedantic)
endif()

add_executable(Lab2
    Register.cpp
    SIGN.cpp
    Words.cpp
    main.cpp
    Register.h
    SIGN.h
    Words.h
    Common/Input.cpp
    Common/Input.h
)
target_include_directories(Lab2 PRIVATE Common)
