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

if(CMAKE_CROSSCOMPILING AND NOT XG1_LIBDRAGON_BUILD)
  find_program(XG1_R4300_AS NAMES as
    PATHS "${PROJECT_SOURCE_DIR}/.wiswa-ci/toolchains/binutils-2.9.5"
    NO_DEFAULT_PATH REQUIRED)
  get_filename_component(XG1_R4300_BINUTILS "${XG1_R4300_AS}" DIRECTORY)
endif()

include("${PROJECT_SOURCE_DIR}/cmake/ido.cmake")

function(xg1_add_sn64_sources target)
  cmake_parse_arguments(SN64 "" "FRONTEND_RELEASE;ASSEMBLER_RELEASE" "FUNCTIONS" ${ARGN})
  if(XG1_LIBDRAGON_BUILD)
    target_sources(${target} PRIVATE ${SN64_UNPARSED_ARGUMENTS})
    return()
  endif()
  set(object_target ${target}_sn64)
  set(launcher "${PROJECT_SOURCE_DIR}/.sbclaude-venv/bin/python"
    "${PROJECT_SOURCE_DIR}/.wiswa-ci/sn64.py")
  if(SN64_ASSEMBLER_RELEASE)
    if(NOT SN64_ASSEMBLER_RELEASE MATCHES "^(2\\.56|2\\.72)$")
      message(FATAL_ERROR "Unsupported ASN64 release")
    endif()
    string(REPLACE "." "" assembler_suffix "${SN64_ASSEMBLER_RELEASE}")
    string(APPEND object_target "_asn${assembler_suffix}")
    list(APPEND launcher --assembler-release "${SN64_ASSEMBLER_RELEASE}")
  endif()
  if(SN64_FRONTEND_RELEASE)
    if(NOT SN64_FRONTEND_RELEASE MATCHES "^(0001|0006)$")
      message(FATAL_ERROR "Unsupported SN64 frontend release")
    endif()
    string(APPEND object_target "_${SN64_FRONTEND_RELEASE}")
    list(APPEND launcher --frontend-release "${SN64_FRONTEND_RELEASE}")
  endif()
  if(SN64_FUNCTIONS)
    list(LENGTH SN64_UNPARSED_ARGUMENTS source_count)
    if(NOT source_count EQUAL 1)
      message(FATAL_ERROR "A named SN64 compilation unit requires exactly one source")
    endif()
    get_filename_component(unit_name "${SN64_UNPARSED_ARGUMENTS}" NAME_WE)
    string(APPEND object_target "_${unit_name}")
    list(JOIN SN64_FUNCTIONS "," procedure_names)
    list(APPEND launcher --unit-functions "${procedure_names}")
  endif()
  add_library(${object_target} OBJECT ${SN64_UNPARSED_ARGUMENTS})
  target_link_libraries(${object_target} PRIVATE xg1_sn64_options)
  if(CMAKE_CROSSCOMPILING)
    target_compile_options(${object_target} PRIVATE -mcpu=4000 -fforce-addr)
    set_property(TARGET ${object_target} PROPERTY C_COMPILER_LAUNCHER "${launcher}")
    set_property(SOURCE ${SN64_UNPARSED_ARGUMENTS} APPEND PROPERTY OBJECT_DEPENDS
      "${PROJECT_SOURCE_DIR}/.wiswa-ci/sn64.py"
      "${PROJECT_SOURCE_DIR}/.wiswa-ci/section-alignment.py")
  endif()
  target_sources(${target} PRIVATE $<TARGET_OBJECTS:${object_target}>)
  set_property(TARGET ${target} PROPERTY LINKER_LANGUAGE C)
endfunction()
