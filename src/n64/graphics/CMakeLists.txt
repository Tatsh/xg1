add_library(
  xg1_n64_graphics STATIC framebuffer.c hudvertex.c lighting.c pairedlightinit.c matrix.c
  matrixtranslate.c packedgeometry.c sprite.c spritebounds.c textureutil.c texturequad.c
  viewoverlay.c scenematrixbuffer.c spriteaxisscale.c viewoverlaycolor.c)
target_link_libraries(xg1_n64_graphics PRIVATE xg1_options)
set_property(GLOBAL APPEND PROPERTY XG1_LIBRARIES xg1_n64_graphics)
if(CMAKE_CROSSCOMPILING)
  target_sources(xg1_n64_graphics PRIVATE screenflashdata.c)
endif()
if(CMAKE_CROSSCOMPILING AND NOT XG1_LIBDRAGON_BUILD)
  set_source_files_properties(
    framebuffer.c texturequad.c viewoverlay.c viewoverlaycolor.c PROPERTIES COMPILE_OPTIONS
    "-fforce-addr")
  set_source_files_properties(
    matrixtranslate.c PROPERTIES COMPILE_OPTIONS "-fno-schedule-insns;-Wa,-O2")
  set_source_files_properties(
    pointlights.c raceviewport.c PROPERTIES COMPILE_OPTIONS "-ffast-math")
endif()
xg1_add_sn64_sources(xg1_n64_graphics ASSEMBLER_RELEASE 2.56 screenflashdecay.c)
xg1_add_sn64_sources(
  xg1_n64_graphics ambientplaneindexnext.c fogplaneindexnext.c ambientplaneindexprevious.c
  fogplaneindexprevious.c screenflash.c proceduraltexture.c screenrectangle.c layeredimage.c
  screenwaving.c screenshot.c orientedquad.c heattextureprepare.c palettedrectangle.c splitscreen.c
  matrixmultiply.c matrixpack.c animateddirectionalquad.c scaledsprite.c ambientcolor.c
  directionalquad.c project_point_guarded.c heattextureconvert.c pointlights.c raceviewport.c)
