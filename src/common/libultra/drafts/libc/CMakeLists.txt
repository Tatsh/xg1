add_library(xg1_common_libultra_drafts_libc STATIC)
target_link_libraries(xg1_common_libultra_drafts_libc PRIVATE xg1_options)
set_property(GLOBAL APPEND PROPERTY XG1_LIBRARIES xg1_common_libultra_drafts_libc)
target_sources(xg1_common_libultra_drafts_libc PRIVATE bzero.c)

if(CMAKE_CROSSCOMPILING AND NOT XG1_LIBDRAGON_BUILD)
  set_source_files_properties(bcopy.c PROPERTIES
    XG1_IDO_OPTIMIZATION "-O2"
    XG1_IDO_OPTIONS "-Wo,-loopunroll,0")
endif()

xg1_add_ido_sources(xg1_common_libultra_drafts_libc bcopy.c)
