add_library(xg1_n64 STATIC
  bootstrap.c
  camerasetuphook.c
  controllerpak.c
  controller.c
  controllerpakfont.c
  controllerpakthread.c
  pakdialoginit.c
  font.c
  fontheight.c
  framebuffer.c
  framebuffertransition.c
  frontendexit.c
  frontendstartup.c
  gameoptions.c
  gameoptionspassword.c
  gameoptionsrender.c
  gamesave.c
  graphicsmemory.c
  guidedprojectilesound.c
  hooks.c
  hudvertex.c
  lensflare.c
  lensflarerelease.c
  lighting.c
  pairedlightinit.c
  localization.c
  lzhuf.c
  lzss.c
  matrix.c
  matrixtranslate.c
  pathnode.c
  memory.c
  menu.c
  menuscreenpresent.c
  menuscreencurrent.c
  menuscreenclose.c
  resourceinit.c
  menubackground.c
  menuentry.c
  menuselected.c
  menuhooks.c
  packedgeometry.c
  racerflash.c
  portal.c
  postracenotification.c
  presentation.c
  raceresults.c
  racerweapon.c
  racermodel.c
  racemodeselection.c
  raceprogressionremaining.c
  resource.c
  resourcecompact.c
  resourcehandleallocate.c
  resourcehandleload.c
  resourcestream.c
  resultoutcomeupdate.c
  resultoutcomeinit.c
  scene.c
  sceneanimation.c
  serialevent.c
  scorepickup.c
  sceneplaylist.c
  sceneplaylistrelease.c
  sound.c
  soundslots.c
  spinningeffect.c
  sprite.c
  spritebounds.c
  standaloneanimation.c
  taskthread.c
  racethreadstart.c
  textentry.c
  textentryopen.c
  texturescroll.c
  textureutil.c
  texturequad.c
  tournamentbracket.c
  tournamentbracketinit.c
  trackmovementprobe.c
  trackselection.c
  viewoverlay.c
  vehicleselection.c
  workheapreset.c
  interrupt.c
  mfs.c
  mfsread.c
  pibyte.c
  pibytecopy.c
  pibytefill.c
  romdma.c
  animationslothook.c
  billboardhook.c
  bracketbackgroundload.c
  bracketleafentrants.c
  bracketrelease.c
  decorationscroll.c
  fontend.c
  fontfamily.c
  formationrenderhook.c
  frontendstartuphook.c
  heapcheckpoint.c
  lensflarepoolhook.c
  lzhufresourcebuffer.c
  memcompare.c
  menuentryrelease.c
  menuentryselect.c
  menufadehook.c
  menufocused.c
  menulocalization.c
  pakdialogrelease.c
  pakfilemanagerrelease.c
  pakoperationrenderhook.c
  pakusableport.c
  pibyterangecopy.c
  pibytewrite.c
  piwordcopy.c
  piwordwrite.c
  resourcepermanentalloc.c
  resourcepermanentload.c
  resultscelltext.c
  savepromptstage.c
  scenematrixbuffer.c
  sceneobjectsuccessors.c
  scorecollectible.c
  scorepickupartwork.c
  soundeffectvolume.c
  spatialsoundrequest.c
  spriteaxisscale.c
  trackcollisionhook.c
  transientmessagehooks.c
  runtimeinithook.c
  animatedtriangle.c
  framebufferfoldfade.c
  frontendstartupadvance.c
  lensflarereset.c
  menuclosecountdown.c
  menufocus.c
  menubackgroundrelease.c
  ramwordbytestore.c
  resultnotificationrelease.c
  resultoutcomerelease.c
  resultoutcomerender.c
  tournamentbackgroundhook.c
  tournamentresultsrelease.c
  viewoverlaycolor.c)
target_link_libraries(xg1_n64 PRIVATE xg1_options)
set_property(GLOBAL APPEND PROPERTY XG1_LIBRARIES xg1_n64)

