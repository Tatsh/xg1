add_library(xg1_common_libultra_libc STATIC)
target_link_libraries(xg1_common_libultra_libc PRIVATE xg1_options)
set_property(GLOBAL APPEND PROPERTY XG1_LIBRARIES xg1_common_libultra_libc)

if(CMAKE_CROSSCOMPILING AND NOT XG1_LIBDRAGON_BUILD)
  set_source_files_properties(
    copyend.c
    strchr.c
    strlen.c
    PROPERTIES
      XG1_IDO_OPTIMIZATION "-O2")
  set_source_files_properties(
    copy.c
    PROPERTIES
      XG1_IDO_OPTIMIZATION "-O2"
      XG1_IDO_OPTIONS "-Wo,-loopunroll,0")
  set_source_files_properties(
    ldiv.c
    PROPERTIES
      XG1_IDO_OPTIMIZATION "-O3")
  set_source_files_properties(
    ll.c
    PROPERTIES
      XG1_IDO_ARCHITECTURE "-mips3"
      XG1_IDO_OPTIONS "-32")
endif()

xg1_add_ido_sources(xg1_common_libultra_libc
  copy.c
  copyend.c
  ldiv.c
  ll.c
  strchr.c
  strlen.c)
