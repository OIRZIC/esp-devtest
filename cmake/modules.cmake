# Declares drivers, middleware, boards and apps, and enforces the layer rules:
#
#   app         -> mw_*, bsp          (app_drv_* demos may also use drv_*)
#   middleware  -> drv_*, mw_*
#   bsp         -> drv_*
#   driver      -> drv_*, platform
#
# Dependencies are linked PRIVATE, so a layer never sees headers two levels down.

# Fails unless every item of the list matches the pattern.
function(_check_requires name pattern)
  foreach(dep IN LISTS ARGN)
    if(NOT dep MATCHES "${pattern}")
      message(FATAL_ERROR "${name} may not depend on ${dep}: see the layer rules in README.md")
    endif()
  endforeach()
endfunction()

function(_check_name name prefix)
  get_filename_component(folder "${CMAKE_CURRENT_SOURCE_DIR}" NAME)
  if(NOT name MATCHES "^${prefix}_[a-z][a-z0-9_]*$" OR NOT name STREQUAL folder)
    message(FATAL_ERROR "'${name}' in folder '${folder}': the name must be ${prefix}_<name> and match its folder")
  endif()
endfunction()

function(_add_module name)
  file(GLOB sources CONFIGURE_DEPENDS *.c)
  add_library(${name} STATIC ${sources})
  target_compile_options(${name} PRIVATE -Wall -Wextra)
  target_include_directories(${name} PUBLIC ${CMAKE_CURRENT_SOURCE_DIR})
  target_link_libraries(${name} PUBLIC platform_common PRIVATE platform_core ${ARGN})
endfunction()

# add_driver(drv_x [REQUIRES drv_y ...])
function(add_driver name)
  cmake_parse_arguments(PARSE_ARGV 1 ARG "" "" "REQUIRES")
  _check_name(${name} drv)
  _check_requires(${name} "^drv_" ${ARG_REQUIRES})
  _add_module(${name} platform_device ${ARG_REQUIRES})
endfunction()

# add_middleware(mw_x [REQUIRES drv_y mw_z ...])
function(add_middleware name)
  cmake_parse_arguments(PARSE_ARGV 1 ARG "" "" "REQUIRES")
  _check_name(${name} mw)
  _check_requires(${name} "^(drv|mw)_" ${ARG_REQUIRES})
  _add_module(${name} ${ARG_REQUIRES})
endfunction()

# add_board(bsp_x [REQUIRES drv_y ...]): apps link it as "bsp"
function(add_board name)
  cmake_parse_arguments(PARSE_ARGV 1 ARG "" "" "REQUIRES")
  _check_name(${name} bsp)
  _check_requires(${name} "^drv_" ${ARG_REQUIRES})
  _add_module(${name} ${ARG_REQUIRES})
  add_library(bsp ALIAS ${name})
endfunction()

# add_app(app_x [REQUIRES mw_y ...]): builds app_x.elf
function(add_app name)
  cmake_parse_arguments(PARSE_ARGV 1 ARG "" "" "REQUIRES")
  _check_name(${name} app)
  if(name MATCHES "^app_drv_")
    _check_requires(${name} "^(drv|mw)_" ${ARG_REQUIRES})
  else()
    _check_requires(${name} "^mw_" ${ARG_REQUIRES})
  endif()

  file(GLOB sources CONFIGURE_DEPENDS *.c)
  add_executable(${name} ${sources})
  set_target_properties(${name} PROPERTIES SUFFIX .elf)
  target_compile_options(${name} PRIVATE -Wall -Wextra)
  target_link_libraries(${name} PRIVATE bsp ${ARG_REQUIRES} platform_core)
  target_link_options(${name} PRIVATE -Wl,-Map=$<TARGET_FILE_DIR:${name}>/${name}.map)

  add_custom_command(TARGET ${name} POST_BUILD
    COMMAND ${Python3_EXECUTABLE} ${PROJECT_SOURCE_DIR}/tools/check_abi.py
            ${ESP32_OBJDUMP} $<TARGET_FILE:${name}>
    COMMAND ${ESP32_SIZE} $<TARGET_FILE:${name}> VERBATIM)
endfunction()

# Adds every module of a layer: <layer>/<group>/<module>.
function(add_layer folder)
  file(GLOB misplaced CONFIGURE_DEPENDS ${PROJECT_SOURCE_DIR}/${folder}/*/CMakeLists.txt)
  if(misplaced)
    message(FATAL_ERROR "Move into a group folder, ${folder}/<group>/<module>: ${misplaced}")
  endif()
  file(GLOB lists CONFIGURE_DEPENDS ${PROJECT_SOURCE_DIR}/${folder}/*/*/CMakeLists.txt)
  foreach(list IN LISTS lists)
    get_filename_component(dir "${list}" DIRECTORY)
    add_subdirectory(${dir})
  endforeach()
endfunction()

# Every middleware needs a demo app: app_mw_<name>.
function(check_middleware_demos)
  file(GLOB dirs CONFIGURE_DEPENDS ${PROJECT_SOURCE_DIR}/middleware/*/mw_*)
  foreach(dir IN LISTS dirs)
    get_filename_component(name "${dir}" NAME)
    if(NOT TARGET app_${name})
      message(FATAL_ERROR "${name} has no demo: add app/middleware/app_${name}")
    endif()
  endforeach()
endfunction()
