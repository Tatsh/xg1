add_library(xg1_n64_race STATIC racermodel.c raceprogressionremaining.c)
target_link_libraries(xg1_n64_race PRIVATE xg1_options)
set_property(GLOBAL APPEND PROPERTY XG1_LIBRARIES xg1_n64_race)
if(CMAKE_CROSSCOMPILING)
  target_sources(xg1_n64_race PRIVATE racermodeldata.c)
endif()
if(CMAKE_CROSSCOMPILING AND NOT XG1_LIBDRAGON_BUILD)
  set_source_files_properties(racerreset.c PROPERTIES COMPILE_OPTIONS "-ffast-math")
  set_source_files_properties(racer_start_load.c PROPERTIES COMPILE_OPTIONS "-mmips-as")
endif()
if(CMAKE_CROSSCOMPILING AND NOT XG1_LIBDRAGON_BUILD)
  set_source_files_properties(racermodel.c PROPERTIES COMPILE_OPTIONS "-fforce-addr")
  set_source_files_properties(raceinterface.c PROPERTIES COMPILE_OPTIONS "-fno-force-addr")
  set_source_files_properties(
    followcamera.c racerai.c racerphysics.c PROPERTIES COMPILE_OPTIONS "-ffast-math")
endif()
xg1_add_sn64_sources(xg1_n64_race FRONTEND_RELEASE 0006 racer_start_load.c)
xg1_add_sn64_sources(
  xg1_n64_race racercamerainit.c raceconfiguration.c racerdetach.c racegraphicsbegin.c
  racerreposition.c raceentrantroster.c racestage.c raceinterface.c racerrankings.c raceinit.c
  racerreset.c followcamera.c racerai.c)
xg1_add_sn64_sources(
  xg1_n64_race racerphysics.c FUNCTIONS InitializeRacerAheadAlongTrackPath
  UpdateRacerPhysicsAndControl)
