cmake_minimum_required(VERSION 3.13)
include($ENV{PICO_SDK_PATH}/external/pico_sdk_import.cmake)

project(node_b_pico2 C CXX ASM)
pico_sdk_init()

add_executable(node_b src/main.c)
target_link_libraries(node_b pico_stdlib hardware_uart pico_multicore)

pico_enable_stdio_usb(node_b 0)
pico_enable_stdio_uart(node_b 0)
pico_add_extra_outputs(node_b)
