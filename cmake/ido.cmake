find_program(XG1_IDO_CC NAMES cc PATHS "${PROJECT_SOURCE_DIR}/.wiswa-ci/toolchains/ido-5.3"
             NO_DEFAULT_PATH REQUIRED)
file(MAKE_DIRECTORY "${CMAKE_CURRENT_BINARY_DIR}/ido")
file(MAKE_DIRECTORY "${PROJECT_SOURCE_DIR}/.wiswa-ci/tmp")
set(ido_include "${PROJECT_SOURCE_DIR}/.wiswa-ci/toolchains/ido-5.3/include")
set(ido_object_map "{}")
set(ido_objects)
foreach(source IN LISTS ido_sources)
  get_source_file_property(architecture "${source}" XG1_IDO_ARCHITECTURE)
  if(NOT architecture)
    set(architecture -mips2)
  endif()
  get_source_file_property(optimization "${source}" XG1_IDO_OPTIMIZATION)
  if(NOT optimization)
    set(optimization -O1)
  endif()
  get_source_file_property(options "${source}" XG1_IDO_OPTIONS)
  if(NOT options)
    set(options)
  endif()
  string(REPLACE "/" "_" stem "${source}")
  set(object "${CMAKE_CURRENT_BINARY_DIR}/ido/${stem}.o")
  add_custom_command(
    OUTPUT "${object}"
    COMMAND "${CMAKE_COMMAND}" -E env "TMPDIR=${PROJECT_SOURCE_DIR}/.wiswa-ci/tmp"
            "${XG1_IDO_CC}" -non_shared -G0 "${architecture}" "${optimization}" ${options}
            "-I${CMAKE_CURRENT_SOURCE_DIR}/n64/libultra/include"
            "-I${CMAKE_CURRENT_SOURCE_DIR}/common/libultra/include"
            "-I${CMAKE_CURRENT_SOURCE_DIR}" "-I${ido_include}" -c
            "${CMAKE_CURRENT_SOURCE_DIR}/${source}" -o "${object}"
    DEPENDS "${CMAKE_CURRENT_SOURCE_DIR}/${source}"
            "${CMAKE_CURRENT_SOURCE_DIR}/n64/libultra/include/abi.h"
            "${CMAKE_CURRENT_SOURCE_DIR}/n64/libultra/include/audio.h"
            "${CMAKE_CURRENT_SOURCE_DIR}/common/libultra/include/format.h"
            "${CMAKE_CURRENT_SOURCE_DIR}/n64/libultra/include/gbi.h"
            "${CMAKE_CURRENT_SOURCE_DIR}/n64/libultra/include/gu.h"
            "${CMAKE_CURRENT_SOURCE_DIR}/common/libultra/include/gu.h"
            "${CMAKE_CURRENT_SOURCE_DIR}/n64/libultra/include/io.h"
            "${CMAKE_CURRENT_SOURCE_DIR}/common/libultra/include/ll.h"
            "${CMAKE_CURRENT_SOURCE_DIR}/common/libultra/include/memory.h"
            "${CMAKE_CURRENT_SOURCE_DIR}/n64/libultra/include/os.h"
            "${CMAKE_CURRENT_SOURCE_DIR}/common/libultra/include/ultratypes.h"
            "${CMAKE_CURRENT_SOURCE_DIR}/n64/libultra/include/vi.h"
            "${ido_include}/stdarg.h" "${ido_include}/stddef.h" "${ido_include}/sgidefs.h"
    VERBATIM)
  list(APPEND ido_objects "${object}")
  string(JSON ido_object_map SET "${ido_object_map}" "${CMAKE_CURRENT_SOURCE_DIR}/${source}"
         "\"${object}\"")
endforeach()
add_custom_target(xg1-ido DEPENDS ${ido_objects})
add_dependencies(xg1 xg1-ido)
file(GENERATE OUTPUT "${CMAKE_BINARY_DIR}/ido-objects.json" CONTENT "${ido_object_map}\n")
