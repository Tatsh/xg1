# Support of the libdragon build that is not part of the reconstruction: the boot routine that loads
# the uncompressed program, the helpers GCC calls, and the data of the game read from the cartridge.
add_library(xg1_n64_libdragon STATIC bootdirect.c gccruntime.c)
target_link_libraries(xg1_n64_libdragon PRIVATE xg1_options)
add_subdirectory(data/us)
