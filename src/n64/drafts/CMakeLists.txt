add_library(xg1_n64_drafts STATIC)
target_sources(xg1_n64_drafts PRIVATE camerasetuphook.c monitorvectors.c pakdialoginit.c resourcecompact.c resourcehandleallocate.c resourcehandleload.c)
target_link_libraries(xg1_n64_drafts PRIVATE xg1_options)
set_property(GLOBAL APPEND PROPERTY XG1_LIBRARIES xg1_n64_drafts)

if(CMAKE_CROSSCOMPILING AND NOT XG1_LIBDRAGON_BUILD)
  set_source_files_properties(vehiclepreview.c PROPERTIES COMPILE_OPTIONS "-ffast-math")
  set_source_files_properties(scrollingtrackcreate.c PROPERTIES COMPILE_OPTIONS "-fno-schedule-insns")
  set_source_files_properties(lensflareload.c PROPERTIES COMPILE_OPTIONS "-fno-schedule-insns")
  set_source_files_properties(scenebillboardload.c PROPERTIES
    COMPILE_OPTIONS "-ffast-math;-O1")
  set_source_files_properties(animationstateadvance.c PROPERTIES COMPILE_OPTIONS "-fno-strength-reduce")
  set_source_files_properties(spinningeffectload.c PROPERTIES
    COMPILE_OPTIONS "-ffast-math;-fno-schedule-insns")
  set_source_files_properties(racer_start_load.c PROPERTIES COMPILE_OPTIONS "-O1")
  set_source_files_properties(racerimpactframe.c PROPERTIES COMPILE_OPTIONS "-ffast-math")
  set_source_files_properties(audiosubmit.c PROPERTIES COMPILE_OPTIONS "-fno-force-addr")
  set_source_files_properties(pakpoll.c PROPERTIES
    COMPILE_OPTIONS "-fno-force-addr;-fno-strength-reduce")
  set_source_files_properties(beamemittercreate.c PROPERTIES COMPILE_OPTIONS "-fno-force-addr")
  set_source_files_properties(lzssresourceload.c PROPERTIES COMPILE_OPTIONS "-fno-force-addr")
  set_source_files_properties(lzhufresourceload.c PROPERTIES COMPILE_OPTIONS "-fno-force-addr")
  set_source_files_properties(trackparticleload.c PROPERTIES
    COMPILE_OPTIONS "-fno-force-addr;-fno-schedule-insns")
  set_source_files_properties(fontbatchqueue.c PROPERTIES
    COMPILE_OPTIONS "-fno-expensive-optimizations")
  set_source_files_properties(romdmabuffered.c PROPERTIES
    COMPILE_OPTIONS "-fno-force-addr;-fno-expensive-optimizations")
  set_source_files_properties(vehiclepreviewsound.c PROPERTIES COMPILE_OPTIONS "-ffast-math")
  set_source_files_properties(lensflareproject.c PROPERTIES
    COMPILE_OPTIONS "-ffast-math;-fno-expensive-optimizations")
  set_source_files_properties(musicplayback.c PROPERTIES COMPILE_OPTIONS "-ffast-math")
  set_source_files_properties(sceneemitterload.c PROPERTIES COMPILE_OPTIONS "-ffast-math")
  set_source_files_properties(vehicleselectioninit.c PROPERTIES COMPILE_OPTIONS "-fno-force-addr")
  set_source_files_properties(enginecallback.c PROPERTIES COMPILE_OPTIONS "-ffast-math")
  set_source_files_properties(selectionstats.c PROPERTIES COMPILE_OPTIONS "-fno-strength-reduce")
  set_source_files_properties(pathprobeahead.c PROPERTIES
    COMPILE_OPTIONS "-ffast-math")
  set_source_files_properties(closestpathnode.c PROPERTIES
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
  set_source_files_properties(swaypropupdate.c PROPERTIES
    COMPILE_OPTIONS "-ffast-math")
  set_source_files_properties(rotatingbeamupdate.c PROPERTIES
    COMPILE_OPTIONS "-ffast-math;-fno-force-addr")
  set_source_files_properties(rumbleupdate.c PROPERTIES
    COMPILE_OPTIONS "-fno-expensive-optimizations")
  set_source_files_properties(scatterwipe.c PROPERTIES
    COMPILE_OPTIONS "-fno-rerun-cse-after-loop")
  set_source_files_properties(spatialsoundlifecycle.c PROPERTIES
    COMPILE_OPTIONS "-fno-force-addr;-fno-schedule-insns")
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
    spinningblastupdate.c
    shockwaveupdate.c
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
    weaponupdate.c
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
  set_source_files_properties(
    rearradar.c
    PROPERTIES
      COMPILE_OPTIONS "-ffast-math;-fno-force-addr;-fno-rerun-cse-after-loop")
  set_source_files_properties(
    textracehud.c
    PROPERTIES
      COMPILE_OPTIONS "-ffast-math;-fno-expensive-optimizations")
  set_source_files_properties(centeredviewportmessage.c PROPERTIES
    COMPILE_OPTIONS "-fno-schedule-insns")
endif()

xg1_add_sn64_sources(xg1_n64_drafts
  animationslotrelease.c
  menulocalizationload.c
  bootunpack.c
  racertriangleemit.c
  animationframe.c
  animationlight.c
  scheduledanimationupdate.c
  heatstyle.c
  heattextureconvert.c
  graphicstasksubmit.c
  graphicstaskframe.c
  contacteffectupdate.c
  project_point_guarded.c
  entrant_name_result.c
  racer_start_load.c
  fading_racer_notification.c
  contacteffect_create.c
  menuentryinput.c
  menuentryinit.c
  menuentryupdate.c
  proceduralheat.c
  fontload.c
  gameoptionsupdate.c
  audioframetask.c
  audiodmacache.c
  audiosubmit.c
  randomdrift.c
  impactinit.c
  uncompressedasset.c
  relocatedlzssasset.c
  assetpointerrelocate.c
  racerrankings.c
  screenflashdecay.c
  racedifficultyitem.c
  fontbatchqueue.c
  romdmabuffered.c
  romdmaunaligned.c
  cartridgetransferinit.c
  framebufferprepare.c
  audiosnapshot.c
  trackpickupspawn.c
  trackpickuprecycle.c
  resultsrow.c
  resultsrowend.c
  modecategoryupdate.c
  pakdelete.c
  pakerror.c
  animationbound.c
  animationslotassign.c
  animationframeseek.c
  animationstateadvance.c
  animationstateinit.c
  textbutton.c
  resultssaveprompt.c
  animateddirectionalquad.c
  menuquadxy.c
  menuquadxz.c
  laptimepopup.c
  presentationload.c
  portalgrid.c
  screenshot.c
  selectionpanellayout.c
  menuinput.c
  menunavigation.c
  menustack.c
  menutransitionbegin.c
  fadeoverlay.c
  pakdialogupdate.c
  pakdeletequeue.c
  paklistqueue.c
  enginecallback.c
  litparticlerender.c
  litparticlecreate.c
  topleftwipe.c
  teleportpair.c
  selectionstats.c
  pathprobeahead.c
  fixedslider.c
  windcallback.c
  bottomrightwipe.c
  sceneobjectload.c
  sceneemitterload.c
  scatterwipe.c
  scatterprepare.c
  fontlookup.c
  paklist.c
  pakcapacity.c
  guidedformationcreate.c
  guidedprojectilecreate.c
  portalnormals.c
  mainthread.c
  proceduraltexture.c
  pakport.c
  trackflashrender.c
  trackflashcreate.c
  trackportalload.c
  areaexplosioncreate.c
  shockwavecreate.c
  pakread.c
  pakfilerow.c
  laprecords.c
  pakfilemanager.c
  pakfilemanagerrender.c
  finishranking.c
  pakwrite.c
  contacteffect.c
  contactorientation.c
  scatteredtile.c
  animationcamera.c
  animationmodel.c
  areaexplosion.c
  areaexplosionupdate.c
  artworkpanel.c
  artworkwidget.c
  audioinit.c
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
  bracketscreeninput.c
  ambientcolor.c
  speedsiphonrender.c
  vehicleselectionupdate.c
  vehicleselectioninit.c
  vehicleselectionrender.c
  vehiclepreviewsound.c
  localizedbanner.c
  localizedbannerstart.c
  localizedbannerupdate.c
  hostcommand101.c
  monitorstreamwrite.c
  monitorstreamread.c
  musicplayback.c
  menuscreenrequest.c
  menufactoryrequest.c
  pakverify.c
  portalwaves.c
  resultnotification.c
  resultscascade.c
  trackfog.c
  chaseformation.c
  choicewidget.c
  controllersettings.c
  continuoussound.c
  diagonalbarwipe.c
  directionalquad.c
  driversavewrite.c
  driversaveread.c
  racerpathplacement.c
  projectileformation.c
  projectilecreate.c
  collisiontrail.c
  collisiontrailcreate.c
  collisiontrailupdate.c
  fadingracestatus.c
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
  menuscreenlookup.c
  menuquaduv.c
  menuquadtexture.c
  modeselection.c
  racemodeitem.c
  racestage.c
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
  closestpathnode.c
  pathweightcompare.c
  racerphysics.c
  racerspatialsound.c
  racerspatialparameters.c
  racershadowupdate.c
  racerreset.c
  racertrianglecreate.c
  racertriangleupdate.c
  racerreposition.c
  racehud.c
  radialflash.c
  racecountdown.c
  raceinterface.c
  raceviewport.c
  raceconfiguration.c
  raceentrantroster.c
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
  resultsupdate.c
  scaledglyph.c
  scaledsprite.c
  sceneemitter.c
  shockwaveburst.c
  shockwaveupdate.c
  shotdispatch.c
  speedsiphon.c
  soundeffectupdate.c
  soundeffectqueue.c
  soundeffectcallbackqueue.c
  spinningblast.c
  spinningblastcreate.c
  spinningeffectrender.c
  spinningeffectload.c
  spinningblastupdate.c
  menufade.c
  defaultsettings.c
  modecategoryitem.c
  rotatingbeamupdate.c
  rumbleupdate.c
  segmentcollision.c
  segmentgrid.c
  selectionpanel.c
  selectionpanelrender.c
  scorepickupupdate.c
  spatialfield.c
  spatialsoundlifecycle.c
  swayproprender.c
  swaypropupdate.c
  sweptcollision.c
  tripwirecreate.c
  racerimpactframe.c
  scheduledanimationload.c
  spriteparticles.c
  styledtext.c
  appendwidetext.c
  trackcollisiongeometry.c
  trackcategory.c
  trackinfluencelink.c
  workheapreset.c
  trackitem.c
  trackselectionupdate.c
  trackselectioninit.c
  scorepickupinit.c
  scorepickupcreate.c
  menubackgroundinit.c
  menuinsert.c
  lensflareocclusion.c
  animationreset.c
  scrollingdecoration.c
  scrollingdecorationcreate.c
  scrollingtrackeffect.c
  scrollingtrackcreate.c
  spreadvolley.c
  racerportalupdate.c
  trackpickup.c
  trackrecordpreview.c
  trackpickupload.c
  trackparticleload.c
  trackpickuprender.c
  trackmotion.c
  tallracehud.c
  topbottomwipe.c
  textracehud.c
  centeredviewportmessage.c
  textentryrender.c
  textentrycharacter.c
  textentryupdate.c
  textentrycheat.c
  textentrywidget.c
  tournamentresults.c
  tournamentresultsinit.c
  tournamentroster.c
  tournamentrosterrender.c
  transitionpattern.c
  tripwire.c
  tripwirerender.c
  twosidedcollision.c
  twosidedgrid.c
  turnindicator.c
  vehiclepreview.c
  visiblescene.c
  weaponcontrols.c
  weaponsoundcallback.c
  weaponaudiblesound.c
  weapontrackedsound.c
  weaponrender.c
  weaponupdate.c
  wavingpanelmesh.c
  wavingpanelsilhouette.c
  wavingoscillators.c
  weaponprojectile.c
  wideracehud.c)
