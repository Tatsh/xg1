add_library(xg1_n64_effect STATIC racerflash.c spinningeffect.c)
target_link_libraries(xg1_n64_effect PRIVATE xg1_options)
set_property(GLOBAL APPEND PROPERTY XG1_LIBRARIES xg1_n64_effect)
if(CMAKE_CROSSCOMPILING AND NOT XG1_LIBDRAGON_BUILD)
  set_source_files_properties(areaexplosion.c PROPERTIES COMPILE_OPTIONS "-fno-cse-follow-jumps")
  set_source_files_properties(areaexplosioncreate.c PROPERTIES COMPILE_OPTIONS "-ffast-math")
  set_source_files_properties(collisiontrailupdate.c PROPERTIES COMPILE_OPTIONS "-ffast-math")
  set_source_files_properties(beamemittercreate.c PROPERTIES COMPILE_OPTIONS "-fno-force-addr")
  set_source_files_properties(
    expandingflashcreate.c PROPERTIES COMPILE_OPTIONS "-fno-schedule-insns")
  set_source_files_properties(
    shockwavecreate.c PROPERTIES COMPILE_OPTIONS "-ffast-math;-fno-schedule-insns")
  set_source_files_properties(racerimpact.c PROPERTIES COMPILE_OPTIONS "-ffast-math")
  set_source_files_properties(
    radialflash.c PROPERTIES COMPILE_OPTIONS "-ffast-math;-fno-force-addr")
  set_source_files_properties(litparticleupdate.c PROPERTIES COMPILE_OPTIONS "-ffast-math")
endif()
if(CMAKE_CROSSCOMPILING AND NOT XG1_LIBDRAGON_BUILD)
  set_source_files_properties(racerflash.c PROPERTIES COMPILE_OPTIONS "-fforce-addr")
  set_source_files_properties(spinningeffectload.c PROPERTIES COMPILE_OPTIONS "-ffast-math")
  set_source_files_properties(spinningblastupdate.c PROPERTIES COMPILE_OPTIONS "-ffast-math")
  set_source_files_properties(
    shockwaveburst.c shockwaverender.c PROPERTIES COMPILE_OPTIONS "-ffast-math")
  set_source_files_properties(racerimpactframe.c PROPERTIES COMPILE_OPTIONS "-ffast-math")
  set_source_files_properties(racershadow.c PROPERTIES COMPILE_OPTIONS "-ffast-math")
  set_source_files_properties(
    rotatingbeamupdate.c PROPERTIES COMPILE_OPTIONS "-ffast-math;-fno-force-addr")
  set_source_files_properties(beamemitter.c PROPERTIES COMPILE_OPTIONS "-ffast-math")
endif()
xg1_add_sn64_sources(xg1_n64_effect ASSEMBLER_RELEASE 2.56 shockwaveburst.c)
xg1_add_sn64_sources(
  xg1_n64_effect areaexplosion.c randomdriftinit.c expanding_flash_update.c expandingflashcreate.c
  combat_effect_list_update.c combateffectallocate.c combateffectpoolinit.c combateffectrender.c
  racershadow.c racershadowcreate.c impactdamage.c racerimpact.c radialflash.c shockwavecreate.c
  shockwaverender.c trackflashupdate.c beamemitterrender.c triangleparticles.c rotatingbeam.c
  rotatingbeamcreate.c expandingflash.c spinningmesh.c litparticleupdate.c spriteparticleupdate.c
  contacteffect.c litparticlecreate.c trackflashrender.c spinningeffectrender.c racershadowupdate.c
  litparticlerender.c contacteffect_create.c impactinit.c spriteparticles.c trackflashcreate.c
  randomdrift.c spinningblast.c spinningblastcreate.c spinningblastupdate.c contacteffectupdate.c
  collisiontrail.c collisiontrailcreate.c spinningeffectload.c racerimpactframe.c
  racerimpactrender.c rotatingbeamupdate.c beamemittercreate.c collisiontrailupdate.c beamemitter.c)
xg1_add_sn64_sources(
  xg1_n64_effect areaexplosioncreate.c FUNCTIONS CreateAreaExplosionWithDebris
  UpdateAreaExplosionWithDebris)
