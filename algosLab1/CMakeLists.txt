cmake_minimum_required(VERSION 4.0)
project(algos)

set(CMAKE_CXX_STANDARD 20)

add_executable(algos main.cpp
        DoubleLinkedList.h
        Stack.h
        ReversePolishNotation.cpp
        ReversePolishNotation.h
        DynamicArray.h
)
