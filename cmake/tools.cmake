# Builds the host tools under tools/ with the host compiler, in a separate build under
# ${CMAKE_BINARY_DIR}/tools. The tools are configured and built here, at configure time, because
# the compiler launchers of the game objects are host tools. The xg1_tools target rebuilds them
# before a command runs one of them.
#
# Each XG1_TOOL_* variable is the path of one tool. A command that runs a tool lists the variable
# and xg1_tools in its DEPENDS.

set(XG1_TOOLS_CMAKE_ARGS
    ""
    CACHE STRING "Extra arguments for configuring the host tools, for example \
-DUSE_SYSTEM_SPDLOG=ON.")
set(XG1_TOOLS_VCPKG_ROOT
    ""
    CACHE PATH "vcpkg checkout that provides the host tools' dependencies listed in vcpkg.json at \
the repository root. The VCPKG_ROOT environment variable is used when XG1_TOOLS_VCPKG_ROOT is \
empty.")

set(_xg1_tools_vcpkg_root "${XG1_TOOLS_VCPKG_ROOT}")
if(NOT _xg1_tools_vcpkg_root)
  set(_xg1_tools_vcpkg_root "$ENV{VCPKG_ROOT}")
endif()
set(_xg1_tools_args ${XG1_TOOLS_CMAKE_ARGS})
if(_xg1_tools_vcpkg_root)
  list(APPEND _xg1_tools_args
       "-DCMAKE_TOOLCHAIN_FILE=${_xg1_tools_vcpkg_root}/scripts/buildsystems/vcpkg.cmake"
       "-DVCPKG_MANIFEST_DIR=${PROJECT_SOURCE_DIR}")
  message(STATUS "The host tools use vcpkg from ${_xg1_tools_vcpkg_root}.")
endif()

set(XG1_TOOLS_DIR "${CMAKE_BINARY_DIR}/tools")
set(XG1_TOOL_SECTION_LAYOUT "${XG1_TOOLS_DIR}/section-layout/section-layout")
set(XG1_TOOL_SN64_COMPILE "${XG1_TOOLS_DIR}/sn64-compile/sn64-compile")
set(XG1_TOOL_UNPACK_ROM "${XG1_TOOLS_DIR}/unpack-rom/unpack-rom")
set(XG1_TOOL_BUILD_ROM "${XG1_TOOLS_DIR}/build-rom/build-rom")
set(XG1_TOOL_PACK_ROM "${XG1_TOOLS_DIR}/pack-rom/pack-rom")

# The host build does not receive the cross toolchain file, on the command line or through the
# environment. Its only toolchain file is the host vcpkg one.
execute_process(
  COMMAND "${CMAKE_COMMAND}" -E env --unset=CMAKE_TOOLCHAIN_FILE "${CMAKE_COMMAND}" -S
          "${PROJECT_SOURCE_DIR}/tools" -B "${XG1_TOOLS_DIR}" -G "${CMAKE_GENERATOR}"
          ${_xg1_tools_args}
  RESULT_VARIABLE _xg1_tools_result)
if(NOT _xg1_tools_result EQUAL 0)
  message(FATAL_ERROR "Configuring the host tools in ${XG1_TOOLS_DIR} failed.")
endif()
execute_process(COMMAND "${CMAKE_COMMAND}" --build "${XG1_TOOLS_DIR}"
                RESULT_VARIABLE _xg1_tools_result)
if(NOT _xg1_tools_result EQUAL 0)
  message(FATAL_ERROR "Building the host tools in ${XG1_TOOLS_DIR} failed.")
endif()

add_custom_target(
  xg1_tools
  COMMAND "${CMAKE_COMMAND}" --build "${XG1_TOOLS_DIR}"
  BYPRODUCTS "${XG1_TOOL_SECTION_LAYOUT}" "${XG1_TOOL_SN64_COMPILE}" "${XG1_TOOL_UNPACK_ROM}"
             "${XG1_TOOL_BUILD_ROM}" "${XG1_TOOL_PACK_ROM}"
  COMMENT "Building the host tools"
  VERBATIM)
