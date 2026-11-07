add_library(xg1 OBJECT common/bezierbuild.c n64/bootstrap.c common/checksum.c n64/controllerpak.c
                      n64/controller.c n64/controllerpakfont.c
                      n64/controllerpakthread.c n64/font.c
                      n64/fontheight.c
                      n64/framebuffer.c n64/framebuffertransition.c n64/frontendexit.c
                      n64/frontendstartup.c n64/gameoptions.c n64/gamesave.c
                      n64/graphicsmemory.c n64/hooks.c n64/hudvertex.c
                      n64/hudweaponenergy.c
                      n64/lensflare.c n64/lighting.c n64/localization.c
                      n64/lzhuf.c n64/lzss.c
                      common/memfill.c
                      n64/matrix.c n64/matrixrotate.c n64/matrixtranslate.c
                      n64/memory.c common/memorymove.c n64/menu.c n64/resourceinit.c
                      n64/menubackground.c n64/menuentry.c n64/menuhooks.c
                      n64/packedgeometry.c n64/racerflash.c
                      n64/portal.c n64/presentation.c n64/raceresults.c n64/racerweapon.c
                      n64/racermodel.c n64/racemodeselection.c common/random.c common/randomnext.c
                      n64/resource.c n64/resourcestream.c
                      n64/scene.c n64/sceneanimation.c n64/scenehooks.c n64/serialevent.c
                      n64/scorepickup.c n64/sceneplaylist.c n64/sceneplaylistrelease.c
                      n64/sound.c n64/soundslots.c n64/spinningeffect.c
                      n64/sprite.c common/stringutil.c
                      n64/standaloneanimation.c n64/taskthread.c n64/textentry.c
                      n64/texturescroll.c n64/textureutil.c n64/texturequad.c
                      n64/tournamentbracket.c n64/trackselection.c n64/viewoverlay.c
                      common/vector.c common/vectordouble.c
                      n64/vehicleselection.c common/wideformat.c
                      common/widestring.c
                      n64/libultra/audio/sequence.c n64/libultra/audio/physicalvoice.c
                      common/libultra/gu/sqrt.c n64/libultra/vi/vigetcontext.c
                      n64/interrupt.c n64/mfs.c n64/mfsread.c n64/pibyte.c n64/pibytecopy.c
                      n64/pibytefill.c
                      n64/romdma.c)
if(CMAKE_CROSSCOMPILING)
  target_sources(xg1 PRIVATE n64/racermodeldata.c n64/vehiclepreviewdata.c)
  find_program(XG1_R4300_AS NAMES as
               PATHS "${PROJECT_SOURCE_DIR}/.wiswa-ci/toolchains/binutils-2.9.5"
               NO_DEFAULT_PATH REQUIRED)
  get_filename_component(r4300_binutils "${XG1_R4300_AS}" DIRECTORY)
  set_source_files_properties(n64/hudweaponenergy.c PROPERTIES COMPILE_OPTIONS
    "-B${r4300_binutils}/;-Wa,-mcpu=4300,-mips2,-32")
  set_source_files_properties(common/bezierbuild.c PROPERTIES COMPILE_OPTIONS "-mcpu=r4000")
  set_source_files_properties(n64/controller.c PROPERTIES COMPILE_OPTIONS "-fforce-addr")
  set_source_files_properties(n64/resourceinit.c PROPERTIES COMPILE_OPTIONS "-fforce-addr")
  set_source_files_properties(n64/soundslots.c PROPERTIES COMPILE_OPTIONS "-fforce-addr")
  set_source_files_properties(n64/framebuffer.c
                              n64/framebuffertransition.c n64/frontendexit.c
                              n64/frontendstartup.c n64/menu.c n64/menubackground.c
                              n64/racermodel.c
                              n64/raceresults.c n64/racerflash.c n64/racemodeselection.c
                              n64/resourcestream.c n64/lensflare.c n64/texturequad.c
                              n64/presentation.c n64/standaloneanimation.c
                              n64/sceneplaylist.c n64/sceneplaylistrelease.c
                              PROPERTIES COMPILE_OPTIONS "-fforce-addr")
  set_source_files_properties(n64/libultra/audio/sequence.c PROPERTIES COMPILE_OPTIONS "-Wa,-O2")
  set_source_files_properties(n64/fontheight.c
                              PROPERTIES COMPILE_OPTIONS "-fforce-addr;-fno-schedule-insns")
  set_source_files_properties(n64/viewoverlay.c
                              PROPERTIES COMPILE_OPTIONS "-fforce-addr")
  set_source_files_properties(n64/matrixtranslate.c
                              PROPERTIES COMPILE_OPTIONS "-fno-schedule-insns;-Wa,-O2")
  set_source_files_properties(n64/matrixrotate.c PROPERTIES COMPILE_OPTIONS "-Wa,-O00")
  set_source_files_properties(common/libultra/gu/sqrt.c PROPERTIES COMPILE_OPTIONS "-ffast-math;-Wa,-O2")
  set_source_files_properties(n64/libultra/vi/vigetcontext.c PROPERTIES COMPILE_OPTIONS "-Wa,-O2")
  set_source_files_properties(n64/mfs.c PROPERTIES COMPILE_OPTIONS "-Wa,-O2")
  set_source_files_properties(common/wideformat.c PROPERTIES COMPILE_OPTIONS "-fforce-addr;-Wa,-O2")
  set_source_files_properties(common/vector.c PROPERTIES COMPILE_OPTIONS "-ffast-math")
  set_source_files_properties(common/vectordouble.c
                              PROPERTIES COMPILE_OPTIONS "-ffast-math;-fno-delayed-branch")
  set_source_files_properties(common/randomnext.c PROPERTIES COMPILE_OPTIONS "-fforce-addr;-Wa,-O2")
