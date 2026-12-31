add_library(
  xg1_n64_pak STATIC controllerpak.c controllerpakfont.c controllerpakthread.c pakdialoginit.c
  pakdialogrelease.c pakfilemanagerrelease.c pakoperationrenderhook.c pakusableport.c)
target_link_libraries(xg1_n64_pak PRIVATE xg1_options)
set_property(GLOBAL APPEND PROPERTY XG1_LIBRARIES xg1_n64_pak)
if(CMAKE_CROSSCOMPILING AND NOT XG1_LIBDRAGON_BUILD)
  set_source_files_properties(pakworkerstart.c PROPERTIES COMPILE_OPTIONS "-fno-force-addr")
  set_source_files_properties(
    pakpoll.c PROPERTIES COMPILE_OPTIONS "-fno-force-addr;-fno-strength-reduce")
endif()
xg1_add_sn64_sources(
  xg1_n64_pak pakworkerstart.c paksaveloadbegin.c pakcapacitybegin.c pakstatuspollbegin.c pakport.c
  pakportscanbegin.c paksavewritebegin.c pakdialogsession.c pakfilemanagerinit.c pakfilemanager.c
  pakfilemanagerrender.c pakscan.c pakdispatcher.c pakpoll.c pakdialogframe.c pakerror.c
  pakfilebackdrop.c nestedpakdialog.c nestedpakfilemanager.c pakoperationui.c pakdialogrender.c
  pakcapacity.c paklist.c pakdialogupdate.c pakverify.c paklistqueue.c pakdeletequeue.c pakdelete.c
  pakwrite.c pakread.c pakfilerow.c)
