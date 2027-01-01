add_library(xg1_options INTERFACE)
target_include_directories(xg1_options INTERFACE
  "${PROJECT_SOURCE_DIR}/src"
  "${PROJECT_SOURCE_DIR}/src/n64/libultra/include"
  "${PROJECT_SOURCE_DIR}/src/common/libultra/include"
  "${PROJECT_SOURCE_DIR}/src/n64"
  "${PROJECT_SOURCE_DIR}/src/common")

add_library(xg1_sn64_options INTERFACE)
target_include_directories(xg1_sn64_options INTERFACE
  "${PROJECT_SOURCE_DIR}/src"
  "${PROJECT_SOURCE_DIR}/src/n64"
  "${PROJECT_SOURCE_DIR}/src/common"
  "${PROJECT_SOURCE_DIR}/src/n64/libultra/include"
  "${PROJECT_SOURCE_DIR}/src/common/libultra/include")

include("${PROJECT_SOURCE_DIR}/cmake/ido.cmake")

# Each replaces the compile options of the sources in the calling directory.
function(xg1_files_compile_options_fast_math)
  set_source_files_properties(${ARGN} PROPERTIES COMPILE_OPTIONS "-ffast-math")
endfunction()

function(xg1_files_compile_options_force_addr)
  set_source_files_properties(${ARGN} PROPERTIES COMPILE_OPTIONS "-fforce-addr")
endfunction()

function(xg1_files_compile_options_no_force_addr)
  set_source_files_properties(${ARGN} PROPERTIES COMPILE_OPTIONS "-fno-force-addr")
endfunction()

function(xg1_add_sn64_sources target)
  cmake_parse_arguments(SN64 "" "FRONTEND_RELEASE;ASSEMBLER_RELEASE" "FUNCTIONS" ${ARGN})
  if(XG1_LIBDRAGON_BUILD)
    target_sources(${target} PRIVATE ${SN64_UNPARSED_ARGUMENTS})
    return()
  endif()
  set(object_target ${target}_sn64)
  set(launcher "${XG1_TOOL_SN64_COMPILE}" --root "${PROJECT_SOURCE_DIR}" --toolchains
               "${XG1_TOOLCHAINS}" --temporary "${CMAKE_BINARY_DIR}/tmp")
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
    list(APPEND launcher --)
    set_property(TARGET ${object_target} PROPERTY C_COMPILER_LAUNCHER "${launcher}")
    set_property(SOURCE ${SN64_UNPARSED_ARGUMENTS} APPEND PROPERTY OBJECT_DEPENDS
      "${XG1_TOOL_SN64_COMPILE}")
  endif()
  target_sources(${target} PRIVATE $<TARGET_OBJECTS:${object_target}>)
  set_property(TARGET ${target} PROPERTY LINKER_LANGUAGE C)
endfunction()