endif()
target_include_directories(xg1 PUBLIC "${CMAKE_CURRENT_SOURCE_DIR}"
                                    "${CMAKE_CURRENT_SOURCE_DIR}/n64/libultra/include"
                                    "${CMAKE_CURRENT_SOURCE_DIR}/common/libultra/include"
                                    "${CMAKE_CURRENT_SOURCE_DIR}/n64"
                                    "${CMAKE_CURRENT_SOURCE_DIR}/common"
                                    "${CMAKE_CURRENT_SOURCE_DIR}/n64/drafts"
                                    "${CMAKE_CURRENT_SOURCE_DIR}/common/drafts"
                                    "${CMAKE_CURRENT_SOURCE_DIR}/n64/libultra/drafts/audio")

add_library(xg1_sn64 OBJECT n64/gamesavewrite.c n64/matrixmultiply.c n64/matrixpack.c n64/pooledshots.c n64/weapondisplacement.c
                           n64/drafts/animationmodel.c common/drafts/animationorientation.c n64/drafts/areaexplosion.c
                           n64/drafts/artworkpanel.c n64/drafts/beamemitter.c n64/drafts/beamemitterrender.c n64/drafts/chaseformation.c
                           n64/drafts/controllersettings.c n64/drafts/collisiontrail.c
                           n64/drafts/fadingracestatus.c n64/drafts/followcamera.c n64/drafts/fullracehud.c n64/drafts/gamescheduler.c
                           n64/drafts/gamesaveread.c n64/drafts/levelresources.c n64/drafts/lensflarerender.c n64/drafts/lzhufdecode.c n64/drafts/modecategory.c n64/drafts/modeselection.c
                           n64/pathframe.c n64/drafts/playlistentry.c n64/drafts/playlistrender.c n64/drafts/playlistsound.c n64/drafts/pointlights.c n64/drafts/pooledshotupdate.c n64/drafts/portaltransit.c n64/drafts/postraceresults.c
                           n64/drafts/racerai.c n64/drafts/racerphysics.c n64/drafts/racehud.c n64/drafts/raceviewport.c
                           n64/drafts/raceconfiguration.c n64/drafts/raceinit.c n64/drafts/projectilerender.c n64/drafts/racershadow.c
                           n64/drafts/raceprogressstrip.c n64/drafts/racerimpact.c
                           n64/drafts/raceworker.c n64/drafts/resultscell.c n64/drafts/resultsinit.c n64/drafts/resultsmodel.c n64/drafts/resultsupdate.c
                           n64/drafts/scaledglyph.c n64/drafts/scaledsprite.c n64/drafts/shockwaveburst.c n64/drafts/shotdispatch.c n64/drafts/soundeffectupdate.c n64/drafts/spinningblast.c
                           n64/drafts/segmentcollision.c n64/drafts/selectionpanel.c n64/drafts/selectionpanelrender.c n64/drafts/scorepickupupdate.c
                           n64/drafts/trackcollisiongeometry.c n64/drafts/trackpickup.c n64/drafts/trackmotion.c
                           n64/drafts/tallracehud.c n64/drafts/textracehud.c n64/drafts/textentryupdate.c n64/drafts/textentrywidget.c n64/drafts/tournamentresults.c
                           n64/drafts/transitionpattern.c n64/drafts/tripwire.c n64/drafts/tripwirerender.c n64/drafts/twosidedcollision.c
                           n64/drafts/vehiclepreview.c n64/drafts/weaponcontrols.c n64/drafts/weaponrender.c n64/drafts/weaponupdate.c
                           n64/drafts/wavingpanelmesh.c n64/drafts/weaponprojectile.c n64/drafts/wideracehud.c)
