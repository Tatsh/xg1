add_library(xg1_common_drafts STATIC)
target_sources(xg1_common_drafts PRIVATE eulerrotation.c)
target_link_libraries(xg1_common_drafts PRIVATE xg1_options)
set_property(GLOBAL APPEND PROPERTY XG1_LIBRARIES xg1_common_drafts)

if(CMAKE_CROSSCOMPILING)
  set_source_files_properties(eulerrotation.c PROPERTIES COMPILE_OPTIONS "-Wa,-O00")
  set_source_files_properties(viewrotation.c PROPERTIES COMPILE_OPTIONS "-ffast-math")
  set_source_files_properties(beziertangent.c PROPERTIES COMPILE_OPTIONS "-ffast-math")
  set_source_files_properties(orientationmatrix.c PROPERTIES COMPILE_OPTIONS "-ffast-math")
endif()

xg1_add_sn64_sources(xg1_common_drafts
  viewrotation.c
  animationorientation.c
  beziertangent.c
  bytewideformat.c
  widedecimal.c
  orientationmatrix.c
  triangleraster.c)
