cmake_minimum_required(VERSION 4.0)
project(timSort2)

set(CMAKE_CXX_STANDARD 20)

add_executable(timSort2 main.cpp
        DynamicArray.h
        timSort.cpp
        timSort.h
        DynamicArray.cpp)
