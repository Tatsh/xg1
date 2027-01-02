cmake_minimum_required(VERSION 3.25)
option(XG1_HOST_BUILD "Compile the sources with the host compiler instead of the cartridge" OFF)
option(BUILD_DOCS "Build the documentation with Doxygen" OFF)
option(BUILD_DOCS_ONLY "Build only the documentation, without a compiler" OFF)
if(BUILD_DOCS_ONLY)
  project(xg1 VERSION 0.0.0 LANGUAGES NONE)
else()
  if(NOT CMAKE_TOOLCHAIN_FILE AND NOT XG1_HOST_BUILD)
    set(CMAKE_TOOLCHAIN_FILE "${CMAKE_CURRENT_SOURCE_DIR}/cmake/n64-gcc-toolchain.cmake")
  endif()
  project(xg1 VERSION 0.0.0 LANGUAGES C ASM)
endif()

if(BUILD_DOCS OR BUILD_DOCS_ONLY)
  set(DOXYGEN_GENERATE_HTML YES)
  set(DOXYGEN_GENERATE_TREEVIEW NO)
  set(DOXYGEN_PAGE_OUTLINE_PANEL NO)
  set(DOXYGEN_HTML_OUTPUT html)
  set(DOXYGEN_JAVADOC_AUTOBRIEF YES)
  set(DOXYGEN_MARKDOWN_ID_STYLE GITHUB)
  set(DOXYGEN_USE_MDFILE_AS_MAINPAGE "${CMAKE_SOURCE_DIR}/README.md")
  set(DOXYGEN_EXTRACT_ALL YES)
  set(DOXYGEN_EXTRACT_STATIC YES)
  set(DOXYGEN_EXCLUDE_SYMBOLS "_*")
  set(DOXYGEN_SORT_MEMBER_DOCS NO)
  set(DOXYGEN_VERBATIM_VARS DOXYGEN_ALIASES)
  # Every reconstructed routine records the address it was recovered from with @ghidraAddress, and
  # a routine whose body is only a placeholder is tagged @stub.
  set(DOXYGEN_ALIASES [[ghidraAddress="\par Ghidra address:^^"]]
                      [[stub="\par Stub:^^The body is a placeholder, not reconstructed yet."]])
  set(DOXYGEN_EXCLUDE_PATTERNS "*/node_modules/*" "*/build/*")
  # Only headers are documented. The Markdown files under docs and src become pages of the site.
  set(DOXYGEN_FILE_PATTERNS "*.h" "*.md")
  set(DOXYGEN_STRIP_FROM_PATH "${CMAKE_SOURCE_DIR}")
  find_package(Doxygen REQUIRED)
  doxygen_add_docs(docs
                   README.md
                   docs
                   src
                   tools/README.md
                   tools/common
                   tools/section-layout/sectionlayout.h
                   tools/sn64-compile/functionsizes.h
                   ALL)
endif()
if(BUILD_DOCS_ONLY)
  return()
endif()

if(XG1_LIBDRAGON_BUILD)
  add_compile_definitions(XG1_LIBDRAGON_BUILD=1)
endif()

if(CMAKE_CROSSCOMPILING)
  include(cmake/tools.cmake)
endif()

if(CMAKE_CROSSCOMPILING AND NOT XG1_LIBDRAGON_BUILD)
  set(CMAKE_AR "${XG1_TOOLCHAINS}/binutils-2.9.5/ar")
  # The original link packed routines without the code padding of these assemblers. CMake has no
  # compiler launcher for assembly, so the assembly rule runs the assembler through section-layout.
  set(CMAKE_ASM_COMPILE_OBJECT
      "${XG1_TOOL_SECTION_LAYOUT} --trim -- <CMAKE_ASM_COMPILER> <DEFINES> <INCLUDES> <FLAGS> -o <OBJECT> <SOURCE>")
  set(CMAKE_C_COMPILER_LAUNCHER "${XG1_TOOL_SECTION_LAYOUT};--trim;--")
  # GCC 2.7.2 lacks -MT and -MF. Its preprocessor writes the dependencies of -MD to the file that
  # follows the option.
  set(CMAKE_DEPFILE_FLAGS_C "-Wp,-MD,<DEP_FILE>")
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
  if(DEFINED ENV{N64_INST})
    set(N64_INST "$ENV{N64_INST}" CACHE PATH "Libdragon cross-toolchain root")
  endif()
  if(XG1_LIBDRAGON_BUILD)
    find_program(XG1_N64_LD NAMES mips64-libdragon-elf-ld mips64-elf-ld
      PATHS "${N64_INST}/bin" REQUIRED)
  endif()
  set(XG1_EXTENDED_ROM "${XG1_UNPACKED_DIR}/extreme-g.extended.z64")
  add_custom_command(
    OUTPUT "${XG1_EXTENDED_ROM}" "${XG1_UNPACKED_DIR}/xg1-us-image.bin"
    COMMAND "${XG1_TOOL_UNPACK_ROM}" "${XG1_ROM}" "${XG1_UNPACKED_DIR}"
    DEPENDS "${XG1_ROM}" "${XG1_TOOL_UNPACK_ROM}" xg1_tools
    COMMENT "Unpacking the original Extreme-G cartridge"
    VERBATIM)
  add_custom_target(unpack-rom DEPENDS "${XG1_EXTENDED_ROM}")

  if(XG1_LIBDRAGON_BUILD)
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
      COMMAND "${XG1_TOOL_BUILD_ROM}" "${XG1_ROM}" "${XG1_PROGRAM}" "${XG1_TEST_ROM}"
      DEPENDS "${XG1_TOOL_BUILD_ROM}" xg1_tools "${XG1_PROGRAM}" "${XG1_ROM}"
      COMMENT "Building the Extreme-G cartridge"
      VERBATIM)
    add_custom_target(rom ALL DEPENDS "${XG1_TEST_ROM}")
  elseif(CMAKE_CROSSCOMPILING)
    add_subdirectory(rom/us)
  endif()
elseif(CMAKE_CROSSCOMPILING AND NOT XG1_LIBDRAGON_BUILD)
  add_subdirectory(rom/us)
endif()