target_include_directories(xg1_sn64 PRIVATE "${CMAKE_CURRENT_SOURCE_DIR}"
                                          "${CMAKE_CURRENT_SOURCE_DIR}/n64"
                                          "${CMAKE_CURRENT_SOURCE_DIR}/common"
                                          "${CMAKE_CURRENT_SOURCE_DIR}/n64/drafts"
                                          "${CMAKE_CURRENT_SOURCE_DIR}/common/drafts"
                                          "${CMAKE_CURRENT_SOURCE_DIR}/n64/libultra/include"
                                          "${CMAKE_CURRENT_SOURCE_DIR}/common/libultra/include")
if(CMAKE_CROSSCOMPILING)
  set_source_files_properties(n64/drafts/wideracehud.c PROPERTIES COMPILE_OPTIONS "-fno-force-addr")
  set_source_files_properties(n64/drafts/tallracehud.c PROPERTIES COMPILE_OPTIONS "-fno-force-addr")
  set_source_files_properties(n64/drafts/lzhufdecode.c PROPERTIES COMPILE_OPTIONS
    "-fno-force-addr")
  set_source_files_properties(n64/drafts/lensflarerender.c PROPERTIES COMPILE_OPTIONS
    "-fno-expensive-optimizations")
  set_source_files_properties(n64/drafts/controllersettings.c n64/drafts/modecategory.c
                              PROPERTIES COMPILE_OPTIONS
    "-fno-strength-reduce")
  set_source_files_properties(n64/drafts/segmentcollision.c PROPERTIES COMPILE_OPTIONS
    "-fno-cse-skip-blocks")
  set_source_files_properties(n64/drafts/gamescheduler.c PROPERTIES COMPILE_OPTIONS
    "-fno-force-addr;-fno-expensive-optimizations")
  set_property(TARGET xg1_sn64 PROPERTY C_COMPILER_LAUNCHER
    "${PROJECT_SOURCE_DIR}/.sbclaude-venv/bin/python;${PROJECT_SOURCE_DIR}/tools/sn64.py")
  target_compile_options(xg1_sn64 PRIVATE -mcpu=4000 -fforce-addr)
  set_source_files_properties(n64/drafts/followcamera.c n64/drafts/playlistsound.c n64/drafts/racerai.c n64/drafts/racerphysics.c n64/drafts/shotdispatch.c n64/drafts/soundeffectupdate.c
                              n64/drafts/raceviewport.c n64/drafts/scorepickupupdate.c n64/drafts/weaponupdate.c n64/drafts/weaponprojectile.c
                              n64/drafts/beamemitter.c n64/drafts/pointlights.c n64/drafts/pooledshotupdate.c n64/drafts/portaltransit.c n64/drafts/chaseformation.c n64/drafts/trackpickup.c n64/drafts/tripwire.c n64/drafts/racerimpact.c n64/drafts/racershadow.c
                              PROPERTIES COMPILE_OPTIONS "-ffast-math")
  set_source_files_properties(n64/drafts/textracehud.c PROPERTIES COMPILE_OPTIONS
    "-ffast-math;-fno-expensive-optimizations")
  set_property(SOURCE n64/gamesavewrite.c n64/matrixmultiply.c n64/matrixpack.c n64/pooledshots.c n64/weapondisplacement.c
                      n64/drafts/animationmodel.c common/drafts/animationorientation.c n64/drafts/areaexplosion.c
                      n64/drafts/artworkpanel.c n64/drafts/beamemitter.c n64/drafts/beamemitterrender.c n64/drafts/chaseformation.c
                      n64/drafts/controllersettings.c n64/drafts/collisiontrail.c
                      n64/drafts/fadingracestatus.c n64/drafts/followcamera.c n64/drafts/fullracehud.c n64/drafts/gamescheduler.c
                      n64/drafts/gamesaveread.c n64/drafts/levelresources.c n64/drafts/lensflarerender.c n64/drafts/lzhufdecode.c n64/drafts/modecategory.c n64/drafts/modeselection.c
                      n64/pathframe.c n64/drafts/playlistentry.c n64/drafts/playlistrender.c n64/drafts/playlistsound.c n64/drafts/pointlights.c n64/drafts/pooledshotupdate.c n64/drafts/portaltransit.c n64/drafts/postraceresults.c
                      n64/drafts/racerai.c n64/drafts/racerphysics.c n64/drafts/racehud.c n64/drafts/raceviewport.c
                      n64/drafts/raceconfiguration.c n64/drafts/raceinit.c n64/drafts/projectilerender.c n64/drafts/racershadow.c
                      n64/drafts/raceprogressstrip.c n64/drafts/racerimpact.c
                      n64/drafts/raceworker.c n64/drafts/resultscell.c n64/drafts/resultsinit.c n64/drafts/resultsmodel.c n64/drafts/resultsupdate.c
                      n64/drafts/scaledglyph.c n64/drafts/scaledsprite.c n64/drafts/shockwaveburst.c n64/drafts/shotdispatch.c n64/drafts/soundeffectupdate.c n64/drafts/spinningblast.c
                      n64/drafts/segmentcollision.c n64/drafts/selectionpanel.c n64/drafts/selectionpanelrender.c n64/drafts/scorepickupupdate.c
                      n64/drafts/trackcollisiongeometry.c n64/drafts/trackpickup.c n64/drafts/trackmotion.c
                      n64/drafts/tallracehud.c n64/drafts/textracehud.c n64/drafts/textentryupdate.c n64/drafts/textentrywidget.c n64/drafts/tournamentresults.c
                      n64/drafts/transitionpattern.c n64/drafts/tripwire.c n64/drafts/tripwirerender.c n64/drafts/twosidedcollision.c
                      n64/drafts/vehiclepreview.c n64/drafts/weaponcontrols.c n64/drafts/weaponrender.c n64/drafts/weaponupdate.c
                      n64/drafts/wavingpanelmesh.c n64/drafts/weaponprojectile.c n64/drafts/wideracehud.c
    APPEND PROPERTY OBJECT_DEPENDS
    "${PROJECT_SOURCE_DIR}/tools/sn64.py")