if(CMAKE_CROSSCOMPILING)
  target_sources(xg1_n64 PRIVATE bootcache.s rammain.s startgame.s)
  target_sources(xg1_n64 PRIVATE monitorvectors.s)
  target_sources(xg1_n64 PRIVATE monitorcache.s monitorexception.s monitorvectorcontinuations.s)
  xg1_add_sn64_sources(xg1_n64 monitorstatus.c FUNCTIONS __osGetSR_800762DC __osSetSR_800762E8)
  target_sources(xg1_n64 PRIVATE racermodeldata.c screenflashdata.c vehiclepreviewdata.c)
endif()

if(CMAKE_CROSSCOMPILING AND NOT XG1_LIBDRAGON_BUILD)
  set_source_files_properties(areaexplosion.c PROPERTIES COMPILE_OPTIONS "-fno-cse-follow-jumps")
  set_source_files_properties(areaexplosioncreate.c PROPERTIES COMPILE_OPTIONS "-ffast-math")
  set_source_files_properties(ballisticcreate.c PROPERTIES COMPILE_OPTIONS "-ffast-math")
  set_source_files_properties(projectilecreate.c PROPERTIES COMPILE_OPTIONS "-ffloat-store")
  set_source_files_properties(guidedprojectileupdate.c PROPERTIES
    COMPILE_OPTIONS "-ffast-math;-fno-force-addr")
  set_source_files_properties(audiosnapshot.c PROPERTIES COMPILE_OPTIONS "-fno-schedule-insns")
  set_source_files_properties(audiodmacache.c audiosubmit.c PROPERTIES COMPILE_OPTIONS "-fno-force-addr")
  set_source_files_properties(framebufferprepare.c PROPERTIES COMPILE_OPTIONS "-fno-force-addr")
  set_source_files_properties(trackpickupload.c PROPERTIES COMPILE_OPTIONS "-fno-force-addr")
  set_source_files_properties(collisiontrailupdate.c PROPERTIES COMPILE_OPTIONS "-ffast-math")
  set_source_files_properties(textentrycharacter.c PROPERTIES COMPILE_OPTIONS "-ffast-math")
  set_source_files_properties(choicewidget.c textbutton.c PROPERTIES
    COMPILE_OPTIONS "-fno-force-addr")
  set_source_files_properties(centeredviewportmessage.c PROPERTIES
    COMPILE_OPTIONS "-fno-schedule-insns")
  set_source_files_properties(beamemittercreate.c PROPERTIES COMPILE_OPTIONS "-fno-force-addr")
  set_source_files_properties(expandingflashcreate.c PROPERTIES COMPILE_OPTIONS "-fno-schedule-insns")
  set_source_files_properties(shockwavecreate.c PROPERTIES
    COMPILE_OPTIONS "-ffast-math;-fno-schedule-insns")
  set_source_files_properties(trackplane.c PROPERTIES COMPILE_OPTIONS "-fno-schedule-insns;-Wa,-O00")
  set_source_files_properties(fontwidth.c PROPERTIES COMPILE_OPTIONS "-fno-schedule-insns")
  set_source_files_properties(frontendstartupupdate.c pakworkerstart.c
                              PROPERTIES COMPILE_OPTIONS "-fno-force-addr")
  set_source_files_properties(animationstateadvance.c PROPERTIES
    COMPILE_OPTIONS "-fno-strength-reduce;-fno-force-addr")
  set_source_files_properties(portalnormals.c PROPERTIES COMPILE_OPTIONS "-fno-strength-reduce")
  set_source_files_properties(pakpoll.c PROPERTIES
    COMPILE_OPTIONS "-fno-force-addr;-fno-strength-reduce")
  set_source_files_properties(soundeffectcallbackqueue.c soundeffectqueue.c
                              PROPERTIES COMPILE_OPTIONS "-fno-force-addr")
  set_source_files_properties(soundeffectupdate.c PROPERTIES COMPILE_OPTIONS "-ffast-math")
  set_source_files_properties(musicplayback.c PROPERTIES COMPILE_OPTIONS "-ffast-math")
  set_source_files_properties(lensflareproject.c PROPERTIES COMPILE_OPTIONS "-ffast-math")
  set_source_files_properties(racerimpact.c PROPERTIES COMPILE_OPTIONS "-ffast-math")
  set_source_files_properties(racerreset.c PROPERTIES COMPILE_OPTIONS "-ffast-math")
  set_source_files_properties(segmentcollision.c PROPERTIES COMPILE_OPTIONS "-fno-cse-skip-blocks")
  set_source_files_properties(radialflash.c speedsiphon.c PROPERTIES
    COMPILE_OPTIONS "-ffast-math;-fno-force-addr")
  set_source_files_properties(pathprobeahead.c pathselect.c
                              PROPERTIES COMPILE_OPTIONS "-ffast-math")
  set_source_files_properties(proceduralquadload.c PROPERTIES COMPILE_OPTIONS "-ffast-math")
  set_source_files_properties(racer_start_load.c PROPERTIES COMPILE_OPTIONS "-mmips-as")
  set_source_files_properties(scenebillboardload.c PROPERTIES
    COMPILE_OPTIONS "-ffast-math;-mmips-as")
  set_source_files_properties(monitorcommands.c PROPERTIES COMPILE_OPTIONS "-fno-force-addr")
  set_source_files_properties(monitortransfer.c PROPERTIES COMPILE_OPTIONS "-fno-force-addr")
  set_source_files_properties(lzhufdecode.c PROPERTIES COMPILE_OPTIONS "-fno-force-addr")
  set_source_files_properties(lzhufinit.c PROPERTIES COMPILE_OPTIONS "-fno-force-addr")
  set_source_files_properties(lzhufresourceload.c PROPERTIES COMPILE_OPTIONS "-fno-force-addr")
  set_source_files_properties(lzssdecode.c PROPERTIES COMPILE_OPTIONS "-fno-force-addr")
  set_source_files_properties(lzssresourceload.c PROPERTIES COMPILE_OPTIONS "-fno-force-addr")
  set_source_files_properties(lzssstreambyte.c PROPERTIES COMPILE_OPTIONS "-fno-force-addr")
  set_source_files_properties(romblockheap.c PROPERTIES COMPILE_OPTIONS "-fno-force-addr")
  set_source_files_properties(romdmabuffered.c PROPERTIES
    COMPILE_OPTIONS "-fno-force-addr;-fno-expensive-optimizations")
  set_source_files_properties(spatialsound.c PROPERTIES COMPILE_OPTIONS "-ffast-math")
  set_source_files_properties(continuoussound.c PROPERTIES COMPILE_OPTIONS "-ffast-math")
  set_source_files_properties(tallracehud.c PROPERTIES COMPILE_OPTIONS "-fno-force-addr")
  set_source_files_properties(wideracehud.c PROPERTIES COMPILE_OPTIONS "-fno-force-addr")
  set_source_files_properties(windcallback.c PROPERTIES COMPILE_OPTIONS "-ffast-math")
  set_source_files_properties(objectenginesound.c PROPERTIES COMPILE_OPTIONS "-ffast-math")
  set_source_files_properties(speedometer.c PROPERTIES COMPILE_OPTIONS "-ffast-math")
  set_source_files_properties(turnindicator.c PROPERTIES COMPILE_OPTIONS "-ffast-math")
  set_source_files_properties(racerspeedtext.c PROPERTIES COMPILE_OPTIONS "-ffast-math")
  set_source_files_properties(litparticleupdate.c PROPERTIES COMPILE_OPTIONS "-ffast-math")
  set_source_files_properties(workheapreset.c PROPERTIES COMPILE_OPTIONS "-O1;-fforce-addr")
