add_library(xg1_n64_libultra_vi STATIC
  vigetcontext.c)
target_link_libraries(xg1_n64_libultra_vi PRIVATE xg1_options)
set_property(GLOBAL APPEND PROPERTY XG1_LIBRARIES xg1_n64_libultra_vi)

if(CMAKE_CROSSCOMPILING AND NOT XG1_LIBDRAGON_BUILD)
  set_source_files_properties(
    vigetcontext.c
    PROPERTIES
      COMPILE_OPTIONS "-Wa,-O2")
endif()

xg1_add_ido_sources(xg1_n64_libultra_vi
  createmanager.c
  viinit.c
  viswapcontext.c
  viblack.c
  visetevent.c
  visetmode.c
  visetspecial.c
  visetx.c
  visety.c
  viswapbuf.c)