endif()
add_dependencies(xg1 xg1_sn64)

set(ido_sources n64/libultra/drafts/audio/cspmidimsg.c n64/libultra/drafts/audio/seqmidimsg.c n64/libultra/audio/allocparam.c
                n64/libultra/audio/auxbusnew.c n64/libultra/audio/auxbuspull.c
                n64/libultra/audio/busparam.c
                n64/libultra/audio/close.c n64/libultra/audio/copy.c
                n64/libultra/audio/cspplay.c n64/libultra/audio/csppostnext.c
                n64/libultra/audio/cspsetbank.c n64/libultra/audio/cspsetchlpriority.c
                n64/libultra/audio/cspsetseq.c n64/libultra/audio/cspsetvol.c n64/libultra/audio/cspstop.c
                n64/libultra/audio/cseqgetloc.c n64/libultra/audio/cseqsetloc.c
                n64/libultra/audio/envmixernew.c n64/libultra/audio/envmixerparam.c
                n64/libultra/audio/evtqflush.c n64/libultra/audio/evtqnew.c n64/libultra/audio/evtqnext.c
                n64/libultra/audio/filternew.c
                n64/libultra/audio/freeparam.c n64/libultra/audio/fxparam.c n64/libultra/audio/fxmodulation.c
                n64/libultra/audio/fxlowpass.c
                n64/libultra/audio/loadnew.c
                n64/libultra/audio/heapalloc.c n64/libultra/audio/heapinit.c n64/libultra/audio/init.c
                n64/libultra/audio/initchanstate.c
                n64/libultra/audio/initfrombank.c
                n64/libultra/audio/link.c n64/libultra/audio/lookupvoice.c
                n64/libultra/audio/lookupsoundquick.c
                n64/libultra/audio/mainbusnew.c n64/libultra/audio/mapvoice.c
                n64/libultra/audio/resetperfchanstate.c n64/libultra/audio/resamplenew.c
                n64/libultra/audio/resampleparam.c
                n64/libultra/audio/savenew.c n64/libultra/audio/saveparam.c n64/libultra/audio/savepull.c
                n64/libultra/audio/seqfilenew.c n64/libultra/audio/setchannelinstrument.c
                n64/libultra/audio/seqgetloc.c n64/libultra/audio/seqpostnext.c
                n64/libultra/audio/seqsetloc.c n64/libultra/audio/seqsectoticks.c
                n64/libultra/audio/seqpstoposc.c n64/libultra/audio/sndpallocate.c
                n64/libultra/audio/cseqsectoticks.c
                n64/libultra/audio/sndpdeallocate.c n64/libultra/audio/sndpgetstate.c
                n64/libultra/audio/sndpplay.c
                n64/libultra/audio/sndpsetfxmix.c n64/libultra/audio/sndpsetpan.c
                n64/libultra/audio/sndpsetpitch.c n64/libultra/audio/sndpsetpriority.c
                n64/libultra/audio/sndpsetsound.c n64/libultra/audio/sndpsetvol.c n64/libultra/audio/sndpstop.c
                n64/libultra/audio/synaddplayer.c n64/libultra/audio/synsetpriority.c
                n64/libultra/audio/synsetpitch.c n64/libultra/audio/synsetpan.c n64/libultra/audio/synsetfxmix.c
                n64/libultra/audio/synstopvoice.c n64/libultra/audio/synstartvoice.c
                n64/libultra/audio/synstartvoiceparams.c
                n64/libultra/audio/synfreevoice.c
                n64/libultra/audio/synsetvol.c
                n64/libultra/audio/unlink.c n64/libultra/audio/unmapvoice.c n64/libultra/audio/voiceeventdelay.c
                n64/libultra/audio/voicepan.c n64/libultra/audio/voicequeue.c n64/libultra/audio/voicevolume.c
                n64/libultra/audio/voiceneedsnotekill.c
                n64/libultra/gu/align.c n64/libultra/gu/coss.c n64/libultra/gu/lookat.c
                n64/libultra/gu/lookatreflect.c
                n64/libultra/gu/mtxcatl.c n64/libultra/gu/mtxident.c n64/libultra/gu/mtxf2l.c
                n64/libultra/gu/mtxxfml.c common/libultra/gu/mtxxfmf.c common/libultra/gu/normalize.c
                n64/libultra/gu/ortho.c n64/libultra/gu/perspective.c n64/libultra/gu/position.c
                n64/libultra/gu/rotate.c n64/libultra/gu/rotaterpy.c
                n64/libultra/gu/scale.c common/libultra/gu/scalef.c n64/libultra/gu/sins.c common/libultra/gu/translatef.c
                n64/libultra/io/aidevicebusy.c n64/libultra/io/aisetnextbuf.c
                n64/libultra/io/contgetquery.c n64/libultra/io/contreaddata.c n64/libultra/io/contaddresscrc.c
                n64/libultra/io/contgetinit.c n64/libultra/io/contpackrequest.c
                n64/libultra/io/contdatacrc.c
                n64/libultra/io/idchecksum.c
                n64/libultra/io/contstartquery.c
                n64/libultra/io/pfsselectbank.c n64/libultra/io/picreateaccessqueue.c n64/libultra/io/pigetaccess.c
                n64/libultra/io/pfsfillpage.c n64/libultra/io/pfscheckid.c n64/libultra/io/pfsdeletefile.c
                n64/libultra/io/pfsgetinit.c n64/libultra/io/pfsrequestdata.c n64/libultra/io/pfsreadwritefile.c
                n64/libultra/io/pfsresizefile.c
                n64/libultra/io/pigetcmdq.c
                n64/libultra/io/pirawread.c n64/libultra/io/pirawdma.c
                n64/libultra/io/pirelaccess.c n64/libultra/io/sidevicebusy.c n64/libultra/io/sirelaccess.c
                n64/libultra/io/sicreateaccessqueue.c n64/libultra/io/sigetaccess.c
                n64/libultra/io/sirawread.c n64/libultra/io/sirawwrite.c n64/libultra/io/sirawdma.c
                n64/libultra/io/spdevicebusy.c n64/libultra/io/sprawdma.c
                n64/libultra/io/spgetstatus.c n64/libultra/io/spsetpc.c n64/libultra/io/spsetstatus.c
                n64/libultra/io/sptaskstartgo.c n64/libultra/io/sptaskyield.c n64/libultra/io/sptaskyielded.c
                n64/libultra/io/sumcalc.c
                common/libultra/libc/copy.c common/libultra/libc/copyend.c common/libultra/libc/ldiv.c common/libultra/libc/ll.c
                n64/libultra/libc/sprintf.c common/libultra/libc/strchr.c common/libultra/libc/strlen.c
                n64/libultra/os/cartrominit.c n64/libultra/os/createmesgqueue.c
                n64/libultra/os/dequeuethread.c n64/libultra/os/destroythread.c n64/libultra/os/getthreadpri.c
                n64/libultra/os/gettime.c n64/libultra/os/leodiskinit.c n64/libultra/os/leoresume.c
                n64/libultra/os/timerservicesinit.c
                n64/libultra/os/settimer.c n64/libultra/os/setthreadpri.c
                n64/libultra/os/resetglobalintmask.c n64/libultra/os/seteventmesg.c
                n64/libultra/os/setglobalintmask.c n64/libultra/os/settimerintr.c
                n64/libultra/os/virtualtophysical.c
                n64/libultra/vi/viblack.c
                n64/libultra/vi/visetevent.c n64/libultra/vi/visetmode.c n64/libultra/vi/visety.c
                n64/libultra/vi/viswapbuf.c)
