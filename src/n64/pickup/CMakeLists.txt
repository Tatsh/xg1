add_library(xg1_n64_pickup STATIC scorepickup.c scorecollectible.c scorepickupartwork.c)
target_link_libraries(xg1_n64_pickup PRIVATE xg1_options)
set_property(GLOBAL APPEND PROPERTY XG1_LIBRARIES xg1_n64_pickup)
if(CMAKE_CROSSCOMPILING AND NOT XG1_LIBDRAGON_BUILD)
  set_source_files_properties(trackpickupload.c PROPERTIES COMPILE_OPTIONS "-fno-force-addr")
endif()
if(CMAKE_CROSSCOMPILING AND NOT XG1_LIBDRAGON_BUILD)
  set_source_files_properties(scorepickupupdate.c PROPERTIES COMPILE_OPTIONS "-ffast-math")
  set_source_files_properties(trackpickup.c PROPERTIES COMPILE_OPTIONS "-ffast-math")
endif()
xg1_add_sn64_sources(
  xg1_n64_pickup trackpickupload.c trackpickuppoolinit.c scorepickuprender.c scoredrop.c
  trackpickuprecycle.c trackpickuprender.c scorepickupcreate.c scorepickupinit.c
  scorepickupupdate.c trackpickupspawn.c pickupqueue.c trackpickup.c)
