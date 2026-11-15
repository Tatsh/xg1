add_library(xg1_common_libultra_drafts_gu STATIC)
target_link_libraries(xg1_common_libultra_drafts_gu PRIVATE xg1_options)
set_property(GLOBAL APPEND PROPERTY XG1_LIBRARIES xg1_common_libultra_drafts_gu)

if(CMAKE_CROSSCOMPILING AND NOT XG1_LIBDRAGON_BUILD)
  set_source_files_properties(alignf.c PROPERTIES
    XG1_IDO_OPTIMIZATION "-O3"
    XG1_IDO_OPTIONS "-Wab,-r4300_mul")
  set_source_files_properties(positionf.c PROPERTIES
    XG1_IDO_OPTIMIZATION "-O3"
    XG1_IDO_OPTIONS "-Wab,-r4300_mul")
  set_source_files_properties(rotaterpyf.c PROPERTIES
    XG1_IDO_OPTIMIZATION "-O3"
    XG1_IDO_OPTIONS "-Wab,-r4300_mul")
endif()

xg1_add_ido_sources(xg1_common_libultra_drafts_gu alignf.c positionf.c rotaterpyf.c)
