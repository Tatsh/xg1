add_library(xg1_n64_drafts STATIC)
target_link_libraries(xg1_n64_drafts PRIVATE xg1_options)
set_property(GLOBAL APPEND PROPERTY XG1_LIBRARIES xg1_n64_drafts)

if(CMAKE_CROSSCOMPILING AND NOT XG1_LIBDRAGON_BUILD)
  set_source_files_properties(driversaveread.c PROPERTIES COMPILE_OPTIONS "-fno-cse-follow-jumps")
  set_source_files_properties(selectionpanel.c PROPERTIES COMPILE_OPTIONS "-ffast-math")
  set_source_files_properties(opponentmarkers.c PROPERTIES
    COMPILE_OPTIONS "-ffast-math")
  set_source_files_properties(
    followcamera.c
    racerai.c
    racerphysics.c
    raceviewport.c
    weaponprojectile.c
    beamemitter.c
    pointlights.c
    pooledshotupdate.c
    portaltransit.c
    chaseformation.c
    trackpickup.c
    trackrecordpreview.c
    weaponupdate.c
    PROPERTIES
      COMPILE_OPTIONS "-ffast-math")
  set_source_files_properties(postraceresults.c PROPERTIES COMPILE_OPTIONS "-ffast-math")
  set_source_files_properties(raceviewport.c PROPERTIES COMPILE_OPTIONS "-ffast-math")
  set_source_files_properties(rearradar.c PROPERTIES COMPILE_OPTIONS "-ffast-math")
  set_source_files_properties(textracehud.c PROPERTIES COMPILE_OPTIONS "-ffast-math;-fno-cse-follow-jumps")
endif()

xg1_add_sn64_sources(xg1_n64_drafts selectionpanel.c FUNCTIONS
  HandleVehicleSelectionPreviewSound UpdateVehicleSelectionPanel
  RenderVehicleSelectionModelPreview)
xg1_add_sn64_sources(xg1_n64_drafts racerphysics.c FUNCTIONS
  InitializeRacerAheadAlongTrackPath UpdateRacerPhysicsAndControl)
xg1_add_sn64_sources(xg1_n64_drafts weaponupdate.c FUNCTIONS
  CreateRacerWeaponController UpdateRacerWeaponController RenderRacerWeaponController)
xg1_add_sn64_sources(xg1_n64_drafts ASSEMBLER_RELEASE 2.56 opponentmarkers.c)
xg1_add_sn64_sources(xg1_n64_drafts
  heatstyle.c
  animationcamera.c
  artworkpanel.c
  beamemitter.c
  chaseformation.c
  driversaveread.c
  followcamera.c
  framebuffertiles.c
  rearradar.c
  gamescheduler.c
  levelresources.c
  lensflarerender.c
  modecategory.c
  pickupqueue.c
  playlistentry.c
  pointlights.c
  pooledshotupdate.c
  portaltransit.c
  postraceresults.c
  racerai.c
  raceviewport.c
  raceprogressstrip.c
  raceworker.c
  resultscell.c
  scaledglyph.c
  sweptcollision.c
  styledtext.c
  trackcollisiongeometry.c
  trackpickup.c
  trackrecordpreview.c
  textracehud.c
  twosidedcollision.c
  weaponprojectile.c)