endif()

if(CMAKE_CROSSCOMPILING AND NOT XG1_LIBDRAGON_BUILD)
  set_source_files_properties(postracesave.c rumbleupdate.c PROPERTIES
    COMPILE_OPTIONS "-fno-expensive-optimizations")
  set_source_files_properties(
    controller.c
    resourcehandleallocate.c
    resourceinit.c
    soundslots.c
    framebuffer.c
    framebuffertransition.c
    frontendexit.c
    frontendstartup.c
    menu.c
    menuscreenpresent.c
    menuscreencurrent.c
    menuscreenclose.c
    menubackground.c
    racermodel.c
    raceresults.c
    racerflash.c
    racemodeselection.c
    resourcestream.c
    lensflare.c
    texturequad.c
    presentation.c
    standaloneanimation.c
    sceneplaylist.c
    sceneplaylistrelease.c
    viewoverlay.c
    animatedtriangle.c
    framebufferfoldfade.c
    frontendstartupadvance.c
    lensflarereset.c
    menuclosecountdown.c
    menufocus.c
    menufocused.c
    menulocalization.c
    menubackgroundrelease.c
    resultnotificationrelease.c
    resultoutcomerelease.c
    resultoutcomerender.c
    resultscelltext.c
    savepromptstage.c
    tournamentbackgroundhook.c
    tournamentresultsrelease.c
    viewoverlaycolor.c
    PROPERTIES
      COMPILE_OPTIONS "-fforce-addr")
  set_source_files_properties(
    fontheight.c
    PROPERTIES
      COMPILE_OPTIONS "-fforce-addr;-fno-schedule-insns")
  set_source_files_properties(
    matrixtranslate.c
    PROPERTIES
      COMPILE_OPTIONS "-fno-schedule-insns;-Wa,-O2")
  set_source_files_properties(
    mfs.c
    ramwordbytestore.c
    PROPERTIES
      COMPILE_OPTIONS "-Wa,-O2")
  set_source_files_properties(sceneemitterload.c PROPERTIES COMPILE_OPTIONS "-ffast-math")
  set_source_files_properties(swaypropupdate.c PROPERTIES
    COMPILE_OPTIONS "-ffast-math")
  set_source_files_properties(closestpathnode.c PROPERTIES
    COMPILE_OPTIONS "-ffast-math")
  set_source_files_properties(spatialsoundlifecycle.c PROPERTIES
    COMPILE_OPTIONS "-fno-force-addr;-fno-schedule-insns")
  set_source_files_properties(enginecallback.c PROPERTIES COMPILE_OPTIONS "-ffast-math")
  set_source_files_properties(trackparticleload.c PROPERTIES COMPILE_OPTIONS "-fno-force-addr")
  set_source_files_properties(raceinterface.c PROPERTIES COMPILE_OPTIONS "-fno-force-addr")
  set_source_files_properties(vehicleselectioninit.c PROPERTIES COMPILE_OPTIONS "-fno-force-addr")
  set_source_files_properties(playlistrender.c PROPERTIES COMPILE_OPTIONS "-ffast-math")
  set_source_files_properties(playlistsound.c PROPERTIES COMPILE_OPTIONS "-ffast-math")
  set_source_files_properties(playlistsoundchannel.c PROPERTIES COMPILE_OPTIONS "-ffast-math")
  set_source_files_properties(tripwire.c PROPERTIES COMPILE_OPTIONS "-ffast-math")
  set_source_files_properties(spinningeffectload.c PROPERTIES COMPILE_OPTIONS "-ffast-math")
  set_source_files_properties(spinningblastupdate.c PROPERTIES COMPILE_OPTIONS "-ffast-math")
  set_source_files_properties(shockwaveburst.c shockwaverender.c PROPERTIES
    COMPILE_OPTIONS "-ffast-math")
  set_source_files_properties(shotdispatch.c PROPERTIES COMPILE_OPTIONS "-ffast-math")
  set_source_files_properties(scorepickupupdate.c PROPERTIES COMPILE_OPTIONS "-ffast-math")
  set_source_files_properties(racerlabels.c PROPERTIES COMPILE_OPTIONS "-ffast-math")
  set_source_files_properties(racerimpactframe.c PROPERTIES COMPILE_OPTIONS "-ffast-math")
  set_source_files_properties(racershadow.c PROPERTIES COMPILE_OPTIONS "-ffast-math")
  set_source_files_properties(fixedorientation.c PROPERTIES COMPILE_OPTIONS "-ffast-math")
  set_source_files_properties(positiontargetframe.c PROPERTIES
    COMPILE_OPTIONS "-ffast-math")
  set_source_files_properties(rotatingbeamupdate.c PROPERTIES
    COMPILE_OPTIONS "-ffast-math;-fno-force-addr")
  set_source_files_properties(lensflareload.c PROPERTIES
    COMPILE_OPTIONS "-fno-schedule-insns;-fno-cse-follow-jumps")
  set_source_files_properties(scatterwipe.c PROPERTIES
    COMPILE_OPTIONS "-fno-rerun-cse-after-loop")
  set_source_files_properties(textentryupdate.c PROPERTIES COMPILE_OPTIONS "-ffast-math")
  set_source_files_properties(fadeoverlay.c PROPERTIES COMPILE_OPTIONS "-ffast-math")
  set_source_files_properties(driversaveread.c PROPERTIES COMPILE_OPTIONS "-fno-cse-follow-jumps")
  set_source_files_properties(
    beamemitter.c
    chaseformation.c
    followcamera.c
    opponentmarkers.c
    pointlights.c
    pooledshotupdate.c
    portaltransit.c
    postraceresults.c
    racerai.c
    racerphysics.c
    raceviewport.c
    rearradar.c
    selectionpanel.c
    trackpickup.c
    trackrecordpreview.c
    weaponprojectile.c
    weaponupdate.c
    PROPERTIES
      COMPILE_OPTIONS "-ffast-math")
  set_source_files_properties(textracehud.c PROPERTIES
    COMPILE_OPTIONS "-ffast-math;-fno-cse-follow-jumps")
