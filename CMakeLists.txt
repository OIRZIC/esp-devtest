cmake_minimum_required(VERSION 3.22)
project(esp32_base LANGUAGES C ASM)
find_package(Python3 REQUIRED COMPONENTS Interpreter)

set(CMAKE_C_STANDARD 11)
set(CMAKE_EXPORT_COMPILE_COMMANDS ON)
add_compile_options(-Os -g -mlongcalls -mtext-section-literals
                    -ffunction-sections -fdata-sections)

set(BOARD bsp_esp32_devkit CACHE STRING "Board: a folder in bsp/")

include(cmake/modules.cmake)
add_subdirectory(platform)
add_layer(driver)
add_subdirectory(bsp/${BOARD})
add_layer(middleware)
add_layer(app)
check_middleware_demos()
