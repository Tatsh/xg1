add_library(
  xg1_n64_runtime STATIC bootstrap.c camerasetuphook.c graphicsmemory.c hooks.c memory.c
  serialevent.c taskthread.c racethreadstart.c workheapreset.c interrupt.c heapcheckpoint.c
  memcompare.c runtimeinithook.c)
target_link_libraries(xg1_n64_runtime PRIVATE xg1_options)
set_property(GLOBAL APPEND PROPERTY XG1_LIBRARIES xg1_n64_runtime)
if(CMAKE_CROSSCOMPILING)
  target_sources(xg1_n64_runtime PRIVATE bootcache.s rammain.s startgame.s)
endif()
if(CMAKE_CROSSCOMPILING AND NOT XG1_LIBDRAGON_BUILD)
  set_source_files_properties(workheapreset.c PROPERTIES COMPILE_OPTIONS "-O1;-fforce-addr")
endif()
xg1_add_sn64_sources(
  xg1_n64_runtime freeheapcounter.c indexedobjectcache.c mainthread.c bootunpack.c
  graphicstaskframe.c graphicstasksubmit.c gamescheduler.c raceworker.c)