set_source_files_properties(n64/libultra/audio/allocparam.c n64/libultra/audio/auxbusnew.c
                            n64/libultra/audio/evtqnext.c
                            n64/libultra/audio/busparam.c n64/libultra/audio/mainbusnew.c
                            n64/libultra/audio/close.c n64/libultra/audio/copy.c
                            n64/libultra/audio/evtqflush.c n64/libultra/audio/evtqnew.c
                            n64/libultra/audio/cspplay.c n64/libultra/audio/csppostnext.c
                            n64/libultra/audio/cspstop.c
                            n64/libultra/audio/heapalloc.c n64/libultra/audio/heapinit.c n64/libultra/audio/init.c
                            n64/libultra/audio/initchanstate.c
                            n64/libultra/audio/filternew.c n64/libultra/audio/freeparam.c
                            n64/libultra/audio/fxparam.c n64/libultra/audio/fxmodulation.c
                            n64/libultra/audio/envmixerparam.c
                            n64/libultra/audio/resampleparam.c
                            n64/libultra/audio/link.c n64/libultra/audio/loadnew.c
                            n64/libultra/audio/mapvoice.c
                            n64/libultra/audio/lookupvoice.c
                            n64/libultra/audio/resetperfchanstate.c
                            n64/libultra/audio/initfrombank.c
                            n64/libultra/audio/savenew.c n64/libultra/audio/saveparam.c
                            n64/libultra/audio/seqfilenew.c n64/libultra/audio/seqgetloc.c
                            n64/libultra/audio/cseqgetloc.c n64/libultra/audio/cseqsetloc.c
                            n64/libultra/audio/setchannelinstrument.c
                            n64/libultra/audio/seqsetloc.c n64/libultra/audio/seqpostnext.c
                            n64/libultra/audio/seqpstoposc.c
                            n64/libultra/audio/sndpsetpriority.c
                            n64/libultra/audio/sndpallocate.c n64/libultra/audio/sndpdeallocate.c
                            n64/libultra/audio/sndpgetstate.c
                            n64/libultra/audio/sndpplay.c
                            n64/libultra/audio/sndpsetpitch.c n64/libultra/audio/sndpsetsound.c
                            n64/libultra/audio/sndpstop.c
                            n64/libultra/audio/synaddplayer.c n64/libultra/audio/synsetpriority.c
                            n64/libultra/audio/synsetpitch.c n64/libultra/audio/synsetpan.c
                            n64/libultra/audio/synsetfxmix.c n64/libultra/audio/synsetvol.c
                            n64/libultra/audio/synstopvoice.c n64/libultra/audio/synstartvoice.c
                            n64/libultra/audio/unlink.c n64/libultra/audio/unmapvoice.c
                            n64/libultra/audio/voiceeventdelay.c
                            n64/libultra/audio/voicepan.c n64/libultra/audio/voicequeue.c
                            n64/libultra/audio/voicevolume.c
                            n64/libultra/gu/coss.c n64/libultra/gu/mtxcatl.c n64/libultra/gu/mtxident.c
                            n64/libultra/gu/sins.c
                            common/libultra/gu/scalef.c common/libultra/gu/translatef.c
                            n64/libultra/gu/mtxxfml.c common/libultra/gu/normalize.c
                            common/libultra/libc/copyend.c
                            n64/libultra/libc/sprintf.c common/libultra/libc/strchr.c common/libultra/libc/strlen.c
                            n64/libultra/os/getthreadpri.c
                            PROPERTIES XG1_IDO_OPTIMIZATION -O2)
