cmake_minimum_required(VERSION 3.16)

project(verifica64 C)

add_executable(verifica64
    src/main.c
)

target_include_directories(verifica64 PRIVATE
    ${CMAKE_SOURCE_DIR}/src
)
