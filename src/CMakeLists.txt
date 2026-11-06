add_library(xg1 OBJECT common/bezierbuild.c common/bootstrap.c common/checksum.c common/controllerpak.c
                      common/controller.c common/controllerpakfont.c
                      common/controllerpakthread.c common/font.c
                      common/fontheight.c
                      common/framebuffer.c common/framebuffertransition.c common/frontendexit.c
                      common/frontendstartup.c common/gameoptions.c common/gamesave.c
                      common/graphicsmemory.c common/hooks.c common/hudvertex.c
                      common/hudweaponenergy.c
                      common/lensflare.c common/lighting.c common/localization.c
                      common/lzhuf.c common/lzss.c
                      common/memfill.c
                      common/matrix.c common/matrixrotate.c common/matrixtranslate.c
                      common/memory.c common/memorymove.c common/menu.c common/resourceinit.c
                      common/menubackground.c common/menuentry.c common/menuhooks.c
                      common/packedgeometry.c common/racerflash.c
                      common/portal.c common/presentation.c common/raceresults.c common/racerweapon.c
                      common/racermodel.c common/racemodeselection.c common/random.c common/randomnext.c
                      common/resource.c common/resourcestream.c
                      common/scene.c common/sceneanimation.c common/scenehooks.c common/serialevent.c
                      common/scorepickup.c common/sceneplaylist.c common/sceneplaylistrelease.c
                      common/sound.c common/soundslots.c common/spinningeffect.c
                      common/sprite.c common/stringutil.c
                      common/standaloneanimation.c common/taskthread.c common/textentry.c
                      common/texturescroll.c common/textureutil.c common/texturequad.c
                      common/tournamentbracket.c common/trackselection.c common/viewoverlay.c
                      common/vector.c common/vectordouble.c
                      common/vehicleselection.c common/wideformat.c
                      common/widestring.c
                      libultra/audio/sequence.c libultra/audio/physicalvoice.c
                      libultra/gu/sqrt.c libultra/vi/vigetcontext.c
                      n64/interrupt.c n64/mfs.c n64/mfsread.c n64/pibyte.c n64/pibytecopy.c
                      n64/pibytefill.c
                      n64/romdma.c)
if(CMAKE_CROSSCOMPILING)
  target_sources(xg1 PRIVATE n64/racermodeldata.c n64/vehiclepreviewdata.c)
  find_program(XG1_R4300_AS NAMES as
               PATHS "${PROJECT_SOURCE_DIR}/.wiswa-ci/toolchains/binutils-2.9.5"
               NO_DEFAULT_PATH REQUIRED)
  get_filename_component(r4300_binutils "${XG1_R4300_AS}" DIRECTORY)
  set_source_files_properties(common/hudweaponenergy.c PROPERTIES COMPILE_OPTIONS
    "-B${r4300_binutils}/;-Wa,-mcpu=4300,-mips2,-32")
  set_source_files_properties(common/bezierbuild.c PROPERTIES COMPILE_OPTIONS "-mcpu=r4000")
  set_source_files_properties(common/controller.c PROPERTIES COMPILE_OPTIONS "-fforce-addr")
  set_source_files_properties(common/resourceinit.c PROPERTIES COMPILE_OPTIONS "-fforce-addr")
  set_source_files_properties(common/soundslots.c PROPERTIES COMPILE_OPTIONS "-fforce-addr")
  set_source_files_properties(common/framebuffer.c
                              common/framebuffertransition.c common/frontendexit.c
                              common/frontendstartup.c common/menu.c common/menubackground.c
                              common/racermodel.c
                              common/raceresults.c common/racerflash.c common/racemodeselection.c
                              common/resourcestream.c common/lensflare.c common/texturequad.c
                              common/presentation.c common/standaloneanimation.c
                              common/sceneplaylist.c common/sceneplaylistrelease.c
                              PROPERTIES COMPILE_OPTIONS "-fforce-addr")
  set_source_files_properties(libultra/audio/sequence.c PROPERTIES COMPILE_OPTIONS "-Wa,-O2")
  set_source_files_properties(common/fontheight.c
                              PROPERTIES COMPILE_OPTIONS "-fforce-addr;-fno-schedule-insns")
  set_source_files_properties(common/viewoverlay.c
                              PROPERTIES COMPILE_OPTIONS "-fforce-addr")
  set_source_files_properties(common/matrixtranslate.c
                              PROPERTIES COMPILE_OPTIONS "-fno-schedule-insns;-Wa,-O2")
  set_source_files_properties(common/matrixrotate.c PROPERTIES COMPILE_OPTIONS "-Wa,-O00")
  set_source_files_properties(libultra/gu/sqrt.c PROPERTIES COMPILE_OPTIONS "-ffast-math;-Wa,-O2")
  set_source_files_properties(libultra/vi/vigetcontext.c PROPERTIES COMPILE_OPTIONS "-Wa,-O2")
  set_source_files_properties(n64/mfs.c PROPERTIES COMPILE_OPTIONS "-Wa,-O2")
  set_source_files_properties(common/wideformat.c PROPERTIES COMPILE_OPTIONS "-fforce-addr;-Wa,-O2")
  set_source_files_properties(common/vector.c PROPERTIES COMPILE_OPTIONS "-ffast-math")
  set_source_files_properties(common/vectordouble.c
                              PROPERTIES COMPILE_OPTIONS "-ffast-math;-fno-delayed-branch")
  set_source_files_properties(common/randomnext.c PROPERTIES COMPILE_OPTIONS "-fforce-addr;-Wa,-O2")
