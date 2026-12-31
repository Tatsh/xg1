add_library(
  xg1_n64_results STATIC postracenotification.c presentation.c raceresults.c resultoutcomeupdate.c
  resultoutcomeinit.c resultscelltext.c savepromptstage.c resultnotificationrelease.c
  resultoutcomerelease.c resultoutcomerender.c tournamentresultsrelease.c)
target_link_libraries(xg1_n64_results PRIVATE xg1_options)
set_property(GLOBAL APPEND PROPERTY XG1_LIBRARIES xg1_n64_results)
if(CMAKE_CROSSCOMPILING AND NOT XG1_LIBDRAGON_BUILD)
  set_source_files_properties(
    raceresults.c presentation.c resultnotificationrelease.c resultoutcomerelease.c
    resultoutcomerender.c resultscelltext.c savepromptstage.c tournamentresultsrelease.c PROPERTIES
    COMPILE_OPTIONS "-fforce-addr")
  set_source_files_properties(postraceresults.c PROPERTIES COMPILE_OPTIONS "-ffast-math")
endif()
xg1_add_sn64_sources(
  xg1_n64_results finishmenudisplaylist.c tournament_results_update.c resultnameentry.c
  resultnotification.c resultnotificationinit.c resultnotificationupdate.c resultsborder.c
  resultsinit.c resultsmodel.c resultsupdate.c resultscascade.c finishranking.c presentationload.c
  fading_racer_notification.c tournamentresultsinit.c fadingracestatus.c entrant_name_result.c
  resultsrow.c resultsrowend.c resultssaveprompt.c tournamentresults.c postraceresults.c
  resultscell.c)
