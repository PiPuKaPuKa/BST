cmake_minimum_required(VERSION 4.3)
project(BST)

set(CMAKE_CXX_STANDARD 20)
set(CMAKE_CXX_SCAN_FOR_MODULES OFF)

add_executable(BST main.cpp BSTree.cpp BSTree.hpp)
target_include_directories(BST PRIVATE ${CMAKE_CURRENT_SOURCE_DIR})
