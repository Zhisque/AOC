cmake_minimum_required(VERSION 3.30)
project(AOC24 C)

set(CMAKE_C_STANDARD 11)

add_executable(AOC24 main.c
        V2DList.c
        V2DList.h
        IntList.c
        IntList.h)
