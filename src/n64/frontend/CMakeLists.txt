add_library(
  xg1_n64_frontend STATIC frontendexit.c frontendstartup.c gameoptions.c gameoptionspassword.c
  gameoptionsrender.c menu.c menuscreenpresent.c menuscreencurrent.c menuscreenclose.c
  menubackground.c menuentry.c menuselected.c menuhooks.c racemodeselection.c textentry.c
  textentryopen.c trackselection.c vehicleselection.c frontendstartuphook.c menuentryrelease.c
  menuentryselect.c menufadehook.c menufocused.c menulocalization.c transientmessagehooks.c
  animatedtriangle.c frontendstartupadvance.c menuclosecountdown.c menufocus.c
  menubackgroundrelease.c)
target_link_libraries(xg1_n64_frontend PRIVATE xg1_options)
set_property(GLOBAL APPEND PROPERTY XG1_LIBRARIES xg1_n64_frontend)
if(CMAKE_CROSSCOMPILING)
  target_sources(xg1_n64_frontend PRIVATE vehiclepreviewdata.c)
endif()
if(CMAKE_CROSSCOMPILING AND NOT XG1_LIBDRAGON_BUILD)
  set_source_files_properties(textentrycharacter.c PROPERTIES COMPILE_OPTIONS "-ffast-math")
  set_source_files_properties(
    choicewidget.c textbutton.c PROPERTIES COMPILE_OPTIONS "-fno-force-addr")
  set_source_files_properties(
    centeredviewportmessage.c PROPERTIES COMPILE_OPTIONS "-fno-schedule-insns")
  set_source_files_properties(frontendstartupupdate.c PROPERTIES COMPILE_OPTIONS "-fno-force-addr")
endif()
if(CMAKE_CROSSCOMPILING AND NOT XG1_LIBDRAGON_BUILD)
  set_source_files_properties(
    frontendexit.c frontendstartup.c menu.c menuscreenpresent.c menuscreencurrent.c
    menuscreenclose.c menubackground.c racemodeselection.c animatedtriangle.c
    frontendstartupadvance.c menuclosecountdown.c menufocus.c menufocused.c menulocalization.c
    menubackgroundrelease.c PROPERTIES COMPILE_OPTIONS "-fforce-addr")
  set_source_files_properties(vehicleselectioninit.c PROPERTIES COMPILE_OPTIONS "-fno-force-addr")
  set_source_files_properties(textentryupdate.c PROPERTIES COMPILE_OPTIONS "-ffast-math")
  set_source_files_properties(
    selectionpanel.c trackrecordpreview.c PROPERTIES COMPILE_OPTIONS "-ffast-math")
endif()
xg1_add_sn64_sources(
  xg1_n64_frontend menuscreenindex.c menuscreeninsert.c textbutton.c menusceneanimationload.c
  gameoptionsinit.c frontendstartupmessage.c frontendstartupupdate.c proceduralheat.c
  proceduralheatinit.c locked_mode_password.c lockedtrackpassword.c textentrykeys.c
  textentryrender.c vehicleselectioninit.c vehicleselectionpanelinit.c textentrycharacter.c
  textentryinsert.c menusceneinit.c menubackgroundinit.c proceduralmenuadvance.c
  racemodeselectioninit.c racemodeconfigtable.c menustackrender.c cheatlabel.c namecheatartwork.c
  menulocalizationload.c menuresources.c wavingoscillators.c wavingpanelinit.c wavingpanelrelease.c
  wavingpanelsilhouette.c wavingpaneltexture.c menuoverlay.c menupanel.c menuedgegradient.c
  trackselectioninit.c trackselectionrender.c menuquadbatch.c menuquaduv.c menuquadxy.c
  menuquadxz.c racemoderender.c menuentryrender.c menufade.c menuworker.c countdownsprite.c
  centeredviewportmessage.c trackcategory.c trackitem.c trackselectionupdate.c modecategoryitem.c
  modecategoryupdate.c artworkwidget.c selectionpanellayout.c selectionpanelrender.c
  gameoptionsupdate.c vehicleselectionrender.c vehicleselectionupdate.c menuinput.c
  racedifficultyitem.c racemodeitem.c menustack.c menuquadtexture.c localizedbanner.c
  localizedbannerstart.c localizedbannerupdate.c menuentryinit.c textentrycheat.c menuentryinput.c
  menunavigation.c menuentryupdate.c proceduralbackground.c selectionstats.c modeselection.c
  choicewidget.c textentrywidget.c wavingpanelmesh.c textentryupdate.c heatstyle.c artworkpanel.c
  modecategory.c trackrecordpreview.c)
xg1_add_sn64_sources(
  xg1_n64_frontend progresspassword.c FUNCTIONS EncodeProgressUnlockPassword
  DecodeProgressUnlockPassword)
xg1_add_sn64_sources(
  xg1_n64_frontend selectionpanel.c FUNCTIONS HandleVehicleSelectionPreviewSound
  UpdateVehicleSelectionPanel RenderVehicleSelectionModelPreview)
