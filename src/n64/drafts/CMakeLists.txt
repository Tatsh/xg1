add_library(xg1_n64_drafts STATIC)
target_link_libraries(xg1_n64_drafts PRIVATE xg1_options)
set_property(GLOBAL APPEND PROPERTY XG1_LIBRARIES xg1_n64_drafts)

if(CMAKE_CROSSCOMPILING)
  set_source_files_properties(
    wideracehud.c
    tallracehud.c
    lzhufdecode.c
    lzhufbyte.c
    PROPERTIES
      COMPILE_OPTIONS "-fno-force-addr")
  set_source_files_properties(opponentmarkers.c PROPERTIES
    COMPILE_OPTIONS "-fno-force-addr;-fno-rerun-cse-after-loop")
  set_source_files_properties(
    lensflarerender.c
    PROPERTIES
      COMPILE_OPTIONS "-fno-expensive-optimizations")
  set_source_files_properties(
    controllersettings.c
    modecategory.c
    PROPERTIES
      COMPILE_OPTIONS "-fno-strength-reduce")
  set_source_files_properties(
    segmentcollision.c
    PROPERTIES
      COMPILE_OPTIONS "-fno-cse-skip-blocks")
  set_source_files_properties(
    gamescheduler.c
    PROPERTIES
      COMPILE_OPTIONS "-fno-force-addr;-fno-expensive-optimizations")
  set_source_files_properties(
    followcamera.c
    playlistsound.c
    racerai.c
    racerphysics.c
    racerreset.c
    shotdispatch.c
    soundeffectupdate.c
    raceviewport.c
    scorepickupupdate.c
    collisiontrailupdate.c
    weaponupdate.c
    weaponprojectile.c
    beamemitter.c
    pointlights.c
    pooledshotupdate.c
    portaltransit.c
    chaseformation.c
    trackpickup.c
    turnindicator.c
    tripwire.c
    racerimpact.c
    racershadow.c
    diagonalbarwipe.c
    speedsiphon.c
    racerlabels.c
    PROPERTIES
      COMPILE_OPTIONS "-ffast-math")
  set_source_files_properties(
    rearradar.c
    PROPERTIES
      COMPILE_OPTIONS "-ffast-math;-fno-force-addr;-fno-rerun-cse-after-loop")
  set_source_files_properties(
    textracehud.c
    PROPERTIES
      COMPILE_OPTIONS "-ffast-math;-fno-expensive-optimizations")
endif()

xg1_add_sn64_sources(xg1_n64_drafts
  animationmodel.c
  areaexplosion.c
  artworkpanel.c
  beamemitter.c
  beamemitterrender.c
  chaseformation.c
  controllersettings.c
  diagonalbarwipe.c
  collisiontrail.c
  collisiontrailupdate.c
  fadingracestatus.c
  followcamera.c
  framebuffertiles.c
  rearradar.c
  fullracehud.c
  gamescheduler.c
  gamesaveread.c
  levelresources.c
  lensflarerender.c
  lzhufdecode.c
  lzhufbyte.c
  modecategory.c
  modeselection.c
  opponentmarkers.c
  playlistentry.c
  playlistrender.c
  playlistsound.c
  pointlights.c
  preparedtext.c
  proceduralbackground.c
  pooledshotupdate.c
  portalmembrane.c
  portaltransit.c
  postraceresults.c
  racerai.c
  racerphysics.c
  racerreset.c
  racehud.c
  raceviewport.c
  raceconfiguration.c
  raceinit.c
  projectilerender.c
  racershadow.c
  raceprogressstrip.c
  racerimpact.c
  racerlabels.c
  racerimpactrender.c
  raceworker.c
  resultscell.c
  resultsinit.c
  resultsmodel.c
  resultsupdate.c
  scaledglyph.c
  scaledsprite.c
  sceneemitter.c
  shockwaveburst.c
  shotdispatch.c
  speedsiphon.c
  soundeffectupdate.c
  spinningblast.c
  segmentcollision.c
  selectionpanel.c
  selectionpanelrender.c
  scorepickupupdate.c
  styledtext.c
  trackcollisiongeometry.c
  trackpickup.c
  trackmotion.c
  tallracehud.c
  textracehud.c
  textentryrender.c
  textentryupdate.c
  textentrywidget.c
  tournamentresults.c
  tournamentroster.c
  tournamentrosterrender.c
  transitionpattern.c
  tripwire.c
  tripwirerender.c
  twosidedcollision.c
  turnindicator.c
  vehiclepreview.c
  weaponcontrols.c
  weaponrender.c
  weaponupdate.c
  wavingpanelmesh.c
  weaponprojectile.c
  wideracehud.c)
