cmake_minimum_required(VERSION 3.21)
project(mmo LANGUAGES CXX)

set(CMAKE_CXX_STANDARD 20)
set(CMAKE_CXX_STANDARD_REQUIRED ON)
set(CMAKE_CXX_EXTENSIONS OFF)

add_subdirectory(labs)
add_subdirectory(libs/proto)