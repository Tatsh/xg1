add_library(xg1_options INTERFACE)
target_include_directories(xg1_options INTERFACE
  "${PROJECT_SOURCE_DIR}/src"
  "${PROJECT_SOURCE_DIR}/src/n64/libultra/include"
  "${PROJECT_SOURCE_DIR}/src/common/libultra/include"
  "${PROJECT_SOURCE_DIR}/src/n64"
  "${PROJECT_SOURCE_DIR}/src/common"
  "${PROJECT_SOURCE_DIR}/src/n64/drafts"
  "${PROJECT_SOURCE_DIR}/src/common/drafts"
  "${PROJECT_SOURCE_DIR}/src/n64/libultra/drafts/audio")

add_library(xg1_sn64_options INTERFACE)
target_include_directories(xg1_sn64_options INTERFACE
  "${PROJECT_SOURCE_DIR}/src"
  "${PROJECT_SOURCE_DIR}/src/n64"
  "${PROJECT_SOURCE_DIR}/src/common"
  "${PROJECT_SOURCE_DIR}/src/n64/drafts"
  "${PROJECT_SOURCE_DIR}/src/common/drafts"
  "${PROJECT_SOURCE_DIR}/src/n64/libultra/include"
  "${PROJECT_SOURCE_DIR}/src/common/libultra/include")

if(CMAKE_CROSSCOMPILING)
  find_program(XG1_R4300_AS NAMES as
    PATHS "${PROJECT_SOURCE_DIR}/.wiswa-ci/toolchains/binutils-2.9.5"
    NO_DEFAULT_PATH REQUIRED)
  get_filename_component(XG1_R4300_BINUTILS "${XG1_R4300_AS}" DIRECTORY)
endif()

include("${PROJECT_SOURCE_DIR}/cmake/ido.cmake")

function(xg1_add_sn64_sources target)
  add_library(${target}_sn64 OBJECT ${ARGN})
  target_link_libraries(${target}_sn64 PRIVATE xg1_sn64_options)
  if(CMAKE_CROSSCOMPILING)
    target_compile_options(${target}_sn64 PRIVATE -mcpu=4000 -fforce-addr)
    set_property(TARGET ${target}_sn64 PROPERTY C_COMPILER_LAUNCHER
      "${PROJECT_SOURCE_DIR}/.sbclaude-venv/bin/python;${PROJECT_SOURCE_DIR}/tools/sn64.py")
    set_property(SOURCE ${ARGN} APPEND PROPERTY OBJECT_DEPENDS
      "${PROJECT_SOURCE_DIR}/tools/sn64.py")
  endif()
  target_sources(${target} PRIVATE $<TARGET_OBJECTS:${target}_sn64>)
  set_property(TARGET ${target} PROPERTY LINKER_LANGUAGE C)
endfunction()
