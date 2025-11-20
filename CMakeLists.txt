cmake_minimum_required(VERSION 4.0)
project(aisd_3_test)

set(CMAKE_CXX_STANDARD 20)

add_executable(aisd_3_test main.cpp
        AVLTree.cpp
        binaryTree.cpp
        parser.h
        parser.cpp
        queue.h
        stack.h)
