add_library(xg1_n64_input STATIC controller.c)
target_link_libraries(xg1_n64_input PRIVATE xg1_options)
set_property(GLOBAL APPEND PROPERTY XG1_LIBRARIES xg1_n64_input)
if(CMAKE_CROSSCOMPILING AND NOT XG1_LIBDRAGON_BUILD)
  set_source_files_properties(
    rumbleupdate.c
    PROPERTIES COMPILE_OPTIONS "-fno-expensive-optimizations")
  xg1_files_compile_options_force_addr(controller.c)
endif()
xg1_add_sn64_sources(xg1_n64_input racerrumblerequest.c rumbleupdate.c controllersettings.c)