set_source_files_properties(common/libultra/libc/copy.c PROPERTIES XG1_IDO_OPTIMIZATION -O2
                                                          XG1_IDO_OPTIONS "-Wo,-loopunroll,0")
set_source_files_properties(n64/libultra/gu/align.c n64/libultra/gu/lookat.c n64/libultra/gu/ortho.c
                            n64/libultra/gu/lookatreflect.c
                            n64/libultra/gu/perspective.c n64/libultra/gu/position.c n64/libultra/gu/rotate.c
                            n64/libultra/gu/rotaterpy.c n64/libultra/gu/scale.c common/libultra/gu/mtxxfmf.c
                            n64/libultra/gu/mtxf2l.c
                            PROPERTIES XG1_IDO_OPTIMIZATION -O3)
set_source_files_properties(n64/libultra/audio/cspsetbank.c n64/libultra/audio/cspsetchlpriority.c
                            n64/libultra/audio/lookupsoundquick.c
                            n64/libultra/audio/voiceneedsnotekill.c
                            n64/libultra/audio/resamplenew.c n64/libultra/audio/envmixernew.c
                            n64/libultra/audio/savepull.c
                            n64/libultra/audio/cspsetseq.c
                            n64/libultra/audio/cspsetvol.c n64/libultra/audio/sndpsetfxmix.c
                            n64/libultra/audio/sndpsetpan.c n64/libultra/audio/sndpsetvol.c
                            PROPERTIES XG1_IDO_OPTIMIZATION -O3)