endif()
target_include_directories(xg1 PUBLIC "${CMAKE_CURRENT_SOURCE_DIR}"
                                    "${CMAKE_CURRENT_SOURCE_DIR}/libultra/include")

add_library(xg1_sn64 OBJECT common/gamesavewrite.c common/matrixmultiply.c common/matrixpack.c common/pooledshots.c common/weapondisplacement.c
                           drafts/animationmodel.c drafts/animationorientation.c drafts/areaexplosion.c
                           drafts/artworkpanel.c drafts/beamemitter.c drafts/beamemitterrender.c drafts/chaseformation.c
                           drafts/controllersettings.c drafts/collisiontrail.c
                           drafts/fadingracestatus.c drafts/followcamera.c drafts/fullracehud.c drafts/gamescheduler.c
                           drafts/gamesaveread.c drafts/levelresources.c drafts/lensflarerender.c drafts/lzhufdecode.c drafts/modecategory.c drafts/modeselection.c
                           common/pathframe.c drafts/playlistentry.c drafts/playlistrender.c drafts/playlistsound.c drafts/pointlights.c drafts/pooledshotupdate.c drafts/portaltransit.c drafts/postraceresults.c
                           drafts/racerai.c drafts/racerphysics.c drafts/racehud.c drafts/raceviewport.c
                           drafts/raceconfiguration.c drafts/raceinit.c drafts/projectilerender.c drafts/racershadow.c
                           drafts/raceprogressstrip.c drafts/racerimpact.c
                           drafts/raceworker.c drafts/resultscell.c drafts/resultsinit.c drafts/resultsmodel.c drafts/resultsupdate.c
                           drafts/scaledglyph.c drafts/scaledsprite.c drafts/shockwaveburst.c drafts/shotdispatch.c drafts/soundeffectupdate.c drafts/spinningblast.c
                           drafts/segmentcollision.c drafts/selectionpanel.c drafts/selectionpanelrender.c drafts/scorepickupupdate.c
                           drafts/trackcollisiongeometry.c drafts/trackpickup.c drafts/trackmotion.c
                           drafts/tallracehud.c drafts/textracehud.c drafts/textentryupdate.c drafts/textentrywidget.c drafts/tournamentresults.c
                           drafts/transitionpattern.c drafts/tripwire.c drafts/tripwirerender.c drafts/twosidedcollision.c
                           drafts/vehiclepreview.c drafts/weaponcontrols.c drafts/weaponrender.c drafts/weaponupdate.c
                           drafts/wavingpanelmesh.c drafts/weaponprojectile.c drafts/wideracehud.c)
target_include_directories(xg1_sn64 PRIVATE "${CMAKE_CURRENT_SOURCE_DIR}/common"
                                          "${CMAKE_CURRENT_SOURCE_DIR}/libultra/include")
