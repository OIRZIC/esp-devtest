# Xtensa GCC for the ESP32 from the Zephyr SDK (compiler only, nothing from Zephyr).
# Set ESP32_GCC_DIR to the compiler's bin directory to override the search.
set(CMAKE_SYSTEM_NAME Generic)
set(CMAKE_SYSTEM_PROCESSOR xtensa)
set(CMAKE_TRY_COMPILE_TARGET_TYPE STATIC_LIBRARY)

if(CMAKE_HOST_WIN32)
  file(TO_CMAKE_PATH "$ENV{USERPROFILE}" _home)
else()
  set(_home "$ENV{HOME}")
endif()
file(GLOB _dirs "${_home}/zephyr-sdk-*/xtensa-espressif_esp32_zephyr-elf/bin")

set(_prefix xtensa-espressif_esp32_zephyr-elf-)
find_program(ESP32_GCC ${_prefix}gcc HINTS "$ENV{ESP32_GCC_DIR}" ${_dirs} REQUIRED)
get_filename_component(_bin "${ESP32_GCC}" DIRECTORY)

set(CMAKE_C_COMPILER "${ESP32_GCC}")
set(CMAKE_ASM_COMPILER "${ESP32_GCC}")
find_program(ESP32_SIZE ${_prefix}size HINTS "${_bin}" REQUIRED)
find_program(ESP32_OBJDUMP ${_prefix}objdump HINTS "${_bin}" REQUIRED)
