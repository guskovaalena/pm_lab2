cmake_minimum_required(VERSION 3.15)
project(PM_LAB2)

set(CMAKE_OSX_ARCHITECTURES "arm64" CACHE STRING "Build architecture for macOS")

set(CMAKE_CXX_STANDARD 17)
set(CMAKE_CXX_STANDARD_REQUIRED ON)
set(CMAKE_CXX_EXTENSIONS OFF)

set(CMAKE_CXX_FLAGS "${CMAKE_CXX_FLAGS} -stdlib=libc++")

add_executable(pm_lab2
    src/main.cpp 
    src/Student.cpp
    src/Timer.cpp
    src/LinearSearch.cpp
    src/BST.cpp
    src/RBT.cpp
    src/HashTable.cpp
)

target_include_directories(pm_lab2 PRIVATE src)
