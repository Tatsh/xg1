# The host tools that the cartridge build runs. The main build configures and builds this project
# with the host compiler before it compiles any game object. The tools are never installed.
#
# Each dependency has a USE_SYSTEM_<NAME> option. With it on, the dependency must come from the
# system, and nothing is downloaded. With it off, the dependency comes from vcpkg when the vcpkg
# toolchain is in use, otherwise from the system when installed, and otherwise from the pinned
# release below. zlib comes only from vcpkg or the system. The vcpkg manifest is vcpkg.json at the
# repository root, selected through VCPKG_MANIFEST_DIR.
cmake_minimum_required(VERSION 3.28)
project(xg1_tools CXX)
# The sources import no C++ modules, and the scan of CMake 3.28 for them is skipped.
set(CMAKE_CXX_SCAN_FOR_MODULES OFF)

set(CMAKE_CXX_STANDARD 23)
set(CMAKE_CXX_STANDARD_REQUIRED ON)
set(CMAKE_CXX_EXTENSIONS OFF)
set(CMAKE_POLICY_DEFAULT_CMP0077 NEW)
if(NOT CMAKE_BUILD_TYPE)
  set(CMAKE_BUILD_TYPE Release)
endif()

include(FetchContent)

# xg1_tools_dependency(<name> PACKAGE <package> URL <url> HASH <hash> [OPTIONS <var>=<value>...])
#
# Makes <package> available from the system with USE_SYSTEM_<name>, and otherwise from vcpkg, the
# system, or the pinned release at <url>. OPTIONS set cache variables of the release before it is
# configured.
function(xg1_tools_dependency name)
  cmake_parse_arguments(PARSE_ARGV 1 _dependency "" "PACKAGE;URL;HASH" "OPTIONS")
  option(USE_SYSTEM_${name} "Take ${_dependency_PACKAGE} from the system, without downloading it."
         OFF)
  if(USE_SYSTEM_${name})
    find_package(${_dependency_PACKAGE} CONFIG REQUIRED)
    message(STATUS "${_dependency_PACKAGE} comes from the system (${${_dependency_PACKAGE}_DIR}).")
    return()
  endif()
  foreach(_option IN LISTS _dependency_OPTIONS)
    string(REGEX MATCH "^([^=]+)=(.*)$" _ "${_option}")
    set(${CMAKE_MATCH_1} "${CMAKE_MATCH_2}" CACHE INTERNAL "")
  endforeach()
  FetchContent_Declare(
    ${_dependency_PACKAGE}
    URL "${_dependency_URL}"
    URL_HASH "SHA256=${_dependency_HASH}"
    SYSTEM EXCLUDE_FROM_ALL
    FIND_PACKAGE_ARGS CONFIG)
  FetchContent_MakeAvailable(${_dependency_PACKAGE})
  if(${_dependency_PACKAGE}_FOUND)
    message(STATUS "${_dependency_PACKAGE} comes from ${${_dependency_PACKAGE}_DIR}.")
  else()
    message(STATUS "${_dependency_PACKAGE} comes from the pinned release ${_dependency_URL}.")
  endif()
endfunction()

xg1_tools_dependency(
  FMT
  PACKAGE fmt
  URL https://github.com/fmtlib/fmt/releases/download/11.1.4/fmt-11.1.4.zip
  HASH 49b039601196e1a765e81c5c9a05a61ed3d33f23b3961323d7322e4fe213d3e6
  OPTIONS FMT_INSTALL=OFF)
xg1_tools_dependency(
  SPDLOG
  PACKAGE spdlog
  URL https://github.com/gabime/spdlog/archive/refs/tags/v1.15.3.tar.gz
  HASH 15a04e69c222eb6c01094b5c7ff8a249b36bb22788d72519646fb85feb267e67
  OPTIONS SPDLOG_INSTALL=OFF SPDLOG_FMT_EXTERNAL=ON)
xg1_tools_dependency(
  ARGPARSE
  PACKAGE argparse
  URL https://github.com/p-ranav/argparse/archive/refs/tags/v3.2.tar.gz
  HASH 9dcb3d8ce0a41b2a48ac8baa54b51a9f1b6a2c52dd374e28cc713bab0568ec98
  OPTIONS ARGPARSE_INSTALL=OFF)
xg1_tools_dependency(
  NLOHMANN_JSON
  PACKAGE nlohmann_json
  URL https://github.com/nlohmann/json/releases/download/v3.12.0/json.tar.xz
  HASH 42f6e95cad6ec532fd372391373363b62a14af6d771056dbfc86160e6dfff7aa
  OPTIONS JSON_Install=OFF JSON_BuildTests=OFF)
find_package(ZLIB REQUIRED)

add_subdirectory(common)
add_subdirectory(section-layout)
add_subdirectory(sn64-compile)
add_subdirectory(unpack-rom)
add_subdirectory(build-rom)
add_subdirectory(pack-rom)
