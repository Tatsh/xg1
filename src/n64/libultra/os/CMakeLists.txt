add_library(xg1_n64_libultra_os STATIC)
target_link_libraries(xg1_n64_libultra_os PRIVATE xg1_options)
set_property(GLOBAL APPEND PROPERTY XG1_LIBRARIES xg1_n64_libultra_os)

if(CMAKE_CROSSCOMPILING)
  target_sources(xg1_n64_libultra_os PRIVATE disableint.s exceptasm.s getcount.s getsr.s invaldcache.s invalicache.s maptlbrdb.s probetlb.s restoreint.s setcompare.s setfpccsr.s setintmask.s setsr.s writebackdcache.s writebackdcacheall.s)
endif()

if(CMAKE_CROSSCOMPILING AND NOT XG1_LIBDRAGON_BUILD)
  set_source_files_properties(
    getthreadpri.c
    PROPERTIES
      XG1_IDO_OPTIMIZATION "-O2")
endif()

xg1_add_ido_sources(xg1_n64_libultra_os
  initialize.c
  cartrominit.c
  createmesgqueue.c
  createthread.c
  dequeuethread.c
  destroythread.c
  getthreadpri.c
  gettime.c
  inserttimer.c
  jammesg.c
  leodiskinit.c
  leoresume.c
  timerservicesinit.c
  timerintr.c
  settimer.c
  setthreadpri.c
  startthread.c
  resetglobalintmask.c
  seteventmesg.c
  setglobalintmask.c
  settimerintr.c
  sendmesg.c
  recvmesg.c
  virtualtophysical.c
  yieldthread.c)
