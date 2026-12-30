set(KERNEL freertos/kernel)
set(PORT ${KERNEL}/portable/ThirdParty/Partner-Supported-Ports/Cadence/Xtensa)

# Types shared by all layers.
add_library(platform_common INTERFACE)
target_include_directories(platform_common INTERFACE common)

# Chip registers: for drivers only.
add_library(platform_device INTERFACE)
target_include_directories(platform_device INTERFACE device)

# Startup, fault reporting and FreeRTOS.
add_library(platform_core STATIC
  startup/startup_esp32.S
  fault/platform_fault.c
  device/xtensa-compat/xthal.c
  device/xtensa-compat/xthal_context.S
  device/xtensa-hal/src/windowspill_asm.S
  ${KERNEL}/event_groups.c
  ${KERNEL}/list.c
  ${KERNEL}/queue.c
  ${KERNEL}/stream_buffer.c
  ${KERNEL}/tasks.c
  ${KERNEL}/timers.c
  ${KERNEL}/portable/MemMang/heap_4.c
  ${PORT}/port.c
  ${PORT}/portasm.S
  ${PORT}/xtensa_context.S
  ${PORT}/xtensa_coproc_handler.S
  ${PORT}/xtensa_intr.c
  ${PORT}/xtensa_intr_asm.S
  ${PORT}/xtensa_vectors.S
)
set_source_files_properties(fault/platform_fault.c device/xtensa-compat/xthal.c
  PROPERTIES COMPILE_OPTIONS "-Wall;-Wextra")

target_include_directories(platform_core PUBLIC freertos/config device/xtensa-compat)
target_include_directories(platform_core SYSTEM PUBLIC
  ${KERNEL}/include ${PORT} device/xtensa-hal/include)
target_include_directories(platform_core PRIVATE fault)
target_link_libraries(platform_core PRIVATE platform_device)

# Nothing refers to the vectors by name, and _sbrk_r is only needed by libc, which
# comes later on the command line: ask for both explicitly.
set(LINKER_SCRIPT ${CMAKE_CURRENT_SOURCE_DIR}/linker/esp32_ram.ld)
target_link_options(platform_core INTERFACE
  -nostdlib -T${LINKER_SCRIPT} -Wl,--gc-sections
  -Wl,-u,_UserExceptionVector -Wl,-u,_sbrk_r)
set_target_properties(platform_core PROPERTIES INTERFACE_LINK_DEPENDS ${LINKER_SCRIPT})

# Do not switch to newlib-nano: see tools/check_abi.py.
target_link_libraries(platform_core INTERFACE -Wl,--start-group -lc -lgcc -Wl,--end-group)
