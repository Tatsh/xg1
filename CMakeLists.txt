cmake_minimum_required(VERSION 3.25)
project(probe VERSION 0.0.0 LANGUAGES C ASM)

if(XG1_LIBDRAGON_BUILD)
  add_compile_definitions(XG1_LIBDRAGON_BUILD=1)
endif()

if(CMAKE_CROSSCOMPILING AND NOT XG1_LIBDRAGON_BUILD)
  set(CMAKE_AR "${PROJECT_SOURCE_DIR}/.wiswa-ci/toolchains/binutils-2.9.5/ar")
  set(CMAKE_ASM_COMPILE_OBJECT
      "<CMAKE_ASM_COMPILER> <DEFINES> <INCLUDES> <FLAGS> -o <OBJECT> <SOURCE>")
endif()

set(CMAKE_C_STANDARD 90)
set(CMAKE_C_STANDARD_REQUIRED ON)
set(CMAKE_C_EXTENSIONS OFF)

set(XG1_UNPACKED_DIR "${CMAKE_BINARY_DIR}/unpacked")
add_subdirectory(src)
if(XG1_LIBDRAGON_BUILD)
  add_subdirectory(libdragon)
endif()

set(XG1_ROM "" CACHE FILEPATH "Original USA Extreme-G cartridge image")
if(NOT XG1_ROM AND DEFINED ENV{XG1_ROM})
  set(XG1_ROM "$ENV{XG1_ROM}" CACHE FILEPATH "Original USA Extreme-G cartridge image" FORCE)