endif()

xg1_add_sn64_sources(xg1_n64 FRONTEND_RELEASE 0006 proceduralquadload.c racer_start_load.c
  scenebillboardload.c)

xg1_add_sn64_sources(xg1_n64 ASSEMBLER_RELEASE 2.56
  portalwaves.c
  screenflashdecay.c
  shockwaveburst.c
  opponentmarkers.c)

xg1_add_sn64_sources(xg1_n64
  areaexplosion.c
  menuscreenindex.c
  menuscreeninsert.c
  segmentgrid.c
  twosidedgrid.c
  textbutton.c
  animationslotassign.c
  animationstateadvance.c
  postracesave.c
  soundeffectcallbackqueue.c
  soundeffectqueue.c
  soundeffectupdate.c
  assetpointerrelocate.c
  relocatedlzssasset.c
  uncompressedasset.c
  menusceneanimationload.c
  sceneobjectallocate.c
  finishmenudisplaylist.c
  objectproxsound.c
  objectenginesound.c
  decayingsound.c
  continuoussound.c
  continuoussoundinit.c
  combatobjectsound.c
  racerlapindicator.c
  racerlaptext.c
  racerrumblerequest.c
  rumbleupdate.c
  gameoptionsinit.c
  presentationtextline.c
  trackplane.c
  audiodmarecycle.c
  audiosnapshot.c
  audiosubmit.c
  pakworkerstart.c
  frontendstartupmessage.c
  frontendstartupupdate.c
  lensflarepoolinit.c
  lensflareacquire.c
  lensflareposition.c
  racerspatialsound.c
  racerspatialsoundplay.c
  freeheapcounter.c
  indexedobjectcache.c
  collisioncontact.c
  ambientplaneindexnext.c
  fogplaneindexnext.c
  ambientplaneindexprevious.c
  fogplaneindexprevious.c
  monitorhostrequest.c
  monitorhostcommand.c
  monitorinit.c
  hostfileopen.c
  hostfileclose.c
  hostfilenamerequest.c
  paksaveloadbegin.c
  audiolistenerrange.c
  audiodmacacheinit.c
  romblockheap.c
  pakcapacitybegin.c
  pakstatuspollbegin.c
  pakport.c
  pakportscanbegin.c
  proceduralheat.c
  proceduralheatinit.c
  randomdriftinit.c
  pooledshotsreset.c
  racerspeedtext.c
  hudweaponenergy.c
  racerscoretext.c
  pickupcounttext.c
  racerboostreserve.c
  racercamerainit.c
  speedsiphon.c
  speedsiphoncreate.c
  speedsiphonrender.c
  spreadvolley.c
  paksavewritebegin.c
  musicfadedurations.c
  musicplayback.c
  expanding_flash_update.c
  expandingflashcreate.c
  trackpickupload.c
  trackpickuppoolinit.c
  tournament_results_update.c
  locked_mode_password.c
  combat_effect_list_update.c
  combateffectallocate.c
  combateffectpoolinit.c
  combateffectrender.c
  lockedtrackpassword.c
  textentrykeys.c
  textentryrender.c
  resultnameentry.c
  resultnotification.c
  resultnotificationinit.c
  resultnotificationupdate.c
  vehicleselectioninit.c
  vehicleselectionpanelinit.c
  fontbatchflush.c
  pakdialogsession.c
  racershadow.c
  racershadowcreate.c
  fontbegin.c
  fontload.c
  fontlookup.c
  fontwidth.c
  textentrycharacter.c
  textentryinsert.c
  menusceneinit.c
  menubackgroundinit.c
  pathprobeahead.c
  pathselect.c
  screenflash.c
  proceduralmenuadvance.c
  proceduraltexture.c
  driverprofileinit.c
  impactdamage.c
  racerimpact.c
  racerimpactsound.c
  radialflash.c
  weaponsound.c
  scorerecord.c
  raceconfiguration.c
  racecountdown.c
  racehud.c
  racemodeselectioninit.c
  racemodeconfigtable.c
  scheduledanimationrender.c
  scheduledanimationupdate.c
  shockwavecreate.c
  shockwaverender.c
  shotdispatch.c
  trackflashupdate.c
  cartridgetransferinit.c
  trackpathprobeinit.c
  beamemitterrender.c
  bracketbackground.c
  bracketmatch.c
  bracketscreen.c
  tournamentbranch.c
  racerdetach.c
  framebufferfold.c
  framebufferprepare.c
  pakfilemanagerinit.c
  pakfilemanager.c
  pakfilemanagerrender.c
  racegraphicsbegin.c
  scrollingmesh.c
  menutransition.c
  menustackrender.c
  screenrectangle.c
  monitorcommands.c
  monitortransfer.c
  lzhufinit.c
  lzhufresourceload.c
  lzssdecode.c
  lzssresourceload.c
  lzssstreambyte.c
  pakscan.c
  pakdispatcher.c
  pakpoll.c
  layeredimage.c
  resultsborder.c
  resultsinit.c
  resultsmodel.c
  cheatlabel.c
  elapsedlaptime.c
  scoredigits.c
  positionindicator.c
  namecheatartwork.c
  racercheatbillboard.c
  scorepickuprender.c
  scoredrop.c
  menulocalizationload.c
  menuresources.c
  screenwaving.c
  screenshot.c
  wavingoscillators.c
  wavingpanelinit.c
  wavingpanelrelease.c
  wavingpanelsilhouette.c
  wavingpaneltexture.c
  menuoverlay.c
  menupanel.c
  menuedgegradient.c
  playlistoverlay.c
  animationtransform.c
  animationlight.c
  animationlighting.c
  animationmodel.c
  animatedbillboard.c
  animatedemitter.c
  animatedlensflare.c
  trackselectioninit.c
  trackselectionrender.c
  scenebillboard.c
  articulatedmounts.c
  pakdialogframe.c
  pakerror.c
  pakfilebackdrop.c
  nestedpakdialog.c
  nestedpakfilemanager.c
  pakoperationui.c
  pakdialogrender.c
  orientedquad.c
  triangleparticles.c
  spatialsound.c
  tallracehud.c
  wideracehud.c
  windcallback.c
  spatialsoundplay.c
  heattextureprepare.c
  rotatingbeam.c
  rotatingbeamcreate.c
  guidedprojectilerender.c
  menuquadbatch.c
  menuquaduv.c
  menuquadxy.c
  menuquadxz.c
  speedometer.c
  healthgauge.c
  racerhealthtext.c
  energygauge.c
  expandingflash.c
  racemoderender.c
  menuentryrender.c
  palettedrectangle.c
  swaypropcreate.c
  scrollingquadpair.c
  spinningmesh.c
  playlistinit.c
  chaseformationinit.c
  chaseformationdetach.c
  litparticleupdate.c
  menufade.c
  menuworker.c
  splitscreen.c
  recoveryportal.c
  racerportalupdate.c
  racerreposition.c
  portalrenderracer.c
  portalrendertrack.c
  portalgrid.c
  portalmembrane.c
  portalnormals.c
  portal_membrane_create.c
  countdownsprite.c
  multipartmodel.c
  spriteparticleupdate.c
  sceneemitterupdate.c
  elapsedlaptext.c
  driversavewrite.c
  gamesaveread.c
  gamesavewrite.c
  matrixmultiply.c
  matrixpack.c
  appendwidetext.c
  centeredviewportmessage.c
  pooledshots.c
  weapondisplacement.c
  weaponhud.c
  pathframe.c
  pathresolve.c
  pathclassify.c
  pathweightcompare.c
  spatialfield.c
  vectorfieldnext.c
  vectorfieldprevious.c
  rosterentry.c
  tournamententrantremove.c
  tournamentroster.c
  tournamentrosterinit.c
  tournamentrosterrelease.c
  tournamentrosterrender.c
  animateddirectionalquad.c
  contacteffect.c
  contactorientation.c
  guidedformationcreate.c
  guidedprojectilecreate.c
  guidedprojectileupdate.c
  hingedstripwipe.c
  hostcommand101.c
  litparticlecreate.c
  mainthread.c
  pakcapacity.c
  paklist.c
  scaledsprite.c
  sceneemitterload.c
  sceneobjectload.c
  scheduledanimationload.c
  teleportpair.c
  topbottomwipe.c
  topleftwipe.c
  trackflashrender.c
  trackfog.c
  trackinfluencelink.c
  resultsupdate.c
  trackcategory.c
  trackitem.c
  audioinit.c
  trackselectionupdate.c
  modecategoryitem.c
  modecategoryupdate.c
  resultscascade.c
  spinningeffectrender.c
  swaypropupdate.c
  artworkwidget.c
  finishranking.c
  selectionpanellayout.c
  controllersettings.c
  selectionpanelrender.c
  bracketscreeninput.c
  gameoptionsupdate.c
  presentationload.c
  vehicleselectionrender.c
  vehicleselectionupdate.c
  menuinput.c
  monitorstreamwrite.c
  ambientcolor.c
  raceentrantroster.c
  animationframe.c
  animationframeseek.c
  fading_racer_notification.c
  animationstateinit.c
  monitorstreamread.c
  animationreset.c
  racertriangleupdate.c
  laptimepopup.c
  tournamentresultsinit.c
  racedifficultyitem.c
  racemodeitem.c
  fadingracestatus.c
  entrant_name_result.c
  pakdialogupdate.c
  bootunpack.c
  pakverify.c
  racershadowupdate.c
  directionalquad.c
  sceneemitter.c
  litparticlerender.c
  laprecords.c
  contacteffect_create.c
  menustack.c
  impactinit.c
  racerspatialparameters.c
  weapontrackedsound.c
  weaponaudiblesound.c
  weaponsoundcallback.c
  visiblescene.c
  spriteparticles.c
  animationslotrelease.c
  orderedanimation.c
  scrollingdecoration.c
  scrollingdecorationcreate.c
  racestage.c
  menuquadtexture.c
  paklistqueue.c
  pakdeletequeue.c
  pakdelete.c
  localizedbanner.c
  localizedbannerstart.c
  localizedbannerupdate.c
  closestpathnode.c
  graphicstaskframe.c
  trackpickuprecycle.c
  trackpickuprender.c
  menuentryinit.c
  graphicstasksubmit.c
  trackflashcreate.c
  scorepickupcreate.c
  scorepickupinit.c
  scorepickupupdate.c
  scrollingtrackcreate.c
  scrollingtrackeffect.c
  spatialsoundlifecycle.c
  textentrycheat.c
  enginecallback.c
  randomdrift.c
  spinningblast.c
  spinningblastcreate.c
  spinningblastupdate.c
  trackparticleload.c
  raceinterface.c
  menuentryinput.c
  menunavigation.c
  menuentryupdate.c
  project_point_guarded.c
  resultsrow.c
  resultsrowend.c
  contacteffectupdate.c
  romdmabuffered.c
  romdmaunaligned.c
  lensflareupdate.c
  resultssaveprompt.c
  trackmotion.c
  playlistrender.c
  playlistsound.c
  playlistsoundchannel.c
  transitionpattern.c
  collisiontrail.c
  collisiontrailcreate.c
  racertrianglecreate.c
  spinningeffectload.c
  fixedscaledeuler.c
  fixedslider.c
  fontbatchqueue.c
  racerlabels.c
  racerimpactframe.c
  racerimpactrender.c
  tripwire.c
  tripwirecreate.c
  tripwirerender.c
  turnindicator.c
  lensflareocclusion.c
  fixedorientation.c
  positiontargetframe.c
  rotatingbeamupdate.c
  racertriangleemit.c
  animationbound.c
  lensflareghost.c
  scatterprepare.c
  pakwrite.c
  beamemittercreate.c
  pakread.c
  ballisticcreate.c
  ballisticrender.c
  ballisticupdate.c
  proceduralbackground.c
  audiodmacache.c
  projectileformation.c
  audioframetask.c
  racerrankings.c
  lensflareload.c
  lensflareproject.c
  playlistupdate.c
  pakfilerow.c
  heattextureconvert.c
  trackpickupspawn.c
  trackportalload.c
  bottomrightwipe.c
  scatteredtile.c
  scatterwipe.c
  weaponcontrols.c
  projectilecreate.c
  selectionstats.c
  projectilerender.c
  modeselection.c
  choicewidget.c
  collisiontrailupdate.c
  textentrywidget.c
  defaultsettings.c
  levelrelocate.c
  swayproprender.c
  wavingpanelmesh.c
  raceinit.c
  bracketsubtree.c
  textentryupdate.c
  fullracehud.c
  tournamentresults.c
  racerreset.c
  segmentcollision.c
  lzhufdecode.c
  lzhufbyte.c
  savedpathframe.c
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

xg1_add_sn64_sources(xg1_n64 areaexplosioncreate.c FUNCTIONS
  CreateAreaExplosionWithDebris UpdateAreaExplosionWithDebris)
xg1_add_sn64_sources(xg1_n64 progresspassword.c FUNCTIONS
  EncodeProgressUnlockPassword DecodeProgressUnlockPassword)
xg1_add_sn64_sources(xg1_n64 compoundmount.c FUNCTIONS
  UpdateHalfScaleWeaponMount UpdateCompoundScaleWeaponMount UpdateVerticallySeparatedWeaponMounts)
xg1_add_sn64_sources(xg1_n64 textwrap.c FUNCTIONS
  RenderPreparedTextLine WrapPreparedTextLine)
xg1_add_sn64_sources(xg1_n64 fadeoverlay.c FUNCTIONS
  RenderMenuScreenFadeOverlay BeginFrontendScreenTransition RequestMenuScreenTransition
  TransitionUsingFrontendScreenFactory SetMenuTransitionParameters DrawFullScreenColorOverlay
  DrawDiagonalRotatingBarWipe)
xg1_add_sn64_sources(xg1_n64 selectionpanel.c FUNCTIONS
  HandleVehicleSelectionPreviewSound UpdateVehicleSelectionPanel
  RenderVehicleSelectionModelPreview)
xg1_add_sn64_sources(xg1_n64 racerphysics.c FUNCTIONS
  InitializeRacerAheadAlongTrackPath UpdateRacerPhysicsAndControl)
xg1_add_sn64_sources(xg1_n64 weaponupdate.c FUNCTIONS
  CreateRacerWeaponController UpdateRacerWeaponController RenderRacerWeaponController)

add_subdirectory(libultra)
