add_library(xg1_common_drafts STATIC)
target_link_libraries(xg1_common_drafts PRIVATE xg1_options)
set_property(GLOBAL APPEND PROPERTY XG1_LIBRARIES xg1_common_drafts)

if(CMAKE_CROSSCOMPILING AND NOT XG1_LIBDRAGON_BUILD)
  set_source_files_properties(trianglenormal.c PROPERTIES COMPILE_OPTIONS "-ffast-math")
  set_source_files_properties(viewrotation.c PROPERTIES COMPILE_OPTIONS "-ffast-math")
  set_source_files_properties(beziertangent.c PROPERTIES COMPILE_OPTIONS "-ffast-math")
  set_source_files_properties(orientationmatrix.c PROPERTIES COMPILE_OPTIONS "-ffast-math")
endif()

xg1_add_sn64_sources(xg1_common_drafts
  boundedrandom.c
  bezierevaluate.c
  beziersample.c
  pointoscillator.c
  viewrotation.c
  animationorientation.c
  beziertangent.c
  bytewideformat.c
  widedecimal.c
  wide_signed_integer.c
  orientationmatrix.c
  trianglenormal.c
  triangleraster.c
  lzhuftreeinit.c)
