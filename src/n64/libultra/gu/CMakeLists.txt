add_library(xg1_n64_libultra_gu STATIC)
target_link_libraries(xg1_n64_libultra_gu PRIVATE xg1_options)
set_property(GLOBAL APPEND PROPERTY XG1_LIBRARIES xg1_n64_libultra_gu)

if(CMAKE_CROSSCOMPILING AND NOT XG1_LIBDRAGON_BUILD)
  set_source_files_properties(
    coss.c
    mtxcatl.c
    mtxident.c
    sins.c
    mtxxfml.c
    PROPERTIES
      XG1_IDO_OPTIMIZATION "-O2")
  set_source_files_properties(
    align.c
    lookat.c
    ortho.c
    lookatreflect.c
    perspective.c
    position.c
    rotate.c
    rotaterpy.c
    scale.c
    translate.c
    PROPERTIES
      XG1_IDO_OPTIMIZATION "-O3")
  set_source_files_properties(
    mtxf2l.c
    mtxl2f.c
    lookatreflectf.c
    rotatef.c
    sinf.c
    cosf.c
    PROPERTIES
      XG1_IDO_OPTIMIZATION "-O3"
      XG1_IDO_OPTIONS "-Wab,-r4300_mul")
endif()

xg1_add_ido_sources(xg1_n64_libultra_gu
  align.c
  coss.c
  lookat.c
  lookatreflect.c
  lookatreflectf.c
  mtxcatl.c
  mtxident.c
  mtxf2l.c
  mtxl2f.c
  mtxxfml.c
  ortho.c
  perspective.c
  position.c
  rotate.c
  rotatef.c
  rotaterpy.c
  scale.c
  sinf.c
  cosf.c
  sins.c
  translate.c)
