add_library(
  xg1_n64_tournament STATIC tournamentbracket.c tournamentbracketinit.c bracketbackgroundload.c
  bracketleafentrants.c bracketrelease.c tournamentbackgroundhook.c)
target_link_libraries(xg1_n64_tournament PRIVATE xg1_options)
set_property(GLOBAL APPEND PROPERTY XG1_LIBRARIES xg1_n64_tournament)
if(CMAKE_CROSSCOMPILING AND NOT XG1_LIBDRAGON_BUILD)
  set_source_files_properties(tournamentbackgroundhook.c PROPERTIES COMPILE_OPTIONS "-fforce-addr")
endif()
xg1_add_sn64_sources(
  xg1_n64_tournament bracketbackground.c bracketmatch.c bracketscreen.c tournamentbranch.c
  rosterentry.c tournamententrantremove.c tournamentroster.c tournamentrosterinit.c
  tournamentrosterrelease.c tournamentrosterrender.c bracketscreeninput.c bracketsubtree.c)
