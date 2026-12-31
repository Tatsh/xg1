add_library(
  xg1_n64_resource STATIC localization.c lzhuf.c lzss.c resourceinit.c resource.c resourcecompact.c
  resourcehandleallocate.c resourcehandleload.c resourcestream.c romdma.c lzhufresourcebuffer.c
  resourcepermanentalloc.c resourcepermanentload.c)
target_link_libraries(xg1_n64_resource PRIVATE xg1_options)
set_property(GLOBAL APPEND PROPERTY XG1_LIBRARIES xg1_n64_resource)
if(CMAKE_CROSSCOMPILING AND NOT XG1_LIBDRAGON_BUILD)
  set_source_files_properties(lzhufdecode.c PROPERTIES COMPILE_OPTIONS "-fno-force-addr")
  set_source_files_properties(lzhufinit.c PROPERTIES COMPILE_OPTIONS "-fno-force-addr")
  set_source_files_properties(lzhufresourceload.c PROPERTIES COMPILE_OPTIONS "-fno-force-addr")
  set_source_files_properties(lzssdecode.c PROPERTIES COMPILE_OPTIONS "-fno-force-addr")
  set_source_files_properties(lzssresourceload.c PROPERTIES COMPILE_OPTIONS "-fno-force-addr")
  set_source_files_properties(lzssstreambyte.c PROPERTIES COMPILE_OPTIONS "-fno-force-addr")
  set_source_files_properties(romblockheap.c PROPERTIES COMPILE_OPTIONS "-fno-force-addr")
  set_source_files_properties(
    romdmabuffered.c PROPERTIES COMPILE_OPTIONS "-fno-force-addr;-fno-expensive-optimizations")
endif()
if(CMAKE_CROSSCOMPILING AND NOT XG1_LIBDRAGON_BUILD)
  set_source_files_properties(
    resourcehandleallocate.c resourceinit.c resourcestream.c PROPERTIES COMPILE_OPTIONS
    "-fforce-addr")
endif()
xg1_add_sn64_sources(
  xg1_n64_resource assetpointerrelocate.c relocatedlzssasset.c uncompressedasset.c romblockheap.c
  lzhufinit.c lzhufresourceload.c lzssdecode.c lzssresourceload.c lzssstreambyte.c romdmabuffered.c
  romdmaunaligned.c levelrelocate.c lzhufdecode.c lzhufbyte.c levelresources.c)
