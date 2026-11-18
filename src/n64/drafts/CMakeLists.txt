add_library(xg1_n64_drafts STATIC)
target_sources(xg1_n64_drafts PRIVATE camerasetuphook.c monitorvectors.c pakdialoginit.c resourcecompact.c resourcehandleallocate.c resourcehandleload.c)
target_link_libraries(xg1_n64_drafts PRIVATE xg1_options)
set_property(GLOBAL APPEND PROPERTY XG1_LIBRARIES xg1_n64_drafts)

if(CMAKE_CROSSCOMPILING AND NOT XG1_LIBDRAGON_BUILD)
  set_source_files_properties(radialflash.c PROPERTIES COMPILE_OPTIONS "-ffast-math")
  set_source_files_properties(areaexplosion.c PROPERTIES COMPILE_OPTIONS "-fno-cse-follow-jumps")
  set_source_files_properties(playlistrender.c PROPERTIES COMPILE_OPTIONS "-ffast-math")
  set_source_files_properties(postracesave.c PROPERTIES COMPILE_OPTIONS "-fno-expensive-optimizations")
  set_source_files_properties(scenebillboardload.c PROPERTIES
    COMPILE_OPTIONS "-ffast-math;-O1")
  set_source_files_properties(spinningeffectload.c PROPERTIES
    COMPILE_OPTIONS "-ffast-math;-fno-schedule-insns")
  set_source_files_properties(racer_start_load.c PROPERTIES COMPILE_OPTIONS "-O1")
  set_source_files_properties(racerimpactframe.c PROPERTIES COMPILE_OPTIONS "-ffast-math")
  set_source_files_properties(audiosubmit.c PROPERTIES COMPILE_OPTIONS "-fno-force-addr")
  set_source_files_properties(pakpoll.c PROPERTIES
    COMPILE_OPTIONS "-fno-force-addr;-fno-strength-reduce")
  set_source_files_properties(lzssresourceload.c PROPERTIES COMPILE_OPTIONS "-fno-force-addr")
  set_source_files_properties(lzhufresourceload.c PROPERTIES COMPILE_OPTIONS "-fno-force-addr")
  set_source_files_properties(driversaveread.c PROPERTIES COMPILE_OPTIONS "-fno-cse-follow-jumps")
  set_source_files_properties(romdmabuffered.c PROPERTIES
    COMPILE_OPTIONS "-fno-force-addr;-fno-expensive-optimizations")
  set_source_files_properties(selectionpanel.c PROPERTIES COMPILE_OPTIONS "-ffast-math")
  set_source_files_properties(lensflareproject.c PROPERTIES
    COMPILE_OPTIONS "-ffast-math;-fno-expensive-optimizations")
  set_source_files_properties(musicplayback.c PROPERTIES COMPILE_OPTIONS "-ffast-math")
  set_source_files_properties(vehicleselectioninit.c PROPERTIES COMPILE_OPTIONS "-fno-force-addr")
  set_source_files_properties(selectionstats.c PROPERTIES COMPILE_OPTIONS "-fno-strength-reduce")
  set_source_files_properties(pathprobeahead.c PROPERTIES
    COMPILE_OPTIONS "-ffast-math")
  set_source_files_properties(windcallback.c PROPERTIES
    COMPILE_OPTIONS "-ffast-math")
  set_source_files_properties(
    wideracehud.c
    tallracehud.c
    lzhufdecode.c
    lzhufbyte.c
    lzhufinit.c
    lzssdecode.c
    lzssstreambyte.c
    PROPERTIES
      COMPILE_OPTIONS "-fno-force-addr")
  set_source_files_properties(opponentmarkers.c PROPERTIES
    COMPILE_OPTIONS "-fno-force-addr;-fno-rerun-cse-after-loop")
  set_source_files_properties(fixedorientation.c PROPERTIES
    COMPILE_OPTIONS "-ffast-math")
  set_source_files_properties(positiontargetframe.c PROPERTIES
    COMPILE_OPTIONS "-ffast-math")
  set_source_files_properties(rotatingbeamupdate.c PROPERTIES
    COMPILE_OPTIONS "-ffast-math;-fno-force-addr")
  set_source_files_properties(rumbleupdate.c PROPERTIES
    COMPILE_OPTIONS "-fno-expensive-optimizations")
  set_source_files_properties(scatterwipe.c PROPERTIES
    COMPILE_OPTIONS "-fno-rerun-cse-after-loop")
  set_source_files_properties(guidedprojectileupdate.c PROPERTIES
    COMPILE_OPTIONS "-ffast-math;-fno-force-addr")
  set_source_files_properties(
    lensflarerender.c
    sweptcollision.c
    PROPERTIES
      COMPILE_OPTIONS "-fno-expensive-optimizations")
  set_source_files_properties(
    controllersettings.c
    portalnormals.c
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
    areaexplosionupdate.c
    shockwaveburst.c
    spinningblastupdate.c
      playlistsound.c
    racerai.c
    racerphysics.c
    ballisticcreate.c
    continuoussound.c
    racerreset.c
    shotdispatch.c
    soundeffectupdate.c
    raceviewport.c
    scorepickupupdate.c
    collisiontrailupdate.c
    weaponprojectile.c
    beamemitter.c
    pointlights.c
    pooledshotupdate.c
    portaltransit.c
    chaseformation.c
    racerpathplacement.c
    trackpickup.c
    trackrecordpreview.c
    turnindicator.c
    tripwire.c
    racerimpact.c
    racershadow.c
    diagonalbarwipe.c
    speedsiphon.c
    racerlabels.c
    textentrycharacter.c
    PROPERTIES
      COMPILE_OPTIONS "-ffast-math")
  set_source_files_properties(centeredviewportmessage.c PROPERTIES
    COMPILE_OPTIONS "-fno-schedule-insns")
  set_source_files_properties(animationstateadvance.c PROPERTIES COMPILE_OPTIONS "-fno-strength-reduce;-fno-force-addr")
  set_source_files_properties(audiosnapshot.c PROPERTIES COMPILE_OPTIONS "-fno-schedule-insns")
  set_source_files_properties(beamemittercreate.c PROPERTIES COMPILE_OPTIONS "-fno-force-addr;-fno-expensive-optimizations")
  set_source_files_properties(fadeoverlay.c PROPERTIES COMPILE_OPTIONS "-fno-schedule-insns2")
  set_source_files_properties(lensflareload.c PROPERTIES COMPILE_OPTIONS "-fno-schedule-insns;-fno-cse-follow-jumps")
  set_source_files_properties(playlistsound.c PROPERTIES COMPILE_OPTIONS "-ffast-math;-fno-force-addr")
  set_source_files_properties(postraceresults.c PROPERTIES COMPILE_OPTIONS "-ffast-math")
  set_source_files_properties(preparedtext.c PROPERTIES COMPILE_OPTIONS "-fno-rerun-cse-after-loop")
  set_source_files_properties(racertriangleemit.c PROPERTIES COMPILE_OPTIONS "-fno-strength-reduce")
  set_source_files_properties(raceviewport.c PROPERTIES COMPILE_OPTIONS "-ffast-math;-fno-rerun-cse-after-loop")
  set_source_files_properties(rearradar.c PROPERTIES COMPILE_OPTIONS "-ffast-math;-fno-force-addr")
  set_source_files_properties(scorepickupinit.c PROPERTIES COMPILE_OPTIONS "-fno-expensive-optimizations")
  set_source_files_properties(tallracehud.c PROPERTIES COMPILE_OPTIONS "-fno-force-addr;-fno-expensive-optimizations")
  set_source_files_properties(textentryupdate.c PROPERTIES COMPILE_OPTIONS "-ffast-math")
  set_source_files_properties(textracehud.c PROPERTIES COMPILE_OPTIONS "-ffast-math;-fno-expensive-optimizations;-fno-cse-follow-jumps")
  set_source_files_properties(trackpickupload.c PROPERTIES COMPILE_OPTIONS "-fno-force-addr")
  set_source_files_properties(wideracehud.c PROPERTIES COMPILE_OPTIONS "-fno-force-addr;-fno-expensive-optimizations")
