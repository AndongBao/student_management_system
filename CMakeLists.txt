cmake_minimum_required(VERSION 3.25)
project(student_management_system C)

set(CMAKE_C_STANDARD 11)

add_executable(student_management_system main.c student.h user.h student.c user.c)