endif()
if(XG1_ROM)
  find_program(XG1_HOST_CXX NAMES c++ g++ REQUIRED)
  if(DEFINED ENV{N64_INST})
    set(N64_INST "$ENV{N64_INST}" CACHE PATH "Libdragon cross-toolchain root")
  endif()
  if(XG1_LIBDRAGON_BUILD)
    find_program(XG1_N64_LD NAMES mips64-libdragon-elf-ld mips64-elf-ld
      PATHS "${N64_INST}/bin" "${PROJECT_SOURCE_DIR}/.wiswa-ci/toolchains/n64/opt/libdragon/bin"
      REQUIRED)
  endif()
  set(XG1_UNPACK_TOOL "${CMAKE_BINARY_DIR}/xg1-unpack-rom")
  set(XG1_EXTENDED_ROM "${XG1_UNPACKED_DIR}/extreme-g.extended.z64")
  add_custom_command(
    OUTPUT "${XG1_UNPACK_TOOL}"
    COMMAND "${XG1_HOST_CXX}" -std=c++17 -O2 "-I${PROJECT_SOURCE_DIR}/tools"
            "${PROJECT_SOURCE_DIR}/tools/unpack-rom.cpp" -o "${XG1_UNPACK_TOOL}"
    DEPENDS "${PROJECT_SOURCE_DIR}/tools/unpack-rom.cpp" "${PROJECT_SOURCE_DIR}/tools/xg1codec.h"
    COMMENT "Building the native Extreme-G unpacker"
    VERBATIM)
  add_custom_command(
    OUTPUT "${XG1_EXTENDED_ROM}" "${XG1_UNPACKED_DIR}/xg1-us-image.bin"
    COMMAND "${XG1_UNPACK_TOOL}" "${XG1_ROM}" "${XG1_UNPACKED_DIR}"
    DEPENDS "${XG1_ROM}" "${XG1_UNPACK_TOOL}"
    COMMENT "Unpacking the original Extreme-G cartridge"
    VERBATIM)
  add_custom_target(unpack-rom DEPENDS "${XG1_EXTENDED_ROM}")

  if(XG1_LIBDRAGON_BUILD)
    set(XG1_BUILD_ROM_TOOL "${CMAKE_BINARY_DIR}/xg1-build-rom")
    add_custom_command(
      OUTPUT "${XG1_BUILD_ROM_TOOL}"
      COMMAND "${XG1_HOST_CXX}" -std=c++17 -O2 "-I${PROJECT_SOURCE_DIR}/tools"
              "${PROJECT_SOURCE_DIR}/tools/build-rom.cpp" -o "${XG1_BUILD_ROM_TOOL}"
      DEPENDS "${PROJECT_SOURCE_DIR}/tools/build-rom.cpp" "${PROJECT_SOURCE_DIR}/tools/xg1codec.h"
      COMMENT "Building the native cartridge packer"
      VERBATIM)
    # Every routine comes from the C, including the drafts, and the hand-written assembly of this
    # repository; the data reads its bytes from the code image unpacked from the cartridge. The
    # draft of the original bootstrap decompressor is replaced by libdragon/bootdirect.c.
    get_property(libraries GLOBAL PROPERTY XG1_LIBRARIES)
    list(APPEND libraries xg1_n64_libdragon xg1_data_us)
    set(objects)
    foreach(library IN LISTS libraries)
      list(APPEND objects "$<FILTER:$<TARGET_OBJECTS:${library}>,EXCLUDE,/bootunpack\\.c\\.obj$>")
    endforeach()
    set(XG1_LINK_SCRIPT "${PROJECT_SOURCE_DIR}/libdragon/xg1-us.ld")
    set(XG1_LINK_SYMBOLS "${PROJECT_SOURCE_DIR}/libdragon/data/us/symbols.ld")
    set(XG1_PROGRAM "${CMAKE_BINARY_DIR}/xg1-us.elf")
    set(XG1_TEST_ROM "${CMAKE_BINARY_DIR}/xg1-us.z64")
    add_custom_command(
      OUTPUT "${XG1_PROGRAM}"
      COMMAND "${XG1_N64_LD}" -T "${XG1_LINK_SCRIPT}" -T "${XG1_LINK_SYMBOLS}"
              --orphan-handling=error -Map "${CMAKE_BINARY_DIR}/xg1-us.map" -o "${XG1_PROGRAM}"
              ${objects}
      DEPENDS ${libraries} "${XG1_LINK_SCRIPT}" "${XG1_LINK_SYMBOLS}"
      COMMENT "Linking the program with libdragon's MIPS linker"
      COMMAND_EXPAND_LISTS
      VERBATIM)
    add_custom_command(
      OUTPUT "${XG1_TEST_ROM}"
      COMMAND "${XG1_BUILD_ROM_TOOL}" "${XG1_ROM}" "${XG1_PROGRAM}" "${XG1_TEST_ROM}"
      DEPENDS "${XG1_BUILD_ROM_TOOL}" "${XG1_PROGRAM}" "${XG1_ROM}"
      COMMENT "Building the Extreme-G cartridge"
      VERBATIM)
    add_custom_target(rom ALL DEPENDS "${XG1_TEST_ROM}")
  elseif(CMAKE_CROSSCOMPILING)
    # Each routine's object is placed at its retail address, and both code regions are compressed
    # again into their retail positions. The report lists every routine that differs.
    set(XG1_ASSEMBLE_ROM_TOOL "${CMAKE_BINARY_DIR}/xg1-assemble-rom")
    add_custom_command(
      OUTPUT "${XG1_ASSEMBLE_ROM_TOOL}"
      COMMAND "${XG1_HOST_CXX}" -std=c++17 -O2 "-I${PROJECT_SOURCE_DIR}/tools"
              "${PROJECT_SOURCE_DIR}/tools/assemble-rom.cpp" -o "${XG1_ASSEMBLE_ROM_TOOL}"
      DEPENDS "${PROJECT_SOURCE_DIR}/tools/assemble-rom.cpp"
              "${PROJECT_SOURCE_DIR}/tools/xg1codec.h"
      COMMENT "Building the native ROM assembler"
      VERBATIM)
    get_property(libraries GLOBAL PROPERTY XG1_LIBRARIES)
    file(GLOB manifests CONFIGURE_DEPENDS "${PROJECT_SOURCE_DIR}/tools/matching/*")
    set(XG1_MATCHING_ROM "${CMAKE_BINARY_DIR}/xg1-us.z64")
    add_custom_command(
      OUTPUT "${XG1_MATCHING_ROM}" "${CMAKE_BINARY_DIR}/xg1-us-report.txt"
      COMMAND "${XG1_ASSEMBLE_ROM_TOOL}" "${XG1_ROM}" "${CMAKE_BINARY_DIR}"
              "${PROJECT_SOURCE_DIR}/tools/matching" "${XG1_MATCHING_ROM}"
              "${CMAKE_BINARY_DIR}/xg1-us-report.txt"
      DEPENDS "${XG1_ASSEMBLE_ROM_TOOL}" "${XG1_ROM}" ${libraries} ${manifests}
      COMMENT "Assembling the Extreme-G cartridge at retail addresses"
      VERBATIM)
    add_custom_target(rom DEPENDS "${XG1_MATCHING_ROM}")
  endif()
endif()
