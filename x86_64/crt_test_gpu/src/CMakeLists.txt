cmake_minimum_required(VERSION 3.16)
project(CrtTestGpu)

# Istruisce CMake a bypassare /tmp e salvare l'eseguibile nella cartella 'out' 
# relativa alla directory dei sorgenti (src/../out)
set(CMAKE_RUNTIME_OUTPUT_DIRECTORY ${CMAKE_CURRENT_SOURCE_DIR}/../out)

# Trova pkg-config e libdrm
find_package(PkgConfig REQUIRED)
pkg_check_modules(DRM REQUIRED libdrm)

# Compilazione e linking
add_executable(crt_test_gpu main.c)
target_include_directories(crt_test_gpu PRIVATE ${DRM_INCLUDE_DIRS})
target_link_libraries(crt_test_gpu PRIVATE ${DRM_LIBRARIES})