if(CMAKE_CROSSCOMPILING)
  set_source_files_properties(drafts/wideracehud.c PROPERTIES COMPILE_OPTIONS "-fno-force-addr")
  set_source_files_properties(drafts/tallracehud.c PROPERTIES COMPILE_OPTIONS "-fno-force-addr")
  set_source_files_properties(drafts/lzhufdecode.c PROPERTIES COMPILE_OPTIONS
    "-fno-force-addr")
  set_source_files_properties(drafts/lensflarerender.c PROPERTIES COMPILE_OPTIONS
    "-fno-expensive-optimizations")
  set_source_files_properties(drafts/controllersettings.c drafts/modecategory.c
                              PROPERTIES COMPILE_OPTIONS
    "-fno-strength-reduce")
  set_source_files_properties(drafts/segmentcollision.c PROPERTIES COMPILE_OPTIONS
    "-fno-cse-skip-blocks")
  set_source_files_properties(drafts/gamescheduler.c PROPERTIES COMPILE_OPTIONS
    "-fno-force-addr;-fno-expensive-optimizations")
  set_property(TARGET xg1_sn64 PROPERTY C_COMPILER_LAUNCHER
    "${PROJECT_SOURCE_DIR}/.sbclaude-venv/bin/python;${PROJECT_SOURCE_DIR}/tools/sn64.py")
  target_compile_options(xg1_sn64 PRIVATE -mcpu=4000 -fforce-addr)
  set_source_files_properties(drafts/followcamera.c drafts/playlistsound.c drafts/racerai.c drafts/racerphysics.c drafts/shotdispatch.c drafts/soundeffectupdate.c
                              drafts/raceviewport.c drafts/scorepickupupdate.c drafts/weaponupdate.c drafts/weaponprojectile.c
                              drafts/beamemitter.c drafts/pointlights.c drafts/pooledshotupdate.c drafts/portaltransit.c drafts/chaseformation.c drafts/trackpickup.c drafts/tripwire.c drafts/racerimpact.c drafts/racershadow.c
                              PROPERTIES COMPILE_OPTIONS "-ffast-math")
  set_source_files_properties(drafts/textracehud.c PROPERTIES COMPILE_OPTIONS
    "-ffast-math;-fno-expensive-optimizations")
  set_property(SOURCE common/gamesavewrite.c common/matrixmultiply.c common/matrixpack.c common/pooledshots.c common/weapondisplacement.c
                      drafts/animationmodel.c drafts/animationorientation.c drafts/areaexplosion.c
                      drafts/artworkpanel.c drafts/beamemitter.c drafts/beamemitterrender.c drafts/chaseformation.c
                      drafts/controllersettings.c drafts/collisiontrail.c
                      drafts/fadingracestatus.c drafts/followcamera.c drafts/fullracehud.c drafts/gamescheduler.c
                      drafts/gamesaveread.c drafts/levelresources.c drafts/lensflarerender.c drafts/lzhufdecode.c drafts/modecategory.c drafts/modeselection.c
                      common/pathframe.c drafts/playlistentry.c drafts/playlistrender.c drafts/playlistsound.c drafts/pointlights.c drafts/pooledshotupdate.c drafts/portaltransit.c drafts/postraceresults.c
                      drafts/racerai.c drafts/racerphysics.c drafts/racehud.c drafts/raceviewport.c
                      drafts/raceconfiguration.c drafts/raceinit.c drafts/projectilerender.c drafts/racershadow.c
                      drafts/raceprogressstrip.c drafts/racerimpact.c
                      drafts/raceworker.c drafts/resultscell.c drafts/resultsinit.c drafts/resultsmodel.c drafts/resultsupdate.c
                      drafts/scaledglyph.c drafts/scaledsprite.c drafts/shockwaveburst.c drafts/shotdispatch.c drafts/soundeffectupdate.c drafts/spinningblast.c
                      drafts/segmentcollision.c drafts/selectionpanel.c drafts/selectionpanelrender.c drafts/scorepickupupdate.c
                      drafts/trackcollisiongeometry.c drafts/trackpickup.c drafts/trackmotion.c
                      drafts/tallracehud.c drafts/textracehud.c drafts/textentryupdate.c drafts/textentrywidget.c drafts/tournamentresults.c
                      drafts/transitionpattern.c drafts/tripwire.c drafts/tripwirerender.c drafts/twosidedcollision.c
                      drafts/vehiclepreview.c drafts/weaponcontrols.c drafts/weaponrender.c drafts/weaponupdate.c
                      drafts/wavingpanelmesh.c drafts/weaponprojectile.c drafts/wideracehud.c
    APPEND PROPERTY OBJECT_DEPENDS
    "${PROJECT_SOURCE_DIR}/tools/sn64.py")
