cmake_minimum_required(VERSION 4.1)
project(c)

set(CMAKE_CXX_STANDARD 20)

include_directories(.)

add_executable(c
        com_sudorm_PS.h
        jni.h
        jni_md.h
        PS.c)
