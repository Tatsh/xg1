add_library(xg1_n64_hud STATIC)
target_link_libraries(xg1_n64_hud PRIVATE xg1_options)
set_property(GLOBAL APPEND PROPERTY XG1_LIBRARIES xg1_n64_hud)
if(CMAKE_CROSSCOMPILING AND NOT XG1_LIBDRAGON_BUILD)
  set_source_files_properties(tallracehud.c PROPERTIES COMPILE_OPTIONS "-fno-force-addr")
  set_source_files_properties(wideracehud.c PROPERTIES COMPILE_OPTIONS "-fno-force-addr")
  set_source_files_properties(speedometer.c PROPERTIES COMPILE_OPTIONS "-ffast-math")
  set_source_files_properties(turnindicator.c PROPERTIES COMPILE_OPTIONS "-ffast-math")
  set_source_files_properties(racerspeedtext.c PROPERTIES COMPILE_OPTIONS "-ffast-math")
endif()
if(CMAKE_CROSSCOMPILING AND NOT XG1_LIBDRAGON_BUILD)
  set_source_files_properties(racerlabels.c PROPERTIES COMPILE_OPTIONS "-ffast-math")
  set_source_files_properties(
    opponentmarkers.c rearradar.c PROPERTIES COMPILE_OPTIONS "-ffast-math")
  set_source_files_properties(
    textracehud.c PROPERTIES COMPILE_OPTIONS "-ffast-math;-fno-cse-follow-jumps")
endif()
xg1_add_sn64_sources(xg1_n64_hud ASSEMBLER_RELEASE 2.56 opponentmarkers.c)
xg1_add_sn64_sources(
  xg1_n64_hud racerlapindicator.c racerlaptext.c racerspeedtext.c hudweaponenergy.c
  racerscoretext.c pickupcounttext.c racecountdown.c racehud.c elapsedlaptime.c scoredigits.c
  positionindicator.c tallracehud.c wideracehud.c speedometer.c healthgauge.c racerhealthtext.c
  energygauge.c elapsedlaptext.c weaponhud.c laptimepopup.c racerlabels.c turnindicator.c
  fullracehud.c rearradar.c raceprogressstrip.c textracehud.c)