set_source_files_properties(n64/libultra/audio/synfreevoice.c n64/libultra/audio/fxlowpass.c
                            n64/libultra/drafts/audio/cspmidimsg.c
                            n64/libultra/drafts/audio/seqmidimsg.c
                            n64/libultra/audio/auxbuspull.c
                            PROPERTIES XG1_IDO_OPTIMIZATION -O3)
set_source_files_properties(common/libultra/libc/ldiv.c PROPERTIES XG1_IDO_OPTIMIZATION -O3)
set_source_files_properties(common/libultra/libc/ll.c PROPERTIES XG1_IDO_ARCHITECTURE -mips3
                                                       XG1_IDO_OPTIONS -32)
set_source_files_properties(n64/libultra/audio/cseqsectoticks.c n64/libultra/audio/seqsectoticks.c
                            n64/libultra/audio/synstartvoiceparams.c
                            PROPERTIES XG1_IDO_OPTIMIZATION -O2)
set_source_files_properties(n64/libultra/audio/fxmodulation.c common/libultra/gu/mtxxfmf.c
                            n64/libultra/gu/mtxf2l.c
                            n64/libultra/audio/cseqsectoticks.c n64/libultra/audio/seqsectoticks.c
                            PROPERTIES XG1_IDO_OPTIONS -Wab,-r4300_mul)
if(CMAKE_CROSSCOMPILING)
  include("${PROJECT_SOURCE_DIR}/cmake/ido.cmake")
else()
  target_sources(xg1 PRIVATE ${ido_sources})
endif()
