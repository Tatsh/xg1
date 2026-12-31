if(CMAKE_CROSSCOMPILING AND NOT XG1_LIBDRAGON_BUILD)
  find_program(XG1_IDO_CC NAMES cc PATHS "${PROJECT_SOURCE_DIR}/.wiswa-ci/toolchains/ido-5.3"
    NO_DEFAULT_PATH REQUIRED)
  file(MAKE_DIRECTORY "${PROJECT_SOURCE_DIR}/.wiswa-ci/tmp")
  set_property(GLOBAL PROPERTY XG1_IDO_OBJECT_MAP "{}")
endif()

function(xg1_add_ido_sources target)
  if(NOT CMAKE_CROSSCOMPILING OR XG1_LIBDRAGON_BUILD)
    target_sources(${target} PRIVATE ${ARGN})
    return()
  endif()
  set(source_root "${PROJECT_SOURCE_DIR}/src")
  set(ido_include "${PROJECT_SOURCE_DIR}/.wiswa-ci/toolchains/ido-5.3/include")
  file(MAKE_DIRECTORY "${CMAKE_CURRENT_BINARY_DIR}/ido")
  get_property(ido_object_map GLOBAL PROPERTY XG1_IDO_OBJECT_MAP)
  foreach(source IN LISTS ARGN)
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
    # Linker section selectors depend on the original object basenames.
    file(RELATIVE_PATH relative "${source_root}" "${CMAKE_CURRENT_SOURCE_DIR}/${source}")
    string(REPLACE "/" "_" stem "${relative}")
    set(object "${CMAKE_CURRENT_BINARY_DIR}/ido/${stem}.o")
    set(local_header)
    string(REGEX REPLACE "\\.c$" ".h" header "${CMAKE_CURRENT_SOURCE_DIR}/${source}")
    if(EXISTS "${header}")
      set(local_header "${header}")
    endif()
    add_custom_command(
      OUTPUT "${object}"
      COMMAND "${CMAKE_COMMAND}" -E env "TMPDIR=${PROJECT_SOURCE_DIR}/.wiswa-ci/tmp"
        "${XG1_IDO_CC}" -non_shared -G0 "${architecture}" "${optimization}" ${options}
        "-I${source_root}/n64/libultra/include"
        "-I${source_root}/common/libultra/include"
        "-I${source_root}" "-I${ido_include}" -c
        "${CMAKE_CURRENT_SOURCE_DIR}/${source}" -o "${object}"
      COMMAND "${PROJECT_SOURCE_DIR}/.sbclaude-venv/bin/python"
        "${PROJECT_SOURCE_DIR}/.wiswa-ci/section-alignment.py" "${object}" .rodata=8 .data=8
      DEPENDS "${CMAKE_CURRENT_SOURCE_DIR}/${source}" ${local_header}
        "${PROJECT_SOURCE_DIR}/.wiswa-ci/section-alignment.py"
        "${source_root}/n64/libultra/include/abi.h"
        "${source_root}/n64/libultra/include/audio.h"
        "${source_root}/n64/libultra/include/fxparamhdl.h"
        "${source_root}/n64/libultra/include/cseqnext.h"
        "${source_root}/n64/libultra/include/wavetable.h"
        "${source_root}/common/libultra/include/format.h"
        "${source_root}/n64/libultra/include/gbi.h"
        "${source_root}/n64/libultra/include/gu.h"
        "${source_root}/common/libultra/include/gu.h"
        "${source_root}/n64/libultra/include/io.h"
        "${source_root}/n64/libultra/include/initialize.h"
        "${source_root}/n64/libultra/include/pfsallocatefile.h"
        "${source_root}/n64/libultra/include/pfschecker.h"
        "${source_root}/n64/libultra/include/pfsdeclarepage.h"
        "${source_root}/n64/libultra/include/pfsdeletefile.h"
        "${source_root}/n64/libultra/include/pfsfilestate.h"
        "${source_root}/n64/libultra/include/pfsidentify.h"
        "${source_root}/n64/libultra/include/pfsrepairpackid.h"
        "${source_root}/n64/libultra/include/pfsreadwritefile.h"
        "${source_root}/n64/libultra/include/devmgr.h"
        "${source_root}/n64/libultra/include/leointerrupt.h"
        "${source_root}/n64/libultra/include/epirawdma.h"
        "${source_root}/common/libultra/include/ll.h"
        "${source_root}/common/libultra/include/memory.h"
        "${source_root}/n64/libultra/include/os.h"
        "${source_root}/common/libultra/include/ultratypes.h"
        "${source_root}/n64/libultra/include/vi.h"
        "${source_root}/n64/libultra/include/viregs.h"
        "${source_root}/n64/libultra/include/xstdio.h"
        "${ido_include}/stdarg.h" "${ido_include}/stddef.h" "${ido_include}/sgidefs.h"
      VERBATIM)
    set_source_files_properties("${object}" PROPERTIES GENERATED TRUE EXTERNAL_OBJECT TRUE)
    target_sources(${target} PRIVATE "${object}")
    string(JSON ido_object_map SET "${ido_object_map}" "${CMAKE_CURRENT_SOURCE_DIR}/${source}"
      "\"${object}\"")
  endforeach()
  set_property(GLOBAL PROPERTY XG1_IDO_OBJECT_MAP "${ido_object_map}")
  set_property(TARGET ${target} PROPERTY LINKER_LANGUAGE C)
endfunction()