endif()
add_dependencies(xg1 xg1_sn64)

set(ido_sources drafts/cspmidimsg.c drafts/seqmidimsg.c libultra/audio/allocparam.c
                libultra/audio/auxbusnew.c libultra/audio/auxbuspull.c
                libultra/audio/busparam.c
                libultra/audio/close.c libultra/audio/copy.c
                libultra/audio/cspplay.c libultra/audio/csppostnext.c
                libultra/audio/cspsetbank.c libultra/audio/cspsetchlpriority.c
                libultra/audio/cspsetseq.c libultra/audio/cspsetvol.c libultra/audio/cspstop.c
                libultra/audio/cseqgetloc.c libultra/audio/cseqsetloc.c
                libultra/audio/envmixernew.c libultra/audio/envmixerparam.c
                libultra/audio/evtqflush.c libultra/audio/evtqnew.c libultra/audio/evtqnext.c
                libultra/audio/filternew.c
                libultra/audio/freeparam.c libultra/audio/fxparam.c libultra/audio/fxmodulation.c
                libultra/audio/fxlowpass.c
                libultra/audio/loadnew.c
                libultra/audio/heapalloc.c libultra/audio/heapinit.c libultra/audio/init.c
                libultra/audio/initchanstate.c
                libultra/audio/initfrombank.c
                libultra/audio/link.c libultra/audio/lookupvoice.c
                libultra/audio/lookupsoundquick.c
                libultra/audio/mainbusnew.c libultra/audio/mapvoice.c
                libultra/audio/resetperfchanstate.c libultra/audio/resamplenew.c
                libultra/audio/resampleparam.c
                libultra/audio/savenew.c libultra/audio/saveparam.c libultra/audio/savepull.c
                libultra/audio/seqfilenew.c libultra/audio/setchannelinstrument.c
                libultra/audio/seqgetloc.c libultra/audio/seqpostnext.c
                libultra/audio/seqsetloc.c libultra/audio/seqsectoticks.c
                libultra/audio/seqpstoposc.c libultra/audio/sndpallocate.c
                libultra/audio/cseqsectoticks.c
                libultra/audio/sndpdeallocate.c libultra/audio/sndpgetstate.c
                libultra/audio/sndpplay.c
                libultra/audio/sndpsetfxmix.c libultra/audio/sndpsetpan.c
                libultra/audio/sndpsetpitch.c libultra/audio/sndpsetpriority.c
                libultra/audio/sndpsetsound.c libultra/audio/sndpsetvol.c libultra/audio/sndpstop.c
                libultra/audio/synaddplayer.c libultra/audio/synsetpriority.c
                libultra/audio/synsetpitch.c libultra/audio/synsetpan.c libultra/audio/synsetfxmix.c
                libultra/audio/synstopvoice.c libultra/audio/synstartvoice.c
                libultra/audio/synstartvoiceparams.c
                libultra/audio/synfreevoice.c
                libultra/audio/synsetvol.c
                libultra/audio/unlink.c libultra/audio/unmapvoice.c libultra/audio/voiceeventdelay.c
                libultra/audio/voicepan.c libultra/audio/voicequeue.c libultra/audio/voicevolume.c
                libultra/audio/voiceneedsnotekill.c
                libultra/gu/align.c libultra/gu/coss.c libultra/gu/lookat.c
                libultra/gu/lookatreflect.c
                libultra/gu/mtxcatl.c libultra/gu/mtxident.c libultra/gu/mtxf2l.c
                libultra/gu/mtxxfml.c libultra/gu/mtxxfmf.c libultra/gu/normalize.c
                libultra/gu/ortho.c libultra/gu/perspective.c libultra/gu/position.c
                libultra/gu/rotate.c libultra/gu/rotaterpy.c
                libultra/gu/scale.c libultra/gu/scalef.c libultra/gu/sins.c libultra/gu/translatef.c
                libultra/io/aidevicebusy.c libultra/io/aisetnextbuf.c
                libultra/io/contgetquery.c libultra/io/contreaddata.c libultra/io/contaddresscrc.c
                libultra/io/contgetinit.c libultra/io/contpackrequest.c
                libultra/io/contdatacrc.c
                libultra/io/idchecksum.c
                libultra/io/contstartquery.c
                libultra/io/pfsselectbank.c libultra/io/picreateaccessqueue.c libultra/io/pigetaccess.c
                libultra/io/pfsfillpage.c libultra/io/pfscheckid.c libultra/io/pfsdeletefile.c
                libultra/io/pfsgetinit.c libultra/io/pfsrequestdata.c libultra/io/pfsreadwritefile.c
                libultra/io/pfsresizefile.c
                libultra/io/pigetcmdq.c
                libultra/io/pirawread.c libultra/io/pirawdma.c
                libultra/io/pirelaccess.c libultra/io/sidevicebusy.c libultra/io/sirelaccess.c
                libultra/io/sicreateaccessqueue.c libultra/io/sigetaccess.c
                libultra/io/sirawread.c libultra/io/sirawwrite.c libultra/io/sirawdma.c
                libultra/io/spdevicebusy.c libultra/io/sprawdma.c
                libultra/io/spgetstatus.c libultra/io/spsetpc.c libultra/io/spsetstatus.c
                libultra/io/sptaskstartgo.c libultra/io/sptaskyield.c libultra/io/sptaskyielded.c
                libultra/io/sumcalc.c
                libultra/libc/copy.c libultra/libc/copyend.c libultra/libc/ldiv.c libultra/libc/ll.c
                libultra/libc/sprintf.c libultra/libc/strchr.c libultra/libc/strlen.c
                libultra/os/cartrominit.c libultra/os/createmesgqueue.c
                libultra/os/dequeuethread.c libultra/os/destroythread.c libultra/os/getthreadpri.c
                libultra/os/gettime.c libultra/os/leodiskinit.c libultra/os/leoresume.c
                libultra/os/timerservicesinit.c
                libultra/os/settimer.c libultra/os/setthreadpri.c
                libultra/os/resetglobalintmask.c libultra/os/seteventmesg.c
                libultra/os/setglobalintmask.c libultra/os/settimerintr.c
                libultra/os/virtualtophysical.c
                libultra/vi/viblack.c
                libultra/vi/visetevent.c libultra/vi/visetmode.c libultra/vi/visety.c
                libultra/vi/viswapbuf.c)
