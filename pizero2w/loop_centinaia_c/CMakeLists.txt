cmake_minimum_required(VERSION 3.16)

project(loop_centinaia_c C)

add_executable(loop_centinaia_c
    src/main.c
)

target_include_directories(loop_centinaia_c PRIVATE
    ${CMAKE_SOURCE_DIR}/src
)
