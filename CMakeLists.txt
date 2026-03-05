cmake_minimum_required(VERSION 3.10)
project(LinkedListSerialization)

set(CMAKE_CXX_STANDARD 17)

add_executable(solution 
    src/main.cpp 
    src/ListManager.cpp 
    src/ListManager.h 
    src/ListNode.h
)