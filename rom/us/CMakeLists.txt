# The USA cartridge built as the original was. Every object is linked at its retail address with
# xg1-us.ld, the data without a C definition comes from the code image unpacked from the original
# cartridge, and pack-rom compresses the two code regions into their original slots. Without the
# original cartridge, the image data, the header, the IPL3, and the assets are zero.
# The image data uses .incbin. The binutils 2.9.5 assembler of the game sources lacks the directive.
# The link uses the GNU binutils 2.45 of libdragon's toolchain, or builds that release when the
# toolchain is absent.
find_program(XG1_MIPS_LD NAMES mips64-elf-ld PATHS "$ENV{N64_INST}/bin")
find_program(XG1_MIPS_AS NAMES mips64-elf-as PATHS "$ENV{N64_INST}/bin")
set(binutils_depends)
if(NOT XG1_MIPS_LD OR NOT XG1_MIPS_AS)
  include(ExternalProject)
  ExternalProject_Add(
    xg1_binutils
    URL "https://ftp.gnu.org/gnu/binutils/binutils-2.45.tar.xz"
    URL_HASH SHA256=c50c0e7f9cb188980e2cc97e4537626b1672441815587f1eab69d2a1bfbef5d2
    DOWNLOAD_EXTRACT_TIMESTAMP TRUE
    CONFIGURE_COMMAND
      <SOURCE_DIR>/configure --prefix=<INSTALL_DIR> --target=mips-elf --disable-nls
      --disable-werror --disable-gdb --disable-gdbserver --disable-sim --disable-gprof
      --disable-gprofng --disable-gold --without-debuginfod MAKEINFO=true
    BUILD_COMMAND make all-gas all-ld
    INSTALL_COMMAND make install-gas install-ld
    BUILD_BYPRODUCTS <INSTALL_DIR>/bin/mips-elf-as <INSTALL_DIR>/bin/mips-elf-ld)
  ExternalProject_Get_Property(xg1_binutils INSTALL_DIR)
  set(XG1_MIPS_AS "${INSTALL_DIR}/bin/mips-elf-as")
  set(XG1_MIPS_LD "${INSTALL_DIR}/bin/mips-elf-ld")
  set(binutils_depends xg1_binutils)
endif()

set(image "${CMAKE_CURRENT_BINARY_DIR}/image.o")
set(image_source "${CMAKE_CURRENT_SOURCE_DIR}/image.s")
if(XG1_ROM)
  set(image_depends unpack-rom)
  set(cartridge "${CMAKE_BINARY_DIR}/xg1-us.z64")
  set(original --original "${XG1_ROM}")
else()
  file(READ "${image_source}" image_text)
  string(REGEX REPLACE "\\.incbin \"xg1-us-image\\.bin\", 0x[0-9a-f]+, " ".space " image_text
                       "${image_text}")
  set(image_source "${CMAKE_CURRENT_BINARY_DIR}/image-zeroed.s")
  file(WRITE "${image_source}" "${image_text}")
  set_property(DIRECTORY APPEND PROPERTY CMAKE_CONFIGURE_DEPENDS
                                         "${CMAKE_CURRENT_SOURCE_DIR}/image.s")
  set(image_depends)
  set(cartridge "${CMAKE_BINARY_DIR}/xg1-us-zeroed.z64")
  set(original)
endif()
add_custom_command(
  OUTPUT "${image}"
  COMMAND "${XG1_MIPS_AS}" -EB -32 "-I${XG1_UNPACKED_DIR}" -o "${image}" "${image_source}"
  DEPENDS "${image_source}" ${image_depends} ${binutils_depends}
  COMMENT "Assembling the code image data"
  VERBATIM)

get_property(libraries GLOBAL PROPERTY XG1_LIBRARIES)
set(archives)
foreach(library IN LISTS libraries)
  list(APPEND archives "$<TARGET_FILE:${library}>")
endforeach()
set(script "${CMAKE_CURRENT_SOURCE_DIR}/xg1-us.ld")
set(symbols "${CMAKE_CURRENT_SOURCE_DIR}/symbols.ld")
set(program "${CMAKE_BINARY_DIR}/xg1-us.elf")
add_custom_command(
  OUTPUT "${program}"
  # The hand-written assembly is MIPS III and the compiled units are MIPS II, as in the original.
  COMMAND "${XG1_MIPS_LD}" -T "${script}" -T "${symbols}" --orphan-handling=error
          --no-warn-mismatch
          -Map "${CMAKE_BINARY_DIR}/xg1-us.map" -o "${program}"
          --whole-archive ${archives} --no-whole-archive "${image}"
  DEPENDS ${libraries} "${image}" "${script}" "${symbols}" ${binutils_depends}
  COMMENT "Linking the program at its retail addresses"
  COMMAND_EXPAND_LISTS
  VERBATIM)
add_custom_command(
  OUTPUT "${cartridge}"
  COMMAND "${XG1_TOOL_PACK_ROM}" ${original} "${program}" "${cartridge}"
  DEPENDS "${XG1_TOOL_PACK_ROM}" xg1_tools "${program}" ${XG1_ROM}
  COMMENT "Packing the Extreme-G cartridge"
  VERBATIM)
add_custom_target(rom ALL DEPENDS "${cartridge}")
