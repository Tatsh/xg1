# The USA cartridge built as the original was. Every object is linked at its retail address with
# xg1-us.ld, the data without a C definition comes from the code image unpacked from the original
# cartridge, and pack-rom compresses the two code regions into their original slots. Without the
# original cartridge, the image data, the header, the IPL3, and the assets are zero.
find_program(XG1_MIPS_LD NAMES mips-ld mips64-elf-ld
  PATHS "${PROJECT_SOURCE_DIR}/.wiswa-ci/toolchains/bin" "$ENV{N64_INST}/bin" NO_DEFAULT_PATH
  REQUIRED)
# The image data uses .incbin, which the binutils 2.9.5 assembler of the game sources lacks.
find_program(XG1_MIPS_AS NAMES mips64-elf-as
  PATHS "${PROJECT_SOURCE_DIR}/.wiswa-ci/toolchains/bin" "$ENV{N64_INST}/bin" NO_DEFAULT_PATH
  REQUIRED)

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
  DEPENDS "${image_source}" ${image_depends}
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
  DEPENDS ${libraries} "${image}" "${script}" "${symbols}"
  COMMENT "Linking the program at its retail addresses"
  COMMAND_EXPAND_LISTS
  VERBATIM)
add_custom_command(
  OUTPUT "${cartridge}"
  COMMAND "${XG1_TOOL_PACK_ROM}" ${original} "${program}" "${cartridge}"
  DEPENDS "${XG1_TOOL_PACK_ROM}" xg1_tools "${program}" ${XG1_ROM}
  COMMENT "Packing the Extreme-G cartridge"
  VERBATIM)
add_custom_target(rom DEPENDS "${cartridge}")
