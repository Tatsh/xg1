add_library(xg1_common_libultra_gu STATIC
  sqrt.c)
target_link_libraries(xg1_common_libultra_gu PRIVATE xg1_options)
set_property(GLOBAL APPEND PROPERTY XG1_LIBRARIES xg1_common_libultra_gu)

if(CMAKE_CROSSCOMPILING AND NOT XG1_LIBDRAGON_BUILD)
  set_source_files_properties(
    sqrt.c
    PROPERTIES
      COMPILE_OPTIONS "-ffast-math;-Wa,-O2")
  set_source_files_properties(
    scalef.c
    normalize.c
    PROPERTIES
      XG1_IDO_OPTIMIZATION "-O2")
  set_source_files_properties(
    alignf.c
    mtxxfmf.c
    lookatf.c
    perspective.c
    positionf.c
    mtxcatf.c
    orthof.c
    rotaterpyf.c
    PROPERTIES
      XG1_IDO_OPTIMIZATION "-O3"
      XG1_IDO_OPTIONS "-Wab,-r4300_mul")
endif()

xg1_add_ido_sources(xg1_common_libultra_gu
  alignf.c
  lookatf.c
  mtxxfmf.c
  mtxcatf.c
  normalize.c
  orthof.c
  perspective.c
  positionf.c
  rotaterpyf.c
  scalef.c)
