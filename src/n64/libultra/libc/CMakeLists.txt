add_library(xg1_n64_libultra_libc STATIC)
target_link_libraries(xg1_n64_libultra_libc PRIVATE xg1_options)
set_property(GLOBAL APPEND PROPERTY XG1_LIBRARIES xg1_n64_libultra_libc)

if(CMAKE_CROSSCOMPILING AND NOT XG1_LIBDRAGON_BUILD)
  set_source_files_properties(sprintf.c PROPERTIES XG1_IDO_OPTIMIZATION "-O2")
  set_source_files_properties(
    xldtob.c
    PROPERTIES XG1_IDO_OPTIMIZATION "-O3" XG1_IDO_OPTIONS "-Wab,-r4300_mul")
  set_source_files_properties(xlitob.c xprintf.c PROPERTIES XG1_IDO_OPTIMIZATION "-O3")
endif()

if(CMAKE_CROSSCOMPILING)
  target_sources(xg1_n64_libultra_libc PRIVATE bcopy.s bzero.s)
endif()

xg1_add_ido_sources(xg1_n64_libultra_libc
  sprintf.c
  xldtob.c
  xlitob.c
  xprintf.c)
