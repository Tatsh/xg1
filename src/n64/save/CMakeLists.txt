add_library(xg1_n64_save STATIC gamesave.c)
target_link_libraries(xg1_n64_save PRIVATE xg1_options)
set_property(GLOBAL APPEND PROPERTY XG1_LIBRARIES xg1_n64_save)
if(CMAKE_CROSSCOMPILING AND NOT XG1_LIBDRAGON_BUILD)
  set_source_files_properties(
    postracesave.c
    PROPERTIES COMPILE_OPTIONS "-fno-expensive-optimizations")
  set_source_files_properties(driversaveread.c PROPERTIES COMPILE_OPTIONS "-fno-cse-follow-jumps")
endif()
xg1_add_sn64_sources(
  xg1_n64_save postracesave.c driverprofileinit.c scorerecord.c driversavewrite.c gamesaveread.c
  gamesavewrite.c laprecords.c defaultsettings.c driversaveread.c)
