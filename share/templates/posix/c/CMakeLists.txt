cmake_minimum_required(VERSION 3.16)

project(@PROJ_NAME@ C)

add_executable(@PROJ_NAME@
    src/main.c
)

target_include_directories(@PROJ_NAME@ PRIVATE
    ${CMAKE_SOURCE_DIR}/src
)
