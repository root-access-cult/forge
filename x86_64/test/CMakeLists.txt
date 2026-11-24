cmake_minimum_required(VERSION 3.16)

project(test C)

add_executable(test
    src/main.c
)

target_include_directories(test PRIVATE
    ${CMAKE_SOURCE_DIR}/src
)
