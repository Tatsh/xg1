add_library(xg1_n64_hud STATIC)
target_link_libraries(xg1_n64_hud PRIVATE xg1_options)
set_property(GLOBAL APPEND PROPERTY XG1_LIBRARIES xg1_n64_hud)
if(CMAKE_CROSSCOMPILING AND NOT XG1_LIBDRAGON_BUILD)
  xg1_files_compile_options_no_force_addr(tallracehud.c wideracehud.c)
  xg1_files_compile_options_fast_math(
    speedometer.c turnindicator.c racerspeedtext.c racerlabels.c opponentmarkers.c rearradar.c)
  set_source_files_properties(
    textracehud.c
    PROPERTIES COMPILE_OPTIONS "-ffast-math;-fno-cse-follow-jumps")
endif()
xg1_add_sn64_sources(xg1_n64_hud ASSEMBLER_RELEASE 2.56 opponentmarkers.c)
xg1_add_sn64_sources(
  xg1_n64_hud racerlapindicator.c racerlaptext.c racerspeedtext.c hudweaponenergy.c
  racerscoretext.c pickupcounttext.c racecountdown.c racehud.c elapsedlaptime.c scoredigits.c
  positionindicator.c tallracehud.c wideracehud.c speedometer.c healthgauge.c racerhealthtext.c
  energygauge.c elapsedlaptext.c weaponhud.c laptimepopup.c racerlabels.c turnindicator.c
  fullracehud.c rearradar.c raceprogressstrip.c textracehud.c)
