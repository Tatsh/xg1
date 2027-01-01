add_library(
  xg1_n64_resource STATIC localization.c lzhuf.c lzss.c resourceinit.c resource.c resourcecompact.c
  resourcehandleallocate.c resourcehandleload.c resourcestream.c romdma.c lzhufresourcebuffer.c
  resourcepermanentalloc.c resourcepermanentload.c)
target_link_libraries(xg1_n64_resource PRIVATE xg1_options)
set_property(GLOBAL APPEND PROPERTY XG1_LIBRARIES xg1_n64_resource)
if(CMAKE_CROSSCOMPILING AND NOT XG1_LIBDRAGON_BUILD)
  xg1_files_compile_options_no_force_addr(
    lzhufdecode.c lzhufinit.c lzhufresourceload.c lzssdecode.c lzssresourceload.c lzssstreambyte.c
    romblockheap.c)
  set_source_files_properties(
    romdmabuffered.c
    PROPERTIES COMPILE_OPTIONS "-fno-force-addr;-fno-expensive-optimizations")
  xg1_files_compile_options_force_addr(resourcehandleallocate.c resourceinit.c resourcestream.c)
endif()
xg1_add_sn64_sources(
  xg1_n64_resource assetpointerrelocate.c relocatedlzssasset.c uncompressedasset.c romblockheap.c
  lzhufinit.c lzhufresourceload.c lzssdecode.c lzssresourceload.c lzssstreambyte.c romdmabuffered.c
  romdmaunaligned.c levelrelocate.c lzhufdecode.c lzhufbyte.c levelresources.c)