endif()

xg1_add_sn64_sources(xg1_n64_drafts shockwaveburst.c FUNCTIONS
  CreateStaggeredShockwaveBurst UpdateStaggeredShockwaveBurst RenderStaggeredShockwaveBurst)
xg1_add_sn64_sources(xg1_n64_drafts selectionpanel.c FUNCTIONS
  HandleVehicleSelectionPreviewSound UpdateVehicleSelectionPanel
  RenderVehicleSelectionModelPreview)
xg1_add_sn64_sources(xg1_n64_drafts
  menulocalizationload.c
  racertriangleemit.c
  animationframe.c
  animationlight.c
  scheduledanimationupdate.c
  heatstyle.c
  heattextureconvert.c
  contacteffectupdate.c
  project_point_guarded.c
  racer_start_load.c
  menuentryinput.c
  menuentryupdate.c
  proceduralheat.c
  fontload.c
  audioframetask.c
  audiodmacache.c
  audiosubmit.c
  uncompressedasset.c
  relocatedlzssasset.c
  assetpointerrelocate.c
  racerrankings.c
  fontbatchqueue.c
  romdmabuffered.c
  romdmaunaligned.c
  cartridgetransferinit.c
  framebufferprepare.c
  audiosnapshot.c
  trackpickupspawn.c
  resultsrow.c
  resultsrowend.c
  modecategoryupdate.c
  pakdelete.c
  pakerror.c
  animationbound.c
  animationslotassign.c
  animationstateadvance.c
  textbutton.c
  resultssaveprompt.c
  menuquadxy.c
  menuquadxz.c
  portalgrid.c
  screenshot.c
  selectionpanellayout.c
  menunavigation.c
  menutransitionbegin.c
  fadeoverlay.c
  topleftwipe.c
  selectionstats.c
  pathprobeahead.c
  fixedslider.c
  windcallback.c
  bottomrightwipe.c
  scatterwipe.c
  scatterprepare.c
  fontlookup.c
  guidedformationcreate.c
  portalnormals.c
  proceduraltexture.c
  pakport.c
  trackportalload.c
  areaexplosioncreate.c
  pakread.c
  pakfilerow.c
  pakfilemanager.c
  pakfilemanagerrender.c
  pakwrite.c
  scatteredtile.c
  animationcamera.c
  animationmodel.c
  areaexplosion.c
  areaexplosionupdate.c
  artworkpanel.c
  ballisticcreate.c
  ballisticrender.c
  ballisticupdate.c
  beamemitter.c
  beamemittercreate.c
  frontendstartupupdate.c
  beamemitterrender.c
  bracketmatch.c
  bracketsubtree.c
  bracketbackground.c
  speedsiphonrender.c
  vehicleselectionupdate.c
  vehicleselectioninit.c
  localizedbanner.c
  musicplayback.c
  portalwaves.c
  resultnotification.c
  trackfog.c
  chaseformation.c
  choicewidget.c
  controllersettings.c
  continuoussound.c
  diagonalbarwipe.c
  driversavewrite.c
  driversaveread.c
  racerpathplacement.c
  projectileformation.c
  projectilecreate.c
  collisiontrail.c
  collisiontrailcreate.c
  collisiontrailupdate.c
  fixedorientation.c
  fixedscaledeuler.c
  followcamera.c
  framebuffertiles.c
  rearradar.c
  fullracehud.c
  gamescheduler.c
  guidedprojectileupdate.c
  gamesaveread.c
  hingedstripwipe.c
  levelrelocate.c
  levelresources.c
  lensflarerender.c
  lensflareproject.c
  lensflareload.c
  lensflareupdate.c
  scenebillboardload.c
  lensflareghost.c
  lzhufdecode.c
  lzhufbyte.c
  lzhufinit.c
  lzssdecode.c
  lzssresourceload.c
  lzhufresourceload.c
  lzssstreambyte.c
  modecategory.c
  menupanel.c
  menuquaduv.c
  modeselection.c
  racemodeitem.c
  opponentmarkers.c
  orderedanimation.c
  pickupqueue.c
  pathresolve.c
  pakdispatcher.c
  pakpoll.c
  postracesave.c
  playlistentry.c
  playlistrender.c
  playlistsound.c
  playlistsoundchannel.c
  playlistupdate.c
  pointlights.c
  positiontargetframe.c
  preparedtext.c
  proceduralbackground.c
  pooledshotupdate.c
  portalmembrane.c
  portaltransit.c
  postraceresults.c
  racerai.c
  pathweightcompare.c
  racerphysics.c
  racerreset.c
  racertrianglecreate.c
  racerreposition.c
  racehud.c
  radialflash.c
  racecountdown.c
  raceviewport.c
  raceconfiguration.c
  raceinit.c
  racercamerainit.c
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
  scaledglyph.c
  shotdispatch.c
  speedsiphon.c
  soundeffectupdate.c
  soundeffectqueue.c
  soundeffectcallbackqueue.c
  spinningblast.c
  spinningeffectload.c
  spinningblastupdate.c
  menufade.c
  defaultsettings.c
  rotatingbeamupdate.c
  rumbleupdate.c
  segmentcollision.c
  segmentgrid.c
  scorepickupupdate.c
  spatialfield.c
  swayproprender.c
  sweptcollision.c
  tripwirecreate.c
  racerimpactframe.c
  styledtext.c
  appendwidetext.c
  trackcollisiongeometry.c
  trackcategory.c
  workheapreset.c
  trackselectioninit.c
  scorepickupinit.c
  menubackgroundinit.c
  lensflareocclusion.c
  scrollingdecoration.c
  scrollingtrackcreate.c
  spreadvolley.c
  racerportalupdate.c
  trackpickup.c
  trackrecordpreview.c
  trackpickupload.c
  trackpickuprender.c
  trackmotion.c
  tallracehud.c
  topbottomwipe.c
  textracehud.c
  centeredviewportmessage.c
  textentryrender.c
  textentrycharacter.c
  textentryupdate.c
  textentrywidget.c
  tournamentresults.c
  tournamentroster.c
  tournamentrosterrender.c
  transitionpattern.c
  tripwire.c
  tripwirerender.c
  twosidedcollision.c
  twosidedgrid.c
  turnindicator.c
  weaponcontrols.c
  weaponrender.c
  weaponupdate.c
  wavingpanelmesh.c
  wavingpanelsilhouette.c
  wavingoscillators.c
  weaponprojectile.c
  wideracehud.c)