set_source_files_properties(libultra/audio/allocparam.c libultra/audio/auxbusnew.c
                            libultra/audio/evtqnext.c
                            libultra/audio/busparam.c libultra/audio/mainbusnew.c
                            libultra/audio/close.c libultra/audio/copy.c
                            libultra/audio/evtqflush.c libultra/audio/evtqnew.c
                            libultra/audio/cspplay.c libultra/audio/csppostnext.c
                            libultra/audio/cspstop.c
                            libultra/audio/heapalloc.c libultra/audio/heapinit.c libultra/audio/init.c
                            libultra/audio/initchanstate.c
                            libultra/audio/filternew.c libultra/audio/freeparam.c
                            libultra/audio/fxparam.c libultra/audio/fxmodulation.c
                            libultra/audio/envmixerparam.c
                            libultra/audio/resampleparam.c
                            libultra/audio/link.c libultra/audio/loadnew.c
                            libultra/audio/mapvoice.c
                            libultra/audio/lookupvoice.c
                            libultra/audio/resetperfchanstate.c
                            libultra/audio/initfrombank.c
                            libultra/audio/savenew.c libultra/audio/saveparam.c
                            libultra/audio/seqfilenew.c libultra/audio/seqgetloc.c
                            libultra/audio/cseqgetloc.c libultra/audio/cseqsetloc.c
                            libultra/audio/setchannelinstrument.c
                            libultra/audio/seqsetloc.c libultra/audio/seqpostnext.c
                            libultra/audio/seqpstoposc.c
                            libultra/audio/sndpsetpriority.c
                            libultra/audio/sndpallocate.c libultra/audio/sndpdeallocate.c
                            libultra/audio/sndpgetstate.c
                            libultra/audio/sndpplay.c
                            libultra/audio/sndpsetpitch.c libultra/audio/sndpsetsound.c
                            libultra/audio/sndpstop.c
                            libultra/audio/synaddplayer.c libultra/audio/synsetpriority.c
                            libultra/audio/synsetpitch.c libultra/audio/synsetpan.c
                            libultra/audio/synsetfxmix.c libultra/audio/synsetvol.c
                            libultra/audio/synstopvoice.c libultra/audio/synstartvoice.c
                            libultra/audio/unlink.c libultra/audio/unmapvoice.c
                            libultra/audio/voiceeventdelay.c
                            libultra/audio/voicepan.c libultra/audio/voicequeue.c
                            libultra/audio/voicevolume.c
                            libultra/gu/coss.c libultra/gu/mtxcatl.c libultra/gu/mtxident.c
                            libultra/gu/sins.c
                            libultra/gu/scalef.c libultra/gu/translatef.c
                            libultra/gu/mtxxfml.c libultra/gu/normalize.c
                            libultra/libc/copyend.c
                            libultra/libc/sprintf.c libultra/libc/strchr.c libultra/libc/strlen.c
                            libultra/os/getthreadpri.c
                            PROPERTIES XG1_IDO_OPTIMIZATION -O2)
