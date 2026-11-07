add_library(xg1_n64_libultra_drafts_libc STATIC)
target_link_libraries(xg1_n64_libultra_drafts_libc PRIVATE xg1_options)
set_property(GLOBAL APPEND PROPERTY XG1_LIBRARIES xg1_n64_libultra_drafts_libc)

if(CMAKE_CROSSCOMPILING)
  set_source_files_properties(xprintf.c PROPERTIES XG1_IDO_OPTIMIZATION "-O3")
endif()

xg1_add_ido_sources(xg1_n64_libultra_drafts_libc xprintf.c)
