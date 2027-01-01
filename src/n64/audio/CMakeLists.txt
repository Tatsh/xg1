add_library(
  xg1_n64_audio STATIC guidedprojectilesound.c sound.c soundslots.c soundeffectvolume.c
  spatialsoundrequest.c)
target_link_libraries(xg1_n64_audio PRIVATE xg1_options)
set_property(GLOBAL APPEND PROPERTY XG1_LIBRARIES xg1_n64_audio)
if(CMAKE_CROSSCOMPILING AND NOT XG1_LIBDRAGON_BUILD)
  set_source_files_properties(audiosnapshot.c PROPERTIES COMPILE_OPTIONS "-fno-schedule-insns")
  xg1_files_compile_options_no_force_addr(
    audiodmacache.c audiosubmit.c soundeffectcallbackqueue.c soundeffectqueue.c)
  xg1_files_compile_options_fast_math(
    soundeffectupdate.c musicplayback.c spatialsound.c continuoussound.c windcallback.c
    objectenginesound.c enginecallback.c playlistsound.c playlistsoundchannel.c)
  xg1_files_compile_options_force_addr(soundslots.c)
  set_source_files_properties(
    spatialsoundlifecycle.c
    PROPERTIES COMPILE_OPTIONS "-fno-force-addr;-fno-schedule-insns")
endif()
xg1_add_sn64_sources(
  xg1_n64_audio soundeffectcallbackqueue.c soundeffectqueue.c soundeffectupdate.c objectproxsound.c
  objectenginesound.c decayingsound.c continuoussound.c continuoussoundinit.c combatobjectsound.c
  audiodmarecycle.c audiosnapshot.c audiosubmit.c racerspatialsound.c racerspatialsoundplay.c
  audiolistenerrange.c audiodmacacheinit.c musicfadedurations.c musicplayback.c racerimpactsound.c
  weaponsound.c spatialsound.c windcallback.c spatialsoundplay.c audioinit.c
  racerspatialparameters.c weapontrackedsound.c weaponaudiblesound.c weaponsoundcallback.c
  spatialsoundlifecycle.c enginecallback.c playlistsound.c playlistsoundchannel.c audiodmacache.c
  audioframetask.c)