set_source_files_properties(libultra/libc/copy.c PROPERTIES XG1_IDO_OPTIMIZATION -O2
                                                          XG1_IDO_OPTIONS "-Wo,-loopunroll,0")
set_source_files_properties(libultra/gu/align.c libultra/gu/lookat.c libultra/gu/ortho.c
                            libultra/gu/lookatreflect.c
                            libultra/gu/perspective.c libultra/gu/position.c libultra/gu/rotate.c
                            libultra/gu/rotaterpy.c libultra/gu/scale.c libultra/gu/mtxxfmf.c
                            libultra/gu/mtxf2l.c
                            PROPERTIES XG1_IDO_OPTIMIZATION -O3)
set_source_files_properties(libultra/audio/cspsetbank.c libultra/audio/cspsetchlpriority.c
                            libultra/audio/lookupsoundquick.c
                            libultra/audio/voiceneedsnotekill.c
                            libultra/audio/resamplenew.c libultra/audio/envmixernew.c
                            libultra/audio/savepull.c
                            libultra/audio/cspsetseq.c
                            libultra/audio/cspsetvol.c libultra/audio/sndpsetfxmix.c
                            libultra/audio/sndpsetpan.c libultra/audio/sndpsetvol.c
                            PROPERTIES XG1_IDO_OPTIMIZATION -O3)
set_source_files_properties(libultra/audio/synfreevoice.c libultra/audio/fxlowpass.c
                            drafts/cspmidimsg.c
                            drafts/seqmidimsg.c
                            libultra/audio/auxbuspull.c
                            PROPERTIES XG1_IDO_OPTIMIZATION -O3)
set_source_files_properties(libultra/libc/ldiv.c PROPERTIES XG1_IDO_OPTIMIZATION -O3)
set_source_files_properties(libultra/libc/ll.c PROPERTIES XG1_IDO_ARCHITECTURE -mips3
                                                       XG1_IDO_OPTIONS -32)
set_source_files_properties(libultra/audio/cseqsectoticks.c libultra/audio/seqsectoticks.c
                            libultra/audio/synstartvoiceparams.c
                            PROPERTIES XG1_IDO_OPTIMIZATION -O2)
set_source_files_properties(libultra/audio/fxmodulation.c libultra/gu/mtxxfmf.c
                            libultra/gu/mtxf2l.c
                            libultra/audio/cseqsectoticks.c libultra/audio/seqsectoticks.c
                            PROPERTIES XG1_IDO_OPTIONS -Wab,-r4300_mul)
if(CMAKE_CROSSCOMPILING)
  include("${PROJECT_SOURCE_DIR}/cmake/ido.cmake")
else()
  target_sources(xg1 PRIVATE ${ido_sources})
endif()
