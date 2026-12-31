add_library(
  xg1_n64_monitor STATIC mfs.c mfsread.c pibyte.c pibytecopy.c pibytefill.c pibyterangecopy.c
  pibytewrite.c piwordcopy.c piwordwrite.c ramwordbytestore.c)
target_link_libraries(xg1_n64_monitor PRIVATE xg1_options)
set_property(GLOBAL APPEND PROPERTY XG1_LIBRARIES xg1_n64_monitor)
if(CMAKE_CROSSCOMPILING)
  target_sources(xg1_n64_monitor PRIVATE monitorvectors.s)
  target_sources(
    xg1_n64_monitor PRIVATE monitorcache.s monitorexception.s monitorvectorcontinuations.s)
  xg1_add_sn64_sources(
    xg1_n64_monitor monitorstatus.c FUNCTIONS __osGetSR_800762DC __osSetSR_800762E8)
endif()
if(CMAKE_CROSSCOMPILING AND NOT XG1_LIBDRAGON_BUILD)
  set_source_files_properties(monitorcommands.c PROPERTIES COMPILE_OPTIONS "-fno-force-addr")
  set_source_files_properties(monitortransfer.c PROPERTIES COMPILE_OPTIONS "-fno-force-addr")
endif()
if(CMAKE_CROSSCOMPILING AND NOT XG1_LIBDRAGON_BUILD)
  set_source_files_properties(mfs.c ramwordbytestore.c PROPERTIES COMPILE_OPTIONS "-Wa,-O2")
endif()
xg1_add_sn64_sources(
  xg1_n64_monitor monitorhostrequest.c monitorhostcommand.c monitorinit.c hostfileopen.c
  hostfileclose.c hostfilenamerequest.c cartridgetransferinit.c monitorcommands.c monitortransfer.c
  hostcommand101.c monitorstreamwrite.c monitorstreamread.c)
