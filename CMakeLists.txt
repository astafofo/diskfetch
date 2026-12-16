cmake_minimum_required(VERSION 3.16)
project(diskfetch LANGUAGES CXX)

if(NOT WIN32)
    message(FATAL_ERROR "diskfetch requires Windows")
endif()

add_executable(diskfetch main.cpp)
target_compile_features(diskfetch PRIVATE cxx_std_17)
