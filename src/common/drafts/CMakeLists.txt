add_library(xg1_common_drafts STATIC)
target_link_libraries(xg1_common_drafts PRIVATE xg1_options)
set_property(GLOBAL APPEND PROPERTY XG1_LIBRARIES xg1_common_drafts)

xg1_add_sn64_sources(xg1_common_drafts
  beziersample.c
  animationorientation.c
  bytewideformat.c)
