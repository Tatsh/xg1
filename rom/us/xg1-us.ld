/*
 * Link script of the USA release at its retail addresses. Every compiled section is placed at
 * the address of the original link, and image.s supplies the data that has no C definition
 * yet from the code image unpacked from the cartridge. Each assertion records the retail
 * address of the section that follows it.
 *
 * The IPL3 loads .boot. The boot routine copies the LZSS stream of .main from its fixed slot
 * and expands it in place, and the game later expands .overlay from its LZHUF stream.
 */
OUTPUT_ARCH(mips)
ENTRY(ramMain)

SECTIONS
{
    .boot 0x8004b400 : {
        ASSERT(ABSOLUTE(.) == 0x8004b400, "src/n64/runtime/rammain.s");
        *libxg1_n64_runtime.a:rammain.s.obj(.text)
        ASSERT(ABSOLUTE(.) == 0x8004b464, "src/n64/runtime/bootcache.s");
        *libxg1_n64_runtime.a:bootcache.s.obj(.text)
        KEEP(*image.o(.image.8004b48c))
        ASSERT(ABSOLUTE(.) == 0x8004b498, "src/n64/runtime/bootunpack.c");
        *libxg1_n64_runtime.a:bootunpack.c.obj(.text)
        KEEP(*image.o(.image.8004b644))
        ASSERT(ABSOLUTE(.) == 0x8004b6e8, "src/n64/race/racermodeldata.c");
        *libxg1_n64_race.a:racermodeldata.c.obj(.data)
        KEEP(*image.o(.image.8004b808))
    }
    ASSERT(ADDR(.boot) + SIZEOF(.boot) == 0x8004b8a0, ".boot size differs")

    .main 0x8004b8a0 : {
        ASSERT(ABSOLUTE(.) == 0x8004b8a0, "src/n64/runtime/startgame.s");
        *libxg1_n64_runtime.a:startgame.s.obj(.text)
        KEEP(*image.o(.image.8004b97c))
        ASSERT(ABSOLUTE(.) == 0x8004b980, "src/n64/runtime/mainthread.c");
        *libxg1_n64_runtime.a:mainthread.c.obj(.rdata)
        KEEP(*image.o(.image.8004b994))
        ASSERT(ABSOLUTE(.) == 0x8004b9a0, "src/n64/graphics/splitscreen.c");
        *libxg1_n64_graphics.a:splitscreen.c.obj(.rdata)
        KEEP(*image.o(.image.8004ba4c))
        ASSERT(ABSOLUTE(.) == 0x8004ba78, "src/n64/race/racerreset.c");
        *libxg1_n64_race.a:racerreset.c.obj(.rdata)
        KEEP(*image.o(.image.8004ba94))
        ASSERT(ABSOLUTE(.) == 0x8004ba98, "src/n64/resource/levelresources.c");
        *libxg1_n64_resource.a:levelresources.c.obj(.rdata)
        KEEP(*image.o(.image.8004bad4))
        ASSERT(ABSOLUTE(.) == 0x8004bad8, "src/n64/transition/topbottomwipe.c");
        *libxg1_n64_transition.a:topbottomwipe.c.obj(.rdata)
        KEEP(*image.o(.image.8004bae4))
        ASSERT(ABSOLUTE(.) == 0x8004baf0, "src/n64/race/raceinit.c");
        *libxg1_n64_race.a:raceinit.c.obj(.rdata)
        KEEP(*image.o(.image.8004bb04))
        ASSERT(ABSOLUTE(.) == 0x8004bb08, "src/n64/runtime/raceworker.c");
        *libxg1_n64_runtime.a:raceworker.c.obj(.rdata)
        ASSERT(ABSOLUTE(.) == 0x8004bb98, "src/n64/runtime/gamescheduler.c");
        *libxg1_n64_runtime.a:gamescheduler.c.obj(.rdata)
        KEEP(*image.o(.image.8004bc10))
        ASSERT(ABSOLUTE(.) == 0x8004bc18, "src/common/matrixrotate.c");
        *libxg1_common.a:matrixrotate.c.obj(.rdata)
        KEEP(*image.o(.image.8004bc5c))
        ASSERT(ABSOLUTE(.) == 0x8004bc68, "src/n64/graphics/project_point_guarded.c");
        *libxg1_n64_graphics.a:project_point_guarded.c.obj(.rdata)
        KEEP(*image.o(.image.8004bc74))
        ASSERT(ABSOLUTE(.) == 0x8004bcf0, "src/n64/audio/musicplayback.c");
        *libxg1_n64_audio.a:musicplayback.c.obj(.rdata)
        KEEP(*image.o(.image.8004bd1c))
        ASSERT(ABSOLUTE(.) == 0x8004bd20, "src/n64/audio/soundeffectcallbackqueue.c");
        *libxg1_n64_audio.a:soundeffectcallbackqueue.c.obj(.rdata)
        KEEP(*image.o(.image.8004bd24))
        ASSERT(ABSOLUTE(.) == 0x8004bd28, "src/n64/audio/soundeffectupdate.c");
        *libxg1_n64_audio.a:soundeffectupdate.c.obj(.rdata)
        KEEP(*image.o(.image.8004bd6c))
        ASSERT(ABSOLUTE(.) == 0x8004bdc4, "src/n64/audio/spatialsoundplay.c");
        *libxg1_n64_audio.a:spatialsoundplay.c.obj(.rdata)
        ASSERT(ABSOLUTE(.) == 0x8004bdc8, "src/n64/audio/racerspatialsoundplay.c");
        *libxg1_n64_audio.a:racerspatialsoundplay.c.obj(.rdata)
        ASSERT(ABSOLUTE(.) == 0x8004bdcc, "src/n64/audio/spatialsoundlifecycle.c");
        *libxg1_n64_audio.a:spatialsoundlifecycle.c.obj(.rdata)
        KEEP(*image.o(.image.8004bdd4))
        ASSERT(ABSOLUTE(.) == 0x8004bde8, "src/n64/audio/enginecallback.c");
        *libxg1_n64_audio.a:enginecallback.c.obj(.rdata)
        KEEP(*image.o(.image.8004be14))
        ASSERT(ABSOLUTE(.) == 0x8004be78, "src/n64/audio/continuoussound.c");
        *libxg1_n64_audio.a:continuoussound.c.obj(.rdata)
        ASSERT(ABSOLUTE(.) == 0x8004be80, "src/n64/frontend/menusceneinit.c");
        *libxg1_n64_frontend.a:menusceneinit.c.obj(.rdata)
        KEEP(*image.o(.image.8004be9c))
        ASSERT(ABSOLUTE(.) == 0x8004bea0, "src/n64/frontend/menuworker.c");
        *libxg1_n64_frontend.a:menuworker.c.obj(.rdata)
        KEEP(*image.o(.image.8004bf04))
        ASSERT(ABSOLUTE(.) == 0x8004bf90, "src/n64/transition/fadeoverlay.c");
        *libxg1_n64_transition.a:fadeoverlay.c.obj(.rdata)
        ASSERT(ABSOLUTE(.) == 0x8004bfe8, "src/n64/transition/hingedstripwipe.c");
        *libxg1_n64_transition.a:hingedstripwipe.c.obj(.rdata)
        KEEP(*image.o(.image.8004c010))
        ASSERT(ABSOLUTE(.) == 0x8004c060, "src/n64/frontend/frontendstartupupdate.c");
        *libxg1_n64_frontend.a:frontendstartupupdate.c.obj(.rdata)
        KEEP(*image.o(.image.8004c078))
        ASSERT(ABSOLUTE(.) == 0x8004c088, "src/common/widedecimal.c");
        *libxg1_common.a:widedecimal.c.obj(.rdata)
        KEEP(*image.o(.image.8004c094))
        ASSERT(ABSOLUTE(.) == 0x8004c098, "src/n64/text/styledtext.c");
        *libxg1_n64_text.a:styledtext.c.obj(.rdata)
        KEEP(*image.o(.image.8004c25c))
        ASSERT(ABSOLUTE(.) == 0x8004c298, "src/n64/race/raceconfiguration.c");
        *libxg1_n64_race.a:raceconfiguration.c.obj(.rdata)
        KEEP(*image.o(.image.8004c2d4))
        ASSERT(ABSOLUTE(.) == 0x8004c2d8, "src/n64/race/racestage.c");
        *libxg1_n64_race.a:racestage.c.obj(.rdata)
        ASSERT(ABSOLUTE(.) == 0x8004c300, "src/n64/race/raceprogressionremaining.c");
        *libxg1_n64_race.a:raceprogressionremaining.c.obj(.rodata)
        ASSERT(ABSOLUTE(.) == 0x8004c328, "src/n64/race/raceentrantroster.c");
        *libxg1_n64_race.a:raceentrantroster.c.obj(.rdata)
        KEEP(*image.o(.image.8004c34c))
        ASSERT(ABSOLUTE(.) == 0x8004c354, "src/n64/frontend/artworkwidget.c");
        *libxg1_n64_frontend.a:artworkwidget.c.obj(.rdata)
        ASSERT(ABSOLUTE(.) == 0x8004c370, "src/n64/graphics/screenshot.c");
        *libxg1_n64_graphics.a:screenshot.c.obj(.rdata)
        KEEP(*image.o(.image.8004c390))
        ASSERT(ABSOLUTE(.) == 0x8004c3b0, "src/n64/hud/racerlabels.c");
        *libxg1_n64_hud.a:racerlabels.c.obj(.rdata)
        ASSERT(ABSOLUTE(.) == 0x8004c3e0, "src/n64/graphics/raceviewport.c");
        *libxg1_n64_graphics.a:raceviewport.c.obj(.rdata)
        KEEP(*image.o(.image.8004c47c))
        ASSERT(ABSOLUTE(.) == 0x8004c480, "src/n64/hud/racehud.c");
        *libxg1_n64_hud.a:racehud.c.obj(.rdata)
        KEEP(*image.o(.image.8004c49c))
        ASSERT(ABSOLUTE(.) == 0x8004c4a8, "src/n64/frontend/menuentryinput.c");
        *libxg1_n64_frontend.a:menuentryinput.c.obj(.rdata)
        KEEP(*image.o(.image.8004c4ac))
        ASSERT(ABSOLUTE(.) == 0x8004c4b8, "src/n64/pak/controllerpakfont.c");
        *libxg1_n64_pak.a:controllerpakfont.c.obj(.rodata)
        ASSERT(ABSOLUTE(.) == 0x8004c6c8, "src/n64/pak/pakdispatcher.c");
        *libxg1_n64_pak.a:pakdispatcher.c.obj(.rdata)
        KEEP(*image.o(.image.8004c6e4))
        ASSERT(ABSOLUTE(.) == 0x8004c6e8, "src/n64/pak/pakport.c");
        *libxg1_n64_pak.a:pakport.c.obj(.rdata)
        ASSERT(ABSOLUTE(.) == 0x8004c718, "src/n64/pak/pakerror.c");
        *libxg1_n64_pak.a:pakerror.c.obj(.rdata)
        KEEP(*image.o(.image.8004c73c))
        ASSERT(ABSOLUTE(.) == 0x8004c788, "src/n64/pak/pakfilerow.c");
        *libxg1_n64_pak.a:pakfilerow.c.obj(.rdata)
        KEEP(*image.o(.image.8004c7ac))
        ASSERT(ABSOLUTE(.) == 0x8004c7b0, "src/n64/monitor/monitorcommands.c");
        *libxg1_n64_monitor.a:monitorcommands.c.obj(.rdata)
        ASSERT(ABSOLUTE(.) == 0x8004c7d8, "src/common/libultra/gu/alignf.c");
        *libxg1_common_libultra_gu.a:common_libultra_gu_alignf.c.o(.rodata)
        KEEP(*image.o(.image.8004c7e0))
        ASSERT(ABSOLUTE(.) == 0x8004c848, "src/n64/libultra/gu/lookatreflectf.c");
        *libxg1_n64_libultra_gu.a:n64_libultra_gu_lookatreflectf.c.o(.rodata)
        KEEP(*image.o(.image.8004c850))
        ASSERT(ABSOLUTE(.) == 0x8004c858, "src/common/libultra/gu/perspective.c");
        *libxg1_common_libultra_gu.a:common_libultra_gu_perspective.c.o(.rodata)
        KEEP(*image.o(.image.8004c860))
        ASSERT(ABSOLUTE(.) == 0x8004c878, "src/common/libultra/gu/rotaterpyf.c");
        *libxg1_common_libultra_gu.a:common_libultra_gu_rotaterpyf.c.o(.rodata)
        KEEP(*image.o(.image.8004c880))
        ASSERT(ABSOLUTE(.) == 0x8004c8d8, "src/common/libultra/gu/positionf.c");
        *libxg1_common_libultra_gu.a:common_libultra_gu_positionf.c.o(.rodata)
        KEEP(*image.o(.image.8004c8e0))
        ASSERT(ABSOLUTE(.) == 0x8004c908, "src/n64/libultra/os/exceptasm.s");
        *libxg1_n64_libultra_os.a:exceptasm.s.obj(.rodata)
        KEEP(*image.o(.image.8004c92c))
        ASSERT(ABSOLUTE(.) == 0x8004c9c8, "src/n64/libultra/audio/cspmidimsg.c");
        *libxg1_n64_libultra_audio.a:n64_libultra_audio_cspmidimsg.c.o(.rodata)
        KEEP(*image.o(.image.8004cc00))
        ASSERT(ABSOLUTE(.) == 0x8004cc08, "src/n64/libultra/audio/seqplayer.c");
        *libxg1_n64_libultra_audio.a:n64_libultra_audio_seqplayer.c.o(.rodata)
        KEEP(*image.o(.image.8004ce48))
        ASSERT(ABSOLUTE(.) == 0x8004ce58, "src/n64/libultra/audio/sndplayer.c");
        *libxg1_n64_libultra_audio.a:n64_libultra_audio_sndplayer.c.o(.rodata)
        ASSERT(ABSOLUTE(.) == 0x8004ce98, "src/n64/libultra/audio/synthesizer.c");
        *libxg1_n64_libultra_audio.a:n64_libultra_audio_synthesizer.c.o(.rodata)
        ASSERT(ABSOLUTE(.) == 0x8004cea8, "src/n64/libultra/audio/fxnew.c");
        *libxg1_n64_libultra_audio.a:n64_libultra_audio_fxnew.c.o(.rodata)
        ASSERT(ABSOLUTE(.) == 0x8004cec8, "src/n64/libultra/audio/envmixer.c");
        *libxg1_n64_libultra_audio.a:n64_libultra_audio_envmixer.c.o(.rodata)
        KEEP(*image.o(.image.8004cf20))
        ASSERT(ABSOLUTE(.) == 0x8004cf28, "src/n64/libultra/audio/resampleparam.c");
        *libxg1_n64_libultra_audio.a:n64_libultra_audio_resampleparam.c.o(.rodata)
        ASSERT(ABSOLUTE(.) == 0x8004cf50, "src/n64/libultra/audio/resample.c");
        *libxg1_n64_libultra_audio.a:n64_libultra_audio_resample.c.o(.rodata)
        KEEP(*image.o(.image.8004cf60))
        ASSERT(ABSOLUTE(.) == 0x8004cf68, "src/n64/libultra/audio/fxparamhdl.c");
        *libxg1_n64_libultra_audio.a:n64_libultra_audio_fxparamhdl.c.o(.rodata)
        KEEP(*image.o(.image.8004cf90))
        ASSERT(ABSOLUTE(.) == 0x8004cfa8, "src/n64/libultra/io/devmgr.c");
        *libxg1_n64_libultra_io.a:n64_libultra_io_devmgr.c.o(.rodata)
        ASSERT(ABSOLUTE(.) == 0x8004cfc8, "src/n64/libultra/libc/xprintf.c");
        *libxg1_n64_libultra_libc.a:n64_libultra_libc_xprintf.c.o(.rodata)
        KEEP(*image.o(.image.8004d0c0))
        ASSERT(ABSOLUTE(.) == 0x8004d128, "src/n64/resource/romdma.c");
        *libxg1_n64_resource.a:romdma.c.obj(.text)
        ASSERT(ABSOLUTE(.) == 0x8004d1a8, "src/n64/resource/romdmaunaligned.c");
        *libxg1_n64_resource.a:romdmaunaligned.c.obj(.text)
        ASSERT(ABSOLUTE(.) == 0x8004d314, "src/n64/runtime/heapcheckpoint.c");
        *libxg1_n64_runtime.a:heapcheckpoint.c.obj(.text)
        ASSERT(ABSOLUTE(.) == 0x8004d344, "src/n64/runtime/workheapreset.c");
        *libxg1_n64_runtime.a:workheapreset.c.obj(.text)
        ASSERT(ABSOLUTE(.) == 0x8004d36c, "src/n64/runtime/memory.c");
        *libxg1_n64_runtime.a:memory.c.obj(.text)
        ASSERT(ABSOLUTE(.) == 0x8004d3c4, "src/n64/resource/romblockheap.c");
        *libxg1_n64_resource.a:romblockheap.c.obj(.text)
        ASSERT(ABSOLUTE(.) == 0x8004d484, "src/n64/resource/lzssresourceload.c");
        *libxg1_n64_resource.a:lzssresourceload.c.obj(.text)
        ASSERT(ABSOLUTE(.) == 0x8004d5cc, "src/n64/resource/lzhufresourceload.c");
        *libxg1_n64_resource.a:lzhufresourceload.c.obj(.text)
        ASSERT(ABSOLUTE(.) == 0x8004d714, "src/n64/resource/lzhufresourcebuffer.c");
        *libxg1_n64_resource.a:lzhufresourcebuffer.c.obj(.text)
        ASSERT(ABSOLUTE(.) == 0x8004d7a4, "src/n64/resource/assetpointerrelocate.c");
        *libxg1_n64_resource.a:assetpointerrelocate.c.obj(.text)
        ASSERT(ABSOLUTE(.) == 0x8004d8f4, "src/n64/resource/relocatedlzssasset.c");
        *libxg1_n64_resource.a:relocatedlzssasset.c.obj(.text)
        ASSERT(ABSOLUTE(.) == 0x8004da70, "src/n64/resource/uncompressedasset.c");
        *libxg1_n64_resource.a:uncompressedasset.c.obj(.text)
        ASSERT(ABSOLUTE(.) == 0x8004dc8c, "src/n64/runtime/bootstrap.c");
        *libxg1_n64_runtime.a:bootstrap.c.obj(.text)
        ASSERT(ABSOLUTE(.) == 0x8004ddfc, "src/n64/runtime/serialevent.c");
        *libxg1_n64_runtime.a:serialevent.c.obj(.text)
        ASSERT(ABSOLUTE(.) == 0x8004de78, "src/n64/runtime/mainthread.c");
        *libxg1_n64_runtime.a:mainthread.c.obj(.text)
        KEEP(*image.o(.image.8004e1ec))
        ASSERT(ABSOLUTE(.) == 0x8004e1f0, "src/n64/runtime/indexedobjectcache.c");
        *libxg1_n64_runtime.a:indexedobjectcache.c.obj(.text)
        ASSERT(ABSOLUTE(.) == 0x8004e21c, "src/n64/runtime/runtimeinithook.c");
        *libxg1_n64_runtime.a:runtimeinithook.c.obj(.text)
        ASSERT(ABSOLUTE(.) == 0x8004e224, "src/n64/input/controller.c");
        *libxg1_n64_input.a:controller.c.obj(.text)
        ASSERT(ABSOLUTE(.) == 0x8004e2d8, "src/n64/graphics/pairedlightinit.c");
        *libxg1_n64_graphics.a:pairedlightinit.c.obj(.text)
        ASSERT(ABSOLUTE(.) == 0x8004e320, "src/common/gravityinit.c");
        *libxg1_common.a:gravityinit.c.obj(.text)
        ASSERT(ABSOLUTE(.) == 0x8004e340, "src/n64/race/racermodel.c");
        *libxg1_n64_race.a:racermodel.c.obj(.text)
        ASSERT(ABSOLUTE(.) == 0x8004e420, "src/n64/graphics/lighting.c");
        *libxg1_n64_graphics.a:lighting.c.obj(.text)
        ASSERT(ABSOLUTE(.) == 0x8004e47c, "src/n64/graphics/splitscreen.c");
        *libxg1_n64_graphics.a:splitscreen.c.obj(.text)
        ASSERT(ABSOLUTE(.) == 0x8004eabc, "src/n64/graphics/scenematrixbuffer.c");
        *libxg1_n64_graphics.a:scenematrixbuffer.c.obj(.text)
        ASSERT(ABSOLUTE(.) == 0x8004eaec, "src/n64/track/closestpathnode.c");
        *libxg1_n64_track.a:closestpathnode.c.obj(.text)
        ASSERT(ABSOLUTE(.) == 0x8004ebf4, "src/n64/track/trackpathprobeinit.c");
        *libxg1_n64_track.a:trackpathprobeinit.c.obj(.text)
        ASSERT(ABSOLUTE(.) == 0x8004eca0, "src/n64/race/racercamerainit.c");
        *libxg1_n64_race.a:racercamerainit.c.obj(.text)
        ASSERT(ABSOLUTE(.) == 0x8004ee30, "src/n64/track/collisioncontact.c");
        *libxg1_n64_track.a:collisioncontact.c.obj(.text)
        ASSERT(ABSOLUTE(.) == 0x8004ee58, "src/n64/race/racerreset.c");
        *libxg1_n64_race.a:racerreset.c.obj(.text)
        ASSERT(ABSOLUTE(.) == 0x8004f498, "src/n64/resource/levelrelocate.c");
        *libxg1_n64_resource.a:levelrelocate.c.obj(.text)
        ASSERT(ABSOLUTE(.) == 0x8004f830, "src/n64/graphics/packedgeometry.c");
        *libxg1_n64_graphics.a:packedgeometry.c.obj(.text)
        ASSERT(ABSOLUTE(.) == 0x8004f8a8, "src/n64/graphics/textureutil.c");
        *libxg1_n64_graphics.a:textureutil.c.obj(.text)
        ASSERT(ABSOLUTE(.) == 0x8004f954, "src/n64/resource/levelresources.c");
        *libxg1_n64_resource.a:levelresources.c.obj(.text)
        KEEP(*image.o(.image.800519a4))
        ASSERT(ABSOLUTE(.) == 0x800519a8, "src/n64/runtime/graphicsmemory.c");
        *libxg1_n64_runtime.a:graphicsmemory.c.obj(.text)
        ASSERT(ABSOLUTE(.) == 0x800519d4, "src/n64/graphics/framebuffer.c");
        *libxg1_n64_graphics.a:framebuffer.c.obj(.text)
        ASSERT(ABSOLUTE(.) == 0x80051aa4, "src/n64/transition/topbottomwipe.c");
        *libxg1_n64_transition.a:topbottomwipe.c.obj(.text)
        ASSERT(ABSOLUTE(.) == 0x80051c28, "src/n64/race/raceinit.c");
        *libxg1_n64_race.a:raceinit.c.obj(.text)
        ASSERT(ABSOLUTE(.) == 0x800524e8, "src/n64/runtime/raceworker.c");
        *libxg1_n64_runtime.a:raceworker.c.obj(.text)
        ASSERT(ABSOLUTE(.) == 0x800538dc, "src/n64/runtime/racethreadstart.c");
        *libxg1_n64_runtime.a:racethreadstart.c.obj(.text)
        ASSERT(ABSOLUTE(.) == 0x80053978, "src/n64/runtime/gamescheduler.c");
        *libxg1_n64_runtime.a:gamescheduler.c.obj(.text)
        KEEP(*image.o(.image.80054664))
        ASSERT(ABSOLUTE(.) == 0x80054668, "src/common/vectornormalizeunchecked.c");
        *libxg1_common.a:vectornormalizeunchecked.c.obj(.text)
        ASSERT(ABSOLUTE(.) == 0x800546b0, "src/common/vectornormalize.c");
        *libxg1_common.a:vectornormalize.c.obj(.text)
        ASSERT(ABSOLUTE(.) == 0x8005472c, "src/common/matrixrotate.c");
        *libxg1_common.a:matrixrotate.c.obj(.text)
        ASSERT(ABSOLUTE(.) == 0x80054b18, "src/n64/graphics/matrixtranslate.c");
        *libxg1_n64_graphics.a:matrixtranslate.c.obj(.text)
        ASSERT(ABSOLUTE(.) == 0x80054c54, "src/n64/graphics/matrixmultiply.c");
        *libxg1_n64_graphics.a:matrixmultiply.c.obj(.text)
        ASSERT(ABSOLUTE(.) == 0x800554b8, "src/common/affinepoint.c");
        *libxg1_common.a:affinepoint.c.obj(.text)
        ASSERT(ABSOLUTE(.) == 0x80055564, "src/n64/graphics/project_point_guarded.c");
        *libxg1_n64_graphics.a:project_point_guarded.c.obj(.text)
        ASSERT(ABSOLUTE(.) == 0x80055644, "src/n64/graphics/matrixpack.c");
        *libxg1_n64_graphics.a:matrixpack.c.obj(.text)
        ASSERT(ABSOLUTE(.) == 0x80055854, "src/n64/graphics/matrix.c");
        *libxg1_n64_graphics.a:matrix.c.obj(.text)
        ASSERT(ABSOLUTE(.) == 0x8005587c, "src/common/trianglecross.c");
        *libxg1_common.a:trianglecross.c.obj(.text)
        ASSERT(ABSOLUTE(.) == 0x8005593c, "src/common/vectorcrossfallback.c");
        *libxg1_common.a:vectorcrossfallback.c.obj(.text)
        ASSERT(ABSOLUTE(.) == 0x800559e8, "src/common/vector.c");
        *libxg1_common.a:vector.c.obj(.text)
        ASSERT(ABSOLUTE(.) == 0x80055a18, "src/common/trianglenormal.c");
        *libxg1_common.a:trianglenormal.c.obj(.text)
        ASSERT(ABSOLUTE(.) == 0x80055be8, "src/n64/track/fixedorientation.c");
        *libxg1_n64_track.a:fixedorientation.c.obj(.text)
        ASSERT(ABSOLUTE(.) == 0x800560bc, "src/common/orientationmatrix.c");
        *libxg1_common.a:orientationmatrix.c.obj(.text)
        ASSERT(ABSOLUTE(.) == 0x8005649c, "src/common/viewrotation.c");
        *libxg1_common.a:viewrotation.c.obj(.text)
        ASSERT(ABSOLUTE(.) == 0x80056704, "src/n64/track/positiontargetframe.c");
        *libxg1_n64_track.a:positiontargetframe.c.obj(.text)
        ASSERT(ABSOLUTE(.) == 0x80056a9c, "src/common/boundedrandom.c");
        *libxg1_common.a:boundedrandom.c.obj(.text)
        ASSERT(ABSOLUTE(.) == 0x80056b40, "src/common/interpolateinteger.c");
        *libxg1_common.a:interpolateinteger.c.obj(.text)
        ASSERT(ABSOLUTE(.) == 0x80056b64, "src/common/interpolate.c");
        *libxg1_common.a:interpolate.c.obj(.text)
        ASSERT(ABSOLUTE(.) == 0x80056ba0, "src/n64/resource/lzssstreambyte.c");
        *libxg1_n64_resource.a:lzssstreambyte.c.obj(.text)
        ASSERT(ABSOLUTE(.) == 0x80056d1c, "src/n64/resource/resourcestream.c");
        *libxg1_n64_resource.a:resourcestream.c.obj(.text)
        ASSERT(ABSOLUTE(.) == 0x80056d74, "src/n64/resource/romdmabuffered.c");
        *libxg1_n64_resource.a:romdmabuffered.c.obj(.text)
        ASSERT(ABSOLUTE(.) == 0x80056fac, "src/n64/resource/lzssdecode.c");
        *libxg1_n64_resource.a:lzssdecode.c.obj(.text)
        ASSERT(ABSOLUTE(.) == 0x80057324, "src/common/lzhuftreeinit.c");
        *libxg1_common.a:lzhuftreeinit.c.obj(.text)
        ASSERT(ABSOLUTE(.) == 0x80057428, "src/common/lzhufrebuild.c");
        *libxg1_common.a:lzhufrebuild.c.obj(.text)
        ASSERT(ABSOLUTE(.) == 0x80057698, "src/n64/resource/lzhufdecode.c");
        *libxg1_n64_resource.a:lzhufdecode.c.obj(.text)
        ASSERT(ABSOLUTE(.) == 0x80057de0, "src/n64/resource/lzhufinit.c");
        *libxg1_n64_resource.a:lzhufinit.c.obj(.text)
        ASSERT(ABSOLUTE(.) == 0x80057f48, "src/n64/resource/lzhufbyte.c");
        *libxg1_n64_resource.a:lzhufbyte.c.obj(.text)
        ASSERT(ABSOLUTE(.) == 0x80058574, "src/n64/resource/lzhuf.c");
        *libxg1_n64_resource.a:lzhuf.c.obj(.text)
        ASSERT(ABSOLUTE(.) == 0x80058594, "src/n64/resource/lzss.c");
        *libxg1_n64_resource.a:lzss.c.obj(.text)
        ASSERT(ABSOLUTE(.) == 0x800585b8, "src/n64/audio/audiodmacache.c");
        *libxg1_n64_audio.a:audiodmacache.c.obj(.text)
        ASSERT(ABSOLUTE(.) == 0x80058738, "src/n64/audio/audiodmacacheinit.c");
        *libxg1_n64_audio.a:audiodmacacheinit.c.obj(.text)
        ASSERT(ABSOLUTE(.) == 0x800587e8, "src/n64/audio/audiodmarecycle.c");
        *libxg1_n64_audio.a:audiodmarecycle.c.obj(.text)
        ASSERT(ABSOLUTE(.) == 0x80058890, "src/n64/audio/audioinit.c");
        *libxg1_n64_audio.a:audioinit.c.obj(.text)
        ASSERT(ABSOLUTE(.) == 0x80058d7c, "src/n64/audio/audiosubmit.c");
        *libxg1_n64_audio.a:audiosubmit.c.obj(.text)
        ASSERT(ABSOLUTE(.) == 0x80058f58, "src/n64/audio/audioframetask.c");
        *libxg1_n64_audio.a:audioframetask.c.obj(.text)
        ASSERT(ABSOLUTE(.) == 0x80059170, "src/n64/audio/sound.c");
        *libxg1_n64_audio.a:sound.c.obj(.text)
        ASSERT(ABSOLUTE(.) == 0x80059218, "src/n64/audio/musicfadedurations.c");
        *libxg1_n64_audio.a:musicfadedurations.c.obj(.text)
        ASSERT(ABSOLUTE(.) == 0x800592e8, "src/n64/audio/musicplayback.c");
        *libxg1_n64_audio.a:musicplayback.c.obj(.text)
        ASSERT(ABSOLUTE(.) == 0x80059584, "src/n64/audio/soundeffectqueue.c");
        *libxg1_n64_audio.a:soundeffectqueue.c.obj(.text)
        ASSERT(ABSOLUTE(.) == 0x8005963c, "src/n64/audio/soundeffectcallbackqueue.c");
        *libxg1_n64_audio.a:soundeffectcallbackqueue.c.obj(.text)
        ASSERT(ABSOLUTE(.) == 0x800596f4, "src/n64/audio/soundslots.c");
        *libxg1_n64_audio.a:soundslots.c.obj(.text)
        ASSERT(ABSOLUTE(.) == 0x80059868, "src/n64/audio/soundeffectvolume.c");
        *libxg1_n64_audio.a:soundeffectvolume.c.obj(.text)
        ASSERT(ABSOLUTE(.) == 0x80059898, "src/n64/audio/soundeffectupdate.c");
        *libxg1_n64_audio.a:soundeffectupdate.c.obj(.text)
        ASSERT(ABSOLUTE(.) == 0x8005a038, "src/n64/audio/spatialsound.c");
        *libxg1_n64_audio.a:spatialsound.c.obj(.text)
        ASSERT(ABSOLUTE(.) == 0x8005a4e8, "src/n64/audio/spatialsoundrequest.c");
        *libxg1_n64_audio.a:spatialsoundrequest.c.obj(.text)
        ASSERT(ABSOLUTE(.) == 0x8005a52c, "src/n64/audio/spatialsoundplay.c");
        *libxg1_n64_audio.a:spatialsoundplay.c.obj(.text)
        ASSERT(ABSOLUTE(.) == 0x8005a5c0, "src/n64/audio/racerspatialparameters.c");
        *libxg1_n64_audio.a:racerspatialparameters.c.obj(.text)
        ASSERT(ABSOLUTE(.) == 0x8005a63c, "src/n64/audio/racerspatialsound.c");
        *libxg1_n64_audio.a:racerspatialsound.c.obj(.text)
        ASSERT(ABSOLUTE(.) == 0x8005a6a0, "src/n64/audio/racerspatialsoundplay.c");
        *libxg1_n64_audio.a:racerspatialsoundplay.c.obj(.text)
        ASSERT(ABSOLUTE(.) == 0x8005a764, "src/n64/audio/spatialsoundlifecycle.c");
        *libxg1_n64_audio.a:spatialsoundlifecycle.c.obj(.text)
        ASSERT(ABSOLUTE(.) == 0x8005a8e8, "src/n64/audio/weapontrackedsound.c");
        *libxg1_n64_audio.a:weapontrackedsound.c.obj(.text)
        ASSERT(ABSOLUTE(.) == 0x8005a95c, "src/n64/audio/weaponaudiblesound.c");
        *libxg1_n64_audio.a:weaponaudiblesound.c.obj(.text)
        ASSERT(ABSOLUTE(.) == 0x8005a9d8, "src/n64/audio/combatobjectsound.c");
        *libxg1_n64_audio.a:combatobjectsound.c.obj(.text)
        ASSERT(ABSOLUTE(.) == 0x8005aa34, "src/n64/audio/guidedprojectilesound.c");
        *libxg1_n64_audio.a:guidedprojectilesound.c.obj(.text)
        ASSERT(ABSOLUTE(.) == 0x8005aa7c, "src/n64/audio/decayingsound.c");
        *libxg1_n64_audio.a:decayingsound.c.obj(.text)
        ASSERT(ABSOLUTE(.) == 0x8005ab24, "src/n64/audio/audiolistenerrange.c");
        *libxg1_n64_audio.a:audiolistenerrange.c.obj(.text)
        ASSERT(ABSOLUTE(.) == 0x8005abe4, "src/n64/audio/objectproxsound.c");
        *libxg1_n64_audio.a:objectproxsound.c.obj(.text)
        ASSERT(ABSOLUTE(.) == 0x8005ac6c, "src/n64/audio/objectenginesound.c");
        *libxg1_n64_audio.a:objectenginesound.c.obj(.text)
        ASSERT(ABSOLUTE(.) == 0x8005acf8, "src/n64/audio/enginecallback.c");
        *libxg1_n64_audio.a:enginecallback.c.obj(.text)
        ASSERT(ABSOLUTE(.) == 0x8005aff8, "src/n64/audio/windcallback.c");
        *libxg1_n64_audio.a:windcallback.c.obj(.text)
        ASSERT(ABSOLUTE(.) == 0x8005b30c, "src/n64/audio/continuoussoundinit.c");
        *libxg1_n64_audio.a:continuoussoundinit.c.obj(.text)
        ASSERT(ABSOLUTE(.) == 0x8005b3ac, "src/n64/audio/continuoussound.c");
        *libxg1_n64_audio.a:continuoussound.c.obj(.text)
        ASSERT(ABSOLUTE(.) == 0x8005b7d8, "src/n64/audio/audiosnapshot.c");
        *libxg1_n64_audio.a:audiosnapshot.c.obj(.text)
        KEEP(*image.o(.image.8005ba2c))
        ASSERT(ABSOLUTE(.) == 0x8005ba30, "src/n64/frontend/menusceneinit.c");
        *libxg1_n64_frontend.a:menusceneinit.c.obj(.text)
        ASSERT(ABSOLUTE(.) == 0x8005bbd0, "src/n64/frontend/menuresources.c");
        *libxg1_n64_frontend.a:menuresources.c.obj(.text)
        ASSERT(ABSOLUTE(.) == 0x8005bdd0, "src/n64/race/raceinterface.c");
        *libxg1_n64_race.a:raceinterface.c.obj(.text)
        ASSERT(ABSOLUTE(.) == 0x8005c0a8, "src/n64/transition/menutransition.c");
        *libxg1_n64_transition.a:menutransition.c.obj(.text)
        ASSERT(ABSOLUTE(.) == 0x8005c2e4, "src/n64/frontend/menuworker.c");
        *libxg1_n64_frontend.a:menuworker.c.obj(.text)
        ASSERT(ABSOLUTE(.) == 0x8005c714, "src/n64/runtime/taskthread.c");
        *libxg1_n64_runtime.a:taskthread.c.obj(.text)
        ASSERT(ABSOLUTE(.) == 0x8005c7b0, "src/n64/frontend/menuquadtexture.c");
        *libxg1_n64_frontend.a:menuquadtexture.c.obj(.text)
        ASSERT(ABSOLUTE(.) == 0x8005c858, "src/n64/frontend/menuquadxy.c");
        *libxg1_n64_frontend.a:menuquadxy.c.obj(.text)
        ASSERT(ABSOLUTE(.) == 0x8005cae0, "src/n64/frontend/menuquadxz.c");
        *libxg1_n64_frontend.a:menuquadxz.c.obj(.text)
        ASSERT(ABSOLUTE(.) == 0x8005cd68, "src/n64/frontend/menuquaduv.c");
        *libxg1_n64_frontend.a:menuquaduv.c.obj(.text)
        ASSERT(ABSOLUTE(.) == 0x8005d12c, "src/n64/frontend/menuquadbatch.c");
        *libxg1_n64_frontend.a:menuquadbatch.c.obj(.text)
        ASSERT(ABSOLUTE(.) == 0x8005d7a8, "src/n64/frontend/menulocalizationload.c");
        *libxg1_n64_frontend.a:menulocalizationload.c.obj(.text)
        ASSERT(ABSOLUTE(.) == 0x8005d830, "src/n64/frontend/menulocalization.c");
        *libxg1_n64_frontend.a:menulocalization.c.obj(.text)
        ASSERT(ABSOLUTE(.) == 0x8005d840, "src/n64/resource/localization.c");
        *libxg1_n64_resource.a:localization.c.obj(.text)
        ASSERT(ABSOLUTE(.) == 0x8005d890, "src/common/numberedwidestring.c");
        *libxg1_common.a:numberedwidestring.c.obj(.text)
        ASSERT(ABSOLUTE(.) == 0x8005da0c, "src/common/widestringsubstitute.c");
        *libxg1_common.a:widestringsubstitute.c.obj(.text)
        ASSERT(ABSOLUTE(.) == 0x8005da70, "src/common/random.c");
        *libxg1_common.a:random.c.obj(.text)
        ASSERT(ABSOLUTE(.) == 0x8005da90, "src/common/randomnext.c");
        *libxg1_common.a:randomnext.c.obj(.text)
        ASSERT(ABSOLUTE(.) == 0x8005db1c, "src/common/memorymove.c");
        *libxg1_common.a:memorymove.c.obj(.text)
        ASSERT(ABSOLUTE(.) == 0x8005dc08, "src/common/memfill.c");
        *libxg1_common.a:memfill.c.obj(.text)
        ASSERT(ABSOLUTE(.) == 0x8005dc74, "src/n64/runtime/memcompare.c");
        *libxg1_n64_runtime.a:memcompare.c.obj(.text)
        ASSERT(ABSOLUTE(.) == 0x8005dcbc, "src/common/scaledeuler.c");
        *libxg1_common.a:scaledeuler.c.obj(.text)
        ASSERT(ABSOLUTE(.) == 0x8005de84, "src/n64/track/fixedscaledeuler.c");
        *libxg1_n64_track.a:fixedscaledeuler.c.obj(.text)
        ASSERT(ABSOLUTE(.) == 0x8005e054, "src/n64/scene/racercheatbillboard.c");
        *libxg1_n64_scene.a:racercheatbillboard.c.obj(.text)
        ASSERT(ABSOLUTE(.) == 0x8005e21c, "src/n64/frontend/namecheatartwork.c");
        *libxg1_n64_frontend.a:namecheatartwork.c.obj(.text)
        ASSERT(ABSOLUTE(.) == 0x8005e50c, "src/n64/frontend/frontendexit.c");
        *libxg1_n64_frontend.a:frontendexit.c.obj(.text)
        KEEP(*image.o(.image.8005e534))
        ASSERT(ABSOLUTE(.) == 0x8005e538, "src/n64/frontend/menuscreeninsert.c");
        *libxg1_n64_frontend.a:menuscreeninsert.c.obj(.text)
        ASSERT(ABSOLUTE(.) == 0x8005e690, "src/n64/frontend/menuscreenclose.c");
        *libxg1_n64_frontend.a:menuscreenclose.c.obj(.text)
        ASSERT(ABSOLUTE(.) == 0x8005e6f4, "src/n64/frontend/menufocus.c");
        *libxg1_n64_frontend.a:menufocus.c.obj(.text)
        ASSERT(ABSOLUTE(.) == 0x8005e754, "src/n64/frontend/menuscreenpresent.c");
        *libxg1_n64_frontend.a:menuscreenpresent.c.obj(.text)
        ASSERT(ABSOLUTE(.) == 0x8005e7a4, "src/n64/frontend/menu.c");
        *libxg1_n64_frontend.a:menu.c.obj(.text)
        ASSERT(ABSOLUTE(.) == 0x8005e81c, "src/n64/frontend/menuscreenindex.c");
        *libxg1_n64_frontend.a:menuscreenindex.c.obj(.text)
        ASSERT(ABSOLUTE(.) == 0x8005e8dc, "src/n64/frontend/menuscreencurrent.c");
        *libxg1_n64_frontend.a:menuscreencurrent.c.obj(.text)
        ASSERT(ABSOLUTE(.) == 0x8005e910, "src/n64/frontend/menufocused.c");
        *libxg1_n64_frontend.a:menufocused.c.obj(.text)
        ASSERT(ABSOLUTE(.) == 0x8005e95c, "src/n64/frontend/menuinput.c");
        *libxg1_n64_frontend.a:menuinput.c.obj(.text)
        ASSERT(ABSOLUTE(.) == 0x8005ec5c, "src/n64/frontend/menustack.c");
        *libxg1_n64_frontend.a:menustack.c.obj(.text)
        ASSERT(ABSOLUTE(.) == 0x8005ef40, "src/n64/frontend/menustackrender.c");
        *libxg1_n64_frontend.a:menustackrender.c.obj(.text)
        ASSERT(ABSOLUTE(.) == 0x8005f0a4, "src/n64/frontend/menuclosecountdown.c");
        *libxg1_n64_frontend.a:menuclosecountdown.c.obj(.text)
        ASSERT(ABSOLUTE(.) == 0x8005f14c, "src/n64/frontend/menufadehook.c");
        *libxg1_n64_frontend.a:menufadehook.c.obj(.text)
        ASSERT(ABSOLUTE(.) == 0x8005f154, "src/n64/frontend/menufade.c");
        *libxg1_n64_frontend.a:menufade.c.obj(.text)
        ASSERT(ABSOLUTE(.) == 0x8005f528, "src/n64/transition/fadeoverlay.c");
        *libxg1_n64_transition.a:fadeoverlay.c.obj(.text)
        ASSERT(ABSOLUTE(.) == 0x80060218, "src/n64/transition/hingedstripwipe.c");
        *libxg1_n64_transition.a:hingedstripwipe.c.obj(.text)
        ASSERT(ABSOLUTE(.) == 0x80060724, "src/n64/transition/scatterwipe.c");
        *libxg1_n64_transition.a:scatterwipe.c.obj(.text)
        ASSERT(ABSOLUTE(.) == 0x80060a48, "src/n64/frontend/localizedbannerstart.c");
        *libxg1_n64_frontend.a:localizedbannerstart.c.obj(.text)
        ASSERT(ABSOLUTE(.) == 0x80060b14, "src/n64/frontend/transientmessagehooks.c");
        *libxg1_n64_frontend.a:transientmessagehooks.c.obj(.text)
        ASSERT(ABSOLUTE(.) == 0x80060b24, "src/n64/frontend/localizedbannerupdate.c");
        *libxg1_n64_frontend.a:localizedbannerupdate.c.obj(.text)
        ASSERT(ABSOLUTE(.) == 0x80060be4, "src/n64/frontend/localizedbanner.c");
        *libxg1_n64_frontend.a:localizedbanner.c.obj(.text)
        KEEP(*image.o(.image.80060e84))
        ASSERT(ABSOLUTE(.) == 0x80060e88, "src/n64/frontend/frontendstartup.c");
        *libxg1_n64_frontend.a:frontendstartup.c.obj(.text)
        ASSERT(ABSOLUTE(.) == 0x80060e98, "src/n64/frontend/frontendstartuphook.c");
        *libxg1_n64_frontend.a:frontendstartuphook.c.obj(.text)
        ASSERT(ABSOLUTE(.) == 0x80060ea0, "src/n64/frontend/frontendstartupupdate.c");
        *libxg1_n64_frontend.a:frontendstartupupdate.c.obj(.text)
        ASSERT(ABSOLUTE(.) == 0x80061060, "src/n64/frontend/frontendstartupmessage.c");
        *libxg1_n64_frontend.a:frontendstartupmessage.c.obj(.text)
        ASSERT(ABSOLUTE(.) == 0x8006110c, "src/n64/frontend/frontendstartupadvance.c");
        *libxg1_n64_frontend.a:frontendstartupadvance.c.obj(.text)
        KEEP(*image.o(.image.80061124))
        ASSERT(ABSOLUTE(.) == 0x80061128, "src/n64/resource/resourceinit.c");
        *libxg1_n64_resource.a:resourceinit.c.obj(.text)
        ASSERT(ABSOLUTE(.) == 0x80061220, "src/n64/resource/resourcehandleallocate.c");
        *libxg1_n64_resource.a:resourcehandleallocate.c.obj(.text)
        ASSERT(ABSOLUTE(.) == 0x80061318, "src/n64/resource/resourcepermanentalloc.c");
        *libxg1_n64_resource.a:resourcepermanentalloc.c.obj(.text)
        ASSERT(ABSOLUTE(.) == 0x80061470, "src/n64/resource/resourcecompact.c");
        *libxg1_n64_resource.a:resourcecompact.c.obj(.text)
        ASSERT(ABSOLUTE(.) == 0x80061580, "src/n64/resource/resource.c");
        *libxg1_n64_resource.a:resource.c.obj(.text)
        ASSERT(ABSOLUTE(.) == 0x8006171c, "src/n64/resource/resourcehandleload.c");
        *libxg1_n64_resource.a:resourcehandleload.c.obj(.text)
        ASSERT(ABSOLUTE(.) == 0x80061860, "src/n64/resource/resourcepermanentload.c");
        *libxg1_n64_resource.a:resourcepermanentload.c.obj(.text)
        ASSERT(ABSOLUTE(.) == 0x800619e8, "src/n64/text/fontload.c");
        *libxg1_n64_text.a:fontload.c.obj(.text)
        ASSERT(ABSOLUTE(.) == 0x80061bcc, "src/n64/text/fontfamily.c");
        *libxg1_n64_text.a:fontfamily.c.obj(.text)
        ASSERT(ABSOLUTE(.) == 0x80061c28, "src/n64/text/fontheight.c");
        *libxg1_n64_text.a:fontheight.c.obj(.text)
        ASSERT(ABSOLUTE(.) == 0x80061ca0, "src/n64/text/font.c");
        *libxg1_n64_text.a:font.c.obj(.text)
        ASSERT(ABSOLUTE(.) == 0x80061d04, "src/n64/text/fontlookup.c");
        *libxg1_n64_text.a:fontlookup.c.obj(.text)
        ASSERT(ABSOLUTE(.) == 0x8006202c, "src/n64/text/scaledglyph.c");
        *libxg1_n64_text.a:scaledglyph.c.obj(.text)
        ASSERT(ABSOLUTE(.) == 0x80062940, "src/n64/text/fontbatchqueue.c");
        *libxg1_n64_text.a:fontbatchqueue.c.obj(.text)
        ASSERT(ABSOLUTE(.) == 0x80062b78, "src/n64/text/fontbegin.c");
        *libxg1_n64_text.a:fontbegin.c.obj(.text)
        ASSERT(ABSOLUTE(.) == 0x80062c80, "src/n64/text/fontend.c");
        *libxg1_n64_text.a:fontend.c.obj(.text)
        ASSERT(ABSOLUTE(.) == 0x80062ea0, "src/n64/text/fontbatchflush.c");
        *libxg1_n64_text.a:fontbatchflush.c.obj(.text)
        ASSERT(ABSOLUTE(.) == 0x80062fe8, "src/n64/text/fontwidth.c");
        *libxg1_n64_text.a:fontwidth.c.obj(.text)
        ASSERT(ABSOLUTE(.) == 0x80063090, "src/common/widestring.c");
        *libxg1_common.a:widestring.c.obj(.text)
        ASSERT(ABSOLUTE(.) == 0x8006317c, "src/common/widesignedinteger.c");
        *libxg1_common.a:widesignedinteger.c.obj(.text)
        ASSERT(ABSOLUTE(.) == 0x80063298, "src/common/wideformat.c");
        *libxg1_common.a:wideformat.c.obj(.text)
        ASSERT(ABSOLUTE(.) == 0x80063330, "src/common/widedecimal.c");
        *libxg1_common.a:widedecimal.c.obj(.text)
        ASSERT(ABSOLUTE(.) == 0x80063518, "src/common/bytewideformat.c");
        *libxg1_common.a:bytewideformat.c.obj(.text)
        ASSERT(ABSOLUTE(.) == 0x80063820, "src/n64/text/textwrap.c");
        *libxg1_n64_text.a:textwrap.c.obj(.text)
        ASSERT(ABSOLUTE(.) == 0x800642a4, "src/n64/text/appendwidetext.c");
        *libxg1_n64_text.a:appendwidetext.c.obj(.text)
        ASSERT(ABSOLUTE(.) == 0x80064404, "src/n64/text/styledtext.c");
        *libxg1_n64_text.a:styledtext.c.obj(.text)
        ASSERT(ABSOLUTE(.) == 0x80064ae8, "src/n64/graphics/sprite.c");
        *libxg1_n64_graphics.a:sprite.c.obj(.text)
        ASSERT(ABSOLUTE(.) == 0x80064c58, "src/n64/graphics/spritebounds.c");
        *libxg1_n64_graphics.a:spritebounds.c.obj(.text)
        ASSERT(ABSOLUTE(.) == 0x80064c94, "src/n64/graphics/scaledsprite.c");
        *libxg1_n64_graphics.a:scaledsprite.c.obj(.text)
        ASSERT(ABSOLUTE(.) == 0x80066038, "src/n64/graphics/spriteaxisscale.c");
        *libxg1_n64_graphics.a:spriteaxisscale.c.obj(.text)
        KEEP(*image.o(.image.800660b4))
        ASSERT(ABSOLUTE(.) == 0x800660b8, "src/n64/frontend/racemodeconfigtable.c");
        *libxg1_n64_frontend.a:racemodeconfigtable.c.obj(.text)
        ASSERT(ABSOLUTE(.) == 0x80066120, "src/n64/save/driverprofileinit.c");
        *libxg1_n64_save.a:driverprofileinit.c.obj(.text)
        ASSERT(ABSOLUTE(.) == 0x800662e0, "src/n64/save/defaultsettings.c");
        *libxg1_n64_save.a:defaultsettings.c.obj(.text)
        ASSERT(ABSOLUTE(.) == 0x800666b4, "src/n64/save/driversavewrite.c");
        *libxg1_n64_save.a:driversavewrite.c.obj(.text)
        ASSERT(ABSOLUTE(.) == 0x80066ad4, "src/n64/save/gamesavewrite.c");
        *libxg1_n64_save.a:gamesavewrite.c.obj(.text)
        ASSERT(ABSOLUTE(.) == 0x800672d8, "src/n64/save/gamesave.c");
        *libxg1_n64_save.a:gamesave.c.obj(.text)
        ASSERT(ABSOLUTE(.) == 0x80067318, "src/n64/save/driversaveread.c");
        *libxg1_n64_save.a:driversaveread.c.obj(.text)
        ASSERT(ABSOLUTE(.) == 0x80067710, "src/n64/save/gamesaveread.c");
        *libxg1_n64_save.a:gamesaveread.c.obj(.text)
        ASSERT(ABSOLUTE(.) == 0x80068360, "src/n64/race/raceconfiguration.c");
        *libxg1_n64_race.a:raceconfiguration.c.obj(.text)
        ASSERT(ABSOLUTE(.) == 0x80068c7c, "src/n64/race/racestage.c");
        *libxg1_n64_race.a:racestage.c.obj(.text)
        ASSERT(ABSOLUTE(.) == 0x80069080, "src/n64/race/raceprogressionremaining.c");
        *libxg1_n64_race.a:raceprogressionremaining.c.obj(.text)
        ASSERT(ABSOLUTE(.) == 0x8006916c, "src/n64/race/raceentrantroster.c");
        *libxg1_n64_race.a:raceentrantroster.c.obj(.text)
        ASSERT(ABSOLUTE(.) == 0x800692d0, "src/n64/frontend/progresspassword.c");
        *libxg1_n64_frontend.a:progresspassword.c.obj(.text)
        ASSERT(ABSOLUTE(.) == 0x800696b4, "src/n64/results/resultnameentry.c");
        *libxg1_n64_results.a:resultnameentry.c.obj(.text)
        ASSERT(ABSOLUTE(.) == 0x800697c0, "src/n64/frontend/gameoptionsinit.c");
        *libxg1_n64_frontend.a:gameoptionsinit.c.obj(.text)
        ASSERT(ABSOLUTE(.) == 0x80069854, "src/n64/frontend/gameoptions.c");
        *libxg1_n64_frontend.a:gameoptions.c.obj(.text)
        ASSERT(ABSOLUTE(.) == 0x800698d4, "src/n64/frontend/gameoptionsupdate.c");
        *libxg1_n64_frontend.a:gameoptionsupdate.c.obj(.text)
        ASSERT(ABSOLUTE(.) == 0x800699dc, "src/n64/frontend/gameoptionsrender.c");
        *libxg1_n64_frontend.a:gameoptionsrender.c.obj(.text)
        ASSERT(ABSOLUTE(.) == 0x80069b98, "src/n64/frontend/artworkwidget.c");
        *libxg1_n64_frontend.a:artworkwidget.c.obj(.text)
        ASSERT(ABSOLUTE(.) == 0x80069f60, "src/n64/track/fixedslider.c");
        *libxg1_n64_track.a:fixedslider.c.obj(.text)
        ASSERT(ABSOLUTE(.) == 0x8006a274, "src/n64/results/entrant_name_result.c");
        *libxg1_n64_results.a:entrant_name_result.c.obj(.text)
        ASSERT(ABSOLUTE(.) == 0x8006a350, "src/n64/frontend/gameoptionspassword.c");
        *libxg1_n64_frontend.a:gameoptionspassword.c.obj(.text)
        KEEP(*image.o(.image.8006a3bc))
        ASSERT(ABSOLUTE(.) == 0x8006a3c0, "src/n64/runtime/hooks.c");
        *libxg1_n64_runtime.a:hooks.c.obj(.text)
        ASSERT(ABSOLUTE(.) == 0x8006a3d8, "src/n64/graphics/screenshot.c");
        *libxg1_n64_graphics.a:screenshot.c.obj(.text)
        ASSERT(ABSOLUTE(.) == 0x8006a6a0, "src/n64/graphics/viewoverlay.c");
        *libxg1_n64_graphics.a:viewoverlay.c.obj(.text)
        ASSERT(ABSOLUTE(.) == 0x8006ab30, "src/n64/hud/racerlabels.c");
        *libxg1_n64_hud.a:racerlabels.c.obj(.text)
        ASSERT(ABSOLUTE(.) == 0x8006b184, "src/n64/graphics/viewoverlaycolor.c");
        *libxg1_n64_graphics.a:viewoverlaycolor.c.obj(.text)
        ASSERT(ABSOLUTE(.) == 0x8006b1ac, "src/n64/graphics/raceviewport.c");
        *libxg1_n64_graphics.a:raceviewport.c.obj(.text)
        ASSERT(ABSOLUTE(.) == 0x8006d824, "src/n64/runtime/graphicstasksubmit.c");
        *libxg1_n64_runtime.a:graphicstasksubmit.c.obj(.text)
        ASSERT(ABSOLUTE(.) == 0x8006d93c, "src/n64/runtime/graphicstaskframe.c");
        *libxg1_n64_runtime.a:graphicstaskframe.c.obj(.text)
        ASSERT(ABSOLUTE(.) == 0x8006da40, "src/n64/race/racegraphicsbegin.c");
        *libxg1_n64_race.a:racegraphicsbegin.c.obj(.text)
        ASSERT(ABSOLUTE(.) == 0x8006dc64, "src/n64/hud/racehud.c");
        *libxg1_n64_hud.a:racehud.c.obj(.text)
        ASSERT(ABSOLUTE(.) == 0x8006f170, "src/n64/results/finishmenudisplaylist.c");
        *libxg1_n64_results.a:finishmenudisplaylist.c.obj(.text)
        ASSERT(ABSOLUTE(.) == 0x8006f1f8, "src/n64/frontend/menuselected.c");
        *libxg1_n64_frontend.a:menuselected.c.obj(.text)
        ASSERT(ABSOLUTE(.) == 0x8006f230, "src/n64/frontend/menuentryselect.c");
        *libxg1_n64_frontend.a:menuentryselect.c.obj(.text)
        ASSERT(ABSOLUTE(.) == 0x8006f28c, "src/n64/frontend/menuentryinit.c");
        *libxg1_n64_frontend.a:menuentryinit.c.obj(.text)
        ASSERT(ABSOLUTE(.) == 0x8006f390, "src/n64/frontend/menuentryrelease.c");
        *libxg1_n64_frontend.a:menuentryrelease.c.obj(.text)
        ASSERT(ABSOLUTE(.) == 0x8006f400, "src/n64/frontend/menuentryinput.c");
        *libxg1_n64_frontend.a:menuentryinput.c.obj(.text)
        ASSERT(ABSOLUTE(.) == 0x8006f5e4, "src/n64/frontend/menunavigation.c");
        *libxg1_n64_frontend.a:menunavigation.c.obj(.text)
        ASSERT(ABSOLUTE(.) == 0x8006f8c0, "src/n64/frontend/menuentryupdate.c");
        *libxg1_n64_frontend.a:menuentryupdate.c.obj(.text)
        ASSERT(ABSOLUTE(.) == 0x8006fa28, "src/n64/frontend/menuentryrender.c");
        *libxg1_n64_frontend.a:menuentryrender.c.obj(.text)
        ASSERT(ABSOLUTE(.) == 0x8006fcf8, "src/n64/frontend/textbutton.c");
        *libxg1_n64_frontend.a:textbutton.c.obj(.text)
        ASSERT(ABSOLUTE(.) == 0x8006fe70, "src/n64/frontend/choicewidget.c");
        *libxg1_n64_frontend.a:choicewidget.c.obj(.text)
        ASSERT(ABSOLUTE(.) == 0x8007033c, "src/n64/frontend/menuentry.c");
        *libxg1_n64_frontend.a:menuentry.c.obj(.text)
        KEEP(*image.o(.image.800706cc))
        ASSERT(ABSOLUTE(.) == 0x800706d0, "src/n64/pak/controllerpakfont.c");
        *libxg1_n64_pak.a:controllerpakfont.c.obj(.text)
        ASSERT(ABSOLUTE(.) == 0x800708bc, "src/common/checksum.c");
        *libxg1_common.a:checksum.c.obj(.text)
        ASSERT(ABSOLUTE(.) == 0x80070934, "src/n64/pak/controllerpak.c");
        *libxg1_n64_pak.a:controllerpak.c.obj(.text)
        ASSERT(ABSOLUTE(.) == 0x80070944, "src/n64/frontend/menuhooks.c");
        *libxg1_n64_frontend.a:menuhooks.c.obj(.text)
        ASSERT(ABSOLUTE(.) == 0x80070954, "src/n64/pak/pakoperationui.c");
        *libxg1_n64_pak.a:pakoperationui.c.obj(.text)
        ASSERT(ABSOLUTE(.) == 0x80070b40, "src/n64/pak/pakoperationrenderhook.c");
        *libxg1_n64_pak.a:pakoperationrenderhook.c.obj(.text)
        ASSERT(ABSOLUTE(.) == 0x80070b48, "src/n64/pak/pakdispatcher.c");
        *libxg1_n64_pak.a:pakdispatcher.c.obj(.text)
        ASSERT(ABSOLUTE(.) == 0x80070ed4, "src/n64/pak/pakworkerstart.c");
        *libxg1_n64_pak.a:pakworkerstart.c.obj(.text)
        ASSERT(ABSOLUTE(.) == 0x80070f80, "src/n64/pak/pakportscanbegin.c");
        *libxg1_n64_pak.a:pakportscanbegin.c.obj(.text)
        ASSERT(ABSOLUTE(.) == 0x80071010, "src/n64/pak/pakstatuspollbegin.c");
        *libxg1_n64_pak.a:pakstatuspollbegin.c.obj(.text)
        ASSERT(ABSOLUTE(.) == 0x800710a4, "src/n64/pak/pakcapacitybegin.c");
        *libxg1_n64_pak.a:pakcapacitybegin.c.obj(.text)
        ASSERT(ABSOLUTE(.) == 0x80071168, "src/n64/pak/paksaveloadbegin.c");
        *libxg1_n64_pak.a:paksaveloadbegin.c.obj(.text)
        ASSERT(ABSOLUTE(.) == 0x80071224, "src/n64/pak/paksavewritebegin.c");
        *libxg1_n64_pak.a:paksavewritebegin.c.obj(.text)
        ASSERT(ABSOLUTE(.) == 0x800712f4, "src/n64/pak/pakdialogsession.c");
        *libxg1_n64_pak.a:pakdialogsession.c.obj(.text)
        ASSERT(ABSOLUTE(.) == 0x800713fc, "src/n64/pak/pakusableport.c");
        *libxg1_n64_pak.a:pakusableport.c.obj(.text)
        ASSERT(ABSOLUTE(.) == 0x80071448, "src/n64/pak/nestedpakdialog.c");
        *libxg1_n64_pak.a:nestedpakdialog.c.obj(.text)
        ASSERT(ABSOLUTE(.) == 0x80071650, "src/n64/pak/nestedpakfilemanager.c");
        *libxg1_n64_pak.a:nestedpakfilemanager.c.obj(.text)
        ASSERT(ABSOLUTE(.) == 0x80071770, "src/n64/pak/paklistqueue.c");
        *libxg1_n64_pak.a:paklistqueue.c.obj(.text)
        ASSERT(ABSOLUTE(.) == 0x80071820, "src/n64/pak/pakdeletequeue.c");
        *libxg1_n64_pak.a:pakdeletequeue.c.obj(.text)
        ASSERT(ABSOLUTE(.) == 0x80071928, "src/n64/pak/pakverify.c");
        *libxg1_n64_pak.a:pakverify.c.obj(.text)
        ASSERT(ABSOLUTE(.) == 0x80071c18, "src/n64/pak/pakport.c");
        *libxg1_n64_pak.a:pakport.c.obj(.text)
        ASSERT(ABSOLUTE(.) == 0x80071f68, "src/n64/pak/pakscan.c");
        *libxg1_n64_pak.a:pakscan.c.obj(.text)
        ASSERT(ABSOLUTE(.) == 0x800721c0, "src/n64/pak/pakpoll.c");
        *libxg1_n64_pak.a:pakpoll.c.obj(.text)
        ASSERT(ABSOLUTE(.) == 0x800722f0, "src/n64/pak/paklist.c");
        *libxg1_n64_pak.a:paklist.c.obj(.text)
        ASSERT(ABSOLUTE(.) == 0x8007261c, "src/n64/pak/pakdelete.c");
        *libxg1_n64_pak.a:pakdelete.c.obj(.text)
        ASSERT(ABSOLUTE(.) == 0x80072884, "src/n64/pak/pakerror.c");
        *libxg1_n64_pak.a:pakerror.c.obj(.text)
        ASSERT(ABSOLUTE(.) == 0x80072a20, "src/n64/pak/pakcapacity.c");
        *libxg1_n64_pak.a:pakcapacity.c.obj(.text)
        ASSERT(ABSOLUTE(.) == 0x80072cac, "src/n64/pak/pakread.c");
        *libxg1_n64_pak.a:pakread.c.obj(.text)
        ASSERT(ABSOLUTE(.) == 0x80073004, "src/n64/pak/pakwrite.c");
        *libxg1_n64_pak.a:pakwrite.c.obj(.text)
        ASSERT(ABSOLUTE(.) == 0x80073374, "src/n64/pak/pakdialogframe.c");
        *libxg1_n64_pak.a:pakdialogframe.c.obj(.text)
        ASSERT(ABSOLUTE(.) == 0x80073800, "src/n64/pak/pakfilebackdrop.c");
        *libxg1_n64_pak.a:pakfilebackdrop.c.obj(.text)
        ASSERT(ABSOLUTE(.) == 0x80073a0c, "src/n64/pak/pakdialoginit.c");
        *libxg1_n64_pak.a:pakdialoginit.c.obj(.text)
        ASSERT(ABSOLUTE(.) == 0x80073bc4, "src/n64/pak/pakdialogrelease.c");
        *libxg1_n64_pak.a:pakdialogrelease.c.obj(.text)
        ASSERT(ABSOLUTE(.) == 0x80073c00, "src/n64/pak/pakdialogupdate.c");
        *libxg1_n64_pak.a:pakdialogupdate.c.obj(.text)
        ASSERT(ABSOLUTE(.) == 0x80073d8c, "src/n64/pak/pakdialogrender.c");
        *libxg1_n64_pak.a:pakdialogrender.c.obj(.text)
        ASSERT(ABSOLUTE(.) == 0x80074048, "src/n64/pak/pakfilemanagerinit.c");
        *libxg1_n64_pak.a:pakfilemanagerinit.c.obj(.text)
        ASSERT(ABSOLUTE(.) == 0x8007426c, "src/n64/pak/pakfilemanagerrelease.c");
        *libxg1_n64_pak.a:pakfilemanagerrelease.c.obj(.text)
        ASSERT(ABSOLUTE(.) == 0x80074298, "src/n64/pak/pakfilemanager.c");
        *libxg1_n64_pak.a:pakfilemanager.c.obj(.text)
        ASSERT(ABSOLUTE(.) == 0x80074608, "src/n64/pak/pakfilemanagerrender.c");
        *libxg1_n64_pak.a:pakfilemanagerrender.c.obj(.text)
        ASSERT(ABSOLUTE(.) == 0x800748e4, "src/n64/pak/pakfilerow.c");
        *libxg1_n64_pak.a:pakfilerow.c.obj(.text)
        ASSERT(ABSOLUTE(.) == 0x80074c44, "src/n64/input/rumbleupdate.c");
        *libxg1_n64_input.a:rumbleupdate.c.obj(.text)
        ASSERT(ABSOLUTE(.) == 0x8007500c, "src/n64/input/racerrumblerequest.c");
        *libxg1_n64_input.a:racerrumblerequest.c.obj(.text)
        ASSERT(ABSOLUTE(.) == 0x800750a8, "src/n64/pak/controllerpakthread.c");
        *libxg1_n64_pak.a:controllerpakthread.c.obj(.text)
        ASSERT(ABSOLUTE(.) == 0x800750d0, "src/n64/runtime/interrupt.c");
        *libxg1_n64_runtime.a:interrupt.c.obj(.text)
        ASSERT(ABSOLUTE(.) == 0x80075138, "src/n64/monitor/mfs.c");
        *libxg1_n64_monitor.a:mfs.c.obj(.text)
        ASSERT(ABSOLUTE(.) == 0x80075170, "src/n64/monitor/mfsread.c");
        *libxg1_n64_monitor.a:mfsread.c.obj(.text)
        ASSERT(ABSOLUTE(.) == 0x800751f4, "src/n64/monitor/pibyte.c");
        *libxg1_n64_monitor.a:pibyte.c.obj(.text)
        ASSERT(ABSOLUTE(.) == 0x80075234, "src/n64/monitor/pibytecopy.c");
        *libxg1_n64_monitor.a:pibytecopy.c.obj(.text)
        ASSERT(ABSOLUTE(.) == 0x80075310, "src/n64/monitor/ramwordbytestore.c");
        *libxg1_n64_monitor.a:ramwordbytestore.c.obj(.text)
        ASSERT(ABSOLUTE(.) == 0x8007534c, "src/n64/monitor/piwordcopy.c");
        *libxg1_n64_monitor.a:piwordcopy.c.obj(.text)
        ASSERT(ABSOLUTE(.) == 0x80075460, "src/n64/monitor/pibytewrite.c");
        *libxg1_n64_monitor.a:pibytewrite.c.obj(.text)
        ASSERT(ABSOLUTE(.) == 0x800754d8, "src/n64/monitor/piwordwrite.c");
        *libxg1_n64_monitor.a:piwordwrite.c.obj(.text)
        ASSERT(ABSOLUTE(.) == 0x800755c4, "src/n64/monitor/pibytefill.c");
        *libxg1_n64_monitor.a:pibytefill.c.obj(.text)
        ASSERT(ABSOLUTE(.) == 0x80075690, "src/n64/monitor/pibyterangecopy.c");
        *libxg1_n64_monitor.a:pibyterangecopy.c.obj(.text)
        ASSERT(ABSOLUTE(.) == 0x80075704, "src/n64/monitor/monitortransfer.c");
        *libxg1_n64_monitor.a:monitortransfer.c.obj(.text)
        ASSERT(ABSOLUTE(.) == 0x800758b4, "src/n64/monitor/cartridgetransferinit.c");
        *libxg1_n64_monitor.a:cartridgetransferinit.c.obj(.text)
        ASSERT(ABSOLUTE(.) == 0x80075a20, "src/n64/monitor/monitorinit.c");
        *libxg1_n64_monitor.a:monitorinit.c.obj(.text)
        ASSERT(ABSOLUTE(.) == 0x80075a8c, "src/n64/monitor/monitorcommands.c");
        *libxg1_n64_monitor.a:monitorcommands.c.obj(.text)
        ASSERT(ABSOLUTE(.) == 0x80075cdc, "src/n64/monitor/monitorhostrequest.c");
        *libxg1_n64_monitor.a:monitorhostrequest.c.obj(.text)
        ASSERT(ABSOLUTE(.) == 0x80075d94, "src/common/stringutil.c");
        *libxg1_common.a:stringutil.c.obj(.text)
        ASSERT(ABSOLUTE(.) == 0x80075db4, "src/n64/monitor/hostcommand101.c");
        *libxg1_n64_monitor.a:hostcommand101.c.obj(.text)
        ASSERT(ABSOLUTE(.) == 0x80075e00, "src/n64/monitor/hostfileopen.c");
        *libxg1_n64_monitor.a:hostfileopen.c.obj(.text)
        ASSERT(ABSOLUTE(.) == 0x80075e90, "src/n64/monitor/hostfilenamerequest.c");
        *libxg1_n64_monitor.a:hostfilenamerequest.c.obj(.text)
        ASSERT(ABSOLUTE(.) == 0x80075f20, "src/n64/monitor/hostfileclose.c");
        *libxg1_n64_monitor.a:hostfileclose.c.obj(.text)
        ASSERT(ABSOLUTE(.) == 0x80075f88, "src/n64/monitor/monitorstreamread.c");
        *libxg1_n64_monitor.a:monitorstreamread.c.obj(.text)
        ASSERT(ABSOLUTE(.) == 0x8007604c, "src/n64/monitor/monitorstreamwrite.c");
        *libxg1_n64_monitor.a:monitorstreamwrite.c.obj(.text)
        ASSERT(ABSOLUTE(.) == 0x80076114, "src/n64/monitor/monitorhostcommand.c");
        *libxg1_n64_monitor.a:monitorhostcommand.c.obj(.text)
        KEEP(*image.o(.image.80076184))
        ASSERT(ABSOLUTE(.) == 0x80076188, "src/n64/monitor/monitorvectorcontinuations.s");
        *libxg1_n64_monitor.a:monitorvectorcontinuations.s.obj(.text)
        ASSERT(ABSOLUTE(.) == 0x800761f8, "src/n64/monitor/monitorvectors.s");
        *libxg1_n64_monitor.a:monitorvectors.s.obj(.text)
        ASSERT(ABSOLUTE(.) == 0x800762a4, "src/n64/monitor/monitorcache.s");
        *libxg1_n64_monitor.a:monitorcache.s.obj(.text)
        ASSERT(ABSOLUTE(.) == 0x800762dc, "src/n64/monitor/monitorstatus.c");
        *libxg1_n64_monitor.a:monitorstatus.c.obj(.text)
        ASSERT(ABSOLUTE(.) == 0x800762f4, "src/n64/monitor/monitorexception.s");
        *libxg1_n64_monitor.a:monitorexception.s.obj(.text)
        KEEP(*image.o(.image.80076a0c))
        ASSERT(ABSOLUTE(.) == 0x80076a10, "src/n64/libultra/audio/rspcommands.s");
        *libxg1_n64_libultra_audio.a:rspcommands.s.obj(.rspcommands)
        KEEP(*image.o(.image.80076e00))
        ASSERT(ABSOLUTE(.) == 0x800777b0, "src/n64/libultra/audio/rspcommands.s");
        *libxg1_n64_libultra_audio.a:rspcommands.s.obj(.rspcommands.mix)
        ASSERT(ABSOLUTE(.) == 0x80077830, "src/n64/libultra/io/rspboot.s");
        *libxg1_n64_libultra_io.a:rspboot.s.obj(.rspboot)
        KEEP(*image.o(.image.80077900))
        ASSERT(ABSOLUTE(.) == 0x80077908, "src/n64/libultra/io/rspgraphics.s");
        *libxg1_n64_libultra_io.a:rspgraphics.s.obj(.rspgraphics.command_dma)
        KEEP(*image.o(.image.8007793c))
        ASSERT(ABSOLUTE(.) == 0x80077948, "src/n64/libultra/io/rspgraphics.s");
        *libxg1_n64_libultra_io.a:rspgraphics.s.obj(.rspgraphics)
        KEEP(*image.o(.image.80077a64))
        ASSERT(ABSOLUTE(.) == 0x80077a78, "src/n64/libultra/io/rspgraphics.s");
        *libxg1_n64_libultra_io.a:rspgraphics.s.obj(.rspgraphics.commands)
        ASSERT(ABSOLUTE(.) == 0x80077c18, "src/n64/libultra/io/rspgraphics.s");
        *libxg1_n64_libultra_io.a:rspgraphics.s.obj(.rspgraphics.rdp_command)
        KEEP(*image.o(.image.80077c6c))
        ASSERT(ABSOLUTE(.) == 0x80077f10, "src/n64/libultra/io/rspgraphics.s");
        *libxg1_n64_libultra_io.a:rspgraphics.s.obj(.rspgraphics.multiply_matrices)
        KEEP(*image.o(.image.80077ff4))
        ASSERT(ABSOLUTE(.) == 0x8007c3f0, "src/common/libultra/gu/alignf.c");
        *libxg1_common_libultra_gu.a:common_libultra_gu_alignf.c.o(.text)
        ASSERT(ABSOLUTE(.) == 0x8007c5b0, "src/n64/libultra/gu/align.c");
        *libxg1_n64_libultra_gu.a:n64_libultra_gu_align.c.o(.text)
        ASSERT(ABSOLUTE(.) == 0x8007c600, "src/common/libultra/gu/sqrt.c");
        *libxg1_common_libultra_gu.a:sqrt.c.obj(.text)
        KEEP(*image.o(.image.8007c608))
        ASSERT(ABSOLUTE(.) == 0x8007c610, "src/n64/libultra/gu/cosf.c");
        *libxg1_n64_libultra_gu.a:n64_libultra_gu_cosf.c.o(.text)
        KEEP(*image.o(.image.8007c778))
        ASSERT(ABSOLUTE(.) == 0x8007c780, "src/n64/libultra/gu/coss.c");
        *libxg1_n64_libultra_gu.a:n64_libultra_gu_coss.c.o(.text)
        ASSERT(ABSOLUTE(.) == 0x8007c7b0, "src/common/libultra/gu/lookatf.c");
        *libxg1_common_libultra_gu.a:common_libultra_gu_lookatf.c.o(.text)
        ASSERT(ABSOLUTE(.) == 0x8007ca68, "src/n64/libultra/gu/lookat.c");
        *libxg1_n64_libultra_gu.a:n64_libultra_gu_lookat.c.o(.text)
        ASSERT(ABSOLUTE(.) == 0x8007cae0, "src/n64/libultra/gu/lookatreflectf.c");
        *libxg1_n64_libultra_gu.a:n64_libultra_gu_lookatreflectf.c.o(.text)
        ASSERT(ABSOLUTE(.) == 0x8007cf20, "src/n64/libultra/gu/lookatreflect.c");
        *libxg1_n64_libultra_gu.a:n64_libultra_gu_lookatreflect.c.o(.text)
        KEEP(*image.o(.image.8007cf98))
        ASSERT(ABSOLUTE(.) == 0x8007cfa0, "src/n64/libultra/gu/mtxf2l.c");
        *libxg1_n64_libultra_gu.a:n64_libultra_gu_mtxf2l.c.o(.text)
        ASSERT(ABSOLUTE(.) == 0x8007d0a0, "src/n64/libultra/gu/mtxident.c");
        *libxg1_n64_libultra_gu.a:n64_libultra_gu_mtxident.c.o(.text)
        ASSERT(ABSOLUTE(.) == 0x8007d158, "src/n64/libultra/gu/mtxl2f.c");
        *libxg1_n64_libultra_gu.a:n64_libultra_gu_mtxl2f.c.o(.text)
        KEEP(*image.o(.image.8007d20c))
        ASSERT(ABSOLUTE(.) == 0x8007d210, "src/common/libultra/gu/mtxxfmf.c");
        *libxg1_common_libultra_gu.a:common_libultra_gu_mtxxfmf.c.o(.text)
        ASSERT(ABSOLUTE(.) == 0x8007d2b0, "src/common/libultra/gu/mtxcatf.c");
        *libxg1_common_libultra_gu.a:common_libultra_gu_mtxcatf.c.o(.text)
        KEEP(*image.o(.image.8007d418))
        ASSERT(ABSOLUTE(.) == 0x8007d420, "src/n64/libultra/gu/mtxxfml.c");
        *libxg1_n64_libultra_gu.a:n64_libultra_gu_mtxxfml.c.o(.text)
        ASSERT(ABSOLUTE(.) == 0x8007d480, "src/n64/libultra/gu/mtxcatl.c");
        *libxg1_n64_libultra_gu.a:n64_libultra_gu_mtxcatl.c.o(.text)
        KEEP(*image.o(.image.8007d4d8))
        ASSERT(ABSOLUTE(.) == 0x8007d4e0, "src/common/libultra/gu/normalize.c");
        *libxg1_common_libultra_gu.a:common_libultra_gu_normalize.c.o(.text)
        KEEP(*image.o(.image.8007d564))
        ASSERT(ABSOLUTE(.) == 0x8007d570, "src/common/libultra/gu/orthof.c");
        *libxg1_common_libultra_gu.a:common_libultra_gu_orthof.c.o(.text)
        ASSERT(ABSOLUTE(.) == 0x8007d6c4, "src/n64/libultra/gu/ortho.c");
        *libxg1_n64_libultra_gu.a:n64_libultra_gu_ortho.c.o(.text)
        KEEP(*image.o(.image.8007d72c))
        ASSERT(ABSOLUTE(.) == 0x8007d730, "src/common/libultra/gu/perspective.c");
        *libxg1_common_libultra_gu.a:common_libultra_gu_perspective.c.o(.text)
        ASSERT(ABSOLUTE(.) == 0x8007d960, "src/n64/libultra/gu/perspective.c");
        *libxg1_n64_libultra_gu.a:n64_libultra_gu_perspective.c.o(.text)
        KEEP(*image.o(.image.8007d9b8))
        ASSERT(ABSOLUTE(.) == 0x8007d9c0, "src/n64/libultra/gu/rotatef.c");
        *libxg1_n64_libultra_gu.a:n64_libultra_gu_rotatef.c.o(.text)
        ASSERT(ABSOLUTE(.) == 0x8007db54, "src/n64/libultra/gu/rotate.c");
        *libxg1_n64_libultra_gu.a:n64_libultra_gu_rotate.c.o(.text)
        KEEP(*image.o(.image.8007dba4))
        ASSERT(ABSOLUTE(.) == 0x8007dbb0, "src/common/libultra/gu/rotaterpyf.c");
        *libxg1_common_libultra_gu.a:common_libultra_gu_rotaterpyf.c.o(.text)
        ASSERT(ABSOLUTE(.) == 0x8007dcfc, "src/n64/libultra/gu/rotaterpy.c");
        *libxg1_n64_libultra_gu.a:n64_libultra_gu_rotaterpy.c.o(.text)
        KEEP(*image.o(.image.8007dd44))
        ASSERT(ABSOLUTE(.) == 0x8007dd50, "src/common/libultra/gu/scalef.c");
        *libxg1_common_libultra_gu.a:common_libultra_gu_scalef.c.o(.text)
        ASSERT(ABSOLUTE(.) == 0x8007dda4, "src/n64/libultra/gu/scale.c");
        *libxg1_n64_libultra_gu.a:n64_libultra_gu_scale.c.o(.text)
        KEEP(*image.o(.image.8007ddec))
        ASSERT(ABSOLUTE(.) == 0x8007ddf0, "src/n64/libultra/gu/sinf.c");
        *libxg1_n64_libultra_gu.a:n64_libultra_gu_sinf.c.o(.text)
        ASSERT(ABSOLUTE(.) == 0x8007dfb0, "src/n64/libultra/gu/sins.c");
        *libxg1_n64_libultra_gu.a:n64_libultra_gu_sins.c.o(.text)
        ASSERT(ABSOLUTE(.) == 0x8007e020, "src/n64/libultra/gu/translate.c");
        *libxg1_n64_libultra_gu.a:n64_libultra_gu_translate.c.o(.text)
        KEEP(*image.o(.image.8007e0bc))
        ASSERT(ABSOLUTE(.) == 0x8007e0c0, "src/common/libultra/gu/positionf.c");
        *libxg1_common_libultra_gu.a:common_libultra_gu_positionf.c.o(.text)
        ASSERT(ABSOLUTE(.) == 0x8007e270, "src/n64/libultra/gu/position.c");
        *libxg1_n64_libultra_gu.a:n64_libultra_gu_position.c.o(.text)
        KEEP(*image.o(.image.8007e2d8))
        ASSERT(ABSOLUTE(.) == 0x8007e2e0, "src/n64/libultra/os/invaldcache.s");
        *libxg1_n64_libultra_os.a:invaldcache.s.obj(.text)
        KEEP(*image.o(.image.8007e38c))
        ASSERT(ABSOLUTE(.) == 0x8007e390, "src/n64/libultra/os/invalicache.s");
        *libxg1_n64_libultra_os.a:invalicache.s.obj(.text)
        KEEP(*image.o(.image.8007e404))
        ASSERT(ABSOLUTE(.) == 0x8007e470, "src/n64/libultra/os/writebackdcache.s");
        *libxg1_n64_libultra_os.a:writebackdcache.s.obj(.text)
        KEEP(*image.o(.image.8007e4e4))
        ASSERT(ABSOLUTE(.) == 0x8007e4f0, "src/n64/libultra/os/writebackdcacheall.s");
        *libxg1_n64_libultra_os.a:writebackdcacheall.s.obj(.text)
        KEEP(*image.o(.image.8007e518))
        ASSERT(ABSOLUTE(.) == 0x8007e520, "src/n64/libultra/os/createmesgqueue.c");
        *libxg1_n64_libultra_os.a:n64_libultra_os_createmesgqueue.c.o(.text)
        KEEP(*image.o(.image.8007e54c))
        ASSERT(ABSOLUTE(.) == 0x8007e550, "src/n64/libultra/os/createthread.c");
        *libxg1_n64_libultra_os.a:n64_libultra_os_createthread.c.o(.text)
        KEEP(*image.o(.image.8007e694))
        ASSERT(ABSOLUTE(.) == 0x8007e6a0, "src/n64/libultra/os/exceptasm.s");
        *libxg1_n64_libultra_os.a:exceptasm.s.obj(.text)
        KEEP(*image.o(.image.8007efa8))
        ASSERT(ABSOLUTE(.) == 0x8007efb0, "src/n64/libultra/os/disableint.s");
        *libxg1_n64_libultra_os.a:disableint.s.obj(.text)
        ASSERT(ABSOLUTE(.) == 0x8007efd0, "src/n64/libultra/os/restoreint.s");
        *libxg1_n64_libultra_os.a:restoreint.s.obj(.text)
        KEEP(*image.o(.image.8007efec))
        ASSERT(ABSOLUTE(.) == 0x8007eff0, "src/n64/libultra/os/setintmask.s");
        *libxg1_n64_libultra_os.a:setintmask.s.obj(.text)
        ASSERT(ABSOLUTE(.) == 0x8007f090, "src/n64/libultra/os/destroythread.c");
        *libxg1_n64_libultra_os.a:n64_libultra_os_destroythread.c.o(.text)
        KEEP(*image.o(.image.8007f188))
        ASSERT(ABSOLUTE(.) == 0x8007f190, "src/n64/libultra/os/gettime.c");
        *libxg1_n64_libultra_os.a:n64_libultra_os_gettime.c.o(.text)
        KEEP(*image.o(.image.8007f214))
        ASSERT(ABSOLUTE(.) == 0x8007f220, "src/n64/libultra/os/getcount.s");
        *libxg1_n64_libultra_os.a:getcount.s.obj(.text)
        KEEP(*image.o(.image.8007f22c))
        ASSERT(ABSOLUTE(.) == 0x8007f230, "src/n64/libultra/os/initialize.c");
        *libxg1_n64_libultra_os.a:n64_libultra_os_initialize.c.o(.text)
        KEEP(*image.o(.image.8007f4bc))
        ASSERT(ABSOLUTE(.) == 0x8007f4c0, "src/n64/libultra/os/getsr.s");
        *libxg1_n64_libultra_os.a:getsr.s.obj(.text)
        KEEP(*image.o(.image.8007f4cc))
        ASSERT(ABSOLUTE(.) == 0x8007f4d0, "src/n64/libultra/os/setfpccsr.s");
        *libxg1_n64_libultra_os.a:setfpccsr.s.obj(.text)
        ASSERT(ABSOLUTE(.) == 0x8007f4e0, "src/n64/libultra/os/setsr.s");
        *libxg1_n64_libultra_os.a:setsr.s.obj(.text)
        ASSERT(ABSOLUTE(.) == 0x8007f4f0, "src/n64/libultra/os/maptlbrdb.s");
        *libxg1_n64_libultra_os.a:maptlbrdb.s.obj(.text)
        KEEP(*image.o(.image.8007f548))
        ASSERT(ABSOLUTE(.) == 0x8007f550, "src/n64/libultra/os/recvmesg.c");
        *libxg1_n64_libultra_os.a:n64_libultra_os_recvmesg.c.o(.text)
        KEEP(*image.o(.image.8007f688))
        ASSERT(ABSOLUTE(.) == 0x8007f690, "src/n64/libultra/os/sendmesg.c");
        *libxg1_n64_libultra_os.a:n64_libultra_os_sendmesg.c.o(.text)
        KEEP(*image.o(.image.8007f7dc))
        ASSERT(ABSOLUTE(.) == 0x8007f7e0, "src/n64/libultra/os/seteventmesg.c");
        *libxg1_n64_libultra_os.a:n64_libultra_os_seteventmesg.c.o(.text)
        KEEP(*image.o(.image.8007f848))
        ASSERT(ABSOLUTE(.) == 0x8007f850, "src/n64/libultra/os/setthreadpri.c");
        *libxg1_n64_libultra_os.a:n64_libultra_os_setthreadpri.c.o(.text)
        ASSERT(ABSOLUTE(.) == 0x8007f930, "src/n64/libultra/os/startthread.c");
        *libxg1_n64_libultra_os.a:n64_libultra_os_startthread.c.o(.text)
        ASSERT(ABSOLUTE(.) == 0x8007fa80, "src/n64/libultra/os/dequeuethread.c");
        *libxg1_n64_libultra_os.a:n64_libultra_os_dequeuethread.c.o(.text)
        ASSERT(ABSOLUTE(.) == 0x8007fac0, "src/n64/libultra/os/timerservicesinit.c");
        *libxg1_n64_libultra_os.a:n64_libultra_os_timerservicesinit.c.o(.text)
        ASSERT(ABSOLUTE(.) == 0x8007fb4c, "src/n64/libultra/os/timerintr.c");
        *libxg1_n64_libultra_os.a:n64_libultra_os_timerintr.c.o(.text)
        ASSERT(ABSOLUTE(.) == 0x8007fcc4, "src/n64/libultra/os/settimerintr.c");
        *libxg1_n64_libultra_os.a:n64_libultra_os_settimerintr.c.o(.text)
        ASSERT(ABSOLUTE(.) == 0x8007fd38, "src/n64/libultra/os/inserttimer.c");
        *libxg1_n64_libultra_os.a:n64_libultra_os_inserttimer.c.o(.text)
        ASSERT(ABSOLUTE(.) == 0x8007fec0, "src/n64/libultra/os/setcompare.s");
        *libxg1_n64_libultra_os.a:setcompare.s.obj(.text)
        KEEP(*image.o(.image.8007fecc))
        ASSERT(ABSOLUTE(.) == 0x8007fed0, "src/n64/libultra/os/virtualtophysical.c");
        *libxg1_n64_libultra_os.a:n64_libultra_os_virtualtophysical.c.o(.text)
        KEEP(*image.o(.image.8007ff4c))
        ASSERT(ABSOLUTE(.) == 0x8007ff50, "src/n64/libultra/os/probetlb.s");
        *libxg1_n64_libultra_os.a:probetlb.s.obj(.text)
        KEEP(*image.o(.image.80080008))
        ASSERT(ABSOLUTE(.) == 0x80080010, "src/n64/libultra/audio/bnkfnew.c");
        *libxg1_n64_libultra_audio.a:n64_libultra_audio_bnkfnew.c.o(.text)
        ASSERT(ABSOLUTE(.) == 0x80080218, "src/n64/libultra/audio/seqfilenew.c");
        *libxg1_n64_libultra_audio.a:n64_libultra_audio_seqfilenew.c.o(.text)
        KEEP(*image.o(.image.80080258))
        ASSERT(ABSOLUTE(.) == 0x80080260, "src/n64/libultra/audio/unlink.c");
        *libxg1_n64_libultra_audio.a:n64_libultra_audio_unlink.c.o(.text)
        ASSERT(ABSOLUTE(.) == 0x80080290, "src/n64/libultra/audio/link.c");
        *libxg1_n64_libultra_audio.a:n64_libultra_audio_link.c.o(.text)
        ASSERT(ABSOLUTE(.) == 0x800802b4, "src/n64/libultra/audio/close.c");
        *libxg1_n64_libultra_audio.a:n64_libultra_audio_close.c.o(.text)
        ASSERT(ABSOLUTE(.) == 0x800802ec, "src/n64/libultra/audio/init.c");
        *libxg1_n64_libultra_audio.a:n64_libultra_audio_init.c.o(.text)
        ASSERT(ABSOLUTE(.) == 0x80080320, "src/n64/libultra/audio/heapinit.c");
        *libxg1_n64_libultra_audio.a:n64_libultra_audio_heapinit.c.o(.text)
        KEEP(*image.o(.image.80080354))
        ASSERT(ABSOLUTE(.) == 0x80080360, "src/n64/libultra/audio/cseqgetloc.c");
        *libxg1_n64_libultra_audio.a:n64_libultra_audio_cseqgetloc.c.o(.text)
        ASSERT(ABSOLUTE(.) == 0x80080400, "src/n64/libultra/audio/cseqsetloc.c");
        *libxg1_n64_libultra_audio.a:n64_libultra_audio_cseqsetloc.c.o(.text)
        ASSERT(ABSOLUTE(.) == 0x800804a0, "src/n64/libultra/audio/cseqnext.c");
        *libxg1_n64_libultra_audio.a:n64_libultra_audio_cseqnext.c.o(.text)
        ASSERT(ABSOLUTE(.) == 0x800809d0, "src/n64/libultra/audio/cseqnewmarker.c");
        *libxg1_n64_libultra_audio.a:n64_libultra_audio_cseqnewmarker.c.o(.text)
        ASSERT(ABSOLUTE(.) == 0x80080b3c, "src/n64/libultra/audio/cseqgetticks.c");
        *libxg1_n64_libultra_audio.a:cseqgetticks.c.obj(.text)
        ASSERT(ABSOLUTE(.) == 0x80080b44, "src/n64/libultra/audio/cseqsectoticks.c");
        *libxg1_n64_libultra_audio.a:n64_libultra_audio_cseqsectoticks.c.o(.text)
        ASSERT(ABSOLUTE(.) == 0x80080c40, "src/n64/libultra/audio/cseqtickstosec.c");
        *libxg1_n64_libultra_audio.a:n64_libultra_audio_cseqtickstosec.c.o(.text)
        ASSERT(ABSOLUTE(.) == 0x80080cac, "src/n64/libultra/audio/cseqnextdelta.c");
        *libxg1_n64_libultra_audio.a:n64_libultra_audio_cseqnextdelta.c.o(.text)
        KEEP(*image.o(.image.80080e14))
        ASSERT(ABSOLUTE(.) == 0x80080e20, "src/n64/libultra/audio/cspgetstate.c");
        *libxg1_n64_libultra_audio.a:cspgetstate.c.obj(.text)
        KEEP(*image.o(.image.80080e28))
        ASSERT(ABSOLUTE(.) == 0x80080e30, "src/n64/libultra/audio/cspplay.c");
        *libxg1_n64_libultra_audio.a:n64_libultra_audio_cspplay.c.o(.text)
        ASSERT(ABSOLUTE(.) == 0x80080e60, "src/n64/libultra/audio/evtqflush.c");
        *libxg1_n64_libultra_audio.a:n64_libultra_audio_evtqflush.c.o(.text)
        ASSERT(ABSOLUTE(.) == 0x80080f7c, "src/n64/libultra/audio/evtqpost.c");
        *libxg1_n64_libultra_audio.a:n64_libultra_audio_evtqpost.c.o(.text)
        ASSERT(ABSOLUTE(.) == 0x800810a0, "src/n64/libultra/audio/evtqnext.c");
        *libxg1_n64_libultra_audio.a:n64_libultra_audio_evtqnext.c.o(.text)
        ASSERT(ABSOLUTE(.) == 0x8008112c, "src/n64/libultra/audio/evtqnew.c");
        *libxg1_n64_libultra_audio.a:n64_libultra_audio_evtqnew.c.o(.text)
        ASSERT(ABSOLUTE(.) == 0x800811a0, "src/n64/libultra/audio/copy.c");
        *libxg1_n64_libultra_audio.a:n64_libultra_audio_copy.c.o(.text)
        KEEP(*image.o(.image.80081214))
        ASSERT(ABSOLUTE(.) == 0x80081220, "src/n64/libultra/audio/cspsetbank.c");
        *libxg1_n64_libultra_audio.a:n64_libultra_audio_cspsetbank.c.o(.text)
        KEEP(*image.o(.image.80081254))
        ASSERT(ABSOLUTE(.) == 0x80081260, "src/n64/libultra/audio/cspsetchlpriority.c");
        *libxg1_n64_libultra_audio.a:n64_libultra_audio_cspsetchlpriority.c.o(.text)
        KEEP(*image.o(.image.800812a8))
        ASSERT(ABSOLUTE(.) == 0x800812b0, "src/n64/libultra/audio/cspsetseq.c");
        *libxg1_n64_libultra_audio.a:n64_libultra_audio_cspsetseq.c.o(.text)
        KEEP(*image.o(.image.800812e4))
        ASSERT(ABSOLUTE(.) == 0x800812f0, "src/n64/libultra/audio/cspsetvol.c");
        *libxg1_n64_libultra_audio.a:n64_libultra_audio_cspsetvol.c.o(.text)
        KEEP(*image.o(.image.8008132c))
        ASSERT(ABSOLUTE(.) == 0x80081330, "src/n64/libultra/audio/cspstop.c");
        *libxg1_n64_libultra_audio.a:n64_libultra_audio_cspstop.c.o(.text)
        ASSERT(ABSOLUTE(.) == 0x80081360, "src/n64/libultra/audio/csppostnext.c");
        *libxg1_n64_libultra_audio.a:n64_libultra_audio_csppostnext.c.o(.text)
        ASSERT(ABSOLUTE(.) == 0x800813d0, "src/n64/libultra/audio/cspmidimsg.c");
        *libxg1_n64_libultra_audio.a:n64_libultra_audio_cspmidimsg.c.o(.text)
        ASSERT(ABSOLUTE(.) == 0x80082420, "src/n64/libultra/audio/cspnew.c");
        *libxg1_n64_libultra_audio.a:n64_libultra_audio_cspnew.c.o(.text)
        KEEP(*image.o(.image.8008258c))
        ASSERT(ABSOLUTE(.) == 0x80082590, "src/n64/libultra/audio/heapalloc.c");
        *libxg1_n64_libultra_audio.a:n64_libultra_audio_heapalloc.c.o(.text)
        KEEP(*image.o(.image.800825e4))
        ASSERT(ABSOLUTE(.) == 0x800825f0, "src/n64/libultra/audio/seqplayer.c");
        *libxg1_n64_libultra_audio.a:n64_libultra_audio_seqplayer.c.o(.text)
        KEEP(*image.o(.image.80083f24))
        ASSERT(ABSOLUTE(.) == 0x80083f30, "src/n64/libultra/audio/seqgetloc.c");
        *libxg1_n64_libultra_audio.a:n64_libultra_audio_seqgetloc.c.o(.text)
        ASSERT(ABSOLUTE(.) == 0x80083f4c, "src/n64/libultra/audio/seqsetloc.c");
        *libxg1_n64_libultra_audio.a:n64_libultra_audio_seqsetloc.c.o(.text)
        ASSERT(ABSOLUTE(.) == 0x80083f68, "src/n64/libultra/audio/seqgetticks.c");
        *libxg1_n64_libultra_audio.a:seqgetticks.c.obj(.text)
        ASSERT(ABSOLUTE(.) == 0x80083f70, "src/n64/libultra/audio/seqnext.c");
        *libxg1_n64_libultra_audio.a:n64_libultra_audio_seqnext.c.o(.text)
        ASSERT(ABSOLUTE(.) == 0x800843f8, "src/n64/libultra/audio/seqnew.c");
        *libxg1_n64_libultra_audio.a:n64_libultra_audio_seqnew.c.o(.text)
        ASSERT(ABSOLUTE(.) == 0x80084550, "src/n64/libultra/audio/sndplayer.c");
        *libxg1_n64_libultra_audio.a:n64_libultra_audio_sndplayer.c.o(.text)
        ASSERT(ABSOLUTE(.) == 0x80084b24, "src/n64/libultra/audio/sndpnew.c");
        *libxg1_n64_libultra_audio.a:n64_libultra_audio_sndpnew.c.o(.text)
        KEEP(*image.o(.image.80084c58))
        ASSERT(ABSOLUTE(.) == 0x80084c60, "src/n64/libultra/audio/sndpallocate.c");
        *libxg1_n64_libultra_audio.a:n64_libultra_audio_sndpallocate.c.o(.text)
        KEEP(*image.o(.image.80084cfc))
        ASSERT(ABSOLUTE(.) == 0x80084d00, "src/n64/libultra/audio/sndpdeallocate.c");
        *libxg1_n64_libultra_audio.a:n64_libultra_audio_sndpdeallocate.c.o(.text)
        ASSERT(ABSOLUTE(.) == 0x80084d50, "src/n64/libultra/audio/sndpsetsound.c");
        *libxg1_n64_libultra_audio.a:n64_libultra_audio_sndpsetsound.c.o(.text)
        KEEP(*image.o(.image.80084d64))
        ASSERT(ABSOLUTE(.) == 0x80084d70, "src/n64/libultra/audio/sndpplay.c");
        *libxg1_n64_libultra_audio.a:n64_libultra_audio_sndpplay.c.o(.text)
        KEEP(*image.o(.image.80084dd4))
        ASSERT(ABSOLUTE(.) == 0x80084de0, "src/n64/libultra/audio/sndpstop.c");
        *libxg1_n64_libultra_audio.a:n64_libultra_audio_sndpstop.c.o(.text)
        KEEP(*image.o(.image.80084e2c))
        ASSERT(ABSOLUTE(.) == 0x80084e30, "src/n64/libultra/audio/sndpgetstate.c");
        *libxg1_n64_libultra_audio.a:n64_libultra_audio_sndpgetstate.c.o(.text)
        ASSERT(ABSOLUTE(.) == 0x80084e50, "src/n64/libultra/audio/sndpsetpitch.c");
        *libxg1_n64_libultra_audio.a:n64_libultra_audio_sndpsetpitch.c.o(.text)
        KEEP(*image.o(.image.80084ea4))
        ASSERT(ABSOLUTE(.) == 0x80084eb0, "src/n64/libultra/audio/sndpsetpriority.c");
        *libxg1_n64_libultra_audio.a:n64_libultra_audio_sndpsetpriority.c.o(.text)
        ASSERT(ABSOLUTE(.) == 0x80084ee0, "src/n64/libultra/audio/sndpsetvol.c");
        *libxg1_n64_libultra_audio.a:n64_libultra_audio_sndpsetvol.c.o(.text)
        KEEP(*image.o(.image.80084f38))
        ASSERT(ABSOLUTE(.) == 0x80084f40, "src/n64/libultra/audio/sndpsetpan.c");
        *libxg1_n64_libultra_audio.a:n64_libultra_audio_sndpsetpan.c.o(.text)
        KEEP(*image.o(.image.80084f98))
        ASSERT(ABSOLUTE(.) == 0x80084fa0, "src/n64/libultra/audio/sndpsetfxmix.c");
        *libxg1_n64_libultra_audio.a:n64_libultra_audio_sndpsetfxmix.c.o(.text)
        KEEP(*image.o(.image.80084ff8))
        ASSERT(ABSOLUTE(.) == 0x80085000, "src/n64/libultra/audio/synthesizer.c");
        *libxg1_n64_libultra_audio.a:n64_libultra_audio_synthesizer.c.o(.text)
        ASSERT(ABSOLUTE(.) == 0x800856e0, "src/n64/libultra/audio/savenew.c");
        *libxg1_n64_libultra_audio.a:n64_libultra_audio_savenew.c.o(.text)
        ASSERT(ABSOLUTE(.) == 0x80085724, "src/n64/libultra/audio/mainbusnew.c");
        *libxg1_n64_libultra_audio.a:n64_libultra_audio_mainbusnew.c.o(.text)
        ASSERT(ABSOLUTE(.) == 0x80085778, "src/n64/libultra/audio/auxbusnew.c");
        *libxg1_n64_libultra_audio.a:n64_libultra_audio_auxbusnew.c.o(.text)
        ASSERT(ABSOLUTE(.) == 0x800857cc, "src/n64/libultra/audio/resamplenew.c");
        *libxg1_n64_libultra_audio.a:n64_libultra_audio_resamplenew.c.o(.text)
        ASSERT(ABSOLUTE(.) == 0x80085854, "src/n64/libultra/audio/loadnew.c");
        *libxg1_n64_libultra_audio.a:n64_libultra_audio_loadnew.c.o(.text)
        ASSERT(ABSOLUTE(.) == 0x800858fc, "src/n64/libultra/audio/envmixernew.c");
        *libxg1_n64_libultra_audio.a:n64_libultra_audio_envmixernew.c.o(.text)
        ASSERT(ABSOLUTE(.) == 0x800859a0, "src/n64/libultra/audio/lowpassinit.c");
        *libxg1_n64_libultra_audio.a:n64_libultra_audio_lowpassinit.c.o(.text)
        ASSERT(ABSOLUTE(.) == 0x80085a40, "src/n64/libultra/audio/fxnew.c");
        *libxg1_n64_libultra_audio.a:n64_libultra_audio_fxnew.c.o(.text)
        KEEP(*image.o(.image.80085e7c))
        ASSERT(ABSOLUTE(.) == 0x80085e80, "src/n64/libultra/audio/loadparam.c");
        *libxg1_n64_libultra_audio.a:n64_libultra_audio_loadparam.c.o(.text)
        ASSERT(ABSOLUTE(.) == 0x80086054, "src/n64/libultra/audio/raw16.c");
        *libxg1_n64_libultra_audio.a:n64_libultra_audio_raw16.c.o(.text)
        ASSERT(ABSOLUTE(.) == 0x80086400, "src/n64/libultra/audio/adpcm.c");
        *libxg1_n64_libultra_audio.a:n64_libultra_audio_adpcm.c.o(.text)
        KEEP(*image.o(.image.800869cc))
        ASSERT(ABSOLUTE(.) == 0x800869d0, "src/n64/libultra/audio/auxbusparam.c");
        *libxg1_n64_libultra_audio.a:n64_libultra_audio_auxbusparam.c.o(.text)
        ASSERT(ABSOLUTE(.) == 0x80086a00, "src/n64/libultra/audio/auxbuspull.c");
        *libxg1_n64_libultra_audio.a:n64_libultra_audio_auxbuspull.c.o(.text)
        KEEP(*image.o(.image.80086ad8))
        ASSERT(ABSOLUTE(.) == 0x80086ae0, "src/n64/libultra/audio/envmixer.c");
        *libxg1_n64_libultra_audio.a:n64_libultra_audio_envmixer.c.o(.text)
        KEEP(*image.o(.image.80087734))
        ASSERT(ABSOLUTE(.) == 0x80087740, "src/n64/libultra/audio/filternew.c");
        *libxg1_n64_libultra_audio.a:n64_libultra_audio_filternew.c.o(.text)
        KEEP(*image.o(.image.8008775c))
        ASSERT(ABSOLUTE(.) == 0x80087760, "src/n64/libultra/audio/mainbusparam.c");
        *libxg1_n64_libultra_audio.a:n64_libultra_audio_mainbusparam.c.o(.text)
        ASSERT(ABSOLUTE(.) == 0x80087790, "src/n64/libultra/audio/mainbuspull.c");
        *libxg1_n64_libultra_audio.a:n64_libultra_audio_mainbuspull.c.o(.text)
        ASSERT(ABSOLUTE(.) == 0x800878b0, "src/n64/libultra/audio/resampleparam.c");
        *libxg1_n64_libultra_audio.a:n64_libultra_audio_resampleparam.c.o(.text)
        ASSERT(ABSOLUTE(.) == 0x8008799c, "src/n64/libultra/audio/resample.c");
        *libxg1_n64_libultra_audio.a:n64_libultra_audio_resample.c.o(.text)
        KEEP(*image.o(.image.80087ba4))
        ASSERT(ABSOLUTE(.) == 0x80087bb0, "src/n64/libultra/audio/fxmodulation.c");
        *libxg1_n64_libultra_audio.a:n64_libultra_audio_fxmodulation.c.o(.text)
        ASSERT(ABSOLUTE(.) == 0x80087c58, "src/n64/libultra/audio/fxlowpass.c");
        *libxg1_n64_libultra_audio.a:n64_libultra_audio_fxlowpass.c.o(.text)
        ASSERT(ABSOLUTE(.) == 0x80087d10, "src/n64/libultra/audio/fxsavebuffer.c");
        *libxg1_n64_libultra_audio.a:n64_libultra_audio_fxsavebuffer.c.o(.text)
        ASSERT(ABSOLUTE(.) == 0x80087e98, "src/n64/libultra/audio/fxloadbuffer.c");
        *libxg1_n64_libultra_audio.a:n64_libultra_audio_fxloadbuffer.c.o(.text)
        ASSERT(ABSOLUTE(.) == 0x80088024, "src/n64/libultra/audio/fxoutput.c");
        *libxg1_n64_libultra_audio.a:n64_libultra_audio_fxoutput.c.o(.text)
        ASSERT(ABSOLUTE(.) == 0x80088248, "src/n64/libultra/audio/fxparamhdl.c");
        *libxg1_n64_libultra_audio.a:n64_libultra_audio_fxparamhdl.c.o(.text)
        ASSERT(ABSOLUTE(.) == 0x800884a4, "src/n64/libultra/audio/fxparam.c");
        *libxg1_n64_libultra_audio.a:n64_libultra_audio_fxparam.c.o(.text)
        ASSERT(ABSOLUTE(.) == 0x800884bc, "src/n64/libultra/audio/fxpull.c");
        *libxg1_n64_libultra_audio.a:n64_libultra_audio_fxpull.c.o(.text)
        KEEP(*image.o(.image.800887fc))
        ASSERT(ABSOLUTE(.) == 0x80088800, "src/n64/libultra/audio/saveparam.c");
        *libxg1_n64_libultra_audio.a:n64_libultra_audio_saveparam.c.o(.text)
        ASSERT(ABSOLUTE(.) == 0x80088834, "src/n64/libultra/audio/savepull.c");
        *libxg1_n64_libultra_audio.a:n64_libultra_audio_savepull.c.o(.text)
        ASSERT(ABSOLUTE(.) == 0x800888c0, "src/n64/libultra/audio/synclearplayers.c");
        *libxg1_n64_libultra_audio.a:synclearplayers.c.obj(.text)
        KEEP(*image.o(.image.800888c8))
        ASSERT(ABSOLUTE(.) == 0x800888d0, "src/n64/libultra/audio/synaddplayer.c");
        *libxg1_n64_libultra_audio.a:n64_libultra_audio_synaddplayer.c.o(.text)
        ASSERT(ABSOLUTE(.) == 0x80088920, "src/n64/libultra/audio/synfreevoice.c");
        *libxg1_n64_libultra_audio.a:n64_libultra_audio_synfreevoice.c.o(.text)
        ASSERT(ABSOLUTE(.) == 0x800889d0, "src/n64/libultra/audio/synstopvoice.c");
        *libxg1_n64_libultra_audio.a:n64_libultra_audio_synstopvoice.c.o(.text)
        KEEP(*image.o(.image.80088a48))
        ASSERT(ABSOLUTE(.) == 0x80088a50, "src/n64/libultra/audio/synstartvoice.c");
        *libxg1_n64_libultra_audio.a:n64_libultra_audio_synstartvoice.c.o(.text)
        KEEP(*image.o(.image.80088adc))
        ASSERT(ABSOLUTE(.) == 0x80088ae0, "src/n64/libultra/audio/synstartvoiceparams.c");
        *libxg1_n64_libultra_audio.a:n64_libultra_audio_synstartvoiceparams.c.o(.text)
        KEEP(*image.o(.image.80088bc4))
        ASSERT(ABSOLUTE(.) == 0x80088bd0, "src/n64/libultra/audio/synsetpitch.c");
        *libxg1_n64_libultra_audio.a:n64_libultra_audio_synsetpitch.c.o(.text)
        KEEP(*image.o(.image.80088c54))
        ASSERT(ABSOLUTE(.) == 0x80088c60, "src/n64/libultra/audio/synsetvol.c");
        *libxg1_n64_libultra_audio.a:n64_libultra_audio_synsetvol.c.o(.text)
        KEEP(*image.o(.image.80088cfc))
        ASSERT(ABSOLUTE(.) == 0x80088d00, "src/n64/libultra/audio/synsetfxmix.c");
        *libxg1_n64_libultra_audio.a:n64_libultra_audio_synsetfxmix.c.o(.text)
        KEEP(*image.o(.image.80088d94))
        ASSERT(ABSOLUTE(.) == 0x80088da0, "src/n64/libultra/audio/synsetpan.c");
        *libxg1_n64_libultra_audio.a:n64_libultra_audio_synsetpan.c.o(.text)
        KEEP(*image.o(.image.80088e24))
        ASSERT(ABSOLUTE(.) == 0x80088e30, "src/n64/libultra/audio/synsetpriority.c");
        *libxg1_n64_libultra_audio.a:n64_libultra_audio_synsetpriority.c.o(.text)
        ASSERT(ABSOLUTE(.) == 0x80088e40, "src/n64/libultra/audio/synallocfx.c");
        *libxg1_n64_libultra_audio.a:n64_libultra_audio_synallocfx.c.o(.text)
        KEEP(*image.o(.image.80088ed8))
        ASSERT(ABSOLUTE(.) == 0x80088ee0, "src/n64/libultra/audio/cents2ratio.c");
        *libxg1_n64_libultra_audio.a:n64_libultra_audio_cents2ratio.c.o(.text)
        ASSERT(ABSOLUTE(.) == 0x80088f30, "src/n64/libultra/io/aisetfreq.c");
        *libxg1_n64_libultra_io.a:n64_libultra_io_aisetfreq.c.o(.text)
        ASSERT(ABSOLUTE(.) == 0x80089090, "src/n64/libultra/io/aisetnextbuf.c");
        *libxg1_n64_libultra_io.a:n64_libultra_io_aisetnextbuf.c.o(.text)
        KEEP(*image.o(.image.80089138))
        ASSERT(ABSOLUTE(.) == 0x80089140, "src/n64/libultra/io/aidevicebusy.c");
        *libxg1_n64_libultra_io.a:n64_libultra_io_aidevicebusy.c.o(.text)
        ASSERT(ABSOLUTE(.) == 0x80089170, "src/n64/libultra/io/sptaskload.c");
        *libxg1_n64_libultra_io.a:n64_libultra_io_sptaskload.c.o(.text)
        ASSERT(ABSOLUTE(.) == 0x8008941c, "src/n64/libultra/io/sptaskstartgo.c");
        *libxg1_n64_libultra_io.a:n64_libultra_io_sptaskstartgo.c.o(.text)
        KEEP(*image.o(.image.8008945c))
        ASSERT(ABSOLUTE(.) == 0x80089460, "src/n64/libultra/io/spdevicebusy.c");
        *libxg1_n64_libultra_io.a:n64_libultra_io_spdevicebusy.c.o(.text)
        KEEP(*image.o(.image.8008948c))
        ASSERT(ABSOLUTE(.) == 0x80089490, "src/n64/libultra/io/spsetstatus.c");
        *libxg1_n64_libultra_io.a:n64_libultra_io_spsetstatus.c.o(.text)
        KEEP(*image.o(.image.8008949c))
        ASSERT(ABSOLUTE(.) == 0x800894a0, "src/n64/libultra/io/spsetpc.c");
        *libxg1_n64_libultra_io.a:n64_libultra_io_spsetpc.c.o(.text)
        KEEP(*image.o(.image.800894d4))
        ASSERT(ABSOLUTE(.) == 0x800894e0, "src/n64/libultra/io/sprawdma.c");
        *libxg1_n64_libultra_io.a:n64_libultra_io_sprawdma.c.o(.text)
        KEEP(*image.o(.image.8008956c))
        ASSERT(ABSOLUTE(.) == 0x80089570, "src/n64/libultra/io/sptaskyield.c");
        *libxg1_n64_libultra_io.a:n64_libultra_io_sptaskyield.c.o(.text)
        ASSERT(ABSOLUTE(.) == 0x80089590, "src/n64/libultra/io/sptaskyielded.c");
        *libxg1_n64_libultra_io.a:n64_libultra_io_sptaskyielded.c.o(.text)
        ASSERT(ABSOLUTE(.) == 0x80089610, "src/n64/libultra/io/spgetstatus.c");
        *libxg1_n64_libultra_io.a:n64_libultra_io_spgetstatus.c.o(.text)
        KEEP(*image.o(.image.8008961c))
        ASSERT(ABSOLUTE(.) == 0x80089620, "src/n64/libultra/vi/createmanager.c");
        *libxg1_n64_libultra_vi.a:n64_libultra_vi_createmanager.c.o(.text)
        KEEP(*image.o(.image.80089974))
        ASSERT(ABSOLUTE(.) == 0x80089980, "src/n64/libultra/os/getthreadpri.c");
        *libxg1_n64_libultra_os.a:n64_libultra_os_getthreadpri.c.o(.text)
        KEEP(*image.o(.image.80089998))
        ASSERT(ABSOLUTE(.) == 0x800899a0, "src/n64/libultra/vi/viinit.c");
        *libxg1_n64_libultra_vi.a:n64_libultra_vi_viinit.c.o(.text)
        KEEP(*image.o(.image.80089adc))
        ASSERT(ABSOLUTE(.) == 0x80089ae0, "src/n64/libultra/vi/vigetcontext.c");
        *libxg1_n64_libultra_vi.a:vigetcontext.c.obj(.text)
        KEEP(*image.o(.image.80089aec))
        ASSERT(ABSOLUTE(.) == 0x80089af0, "src/n64/libultra/vi/visetevent.c");
        *libxg1_n64_libultra_vi.a:n64_libultra_vi_visetevent.c.o(.text)
        KEEP(*image.o(.image.80089b5c))
        ASSERT(ABSOLUTE(.) == 0x80089b60, "src/n64/libultra/vi/visetmode.c");
        *libxg1_n64_libultra_vi.a:n64_libultra_vi_visetmode.c.o(.text)
        KEEP(*image.o(.image.80089bc8))
        ASSERT(ABSOLUTE(.) == 0x80089bd0, "src/n64/libultra/vi/visetspecial.c");
        *libxg1_n64_libultra_vi.a:n64_libultra_vi_visetspecial.c.o(.text)
        KEEP(*image.o(.image.80089d88))
        ASSERT(ABSOLUTE(.) == 0x80089d90, "src/n64/libultra/vi/visetx.c");
        *libxg1_n64_libultra_vi.a:n64_libultra_vi_visetx.c.o(.text)
        KEEP(*image.o(.image.80089eb8))
        ASSERT(ABSOLUTE(.) == 0x80089ec0, "src/n64/libultra/vi/visety.c");
        *libxg1_n64_libultra_vi.a:n64_libultra_vi_visety.c.o(.text)
        KEEP(*image.o(.image.80089f18))
        ASSERT(ABSOLUTE(.) == 0x80089f20, "src/n64/libultra/vi/viswapbuf.c");
        *libxg1_n64_libultra_vi.a:n64_libultra_vi_viswapbuf.c.o(.text)
        ASSERT(ABSOLUTE(.) == 0x80089f70, "src/n64/libultra/vi/viswapcontext.c");
        *libxg1_n64_libultra_vi.a:n64_libultra_vi_viswapcontext.c.o(.text)
        KEEP(*image.o(.image.8008a2cc))
        ASSERT(ABSOLUTE(.) == 0x8008a2d0, "src/n64/libultra/vi/viblack.c");
        *libxg1_n64_libultra_vi.a:n64_libultra_vi_viblack.c.o(.text)
        ASSERT(ABSOLUTE(.) == 0x8008a340, "src/n64/libultra/io/sirawread.c");
        *libxg1_n64_libultra_io.a:n64_libultra_io_sirawread.c.o(.text)
        ASSERT(ABSOLUTE(.) == 0x8008a390, "src/n64/libultra/io/sidevicebusy.c");
        *libxg1_n64_libultra_io.a:n64_libultra_io_sidevicebusy.c.o(.text)
        KEEP(*image.o(.image.8008a3bc))
        ASSERT(ABSOLUTE(.) == 0x8008a3c0, "src/n64/libultra/io/sirawwrite.c");
        *libxg1_n64_libultra_io.a:n64_libultra_io_sirawwrite.c.o(.text)
        KEEP(*image.o(.image.8008a40c))
        ASSERT(ABSOLUTE(.) == 0x8008a410, "src/n64/libultra/io/contstartquery.c");
        *libxg1_n64_libultra_io.a:n64_libultra_io_contstartquery.c.o(.text)
        ASSERT(ABSOLUTE(.) == 0x8008a494, "src/n64/libultra/io/contgetquery.c");
        *libxg1_n64_libultra_io.a:n64_libultra_io_contgetquery.c.o(.text)
        KEEP(*image.o(.image.8008a4bc))
        ASSERT(ABSOLUTE(.) == 0x8008a4c0, "src/n64/libultra/io/sirawdma.c");
        *libxg1_n64_libultra_io.a:n64_libultra_io_sirawdma.c.o(.text)
        KEEP(*image.o(.image.8008a56c))
        ASSERT(ABSOLUTE(.) == 0x8008a570, "src/n64/libultra/io/sicreateaccessqueue.c");
        *libxg1_n64_libultra_io.a:n64_libultra_io_sicreateaccessqueue.c.o(.text)
        ASSERT(ABSOLUTE(.) == 0x8008a5c0, "src/n64/libultra/io/sigetaccess.c");
        *libxg1_n64_libultra_io.a:n64_libultra_io_sigetaccess.c.o(.text)
        ASSERT(ABSOLUTE(.) == 0x8008a604, "src/n64/libultra/io/sirelaccess.c");
        *libxg1_n64_libultra_io.a:n64_libultra_io_sirelaccess.c.o(.text)
        ASSERT(ABSOLUTE(.) == 0x8008a630, "src/n64/libultra/io/contreaddata.c");
        *libxg1_n64_libultra_io.a:n64_libultra_io_contreaddata.c.o(.text)
        KEEP(*image.o(.image.8008a888))
        ASSERT(ABSOLUTE(.) == 0x8008a890, "src/n64/libultra/io/controller.c");
        *libxg1_n64_libultra_io.a:n64_libultra_io_controller.c.o(.text)
        ASSERT(ABSOLUTE(.) == 0x8008aa88, "src/n64/libultra/io/contgetinit.c");
        *libxg1_n64_libultra_io.a:n64_libultra_io_contgetinit.c.o(.text)
        ASSERT(ABSOLUTE(.) == 0x8008ab58, "src/n64/libultra/io/contpackrequest.c");
        *libxg1_n64_libultra_io.a:n64_libultra_io_contpackrequest.c.o(.text)
        KEEP(*image.o(.image.8008ac4c))
        ASSERT(ABSOLUTE(.) == 0x8008ac50, "src/n64/libultra/os/settimer.c");
        *libxg1_n64_libultra_os.a:n64_libultra_os_settimer.c.o(.text)
        KEEP(*image.o(.image.8008ad24))
        ASSERT(ABSOLUTE(.) == 0x8008ad30, "src/n64/libultra/io/pfsallocatefile.c");
        *libxg1_n64_libultra_io.a:n64_libultra_io_pfsallocatefile.c.o(.text)
        ASSERT(ABSOLUTE(.) == 0x8008b1b4, "src/n64/libultra/io/pfsdeclarepage.c");
        *libxg1_n64_libultra_io.a:n64_libultra_io_pfsdeclarepage.c.o(.text)
        ASSERT(ABSOLUTE(.) == 0x8008b418, "src/n64/libultra/io/pfsfillpage.c");
        *libxg1_n64_libultra_io.a:n64_libultra_io_pfsfillpage.c.o(.text)
        KEEP(*image.o(.image.8008b4d8))
        ASSERT(ABSOLUTE(.) == 0x8008b4e0, "src/n64/libultra/io/contramwrite.c");
        *libxg1_n64_libultra_io.a:n64_libultra_io_contramwrite.c.o(.text)
        ASSERT(ABSOLUTE(.) == 0x8008b860, "src/n64/libultra/io/contaddresscrc.c");
        *libxg1_n64_libultra_io.a:n64_libultra_io_contaddresscrc.c.o(.text)
        ASSERT(ABSOLUTE(.) == 0x8008b910, "src/n64/libultra/io/contdatacrc.c");
        *libxg1_n64_libultra_io.a:n64_libultra_io_contdatacrc.c.o(.text)
        ASSERT(ABSOLUTE(.) == 0x8008b9e0, "src/n64/libultra/io/sumcalc.c");
        *libxg1_n64_libultra_io.a:n64_libultra_io_sumcalc.c.o(.text)
        ASSERT(ABSOLUTE(.) == 0x8008ba3c, "src/n64/libultra/io/idchecksum.c");
        *libxg1_n64_libultra_io.a:n64_libultra_io_idchecksum.c.o(.text)
        ASSERT(ABSOLUTE(.) == 0x8008baa4, "src/n64/libultra/io/pfsrepairpackid.c");
        *libxg1_n64_libultra_io.a:n64_libultra_io_pfsrepairpackid.c.o(.text)
        ASSERT(ABSOLUTE(.) == 0x8008bebc, "src/n64/libultra/io/pfscheckpackid.c");
        *libxg1_n64_libultra_io.a:n64_libultra_io_pfscheckpackid.c.o(.text)
        ASSERT(ABSOLUTE(.) == 0x8008c054, "src/n64/libultra/io/pfsgetid.c");
        *libxg1_n64_libultra_io.a:n64_libultra_io_pfsgetid.c.o(.text)
        ASSERT(ABSOLUTE(.) == 0x8008c2b0, "src/n64/libultra/io/pfscheckid.c");
        *libxg1_n64_libultra_io.a:n64_libultra_io_pfscheckid.c.o(.text)
        ASSERT(ABSOLUTE(.) == 0x8008c3ac, "src/n64/libultra/io/pfsrwinode.c");
        *libxg1_n64_libultra_io.a:n64_libultra_io_pfsrwinode.c.o(.text)
        ASSERT(ABSOLUTE(.) == 0x8008c6cc, "src/n64/libultra/io/pfsselectbank.c");
        *libxg1_n64_libultra_io.a:n64_libultra_io_pfsselectbank.c.o(.text)
        KEEP(*image.o(.image.8008c738))
        ASSERT(ABSOLUTE(.) == 0x8008c740, "src/n64/libultra/io/contramread.c");
        *libxg1_n64_libultra_io.a:n64_libultra_io_contramread.c.o(.text)
        KEEP(*image.o(.image.8008cac4))
        ASSERT(ABSOLUTE(.) == 0x8008cad0, "src/n64/libultra/io/pfsdelete.c");
        *libxg1_n64_libultra_io.a:n64_libultra_io_pfsdelete.c.o(.text)
        ASSERT(ABSOLUTE(.) == 0x8008cdb0, "src/n64/libultra/io/pfsreleasepages.c");
        *libxg1_n64_libultra_io.a:n64_libultra_io_pfsreleasepages.c.o(.text)
        ASSERT(ABSOLUTE(.) == 0x8008cfe8, "src/n64/libultra/io/pfsdeletefile.c");
        *libxg1_n64_libultra_io.a:n64_libultra_io_pfsdeletefile.c.o(.text)
        KEEP(*image.o(.image.8008d0d8))
        ASSERT(ABSOLUTE(.) == 0x8008d0e0, "src/n64/libultra/io/pfsreadwritefile.c");
        *libxg1_n64_libultra_io.a:n64_libultra_io_pfsreadwritefile.c.o(.text)
        KEEP(*image.o(.image.8008d5dc))
        ASSERT(ABSOLUTE(.) == 0x8008d5e0, "src/n64/libultra/io/pfsfilestate.c");
        *libxg1_n64_libultra_io.a:n64_libultra_io_pfsfilestate.c.o(.text)
        ASSERT(ABSOLUTE(.) == 0x8008d8d0, "src/n64/libultra/io/pfsfindfile.c");
        *libxg1_n64_libultra_io.a:n64_libultra_io_pfsfindfile.c.o(.text)
        KEEP(*image.o(.image.8008da84))
        ASSERT(ABSOLUTE(.) == 0x8008da90, "src/n64/libultra/io/pfsisplug.c");
        *libxg1_n64_libultra_io.a:n64_libultra_io_pfsisplug.c.o(.text)
        ASSERT(ABSOLUTE(.) == 0x8008dc30, "src/n64/libultra/io/pfsrequestdata.c");
        *libxg1_n64_libultra_io.a:n64_libultra_io_pfsrequestdata.c.o(.text)
        ASSERT(ABSOLUTE(.) == 0x8008dd2c, "src/n64/libultra/io/pfsgetinit.c");
        *libxg1_n64_libultra_io.a:n64_libultra_io_pfsgetinit.c.o(.text)
        KEEP(*image.o(.image.8008ddfc))
        ASSERT(ABSOLUTE(.) == 0x8008de00, "src/n64/libultra/io/pfsfreeblocks.c");
        *libxg1_n64_libultra_io.a:n64_libultra_io_pfsfreeblocks.c.o(.text)
        KEEP(*image.o(.image.8008df4c))
        ASSERT(ABSOLUTE(.) == 0x8008df50, "src/n64/libultra/io/pfsnumfiles.c");
        *libxg1_n64_libultra_io.a:n64_libultra_io_pfsnumfiles.c.o(.text)
        KEEP(*image.o(.image.8008e094))
        ASSERT(ABSOLUTE(.) == 0x8008e0a0, "src/n64/libultra/io/pfsresizefile.c");
        *libxg1_n64_libultra_io.a:n64_libultra_io_pfsresizefile.c.o(.text)
        KEEP(*image.o(.image.8008eab8))
        ASSERT(ABSOLUTE(.) == 0x8008eac0, "src/n64/libultra/io/pfsinitpak.c");
        *libxg1_n64_libultra_io.a:n64_libultra_io_pfsinitpak.c.o(.text)
        KEEP(*image.o(.image.8008ed24))
        ASSERT(ABSOLUTE(.) == 0x8008ed30, "src/n64/libultra/io/pfschecker.c");
        *libxg1_n64_libultra_io.a:n64_libultra_io_pfschecker.c.o(.text)
        ASSERT(ABSOLUTE(.) == 0x8008f790, "src/n64/libultra/io/pfsrepairid.c");
        *libxg1_n64_libultra_io.a:n64_libultra_io_pfsrepairid.c.o(.text)
        KEEP(*image.o(.image.8008f9ec))
        ASSERT(ABSOLUTE(.) == 0x8008f9f0, "src/n64/libultra/io/pfsgetstatus.c");
        *libxg1_n64_libultra_io.a:n64_libultra_io_pfsgetstatus.c.o(.text)
        KEEP(*image.o(.image.8008fafc))
        ASSERT(ABSOLUTE(.) == 0x8008fb00, "src/n64/libultra/io/motorstop.c");
        *libxg1_n64_libultra_io.a:n64_libultra_io_motorstop.c.o(.text)
        ASSERT(ABSOLUTE(.) == 0x8008fc68, "src/n64/libultra/io/motorstart.c");
        *libxg1_n64_libultra_io.a:n64_libultra_io_motorstart.c.o(.text)
        ASSERT(ABSOLUTE(.) == 0x8008fdd4, "src/n64/libultra/io/motorinit.c");
        *libxg1_n64_libultra_io.a:n64_libultra_io_motorinit.c.o(.text)
        KEEP(*image.o(.image.80090114))
        ASSERT(ABSOLUTE(.) == 0x80090120, "src/n64/libultra/io/pirawread.c");
        *libxg1_n64_libultra_io.a:n64_libultra_io_pirawread.c.o(.text)
        KEEP(*image.o(.image.80090174))
        ASSERT(ABSOLUTE(.) == 0x80090180, "src/n64/libultra/io/picreatemanager.c");
        *libxg1_n64_libultra_io.a:n64_libultra_io_picreatemanager.c.o(.text)
        KEEP(*image.o(.image.80090308))
        ASSERT(ABSOLUTE(.) == 0x80090310, "src/n64/libultra/io/pirawdma.c");
        *libxg1_n64_libultra_io.a:n64_libultra_io_pirawdma.c.o(.text)
        ASSERT(ABSOLUTE(.) == 0x800903f0, "src/n64/libultra/io/epirawdma.c");
        *libxg1_n64_libultra_io.a:n64_libultra_io_epirawdma.c.o(.text)
        KEEP(*image.o(.image.80090614))
        ASSERT(ABSOLUTE(.) == 0x80090620, "src/n64/libultra/os/cartrominit.c");
        *libxg1_n64_libultra_os.a:n64_libultra_os_cartrominit.c.o(.text)
        KEEP(*image.o(.image.8009070c))
        ASSERT(ABSOLUTE(.) == 0x80090710, "src/n64/libultra/os/leodiskinit.c");
        *libxg1_n64_libultra_os.a:n64_libultra_os_leodiskinit.c.o(.text)
        KEEP(*image.o(.image.80090808))
        ASSERT(ABSOLUTE(.) == 0x80090810, "src/n64/libultra/io/leointerrupt.c");
        *libxg1_n64_libultra_io.a:n64_libultra_io_leointerrupt.c.o(.text)
        ASSERT(ABSOLUTE(.) == 0x80090eb4, "src/n64/libultra/io/leo_abnormal_resume.c");
        *libxg1_n64_libultra_io.a:n64_libultra_io_leo_abnormal_resume.c.o(.text)
        ASSERT(ABSOLUTE(.) == 0x80090f9c, "src/n64/libultra/os/leoresume.c");
        *libxg1_n64_libultra_os.a:n64_libultra_os_leoresume.c.o(.text)
        KEEP(*image.o(.image.80091088))
        ASSERT(ABSOLUTE(.) == 0x80091090, "src/n64/libultra/io/devmgr.c");
        *libxg1_n64_libultra_io.a:n64_libultra_io_devmgr.c.o(.text)
        ASSERT(ABSOLUTE(.) == 0x80091520, "src/n64/libultra/os/resetglobalintmask.c");
        *libxg1_n64_libultra_os.a:n64_libultra_os_resetglobalintmask.c.o(.text)
        KEEP(*image.o(.image.80091578))
        ASSERT(ABSOLUTE(.) == 0x80091580, "src/n64/libultra/os/setglobalintmask.c");
        *libxg1_n64_libultra_os.a:n64_libultra_os_setglobalintmask.c.o(.text)
        KEEP(*image.o(.image.800915cc))
        ASSERT(ABSOLUTE(.) == 0x800915d0, "src/n64/libultra/os/yieldthread.c");
        *libxg1_n64_libultra_os.a:n64_libultra_os_yieldthread.c.o(.text)
        KEEP(*image.o(.image.8009161c))
        ASSERT(ABSOLUTE(.) == 0x80091620, "src/n64/libultra/io/epirawread.c");
        *libxg1_n64_libultra_io.a:n64_libultra_io_epirawread.c.o(.text)
        ASSERT(ABSOLUTE(.) == 0x80091670, "src/n64/libultra/io/epirawwrite.c");
        *libxg1_n64_libultra_io.a:n64_libultra_io_epirawwrite.c.o(.text)
        KEEP(*image.o(.image.800916bc))
        ASSERT(ABSOLUTE(.) == 0x800916c0, "src/n64/libultra/io/picreateaccessqueue.c");
        *libxg1_n64_libultra_io.a:n64_libultra_io_picreateaccessqueue.c.o(.text)
        ASSERT(ABSOLUTE(.) == 0x80091710, "src/n64/libultra/io/pigetaccess.c");
        *libxg1_n64_libultra_io.a:n64_libultra_io_pigetaccess.c.o(.text)
        ASSERT(ABSOLUTE(.) == 0x80091754, "src/n64/libultra/io/pirelaccess.c");
        *libxg1_n64_libultra_io.a:n64_libultra_io_pirelaccess.c.o(.text)
        ASSERT(ABSOLUTE(.) == 0x80091780, "src/n64/libultra/io/pistartdma.c");
        *libxg1_n64_libultra_io.a:n64_libultra_io_pistartdma.c.o(.text)
        KEEP(*image.o(.image.8009188c))
        ASSERT(ABSOLUTE(.) == 0x80091890, "src/n64/libultra/os/jammesg.c");
        *libxg1_n64_libultra_os.a:n64_libultra_os_jammesg.c.o(.text)
        ASSERT(ABSOLUTE(.) == 0x800919e0, "src/n64/libultra/io/pigetcmdq.c");
        *libxg1_n64_libultra_io.a:n64_libultra_io_pigetcmdq.c.o(.text)
        KEEP(*image.o(.image.80091a08))
        ASSERT(ABSOLUTE(.) == 0x80091a10, "src/n64/libultra/libc/bcopy.s");
        *libxg1_n64_libultra_libc.a:bcopy.s.obj(.text)
        KEEP(*image.o(.image.80091d14))
        ASSERT(ABSOLUTE(.) == 0x80091d20, "src/n64/libultra/libc/bzero.s");
        *libxg1_n64_libultra_libc.a:bzero.s.obj(.text)
        KEEP(*image.o(.image.80091dbc))
        ASSERT(ABSOLUTE(.) == 0x80091dc0, "src/common/libultra/libc/ll.c");
        *libxg1_common_libultra_libc.a:common_libultra_libc_ll.c.o(.text)
        ASSERT(ABSOLUTE(.) == 0x80092080, "src/common/libultra/libc/copyend.c");
        *libxg1_common_libultra_libc.a:common_libultra_libc_copyend.c.o(.text)
        ASSERT(ABSOLUTE(.) == 0x800920a4, "src/n64/libultra/libc/sprintf.c");
        *libxg1_n64_libultra_libc.a:n64_libultra_libc_sprintf.c.o(.text)
        KEEP(*image.o(.image.800920fc))
        ASSERT(ABSOLUTE(.) == 0x80092100, "src/common/libultra/libc/copy.c");
        *libxg1_common_libultra_libc.a:common_libultra_libc_copy.c.o(.text)
        ASSERT(ABSOLUTE(.) == 0x8009212c, "src/common/libultra/libc/strlen.c");
        *libxg1_common_libultra_libc.a:common_libultra_libc_strlen.c.o(.text)
        ASSERT(ABSOLUTE(.) == 0x80092154, "src/common/libultra/libc/strchr.c");
        *libxg1_common_libultra_libc.a:common_libultra_libc_strchr.c.o(.text)
        KEEP(*image.o(.image.80092194))
        ASSERT(ABSOLUTE(.) == 0x800921a0, "src/n64/libultra/libc/xprintf.c");
        *libxg1_n64_libultra_libc.a:n64_libultra_libc_xprintf.c.o(.text)
        KEEP(*image.o(.image.80092e58))
        ASSERT(ABSOLUTE(.) == 0x80092e60, "src/n64/libultra/libc/xlitob.c");
        *libxg1_n64_libultra_libc.a:n64_libultra_libc_xlitob.c.o(.text)
        KEEP(*image.o(.image.800930f8))
        ASSERT(ABSOLUTE(.) == 0x80093100, "src/common/libultra/libc/ldiv.c");
        *libxg1_common_libultra_libc.a:common_libultra_libc_ldiv.c.o(.text)
        KEEP(*image.o(.image.80093284))
        ASSERT(ABSOLUTE(.) == 0x80093290, "src/n64/libultra/libc/xldtob.c");
        *libxg1_n64_libultra_libc.a:n64_libultra_libc_xldtob.c.o(.text)
        KEEP(*image.o(.image.80093d4c))
        ASSERT(ABSOLUTE(.) == 0x80093d50, "src/n64/libultra/audio/synallocvoice.c");
        *libxg1_n64_libultra_audio.a:synallocvoice.c.obj(.text)
        ASSERT(ABSOLUTE(.) == 0x80093ea0, "src/n64/libultra/audio/physicalvoice.c");
        *libxg1_n64_libultra_audio.a:physicalvoice.c.obj(.text)
        KEEP(*image.o(.image.80093f5c))
        ASSERT(ABSOLUTE(.) == 0x8009a5d8, "src/n64/libultra/os/initialize.c");
        *libxg1_n64_libultra_os.a:n64_libultra_os_initialize.c.o(.data)
        KEEP(*image.o(.image.8009a5f0))
        ASSERT(ABSOLUTE(.) == 0x8009a8c8, "src/n64/libultra/audio/envmixer.c");
        *libxg1_n64_libultra_audio.a:n64_libultra_audio_envmixer.c.o(.data)
        KEEP(*image.o(.image.8009a908))
        ASSERT(ABSOLUTE(.) == 0x8009a918, "src/n64/libultra/vi/createmanager.c");
        *libxg1_n64_libultra_vi.a:n64_libultra_vi_createmanager.c.o(.data)
        KEEP(*image.o(.image.8009a920))
        ASSERT(ABSOLUTE(.) == 0x8009b7d8, "src/n64/libultra/io/picreatemanager.c");
        *libxg1_n64_libultra_io.a:n64_libultra_io_picreatemanager.c.o(.data)
        KEEP(*image.o(.image.8009b7e0))
    }
    ASSERT(ADDR(.main) + SIZEOF(.main) == 0x8009b898, ".main size differs")

    .overlay 0x8009b898 : {
        ASSERT(ABSOLUTE(.) == 0x8009b898, "src/n64/pickup/trackpickupload.c");
        *libxg1_n64_pickup.a:trackpickupload.c.obj(.rdata)
        ASSERT(ABSOLUTE(.) == 0x8009b8b0, "src/n64/pickup/trackpickup.c");
        *libxg1_n64_pickup.a:trackpickup.c.obj(.rdata)
        KEEP(*image.o(.image.8009b9bc))
        ASSERT(ABSOLUTE(.) == 0x8009b9c0, "src/n64/pickup/trackpickuprender.c");
        *libxg1_n64_pickup.a:trackpickuprender.c.obj(.rdata)
        KEEP(*image.o(.image.8009b9c4))
        ASSERT(ABSOLUTE(.) == 0x8009b9c8, "src/n64/pickup/trackpickuprecycle.c");
        *libxg1_n64_pickup.a:trackpickuprecycle.c.obj(.rdata)
        KEEP(*image.o(.image.8009b9cc))
        ASSERT(ABSOLUTE(.) == 0x8009b9d0, "src/n64/pickup/trackpickupspawn.c");
        *libxg1_n64_pickup.a:trackpickupspawn.c.obj(.rdata)
        KEEP(*image.o(.image.8009b9dc))
        ASSERT(ABSOLUTE(.) == 0x8009b9e0, "src/n64/graphics/pointlights.c");
        *libxg1_n64_graphics.a:pointlights.c.obj(.rdata)
        ASSERT(ABSOLUTE(.) == 0x8009b9ec, "src/n64/track/trackfog.c");
        *libxg1_n64_track.a:trackfog.c.obj(.rdata)
        ASSERT(ABSOLUTE(.) == 0x8009b9f8, "src/n64/race/followcamera.c");
        *libxg1_n64_race.a:followcamera.c.obj(.rdata)
        ASSERT(ABSOLUTE(.) == 0x8009bb60, "src/n64/track/pathclassify.c");
        *libxg1_n64_track.a:pathclassify.c.obj(.rdata)
        KEEP(*image.o(.image.8009bb64))
        ASSERT(ABSOLUTE(.) == 0x8009bb74, "src/n64/track/savedpathframe.c");
        *libxg1_n64_track.a:savedpathframe.c.obj(.rdata)
        ASSERT(ABSOLUTE(.) == 0x8009bb7c, "src/n64/track/pathresolve.c");
        *libxg1_n64_track.a:pathresolve.c.obj(.rdata)
        ASSERT(ABSOLUTE(.) == 0x8009bb88, "src/n64/race/racerreposition.c");
        *libxg1_n64_race.a:racerreposition.c.obj(.rdata)
        ASSERT(ABSOLUTE(.) == 0x8009bb98, "src/n64/race/racerphysics.c");
        *libxg1_n64_race.a:racerphysics.c.obj(.rdata)
        KEEP(*image.o(.image.8009be44))
        ASSERT(ABSOLUTE(.) == 0x8009be48, "src/n64/weapon/chaseformationinit.c");
        *libxg1_n64_weapon.a:chaseformationinit.c.obj(.rdata)
        ASSERT(ABSOLUTE(.) == 0x8009bec0, "src/n64/race/racerdetach.c");
        *libxg1_n64_race.a:racerdetach.c.obj(.rdata)
        KEEP(*image.o(.image.8009bec4))
        ASSERT(ABSOLUTE(.) == 0x8009bec8, "src/n64/weapon/chaseformation.c");
        *libxg1_n64_weapon.a:chaseformation.c.obj(.rdata)
        KEEP(*image.o(.image.8009bf1c))
        ASSERT(ABSOLUTE(.) == 0x8009bf20, "src/n64/track/trackmotion.c");
        *libxg1_n64_track.a:trackmotion.c.obj(.rdata)
        ASSERT(ABSOLUTE(.) == 0x8009bf44, "src/n64/track/pathweightcompare.c");
        *libxg1_n64_track.a:pathweightcompare.c.obj(.rdata)
        KEEP(*image.o(.image.8009bf4c))
        ASSERT(ABSOLUTE(.) == 0x8009bf58, "src/n64/race/racerai.c");
        *libxg1_n64_race.a:racerai.c.obj(.rdata)
        ASSERT(ABSOLUTE(.) == 0x8009c1cc, "src/n64/results/finishranking.c");
        *libxg1_n64_results.a:finishranking.c.obj(.rdata)
        ASSERT(ABSOLUTE(.) == 0x8009c1d8, "src/n64/track/trackcollisiongeometry.c");
        *libxg1_n64_track.a:trackcollisiongeometry.c.obj(.rdata)
        KEEP(*image.o(.image.8009c1e4))
        ASSERT(ABSOLUTE(.) == 0x8009c1e8, "src/n64/scene/proceduralquadload.c");
        *libxg1_n64_scene.a:proceduralquadload.c.obj(.rdata)
        ASSERT(ABSOLUTE(.) == 0x8009c1fc, "src/n64/graphics/directionalquad.c");
        *libxg1_n64_graphics.a:directionalquad.c.obj(.rdata)
        KEEP(*image.o(.image.8009c200))
        ASSERT(ABSOLUTE(.) == 0x8009c218, "src/n64/scene/sceneemitter.c");
        *libxg1_n64_scene.a:sceneemitter.c.obj(.rdata)
        KEEP(*image.o(.image.8009c220))
        ASSERT(ABSOLUTE(.) == 0x8009c22c, "src/n64/effect/randomdrift.c");
        *libxg1_n64_effect.a:randomdrift.c.obj(.rdata)
        ASSERT(ABSOLUTE(.) == 0x8009c238, "src/n64/effect/impactinit.c");
        *libxg1_n64_effect.a:impactinit.c.obj(.rdata)
        ASSERT(ABSOLUTE(.) == 0x8009c240, "src/n64/effect/racerimpactframe.c");
        *libxg1_n64_effect.a:racerimpactframe.c.obj(.rdata)
        KEEP(*image.o(.image.8009c248))
        ASSERT(ABSOLUTE(.) == 0x8009c270, "src/n64/effect/racerimpact.c");
        *libxg1_n64_effect.a:racerimpact.c.obj(.rdata)
        ASSERT(ABSOLUTE(.) == 0x8009c2c0, "src/n64/effect/racerimpactrender.c");
        *libxg1_n64_effect.a:racerimpactrender.c.obj(.rdata)
        ASSERT(ABSOLUTE(.) == 0x8009c2c8, "src/n64/effect/beamemitter.c");
        *libxg1_n64_effect.a:beamemitter.c.obj(.rdata)
        KEEP(*image.o(.image.8009c354))
        ASSERT(ABSOLUTE(.) == 0x8009c358, "src/n64/effect/beamemitterrender.c");
        *libxg1_n64_effect.a:beamemitterrender.c.obj(.rdata)
        ASSERT(ABSOLUTE(.) == 0x8009c368, "src/n64/effect/beamemittercreate.c");
        *libxg1_n64_effect.a:beamemittercreate.c.obj(.rdata)
        KEEP(*image.o(.image.8009c37c))
        ASSERT(ABSOLUTE(.) == 0x8009c3b0, "src/n64/weapon/weaponcontrols.c");
        *libxg1_n64_weapon.a:weaponcontrols.c.obj(.rdata)
        ASSERT(ABSOLUTE(.) == 0x8009c520, "src/n64/effect/areaexplosioncreate.c");
        *libxg1_n64_effect.a:areaexplosioncreate.c.obj(.rdata)
        ASSERT(ABSOLUTE(.) == 0x8009c7b4, "src/n64/effect/areaexplosion.c");
        *libxg1_n64_effect.a:areaexplosion.c.obj(.rdata)
        ASSERT(ABSOLUTE(.) == 0x8009c7c0, "src/n64/effect/shockwavecreate.c");
        *libxg1_n64_effect.a:shockwavecreate.c.obj(.rdata)
        ASSERT(ABSOLUTE(.) == 0x8009c7d4, "src/n64/effect/shockwaveburst.c");
        *libxg1_n64_effect.a:shockwaveburst.c.obj(.rdata)
        ASSERT(ABSOLUTE(.) == 0x8009c838, "src/n64/effect/shockwaverender.c");
        *libxg1_n64_effect.a:shockwaverender.c.obj(.rdata)
        ASSERT(ABSOLUTE(.) == 0x8009c854, "src/n64/effect/spinningblastcreate.c");
        *libxg1_n64_effect.a:spinningblastcreate.c.obj(.rdata)
        KEEP(*image.o(.image.8009c864))
        ASSERT(ABSOLUTE(.) == 0x8009c8b8, "src/n64/effect/spinningblast.c");
        *libxg1_n64_effect.a:spinningblast.c.obj(.rdata)
        KEEP(*image.o(.image.8009c8c4))
        ASSERT(ABSOLUTE(.) == 0x8009c8d8, "src/n64/hud/weaponhud.c");
        *libxg1_n64_hud.a:weaponhud.c.obj(.rdata)
        KEEP(*image.o(.image.8009c8f0))
        ASSERT(ABSOLUTE(.) == 0x8009c908, "src/n64/hud/turnindicator.c");
        *libxg1_n64_hud.a:turnindicator.c.obj(.rdata)
        KEEP(*image.o(.image.8009c920))
        ASSERT(ABSOLUTE(.) == 0x8009c930, "src/n64/hud/healthgauge.c");
        *libxg1_n64_hud.a:healthgauge.c.obj(.rdata)
        KEEP(*image.o(.image.8009c944))
        ASSERT(ABSOLUTE(.) == 0x8009c948, "src/n64/hud/energygauge.c");
        *libxg1_n64_hud.a:energygauge.c.obj(.rdata)
        ASSERT(ABSOLUTE(.) == 0x8009c950, "src/n64/frontend/countdownsprite.c");
        *libxg1_n64_frontend.a:countdownsprite.c.obj(.rdata)
        KEEP(*image.o(.image.8009c994))
        ASSERT(ABSOLUTE(.) == 0x8009c9d0, "src/n64/hud/rearradar.c");
        *libxg1_n64_hud.a:rearradar.c.obj(.rdata)
        ASSERT(ABSOLUTE(.) == 0x8009ca2c, "src/n64/hud/opponentmarkers.c");
        *libxg1_n64_hud.a:opponentmarkers.c.obj(.rdata)
        ASSERT(ABSOLUTE(.) == 0x8009ca50, "src/n64/hud/raceprogressstrip.c");
        *libxg1_n64_hud.a:raceprogressstrip.c.obj(.rdata)
        ASSERT(ABSOLUTE(.) == 0x8009caa0, "src/n64/results/fading_racer_notification.c");
        *libxg1_n64_results.a:fading_racer_notification.c.obj(.rdata)
        KEEP(*image.o(.image.8009caa4))
        ASSERT(ABSOLUTE(.) == 0x8009cac0, "src/n64/hud/fullracehud.c");
        *libxg1_n64_hud.a:fullracehud.c.obj(.rdata)
        KEEP(*image.o(.image.8009caf4))
        ASSERT(ABSOLUTE(.) == 0x8009caf8, "src/n64/hud/wideracehud.c");
        *libxg1_n64_hud.a:wideracehud.c.obj(.rdata)
        KEEP(*image.o(.image.8009cb2c))
        ASSERT(ABSOLUTE(.) == 0x8009cb30, "src/n64/hud/tallracehud.c");
        *libxg1_n64_hud.a:tallracehud.c.obj(.rdata)
        KEEP(*image.o(.image.8009cb64))
        ASSERT(ABSOLUTE(.) == 0x8009cb7c, "src/n64/hud/racerspeedtext.c");
        *libxg1_n64_hud.a:racerspeedtext.c.obj(.rdata)
        KEEP(*image.o(.image.8009cb80))
        ASSERT(ABSOLUTE(.) == 0x8009cba0, "src/n64/hud/hudweaponenergy.c");
        *libxg1_n64_hud.a:hudweaponenergy.c.obj(.rdata)
        KEEP(*image.o(.image.8009cba8))
        ASSERT(ABSOLUTE(.) == 0x8009cbc0, "src/n64/hud/textracehud.c");
        *libxg1_n64_hud.a:textracehud.c.obj(.rdata)
        KEEP(*image.o(.image.8009cc04))
        ASSERT(ABSOLUTE(.) == 0x8009cc10, "src/n64/weapon/pooledshotupdate.c");
        *libxg1_n64_weapon.a:pooledshotupdate.c.obj(.rdata)
        ASSERT(ABSOLUTE(.) == 0x8009cc54, "src/n64/weapon/pooledshots.c");
        *libxg1_n64_weapon.a:pooledshots.c.obj(.rdata)
        ASSERT(ABSOLUTE(.) == 0x8009cc88, "src/n64/weapon/shotdispatch.c");
        *libxg1_n64_weapon.a:shotdispatch.c.obj(.rdata)
        KEEP(*image.o(.image.8009ccec))
        ASSERT(ABSOLUTE(.) == 0x8009ccf0, "src/n64/weapon/spreadvolley.c");
        *libxg1_n64_weapon.a:spreadvolley.c.obj(.rdata)
        KEEP(*image.o(.image.8009cd04))
        ASSERT(ABSOLUTE(.) == 0x8009cd08, "src/n64/weapon/guidedformationcreate.c");
        *libxg1_n64_weapon.a:guidedformationcreate.c.obj(.rdata)
        KEEP(*image.o(.image.8009cd3c))
        ASSERT(ABSOLUTE(.) == 0x8009cd40, "src/n64/weapon/projectileformation.c");
        *libxg1_n64_weapon.a:projectileformation.c.obj(.rdata)
        KEEP(*image.o(.image.8009cd70))
        ASSERT(ABSOLUTE(.) == 0x8009cd88, "src/n64/weapon/projectilecreate.c");
        *libxg1_n64_weapon.a:projectilecreate.c.obj(.rdata)
        KEEP(*image.o(.image.8009cdcc))
        ASSERT(ABSOLUTE(.) == 0x8009cde8, "src/n64/weapon/weaponprojectile.c");
        *libxg1_n64_weapon.a:weaponprojectile.c.obj(.rdata)
        KEEP(*image.o(.image.8009ce3c))
        ASSERT(ABSOLUTE(.) == 0x8009ce40, "src/n64/weapon/projectilerender.c");
        *libxg1_n64_weapon.a:projectilerender.c.obj(.rdata)
        ASSERT(ABSOLUTE(.) == 0x8009ce58, "src/n64/weapon/weaponupdate.c");
        *libxg1_n64_weapon.a:weaponupdate.c.obj(.rdata)
        KEEP(*image.o(.image.8009dbb4))
        ASSERT(ABSOLUTE(.) == 0x8009dc28, "src/n64/weapon/ballisticcreate.c");
        *libxg1_n64_weapon.a:ballisticcreate.c.obj(.rdata)
        KEEP(*image.o(.image.8009dc2c))
        ASSERT(ABSOLUTE(.) == 0x8009dc48, "src/n64/weapon/ballisticupdate.c");
        *libxg1_n64_weapon.a:ballisticupdate.c.obj(.rdata)
        ASSERT(ABSOLUTE(.) == 0x8009dc64, "src/n64/weapon/ballisticrender.c");
        *libxg1_n64_weapon.a:ballisticrender.c.obj(.rdata)
        ASSERT(ABSOLUTE(.) == 0x8009dc78, "src/n64/weapon/tripwirecreate.c");
        *libxg1_n64_weapon.a:tripwirecreate.c.obj(.rdata)
        ASSERT(ABSOLUTE(.) == 0x8009dc80, "src/n64/weapon/tripwire.c");
        *libxg1_n64_weapon.a:tripwire.c.obj(.rdata)
        KEEP(*image.o(.image.8009dcec))
        ASSERT(ABSOLUTE(.) == 0x8009dcf0, "src/n64/weapon/tripwirerender.c");
        *libxg1_n64_weapon.a:tripwirerender.c.obj(.rdata)
        KEEP(*image.o(.image.8009dd0c))
        ASSERT(ABSOLUTE(.) == 0x8009dd10, "src/n64/effect/racershadowcreate.c");
        *libxg1_n64_effect.a:racershadowcreate.c.obj(.rdata)
        ASSERT(ABSOLUTE(.) == 0x8009dd18, "src/n64/effect/racershadow.c");
        *libxg1_n64_effect.a:racershadow.c.obj(.rdata)
        KEEP(*image.o(.image.8009dd4c))
        ASSERT(ABSOLUTE(.) == 0x8009dd50, "src/n64/track/portalgrid.c");
        *libxg1_n64_track.a:portalgrid.c.obj(.rdata)
        KEEP(*image.o(.image.8009ddcc))
        ASSERT(ABSOLUTE(.) == 0x8009ddd0, "src/n64/track/trackportalload.c");
        *libxg1_n64_track.a:trackportalload.c.obj(.rdata)
        KEEP(*image.o(.image.8009dde4))
        ASSERT(ABSOLUTE(.) == 0x8009dde8, "src/n64/track/teleportpair.c");
        *libxg1_n64_track.a:teleportpair.c.obj(.rdata)
        ASSERT(ABSOLUTE(.) == 0x8009ddf0, "src/n64/track/recoveryportal.c");
        *libxg1_n64_track.a:recoveryportal.c.obj(.rdata)
        ASSERT(ABSOLUTE(.) == 0x8009de00, "src/n64/track/racerportalupdate.c");
        *libxg1_n64_track.a:racerportalupdate.c.obj(.rdata)
        KEEP(*image.o(.image.8009de04))
        ASSERT(ABSOLUTE(.) == 0x8009de08, "src/n64/track/portaltransit.c");
        *libxg1_n64_track.a:portaltransit.c.obj(.rdata)
        KEEP(*image.o(.image.8009dec4))
        ASSERT(ABSOLUTE(.) == 0x8009dec8, "src/n64/track/portalmembrane.c");
        *libxg1_n64_track.a:portalmembrane.c.obj(.rdata)
        ASSERT(ABSOLUTE(.) == 0x8009deec, "src/n64/track/portalwaves.c");
        *libxg1_n64_track.a:portalwaves.c.obj(.rdata)
        ASSERT(ABSOLUTE(.) == 0x8009df18, "src/n64/track/portalnormals.c");
        *libxg1_n64_track.a:portalnormals.c.obj(.rdata)
        KEEP(*image.o(.image.8009df28))
        ASSERT(ABSOLUTE(.) == 0x8009df34, "src/n64/scene/playlistupdate.c");
        *libxg1_n64_scene.a:playlistupdate.c.obj(.rdata)
        ASSERT(ABSOLUTE(.) == 0x8009df38, "src/n64/transition/transitionpattern.c");
        *libxg1_n64_transition.a:transitionpattern.c.obj(.rdata)
        KEEP(*image.o(.image.8009df5c))
        ASSERT(ABSOLUTE(.) == 0x8009df74, "src/n64/scene/playlistrender.c");
        *libxg1_n64_scene.a:playlistrender.c.obj(.rdata)
        ASSERT(ABSOLUTE(.) == 0x8009df98, "src/n64/audio/playlistsound.c");
        *libxg1_n64_audio.a:playlistsound.c.obj(.rdata)
        ASSERT(ABSOLUTE(.) == 0x8009e058, "src/n64/audio/playlistsoundchannel.c");
        *libxg1_n64_audio.a:playlistsoundchannel.c.obj(.rdata)
        KEEP(*image.o(.image.8009e060))
        ASSERT(ABSOLUTE(.) == 0x8009e0e8, "src/n64/frontend/textentryupdate.c");
        *libxg1_n64_frontend.a:textentryupdate.c.obj(.rdata)
        KEEP(*image.o(.image.8009e114))
        ASSERT(ABSOLUTE(.) == 0x8009e130, "src/n64/frontend/textentrycharacter.c");
        *libxg1_n64_frontend.a:textentrycharacter.c.obj(.rdata)
        KEEP(*image.o(.image.8009e174))
        ASSERT(ABSOLUTE(.) == 0x8009e180, "src/n64/frontend/textentrywidget.c");
        *libxg1_n64_frontend.a:textentrywidget.c.obj(.rdata)
        KEEP(*image.o(.image.8009e1a4))
        ASSERT(ABSOLUTE(.) == 0x8009e1a8, "src/n64/frontend/racemodeselectioninit.c");
        *libxg1_n64_frontend.a:racemodeselectioninit.c.obj(.rdata)
        KEEP(*image.o(.image.8009e1ac))
        ASSERT(ABSOLUTE(.) == 0x8009e1dc, "src/n64/frontend/racemoderender.c");
        *libxg1_n64_frontend.a:racemoderender.c.obj(.rdata)
        KEEP(*image.o(.image.8009e1e4))
        ASSERT(ABSOLUTE(.) == 0x8009e1f0, "src/n64/frontend/modecategoryupdate.c");
        *libxg1_n64_frontend.a:modecategoryupdate.c.obj(.rdata)
        KEEP(*image.o(.image.8009e21c))
        ASSERT(ABSOLUTE(.) == 0x8009e220, "src/n64/frontend/modecategory.c");
        *libxg1_n64_frontend.a:modecategory.c.obj(.rdata)
        KEEP(*image.o(.image.8009e26c))
        ASSERT(ABSOLUTE(.) == 0x8009e290, "src/n64/frontend/trackrecordpreview.c");
        *libxg1_n64_frontend.a:trackrecordpreview.c.obj(.rdata)
        KEEP(*image.o(.image.8009e29c))
        ASSERT(ABSOLUTE(.) == 0x8009e2a8, "src/n64/frontend/artworkpanel.c");
        *libxg1_n64_frontend.a:artworkpanel.c.obj(.rdata)
        KEEP(*image.o(.image.8009e2fc))
        ASSERT(ABSOLUTE(.) == 0x8009e300, "src/n64/frontend/selectionpanellayout.c");
        *libxg1_n64_frontend.a:selectionpanellayout.c.obj(.rdata)
        ASSERT(ABSOLUTE(.) == 0x8009e318, "src/n64/frontend/vehicleselectionpanelinit.c");
        *libxg1_n64_frontend.a:vehicleselectionpanelinit.c.obj(.rdata)
        KEEP(*image.o(.image.8009e324))
        ASSERT(ABSOLUTE(.) == 0x8009e328, "src/n64/frontend/selectionpanel.c");
        *libxg1_n64_frontend.a:selectionpanel.c.obj(.rdata)
        KEEP(*image.o(.image.8009e50c))
        ASSERT(ABSOLUTE(.) == 0x8009e588, "src/n64/input/controllersettings.c");
        *libxg1_n64_input.a:controllersettings.c.obj(.rdata)
        KEEP(*image.o(.image.8009e644))
        ASSERT(ABSOLUTE(.) == 0x8009e654, "src/n64/frontend/selectionpanelrender.c");
        *libxg1_n64_frontend.a:selectionpanelrender.c.obj(.rdata)
        ASSERT(ABSOLUTE(.) == 0x8009e668, "src/n64/results/resultssaveprompt.c");
        *libxg1_n64_results.a:resultssaveprompt.c.obj(.rdata)
        KEEP(*image.o(.image.8009e694))
        ASSERT(ABSOLUTE(.) == 0x8009e6a8, "src/n64/results/resultsinit.c");
        *libxg1_n64_results.a:resultsinit.c.obj(.rdata)
        ASSERT(ABSOLUTE(.) == 0x8009e6d8, "src/n64/results/resultscascade.c");
        *libxg1_n64_results.a:resultscascade.c.obj(.rdata)
        KEEP(*image.o(.image.8009e6ec))
        ASSERT(ABSOLUTE(.) == 0x8009e6f0, "src/n64/results/resultscell.c");
        *libxg1_n64_results.a:resultscell.c.obj(.rdata)
        ASSERT(ABSOLUTE(.) == 0x8009e748, "src/n64/results/resultsmodel.c");
        *libxg1_n64_results.a:resultsmodel.c.obj(.rdata)
        ASSERT(ABSOLUTE(.) == 0x8009e7a8, "src/n64/results/postraceresults.c");
        *libxg1_n64_results.a:postraceresults.c.obj(.rdata)
        KEEP(*image.o(.image.8009e8bc))
        ASSERT(ABSOLUTE(.) == 0x8009e8e0, "src/n64/transition/framebuffertiles.c");
        *libxg1_n64_transition.a:framebuffertiles.c.obj(.rdata)
        KEEP(*image.o(.image.8009e8ec))
        ASSERT(ABSOLUTE(.) == 0x8009e8f0, "src/n64/transition/framebufferfold.c");
        *libxg1_n64_transition.a:framebufferfold.c.obj(.rdata)
        KEEP(*image.o(.image.8009e92c))
        ASSERT(ABSOLUTE(.) == 0x8009e938, "src/common/pointoscillatorinit.c");
        *libxg1_common.a:pointoscillatorinit.c.obj(.rdata)
        ASSERT(ABSOLUTE(.) == 0x8009e958, "src/common/pointoscillator.c");
        *libxg1_common.a:pointoscillator.c.obj(.rdata)
        KEEP(*image.o(.image.8009e974))
        ASSERT(ABSOLUTE(.) == 0x8009e978, "src/common/triangleraster.c");
        *libxg1_common.a:triangleraster.c.obj(.rdata)
        ASSERT(ABSOLUTE(.) == 0x8009e97c, "src/n64/frontend/menubackgroundinit.c");
        *libxg1_n64_frontend.a:menubackgroundinit.c.obj(.rdata)
        KEEP(*image.o(.image.8009e984))
        ASSERT(ABSOLUTE(.) == 0x8009e98c, "src/n64/frontend/proceduralbackground.c");
        *libxg1_n64_frontend.a:proceduralbackground.c.obj(.rdata)
        KEEP(*image.o(.image.8009e99c))
        ASSERT(ABSOLUTE(.) == 0x8009e9a0, "src/n64/tournament/tournamentroster.c");
        *libxg1_n64_tournament.a:tournamentroster.c.obj(.rdata)
        KEEP(*image.o(.image.8009e9b8))
        ASSERT(ABSOLUTE(.) == 0x8009e9f8, "src/n64/tournament/bracketsubtree.c");
        *libxg1_n64_tournament.a:bracketsubtree.c.obj(.rdata)
        KEEP(*image.o(.image.8009ea0c))
        ASSERT(ABSOLUTE(.) == 0x8009ea24, "src/n64/tournament/bracketbackground.c");
        *libxg1_n64_tournament.a:bracketbackground.c.obj(.rdata)
        KEEP(*image.o(.image.8009ea28))
        ASSERT(ABSOLUTE(.) == 0x8009ea58, "src/n64/graphics/screenflashdata.c");
        *libxg1_n64_graphics.a:screenflashdata.c.obj(.rodata)
        ASSERT(ABSOLUTE(.) == 0x8009ea5c, "src/n64/graphics/screenflashdecay.c");
        *libxg1_n64_graphics.a:screenflashdecay.c.obj(.rdata)
        ASSERT(ABSOLUTE(.) == 0x8009ea68, "src/n64/graphics/screenflash.c");
        *libxg1_n64_graphics.a:screenflash.c.obj(.rdata)
        KEEP(*image.o(.image.8009ea70))
        ASSERT(ABSOLUTE(.) == 0x8009eaa8, "src/n64/effect/collisiontrailupdate.c");
        *libxg1_n64_effect.a:collisiontrailupdate.c.obj(.rdata)
        ASSERT(ABSOLUTE(.) == 0x8009eae0, "src/n64/effect/collisiontrail.c");
        *libxg1_n64_effect.a:collisiontrail.c.obj(.rdata)
        KEEP(*image.o(.image.8009eafc))
        ASSERT(ABSOLUTE(.) == 0x8009eb30, "src/common/animationposition.c");
        *libxg1_common.a:animationposition.c.obj(.rdata)
        KEEP(*image.o(.image.8009eb50))
        ASSERT(ABSOLUTE(.) == 0x8009eb58, "src/common/animationorientation.c");
        *libxg1_common.a:animationorientation.c.obj(.rdata)
        KEEP(*image.o(.image.8009ec14))
        ASSERT(ABSOLUTE(.) == 0x8009ec30, "src/common/bezierevaluate.c");
        *libxg1_common.a:bezierevaluate.c.obj(.rdata)
        KEEP(*image.o(.image.8009ec44))
        ASSERT(ABSOLUTE(.) == 0x8009ecd8, "src/n64/scene/animatedemitter.c");
        *libxg1_n64_scene.a:animatedemitter.c.obj(.rdata)
        KEEP(*image.o(.image.8009ecdc))
        ASSERT(ABSOLUTE(.) == 0x8009ed00, "src/n64/graphics/animateddirectionalquad.c");
        *libxg1_n64_graphics.a:animateddirectionalquad.c.obj(.rdata)
        KEEP(*image.o(.image.8009ed04))
        ASSERT(ABSOLUTE(.) == 0x8009ed28, "src/n64/scene/animatedlensflare.c");
        *libxg1_n64_scene.a:animatedlensflare.c.obj(.rdata)
        ASSERT(ABSOLUTE(.) == 0x8009ed30, "src/n64/scene/animationtransform.c");
        *libxg1_n64_scene.a:animationtransform.c.obj(.rdata)
        KEEP(*image.o(.image.8009ed34))
        ASSERT(ABSOLUTE(.) == 0x8009ed38, "src/n64/scene/animationcamera.c");
        *libxg1_n64_scene.a:animationcamera.c.obj(.rdata)
        KEEP(*image.o(.image.8009ed4c))
        ASSERT(ABSOLUTE(.) == 0x8009ed50, "src/n64/scene/animationlight.c");
        *libxg1_n64_scene.a:animationlight.c.obj(.rdata)
        KEEP(*image.o(.image.8009ed94))
        ASSERT(ABSOLUTE(.) == 0x8009eda0, "src/n64/frontend/cheatlabel.c");
        *libxg1_n64_frontend.a:cheatlabel.c.obj(.rdata)
        KEEP(*image.o(.image.8009eda4))
        ASSERT(ABSOLUTE(.) == 0x8009eda8, "src/n64/scene/multipartmodel.c");
        *libxg1_n64_scene.a:multipartmodel.c.obj(.rdata)
        KEEP(*image.o(.image.8009edb4))
        ASSERT(ABSOLUTE(.) == 0x8009edb8, "src/n64/effect/spinningmesh.c");
        *libxg1_n64_effect.a:spinningmesh.c.obj(.rdata)
        KEEP(*image.o(.image.8009edcc))
        ASSERT(ABSOLUTE(.) == 0x8009edd0, "src/n64/scene/animationmodel.c");
        *libxg1_n64_scene.a:animationmodel.c.obj(.rdata)
        KEEP(*image.o(.image.8009edec))
        ASSERT(ABSOLUTE(.) == 0x8009ee20, "src/n64/scene/scheduledanimationrender.c");
        *libxg1_n64_scene.a:scheduledanimationrender.c.obj(.rdata)
        KEEP(*image.o(.image.8009ee24))
        ASSERT(ABSOLUTE(.) == 0x8009ee78, "src/n64/effect/rotatingbeam.c");
        *libxg1_n64_effect.a:rotatingbeam.c.obj(.rdata)
        ASSERT(ABSOLUTE(.) == 0x8009ee90, "src/n64/frontend/wavingpanelinit.c");
        *libxg1_n64_frontend.a:wavingpanelinit.c.obj(.rdata)
        KEEP(*image.o(.image.8009ee94))
        ASSERT(ABSOLUTE(.) == 0x8009ee98, "src/n64/frontend/wavingoscillators.c");
        *libxg1_n64_frontend.a:wavingoscillators.c.obj(.rdata)
        ASSERT(ABSOLUTE(.) == 0x8009ef48, "src/n64/frontend/wavingpanelmesh.c");
        *libxg1_n64_frontend.a:wavingpanelmesh.c.obj(.rdata)
        KEEP(*image.o(.image.8009ef5c))
        ASSERT(ABSOLUTE(.) == 0x8009ef68, "src/n64/weapon/speedsiphon.c");
        *libxg1_n64_weapon.a:speedsiphon.c.obj(.rdata)
        KEEP(*image.o(.image.8009efac))
        ASSERT(ABSOLUTE(.) == 0x8009efc8, "src/n64/weapon/speedsiphonrender.c");
        *libxg1_n64_weapon.a:speedsiphonrender.c.obj(.rdata)
        KEEP(*image.o(.image.8009efd0))
        ASSERT(ABSOLUTE(.) == 0x8009f010, "src/n64/scene/lensflareload.c");
        *libxg1_n64_scene.a:lensflareload.c.obj(.rdata)
        KEEP(*image.o(.image.8009f014))
        ASSERT(ABSOLUTE(.) == 0x8009f018, "src/n64/scene/lensflareproject.c");
        *libxg1_n64_scene.a:lensflareproject.c.obj(.rdata)
        KEEP(*image.o(.image.8009f04c))
        ASSERT(ABSOLUTE(.) == 0x8009f050, "src/n64/scene/lensflareghost.c");
        *libxg1_n64_scene.a:lensflareghost.c.obj(.rdata)
        ASSERT(ABSOLUTE(.) == 0x8009f07c, "src/n64/scene/lensflarerender.c");
        *libxg1_n64_scene.a:lensflarerender.c.obj(.rdata)
        ASSERT(ABSOLUTE(.) == 0x8009f0e8, "src/n64/scene/lensflareocclusion.c");
        *libxg1_n64_scene.a:lensflareocclusion.c.obj(.rdata)
        KEEP(*image.o(.image.8009f0f8))
        ASSERT(ABSOLUTE(.) == 0x8009f100, "src/n64/effect/trackflashrender.c");
        *libxg1_n64_effect.a:trackflashrender.c.obj(.rdata)
        KEEP(*image.o(.image.8009f104))
        ASSERT(ABSOLUTE(.) == 0x8009f10c, "src/n64/effect/triangleparticles.c");
        *libxg1_n64_effect.a:triangleparticles.c.obj(.rdata)
        KEEP(*image.o(.image.8009f124))
        ASSERT(ABSOLUTE(.) == 0x8009f138, "src/n64/scene/scenebillboardload.c");
        *libxg1_n64_scene.a:scenebillboardload.c.obj(.rdata)
        ASSERT(ABSOLUTE(.) == 0x8009f148, "src/n64/effect/spriteparticleupdate.c");
        *libxg1_n64_effect.a:spriteparticleupdate.c.obj(.rdata)
        ASSERT(ABSOLUTE(.) == 0x8009f188, "src/n64/effect/spriteparticles.c");
        *libxg1_n64_effect.a:spriteparticles.c.obj(.rdata)
        KEEP(*image.o(.image.8009f194))
        ASSERT(ABSOLUTE(.) == 0x8009f1b4, "src/n64/effect/litparticleupdate.c");
        *libxg1_n64_effect.a:litparticleupdate.c.obj(.rdata)
        ASSERT(ABSOLUTE(.) == 0x8009f1c8, "src/n64/effect/litparticlerender.c");
        *libxg1_n64_effect.a:litparticlerender.c.obj(.rdata)
        ASSERT(ABSOLUTE(.) == 0x8009f1f0, "src/n64/scene/swaypropcreate.c");
        *libxg1_n64_scene.a:swaypropcreate.c.obj(.rdata)
        KEEP(*image.o(.image.8009f1f4))
        ASSERT(ABSOLUTE(.) == 0x8009f230, "src/n64/scene/swayproprender.c");
        *libxg1_n64_scene.a:swayproprender.c.obj(.rdata)
        KEEP(*image.o(.image.8009f24c))
        ASSERT(ABSOLUTE(.) == 0x8009f250, "src/n64/effect/spinningeffectload.c");
        *libxg1_n64_effect.a:spinningeffectload.c.obj(.rdata)
        KEEP(*image.o(.image.8009f264))
        ASSERT(ABSOLUTE(.) == 0x8009f268, "src/n64/effect/spinningeffectrender.c");
        *libxg1_n64_effect.a:spinningeffectrender.c.obj(.rdata)
        KEEP(*image.o(.image.8009f274))
        ASSERT(ABSOLUTE(.) == 0x8009f278, "src/n64/pickup/scorepickupinit.c");
        *libxg1_n64_pickup.a:scorepickupinit.c.obj(.rdata)
        ASSERT(ABSOLUTE(.) == 0x8009f27c, "src/n64/pickup/scorepickupcreate.c");
        *libxg1_n64_pickup.a:scorepickupcreate.c.obj(.rdata)
        KEEP(*image.o(.image.8009f284))
        ASSERT(ABSOLUTE(.) == 0x8009f288, "src/n64/pickup/scorepickupupdate.c");
        *libxg1_n64_pickup.a:scorepickupupdate.c.obj(.rdata)
        KEEP(*image.o(.image.8009f2d8))
        ASSERT(ABSOLUTE(.) == 0x8009f2e8, "src/n64/effect/contacteffect_create.c");
        *libxg1_n64_effect.a:contacteffect_create.c.obj(.rdata)
        KEEP(*image.o(.image.8009f2f4))
        ASSERT(ABSOLUTE(.) == 0x8009f2f8, "src/n64/track/contactorientation.c");
        *libxg1_n64_track.a:contactorientation.c.obj(.rdata)
        ASSERT(ABSOLUTE(.) == 0x8009f310, "src/n64/scene/sceneobjectload.c");
        *libxg1_n64_scene.a:sceneobjectload.c.obj(.text)
        ASSERT(ABSOLUTE(.) == 0x8009f630, "src/n64/scene/scene.c");
        *libxg1_n64_scene.a:scene.c.obj(.text)
        ASSERT(ABSOLUTE(.) == 0x8009f690, "src/n64/scene/visiblescene.c");
        *libxg1_n64_scene.a:visiblescene.c.obj(.text)
        ASSERT(ABSOLUTE(.) == 0x8009fbb8, "src/n64/scene/sceneobjectallocate.c");
        *libxg1_n64_scene.a:sceneobjectallocate.c.obj(.text)
        ASSERT(ABSOLUTE(.) == 0x8009fc40, "src/n64/scene/sceneobjectsuccessors.c");
        *libxg1_n64_scene.a:sceneobjectsuccessors.c.obj(.text)
        ASSERT(ABSOLUTE(.) == 0x8009fc50, "src/n64/pickup/trackpickupload.c");
        *libxg1_n64_pickup.a:trackpickupload.c.obj(.text)
        ASSERT(ABSOLUTE(.) == 0x800a01d8, "src/n64/pickup/trackpickup.c");
        *libxg1_n64_pickup.a:trackpickup.c.obj(.text)
        ASSERT(ABSOLUTE(.) == 0x800a0a9c, "src/n64/pickup/trackpickuprender.c");
        *libxg1_n64_pickup.a:trackpickuprender.c.obj(.text)
        ASSERT(ABSOLUTE(.) == 0x800a0fb4, "src/n64/pickup/trackpickuppoolinit.c");
        *libxg1_n64_pickup.a:trackpickuppoolinit.c.obj(.text)
        ASSERT(ABSOLUTE(.) == 0x800a1048, "src/n64/pickup/trackpickuprecycle.c");
        *libxg1_n64_pickup.a:trackpickuprecycle.c.obj(.text)
        ASSERT(ABSOLUTE(.) == 0x800a114c, "src/n64/pickup/trackpickupspawn.c");
        *libxg1_n64_pickup.a:trackpickupspawn.c.obj(.text)
        KEEP(*image.o(.image.800a13ac))
        ASSERT(ABSOLUTE(.) == 0x800a13b0, "src/n64/track/trackinfluencelink.c");
        *libxg1_n64_track.a:trackinfluencelink.c.obj(.text)
        ASSERT(ABSOLUTE(.) == 0x800a13e8, "src/n64/graphics/pointlights.c");
        *libxg1_n64_graphics.a:pointlights.c.obj(.text)
        ASSERT(ABSOLUTE(.) == 0x800a1cb4, "src/n64/track/trackplane.c");
        *libxg1_n64_track.a:trackplane.c.obj(.text)
        ASSERT(ABSOLUTE(.) == 0x800a1d50, "src/n64/graphics/ambientplaneindexnext.c");
        *libxg1_n64_graphics.a:ambientplaneindexnext.c.obj(.text)
        ASSERT(ABSOLUTE(.) == 0x800a1d78, "src/n64/graphics/ambientplaneindexprevious.c");
        *libxg1_n64_graphics.a:ambientplaneindexprevious.c.obj(.text)
        ASSERT(ABSOLUTE(.) == 0x800a1d9c, "src/n64/graphics/ambientcolor.c");
        *libxg1_n64_graphics.a:ambientcolor.c.obj(.text)
        ASSERT(ABSOLUTE(.) == 0x800a21f8, "src/n64/graphics/fogplaneindexnext.c");
        *libxg1_n64_graphics.a:fogplaneindexnext.c.obj(.text)
        ASSERT(ABSOLUTE(.) == 0x800a2220, "src/n64/graphics/fogplaneindexprevious.c");
        *libxg1_n64_graphics.a:fogplaneindexprevious.c.obj(.text)
        ASSERT(ABSOLUTE(.) == 0x800a2244, "src/n64/track/trackfog.c");
        *libxg1_n64_track.a:trackfog.c.obj(.text)
        ASSERT(ABSOLUTE(.) == 0x800a2688, "src/n64/track/vectorfieldnext.c");
        *libxg1_n64_track.a:vectorfieldnext.c.obj(.text)
        ASSERT(ABSOLUTE(.) == 0x800a27a0, "src/n64/track/vectorfieldprevious.c");
        *libxg1_n64_track.a:vectorfieldprevious.c.obj(.text)
        ASSERT(ABSOLUTE(.) == 0x800a28b4, "src/n64/track/spatialfield.c");
        *libxg1_n64_track.a:spatialfield.c.obj(.text)
        ASSERT(ABSOLUTE(.) == 0x800a2e28, "src/n64/runtime/camerasetuphook.c");
        *libxg1_n64_runtime.a:camerasetuphook.c.obj(.text)
        ASSERT(ABSOLUTE(.) == 0x800a2e38, "src/n64/race/followcamera.c");
        *libxg1_n64_race.a:followcamera.c.obj(.text)
        KEEP(*image.o(.image.800a5134))
        ASSERT(ABSOLUTE(.) == 0x800a5138, "src/n64/race/racer_start_load.c");
        *libxg1_n64_race.a:racer_start_load.c.obj(.text)
        ASSERT(ABSOLUTE(.) == 0x800a521c, "src/n64/race/racerrankings.c");
        *libxg1_n64_race.a:racerrankings.c.obj(.text)
        ASSERT(ABSOLUTE(.) == 0x800a5440, "src/n64/track/pathnode.c");
        *libxg1_n64_track.a:pathnode.c.obj(.text)
        ASSERT(ABSOLUTE(.) == 0x800a54d0, "src/n64/track/pathclassify.c");
        *libxg1_n64_track.a:pathclassify.c.obj(.text)
        ASSERT(ABSOLUTE(.) == 0x800a5760, "src/n64/track/pathframe.c");
        *libxg1_n64_track.a:pathframe.c.obj(.text)
        ASSERT(ABSOLUTE(.) == 0x800a5e60, "src/n64/track/savedpathframe.c");
        *libxg1_n64_track.a:savedpathframe.c.obj(.text)
        ASSERT(ABSOLUTE(.) == 0x800a6228, "src/n64/track/pathselect.c");
        *libxg1_n64_track.a:pathselect.c.obj(.text)
        ASSERT(ABSOLUTE(.) == 0x800a63cc, "src/n64/track/pathresolve.c");
        *libxg1_n64_track.a:pathresolve.c.obj(.text)
        ASSERT(ABSOLUTE(.) == 0x800a695c, "src/n64/race/racerreposition.c");
        *libxg1_n64_race.a:racerreposition.c.obj(.text)
        ASSERT(ABSOLUTE(.) == 0x800a6d58, "src/n64/weapon/racerboostreserve.c");
        *libxg1_n64_weapon.a:racerboostreserve.c.obj(.text)
        ASSERT(ABSOLUTE(.) == 0x800a6dc0, "src/n64/race/racerphysics.c");
        *libxg1_n64_race.a:racerphysics.c.obj(.text)
        ASSERT(ABSOLUTE(.) == 0x800aafb4, "src/n64/track/pathprobeahead.c");
        *libxg1_n64_track.a:pathprobeahead.c.obj(.text)
        ASSERT(ABSOLUTE(.) == 0x800ab2c8, "src/n64/weapon/chaseformationinit.c");
        *libxg1_n64_weapon.a:chaseformationinit.c.obj(.text)
        ASSERT(ABSOLUTE(.) == 0x800ab6b8, "src/n64/race/racerdetach.c");
        *libxg1_n64_race.a:racerdetach.c.obj(.text)
        ASSERT(ABSOLUTE(.) == 0x800ab898, "src/n64/weapon/chaseformationdetach.c");
        *libxg1_n64_weapon.a:chaseformationdetach.c.obj(.text)
        ASSERT(ABSOLUTE(.) == 0x800ab8fc, "src/n64/weapon/chaseformation.c");
        *libxg1_n64_weapon.a:chaseformation.c.obj(.text)
        ASSERT(ABSOLUTE(.) == 0x800ac38c, "src/n64/track/trackmotion.c");
        *libxg1_n64_track.a:trackmotion.c.obj(.text)
        ASSERT(ABSOLUTE(.) == 0x800acb98, "src/n64/track/pathweightcompare.c");
        *libxg1_n64_track.a:pathweightcompare.c.obj(.text)
        ASSERT(ABSOLUTE(.) == 0x800acca4, "src/n64/race/racerai.c");
        *libxg1_n64_race.a:racerai.c.obj(.text)
        ASSERT(ABSOLUTE(.) == 0x800ae5ec, "src/n64/results/finishranking.c");
        *libxg1_n64_results.a:finishranking.c.obj(.text)
        ASSERT(ABSOLUTE(.) == 0x800ae7f8, "src/common/vectortrackdot.c");
        *libxg1_common.a:vectortrackdot.c.obj(.text)
        ASSERT(ABSOLUTE(.) == 0x800ae828, "src/n64/track/trackcollisiongeometry.c");
        *libxg1_n64_track.a:trackcollisiongeometry.c.obj(.text)
        ASSERT(ABSOLUTE(.) == 0x800af5a4, "src/n64/track/sweptcollision.c");
        *libxg1_n64_track.a:sweptcollision.c.obj(.text)
        ASSERT(ABSOLUTE(.) == 0x800afb14, "src/n64/track/segmentcollision.c");
        *libxg1_n64_track.a:segmentcollision.c.obj(.text)
        ASSERT(ABSOLUTE(.) == 0x800b054c, "src/n64/track/segmentgrid.c");
        *libxg1_n64_track.a:segmentgrid.c.obj(.text)
        ASSERT(ABSOLUTE(.) == 0x800b090c, "src/n64/track/twosidedcollision.c");
        *libxg1_n64_track.a:twosidedcollision.c.obj(.text)
        ASSERT(ABSOLUTE(.) == 0x800b12ec, "src/n64/track/twosidedgrid.c");
        *libxg1_n64_track.a:twosidedgrid.c.obj(.text)
        ASSERT(ABSOLUTE(.) == 0x800b16ac, "src/n64/track/trackmovementprobe.c");
        *libxg1_n64_track.a:trackmovementprobe.c.obj(.text)
        ASSERT(ABSOLUTE(.) == 0x800b1768, "src/n64/scene/proceduralquadload.c");
        *libxg1_n64_scene.a:proceduralquadload.c.obj(.text)
        ASSERT(ABSOLUTE(.) == 0x800b1988, "src/n64/scene/trackcollisionhook.c");
        *libxg1_n64_scene.a:trackcollisionhook.c.obj(.text)
        ASSERT(ABSOLUTE(.) == 0x800b1990, "src/n64/graphics/directionalquad.c");
        *libxg1_n64_graphics.a:directionalquad.c.obj(.text)
        ASSERT(ABSOLUTE(.) == 0x800b1eac, "src/n64/graphics/heattextureconvert.c");
        *libxg1_n64_graphics.a:heattextureconvert.c.obj(.text)
        ASSERT(ABSOLUTE(.) == 0x800b1fcc, "src/n64/frontend/proceduralheatinit.c");
        *libxg1_n64_frontend.a:proceduralheatinit.c.obj(.text)
        ASSERT(ABSOLUTE(.) == 0x800b2094, "src/n64/frontend/proceduralheat.c");
        *libxg1_n64_frontend.a:proceduralheat.c.obj(.text)
        ASSERT(ABSOLUTE(.) == 0x800b22ac, "src/n64/graphics/heattextureprepare.c");
        *libxg1_n64_graphics.a:heattextureprepare.c.obj(.text)
        ASSERT(ABSOLUTE(.) == 0x800b2324, "src/n64/frontend/heatstyle.c");
        *libxg1_n64_frontend.a:heatstyle.c.obj(.text)
        ASSERT(ABSOLUTE(.) == 0x800b2508, "src/n64/scene/sceneemitterload.c");
        *libxg1_n64_scene.a:sceneemitterload.c.obj(.text)
        ASSERT(ABSOLUTE(.) == 0x800b27f8, "src/n64/scene/sceneemitterupdate.c");
        *libxg1_n64_scene.a:sceneemitterupdate.c.obj(.text)
        ASSERT(ABSOLUTE(.) == 0x800b2b8c, "src/n64/scene/sceneemitter.c");
        *libxg1_n64_scene.a:sceneemitter.c.obj(.text)
        ASSERT(ABSOLUTE(.) == 0x800b3194, "src/common/floatapproach.c");
        *libxg1_common.a:floatapproach.c.obj(.text)
        ASSERT(ABSOLUTE(.) == 0x800b31f8, "src/n64/effect/randomdriftinit.c");
        *libxg1_n64_effect.a:randomdriftinit.c.obj(.text)
        ASSERT(ABSOLUTE(.) == 0x800b3288, "src/n64/effect/randomdrift.c");
        *libxg1_n64_effect.a:randomdrift.c.obj(.text)
        KEEP(*image.o(.image.800b34a4))
        ASSERT(ABSOLUTE(.) == 0x800b34a8, "src/n64/effect/impactinit.c");
        *libxg1_n64_effect.a:impactinit.c.obj(.text)
        ASSERT(ABSOLUTE(.) == 0x800b3694, "src/n64/effect/racerimpactframe.c");
        *libxg1_n64_effect.a:racerimpactframe.c.obj(.text)
        ASSERT(ABSOLUTE(.) == 0x800b3868, "src/n64/effect/impactdamage.c");
        *libxg1_n64_effect.a:impactdamage.c.obj(.text)
        ASSERT(ABSOLUTE(.) == 0x800b3a20, "src/n64/audio/racerimpactsound.c");
        *libxg1_n64_audio.a:racerimpactsound.c.obj(.text)
        ASSERT(ABSOLUTE(.) == 0x800b3b44, "src/n64/effect/racerimpact.c");
        *libxg1_n64_effect.a:racerimpact.c.obj(.text)
        ASSERT(ABSOLUTE(.) == 0x800b43d8, "src/n64/effect/racerimpactrender.c");
        *libxg1_n64_effect.a:racerimpactrender.c.obj(.text)
        ASSERT(ABSOLUTE(.) == 0x800b4a80, "src/n64/effect/combateffectpoolinit.c");
        *libxg1_n64_effect.a:combateffectpoolinit.c.obj(.text)
        ASSERT(ABSOLUTE(.) == 0x800b4afc, "src/n64/effect/combateffectallocate.c");
        *libxg1_n64_effect.a:combateffectallocate.c.obj(.text)
        ASSERT(ABSOLUTE(.) == 0x800b4b60, "src/n64/effect/combat_effect_list_update.c");
        *libxg1_n64_effect.a:combat_effect_list_update.c.obj(.text)
        ASSERT(ABSOLUTE(.) == 0x800b4c40, "src/n64/effect/combateffectrender.c");
        *libxg1_n64_effect.a:combateffectrender.c.obj(.text)
        ASSERT(ABSOLUTE(.) == 0x800b4ca4, "src/n64/effect/beamemitter.c");
        *libxg1_n64_effect.a:beamemitter.c.obj(.text)
        ASSERT(ABSOLUTE(.) == 0x800b5650, "src/n64/effect/beamemitterrender.c");
        *libxg1_n64_effect.a:beamemitterrender.c.obj(.text)
        ASSERT(ABSOLUTE(.) == 0x800b5e4c, "src/n64/effect/beamemittercreate.c");
        *libxg1_n64_effect.a:beamemittercreate.c.obj(.text)
        ASSERT(ABSOLUTE(.) == 0x800b6014, "src/n64/audio/weaponsoundcallback.c");
        *libxg1_n64_audio.a:weaponsoundcallback.c.obj(.text)
        ASSERT(ABSOLUTE(.) == 0x800b6168, "src/n64/audio/weaponsound.c");
        *libxg1_n64_audio.a:weaponsound.c.obj(.text)
        ASSERT(ABSOLUTE(.) == 0x800b6320, "src/n64/weapon/weaponcontrols.c");
        *libxg1_n64_weapon.a:weaponcontrols.c.obj(.text)
        ASSERT(ABSOLUTE(.) == 0x800b6a90, "src/n64/effect/areaexplosioncreate.c");
        *libxg1_n64_effect.a:areaexplosioncreate.c.obj(.text)
        ASSERT(ABSOLUTE(.) == 0x800b7300, "src/n64/effect/areaexplosion.c");
        *libxg1_n64_effect.a:areaexplosion.c.obj(.text)
        ASSERT(ABSOLUTE(.) == 0x800b7d6c, "src/n64/effect/shockwavecreate.c");
        *libxg1_n64_effect.a:shockwavecreate.c.obj(.text)
        ASSERT(ABSOLUTE(.) == 0x800b7f18, "src/n64/effect/shockwaveburst.c");
        *libxg1_n64_effect.a:shockwaveburst.c.obj(.text)
        ASSERT(ABSOLUTE(.) == 0x800b8424, "src/n64/effect/shockwaverender.c");
        *libxg1_n64_effect.a:shockwaverender.c.obj(.text)
        ASSERT(ABSOLUTE(.) == 0x800b8d30, "src/n64/effect/spinningblastcreate.c");
        *libxg1_n64_effect.a:spinningblastcreate.c.obj(.text)
        ASSERT(ABSOLUTE(.) == 0x800b8e64, "src/n64/effect/spinningblastupdate.c");
        *libxg1_n64_effect.a:spinningblastupdate.c.obj(.text)
        ASSERT(ABSOLUTE(.) == 0x800b9244, "src/n64/effect/spinningblast.c");
        *libxg1_n64_effect.a:spinningblast.c.obj(.text)
        ASSERT(ABSOLUTE(.) == 0x800b99b0, "src/n64/graphics/palettedrectangle.c");
        *libxg1_n64_graphics.a:palettedrectangle.c.obj(.text)
        ASSERT(ABSOLUTE(.) == 0x800b9c80, "src/n64/graphics/texturequad.c");
        *libxg1_n64_graphics.a:texturequad.c.obj(.text)
        ASSERT(ABSOLUTE(.) == 0x800b9d5c, "src/n64/graphics/orientedquad.c");
        *libxg1_n64_graphics.a:orientedquad.c.obj(.text)
        ASSERT(ABSOLUTE(.) == 0x800ba204, "src/n64/graphics/screenrectangle.c");
        *libxg1_n64_graphics.a:screenrectangle.c.obj(.text)
        ASSERT(ABSOLUTE(.) == 0x800ba448, "src/n64/runtime/freeheapcounter.c");
        *libxg1_n64_runtime.a:freeheapcounter.c.obj(.text)
        ASSERT(ABSOLUTE(.) == 0x800ba4f8, "src/n64/pickup/pickupqueue.c");
        *libxg1_n64_pickup.a:pickupqueue.c.obj(.text)
        ASSERT(ABSOLUTE(.) == 0x800ba9e0, "src/n64/hud/weaponhud.c");
        *libxg1_n64_hud.a:weaponhud.c.obj(.text)
        ASSERT(ABSOLUTE(.) == 0x800bad60, "src/n64/hud/turnindicator.c");
        *libxg1_n64_hud.a:turnindicator.c.obj(.text)
        ASSERT(ABSOLUTE(.) == 0x800bb310, "src/n64/hud/scoredigits.c");
        *libxg1_n64_hud.a:scoredigits.c.obj(.text)
        ASSERT(ABSOLUTE(.) == 0x800bb47c, "src/n64/hud/elapsedlaptime.c");
        *libxg1_n64_hud.a:elapsedlaptime.c.obj(.text)
        ASSERT(ABSOLUTE(.) == 0x800bb76c, "src/n64/hud/racerlapindicator.c");
        *libxg1_n64_hud.a:racerlapindicator.c.obj(.text)
        ASSERT(ABSOLUTE(.) == 0x800bb80c, "src/n64/hud/positionindicator.c");
        *libxg1_n64_hud.a:positionindicator.c.obj(.text)
        ASSERT(ABSOLUTE(.) == 0x800bb93c, "src/n64/hud/speedometer.c");
        *libxg1_n64_hud.a:speedometer.c.obj(.text)
        ASSERT(ABSOLUTE(.) == 0x800bc00c, "src/n64/hud/healthgauge.c");
        *libxg1_n64_hud.a:healthgauge.c.obj(.text)
        ASSERT(ABSOLUTE(.) == 0x800bc40c, "src/n64/hud/energygauge.c");
        *libxg1_n64_hud.a:energygauge.c.obj(.text)
        ASSERT(ABSOLUTE(.) == 0x800bc720, "src/n64/frontend/countdownsprite.c");
        *libxg1_n64_frontend.a:countdownsprite.c.obj(.text)
        ASSERT(ABSOLUTE(.) == 0x800bcd5c, "src/n64/hud/racecountdown.c");
        *libxg1_n64_hud.a:racecountdown.c.obj(.text)
        ASSERT(ABSOLUTE(.) == 0x800bd038, "src/n64/results/fadingracestatus.c");
        *libxg1_n64_results.a:fadingracestatus.c.obj(.text)
        ASSERT(ABSOLUTE(.) == 0x800bde7c, "src/n64/hud/rearradar.c");
        *libxg1_n64_hud.a:rearradar.c.obj(.text)
        ASSERT(ABSOLUTE(.) == 0x800be51c, "src/n64/hud/opponentmarkers.c");
        *libxg1_n64_hud.a:opponentmarkers.c.obj(.text)
        ASSERT(ABSOLUTE(.) == 0x800beb1c, "src/n64/graphics/hudvertex.c");
        *libxg1_n64_graphics.a:hudvertex.c.obj(.text)
        ASSERT(ABSOLUTE(.) == 0x800beb40, "src/n64/hud/raceprogressstrip.c");
        *libxg1_n64_hud.a:raceprogressstrip.c.obj(.text)
        ASSERT(ABSOLUTE(.) == 0x800bfa0c, "src/n64/results/fading_racer_notification.c");
        *libxg1_n64_results.a:fading_racer_notification.c.obj(.text)
        ASSERT(ABSOLUTE(.) == 0x800bfaf4, "src/n64/hud/laptimepopup.c");
        *libxg1_n64_hud.a:laptimepopup.c.obj(.text)
        ASSERT(ABSOLUTE(.) == 0x800bfd7c, "src/n64/frontend/centeredviewportmessage.c");
        *libxg1_n64_frontend.a:centeredviewportmessage.c.obj(.text)
        ASSERT(ABSOLUTE(.) == 0x800bfea0, "src/n64/hud/fullracehud.c");
        *libxg1_n64_hud.a:fullracehud.c.obj(.text)
        ASSERT(ABSOLUTE(.) == 0x800c06e4, "src/n64/hud/wideracehud.c");
        *libxg1_n64_hud.a:wideracehud.c.obj(.text)
        ASSERT(ABSOLUTE(.) == 0x800c0e14, "src/n64/hud/tallracehud.c");
        *libxg1_n64_hud.a:tallracehud.c.obj(.text)
        ASSERT(ABSOLUTE(.) == 0x800c153c, "src/n64/hud/racerscoretext.c");
        *libxg1_n64_hud.a:racerscoretext.c.obj(.text)
        ASSERT(ABSOLUTE(.) == 0x800c15cc, "src/n64/hud/elapsedlaptext.c");
        *libxg1_n64_hud.a:elapsedlaptext.c.obj(.text)
        ASSERT(ABSOLUTE(.) == 0x800c17e4, "src/n64/hud/racerspeedtext.c");
        *libxg1_n64_hud.a:racerspeedtext.c.obj(.text)
        ASSERT(ABSOLUTE(.) == 0x800c18b4, "src/n64/hud/racerhealthtext.c");
        *libxg1_n64_hud.a:racerhealthtext.c.obj(.text)
        ASSERT(ABSOLUTE(.) == 0x800c1a18, "src/n64/hud/hudweaponenergy.c");
        *libxg1_n64_hud.a:hudweaponenergy.c.obj(.text)
        ASSERT(ABSOLUTE(.) == 0x800c1b18, "src/n64/hud/racerlaptext.c");
        *libxg1_n64_hud.a:racerlaptext.c.obj(.text)
        ASSERT(ABSOLUTE(.) == 0x800c1bac, "src/n64/hud/pickupcounttext.c");
        *libxg1_n64_hud.a:pickupcounttext.c.obj(.text)
        ASSERT(ABSOLUTE(.) == 0x800c1c14, "src/n64/hud/textracehud.c");
        *libxg1_n64_hud.a:textracehud.c.obj(.text)
        KEEP(*image.o(.image.800c2584))
        ASSERT(ABSOLUTE(.) == 0x800c2588, "src/n64/weapon/pooledshotsreset.c");
        *libxg1_n64_weapon.a:pooledshotsreset.c.obj(.text)
        ASSERT(ABSOLUTE(.) == 0x800c2618, "src/n64/weapon/pooledshotupdate.c");
        *libxg1_n64_weapon.a:pooledshotupdate.c.obj(.text)
        ASSERT(ABSOLUTE(.) == 0x800c2fe0, "src/n64/weapon/pooledshots.c");
        *libxg1_n64_weapon.a:pooledshots.c.obj(.text)
        ASSERT(ABSOLUTE(.) == 0x800c3d08, "src/n64/weapon/shotdispatch.c");
        *libxg1_n64_weapon.a:shotdispatch.c.obj(.text)
        KEEP(*image.o(.image.800c44b4))
        ASSERT(ABSOLUTE(.) == 0x800c44b8, "src/n64/weapon/spreadvolley.c");
        *libxg1_n64_weapon.a:spreadvolley.c.obj(.text)
        ASSERT(ABSOLUTE(.) == 0x800c46b0, "src/n64/weapon/guidedformationcreate.c");
        *libxg1_n64_weapon.a:guidedformationcreate.c.obj(.text)
        ASSERT(ABSOLUTE(.) == 0x800c49e0, "src/n64/weapon/projectileformation.c");
        *libxg1_n64_weapon.a:projectileformation.c.obj(.text)
        ASSERT(ABSOLUTE(.) == 0x800c4dc4, "src/n64/scene/formationrenderhook.c");
        *libxg1_n64_scene.a:formationrenderhook.c.obj(.text)
        ASSERT(ABSOLUTE(.) == 0x800c4dcc, "src/n64/weapon/projectilecreate.c");
        *libxg1_n64_weapon.a:projectilecreate.c.obj(.text)
        ASSERT(ABSOLUTE(.) == 0x800c5180, "src/n64/weapon/weaponprojectile.c");
        *libxg1_n64_weapon.a:weaponprojectile.c.obj(.text)
        ASSERT(ABSOLUTE(.) == 0x800c5f9c, "src/n64/weapon/projectilerender.c");
        *libxg1_n64_weapon.a:projectilerender.c.obj(.text)
        KEEP(*image.o(.image.800c686c))
        ASSERT(ABSOLUTE(.) == 0x800c6870, "src/n64/weapon/racerweapon.c");
        *libxg1_n64_weapon.a:racerweapon.c.obj(.text)
        ASSERT(ABSOLUTE(.) == 0x800c6884, "src/n64/weapon/weaponupdate.c");
        *libxg1_n64_weapon.a:weaponupdate.c.obj(.text)
        ASSERT(ABSOLUTE(.) == 0x800d1258, "src/n64/weapon/weapondisplacement.c");
        *libxg1_n64_weapon.a:weapondisplacement.c.obj(.text)
        ASSERT(ABSOLUTE(.) == 0x800d1474, "src/n64/weapon/articulatedmounts.c");
        *libxg1_n64_weapon.a:articulatedmounts.c.obj(.text)
        ASSERT(ABSOLUTE(.) == 0x800d17e8, "src/n64/weapon/compoundmount.c");
        *libxg1_n64_weapon.a:compoundmount.c.obj(.text)
        KEEP(*image.o(.image.800d1c44))
        ASSERT(ABSOLUTE(.) == 0x800d1c48, "src/n64/weapon/ballisticcreate.c");
        *libxg1_n64_weapon.a:ballisticcreate.c.obj(.text)
        ASSERT(ABSOLUTE(.) == 0x800d2080, "src/n64/weapon/ballisticupdate.c");
        *libxg1_n64_weapon.a:ballisticupdate.c.obj(.text)
        ASSERT(ABSOLUTE(.) == 0x800d25ec, "src/n64/weapon/ballisticrender.c");
        *libxg1_n64_weapon.a:ballisticrender.c.obj(.text)
        ASSERT(ABSOLUTE(.) == 0x800d2b88, "src/n64/weapon/tripwirecreate.c");
        *libxg1_n64_weapon.a:tripwirecreate.c.obj(.text)
        ASSERT(ABSOLUTE(.) == 0x800d2d5c, "src/n64/weapon/tripwire.c");
        *libxg1_n64_weapon.a:tripwire.c.obj(.text)
        ASSERT(ABSOLUTE(.) == 0x800d37b0, "src/n64/weapon/tripwirerender.c");
        *libxg1_n64_weapon.a:tripwirerender.c.obj(.text)
        ASSERT(ABSOLUTE(.) == 0x800d3ff0, "src/n64/effect/racershadowcreate.c");
        *libxg1_n64_effect.a:racershadowcreate.c.obj(.text)
        ASSERT(ABSOLUTE(.) == 0x800d40f8, "src/n64/effect/racershadowupdate.c");
        *libxg1_n64_effect.a:racershadowupdate.c.obj(.text)
        ASSERT(ABSOLUTE(.) == 0x800d4174, "src/n64/effect/racershadow.c");
        *libxg1_n64_effect.a:racershadow.c.obj(.text)
        ASSERT(ABSOLUTE(.) == 0x800d4968, "src/n64/track/portalgrid.c");
        *libxg1_n64_track.a:portalgrid.c.obj(.text)
        ASSERT(ABSOLUTE(.) == 0x800d4c34, "src/n64/track/trackportalload.c");
        *libxg1_n64_track.a:trackportalload.c.obj(.text)
        ASSERT(ABSOLUTE(.) == 0x800d4f8c, "src/n64/track/teleportpair.c");
        *libxg1_n64_track.a:teleportpair.c.obj(.text)
        ASSERT(ABSOLUTE(.) == 0x800d5298, "src/n64/track/recoveryportal.c");
        *libxg1_n64_track.a:recoveryportal.c.obj(.text)
        ASSERT(ABSOLUTE(.) == 0x800d58d8, "src/n64/track/portal.c");
        *libxg1_n64_track.a:portal.c.obj(.text)
        ASSERT(ABSOLUTE(.) == 0x800d5904, "src/n64/track/racerportalupdate.c");
        *libxg1_n64_track.a:racerportalupdate.c.obj(.text)
        ASSERT(ABSOLUTE(.) == 0x800d5b00, "src/n64/track/portaltransit.c");
        *libxg1_n64_track.a:portaltransit.c.obj(.text)
        ASSERT(ABSOLUTE(.) == 0x800d6870, "src/n64/track/portalrendertrack.c");
        *libxg1_n64_track.a:portalrendertrack.c.obj(.text)
        ASSERT(ABSOLUTE(.) == 0x800d68c4, "src/n64/track/portalrenderracer.c");
        *libxg1_n64_track.a:portalrenderracer.c.obj(.text)
        ASSERT(ABSOLUTE(.) == 0x800d6918, "src/n64/track/portalmembrane.c");
        *libxg1_n64_track.a:portalmembrane.c.obj(.text)
        ASSERT(ABSOLUTE(.) == 0x800d6f64, "src/n64/track/portal_membrane_create.c");
        *libxg1_n64_track.a:portal_membrane_create.c.obj(.text)
        ASSERT(ABSOLUTE(.) == 0x800d704c, "src/n64/track/portalwaves.c");
        *libxg1_n64_track.a:portalwaves.c.obj(.text)
        ASSERT(ABSOLUTE(.) == 0x800d7494, "src/n64/track/portalnormals.c");
        *libxg1_n64_track.a:portalnormals.c.obj(.text)
        ASSERT(ABSOLUTE(.) == 0x800d77c8, "src/n64/scene/playlistinit.c");
        *libxg1_n64_scene.a:playlistinit.c.obj(.text)
        ASSERT(ABSOLUTE(.) == 0x800d7a68, "src/n64/scene/sceneplaylistrelease.c");
        *libxg1_n64_scene.a:sceneplaylistrelease.c.obj(.text)
        ASSERT(ABSOLUTE(.) == 0x800d7b4c, "src/n64/scene/playlistupdate.c");
        *libxg1_n64_scene.a:playlistupdate.c.obj(.text)
        ASSERT(ABSOLUTE(.) == 0x800d8040, "src/n64/transition/topleftwipe.c");
        *libxg1_n64_transition.a:topleftwipe.c.obj(.text)
        ASSERT(ABSOLUTE(.) == 0x800d8348, "src/n64/transition/bottomrightwipe.c");
        *libxg1_n64_transition.a:bottomrightwipe.c.obj(.text)
        ASSERT(ABSOLUTE(.) == 0x800d8660, "src/n64/transition/transitionpattern.c");
        *libxg1_n64_transition.a:transitionpattern.c.obj(.text)
        ASSERT(ABSOLUTE(.) == 0x800d95c0, "src/n64/scene/playlistoverlay.c");
        *libxg1_n64_scene.a:playlistoverlay.c.obj(.text)
        ASSERT(ABSOLUTE(.) == 0x800d982c, "src/n64/scene/playlistentry.c");
        *libxg1_n64_scene.a:playlistentry.c.obj(.text)
        ASSERT(ABSOLUTE(.) == 0x800d9f30, "src/n64/scene/playlistrender.c");
        *libxg1_n64_scene.a:playlistrender.c.obj(.text)
        ASSERT(ABSOLUTE(.) == 0x800da6bc, "src/n64/scene/sceneplaylist.c");
        *libxg1_n64_scene.a:sceneplaylist.c.obj(.text)
        ASSERT(ABSOLUTE(.) == 0x800da73c, "src/n64/audio/playlistsound.c");
        *libxg1_n64_audio.a:playlistsound.c.obj(.text)
        ASSERT(ABSOLUTE(.) == 0x800daef8, "src/n64/audio/playlistsoundchannel.c");
        *libxg1_n64_audio.a:playlistsoundchannel.c.obj(.text)
        KEEP(*image.o(.image.800daffc))
        ASSERT(ABSOLUTE(.) == 0x800db000, "src/n64/frontend/textentrykeys.c");
        *libxg1_n64_frontend.a:textentrykeys.c.obj(.text)
        ASSERT(ABSOLUTE(.) == 0x800db110, "src/n64/frontend/textentryinsert.c");
        *libxg1_n64_frontend.a:textentryinsert.c.obj(.text)
        ASSERT(ABSOLUTE(.) == 0x800db1b8, "src/n64/frontend/textentry.c");
        *libxg1_n64_frontend.a:textentry.c.obj(.text)
        ASSERT(ABSOLUTE(.) == 0x800db2c4, "src/common/stringcompare.c");
        *libxg1_common.a:stringcompare.c.obj(.text)
        ASSERT(ABSOLUTE(.) == 0x800db328, "src/n64/frontend/textentrycheat.c");
        *libxg1_n64_frontend.a:textentrycheat.c.obj(.text)
        ASSERT(ABSOLUTE(.) == 0x800db480, "src/n64/frontend/textentryupdate.c");
        *libxg1_n64_frontend.a:textentryupdate.c.obj(.text)
        ASSERT(ABSOLUTE(.) == 0x800dbb88, "src/n64/frontend/textentryrender.c");
        *libxg1_n64_frontend.a:textentryrender.c.obj(.text)
        ASSERT(ABSOLUTE(.) == 0x800dc1d8, "src/n64/frontend/textentrycharacter.c");
        *libxg1_n64_frontend.a:textentrycharacter.c.obj(.text)
        ASSERT(ABSOLUTE(.) == 0x800dc724, "src/n64/frontend/textentrywidget.c");
        *libxg1_n64_frontend.a:textentrywidget.c.obj(.text)
        ASSERT(ABSOLUTE(.) == 0x800dcfe8, "src/n64/frontend/textentryopen.c");
        *libxg1_n64_frontend.a:textentryopen.c.obj(.text)
        KEEP(*image.o(.image.800dd11c))
        ASSERT(ABSOLUTE(.) == 0x800dd120, "src/n64/frontend/racemodeselectioninit.c");
        *libxg1_n64_frontend.a:racemodeselectioninit.c.obj(.text)
        ASSERT(ABSOLUTE(.) == 0x800dd2f8, "src/n64/frontend/racemodeselection.c");
        *libxg1_n64_frontend.a:racemodeselection.c.obj(.text)
        ASSERT(ABSOLUTE(.) == 0x800dd368, "src/n64/frontend/modeselection.c");
        *libxg1_n64_frontend.a:modeselection.c.obj(.text)
        ASSERT(ABSOLUTE(.) == 0x800dda60, "src/n64/frontend/racemoderender.c");
        *libxg1_n64_frontend.a:racemoderender.c.obj(.text)
        ASSERT(ABSOLUTE(.) == 0x800dde58, "src/n64/frontend/modecategoryupdate.c");
        *libxg1_n64_frontend.a:modecategoryupdate.c.obj(.text)
        ASSERT(ABSOLUTE(.) == 0x800de0c0, "src/n64/frontend/modecategory.c");
        *libxg1_n64_frontend.a:modecategory.c.obj(.text)
        ASSERT(ABSOLUTE(.) == 0x800dec30, "src/n64/frontend/modecategoryitem.c");
        *libxg1_n64_frontend.a:modecategoryitem.c.obj(.text)
        ASSERT(ABSOLUTE(.) == 0x800df004, "src/n64/frontend/racemodeitem.c");
        *libxg1_n64_frontend.a:racemodeitem.c.obj(.text)
        ASSERT(ABSOLUTE(.) == 0x800df418, "src/n64/frontend/racedifficultyitem.c");
        *libxg1_n64_frontend.a:racedifficultyitem.c.obj(.text)
        ASSERT(ABSOLUTE(.) == 0x800df650, "src/n64/frontend/locked_mode_password.c");
        *libxg1_n64_frontend.a:locked_mode_password.c.obj(.text)
        ASSERT(ABSOLUTE(.) == 0x800df730, "src/n64/frontend/trackselectioninit.c");
        *libxg1_n64_frontend.a:trackselectioninit.c.obj(.text)
        ASSERT(ABSOLUTE(.) == 0x800df938, "src/n64/frontend/trackselection.c");
        *libxg1_n64_frontend.a:trackselection.c.obj(.text)
        ASSERT(ABSOLUTE(.) == 0x800df9bc, "src/n64/frontend/trackselectionupdate.c");
        *libxg1_n64_frontend.a:trackselectionupdate.c.obj(.text)
        ASSERT(ABSOLUTE(.) == 0x800dfe94, "src/n64/frontend/trackrecordpreview.c");
        *libxg1_n64_frontend.a:trackrecordpreview.c.obj(.text)
        ASSERT(ABSOLUTE(.) == 0x800e03c8, "src/n64/frontend/trackselectionrender.c");
        *libxg1_n64_frontend.a:trackselectionrender.c.obj(.text)
        ASSERT(ABSOLUTE(.) == 0x800e0734, "src/n64/frontend/menupanel.c");
        *libxg1_n64_frontend.a:menupanel.c.obj(.text)
        ASSERT(ABSOLUTE(.) == 0x800e0b3c, "src/n64/frontend/artworkpanel.c");
        *libxg1_n64_frontend.a:artworkpanel.c.obj(.text)
        ASSERT(ABSOLUTE(.) == 0x800e1654, "src/n64/frontend/trackcategory.c");
        *libxg1_n64_frontend.a:trackcategory.c.obj(.text)
        ASSERT(ABSOLUTE(.) == 0x800e1bfc, "src/n64/frontend/trackitem.c");
        *libxg1_n64_frontend.a:trackitem.c.obj(.text)
        ASSERT(ABSOLUTE(.) == 0x800e20ec, "src/n64/frontend/lockedtrackpassword.c");
        *libxg1_n64_frontend.a:lockedtrackpassword.c.obj(.text)
        KEEP(*image.o(.image.800e21ec))
        ASSERT(ABSOLUTE(.) == 0x800e21f0, "src/n64/frontend/selectionpanellayout.c");
        *libxg1_n64_frontend.a:selectionpanellayout.c.obj(.text)
        ASSERT(ABSOLUTE(.) == 0x800e24c4, "src/n64/frontend/vehicleselectionpanelinit.c");
        *libxg1_n64_frontend.a:vehicleselectionpanelinit.c.obj(.text)
        ASSERT(ABSOLUTE(.) == 0x800e2608, "src/n64/frontend/selectionpanel.c");
        *libxg1_n64_frontend.a:selectionpanel.c.obj(.text)
        ASSERT(ABSOLUTE(.) == 0x800e5d68, "src/n64/frontend/selectionstats.c");
        *libxg1_n64_frontend.a:selectionstats.c.obj(.text)
        ASSERT(ABSOLUTE(.) == 0x800e607c, "src/n64/input/controllersettings.c");
        *libxg1_n64_input.a:controllersettings.c.obj(.text)
        ASSERT(ABSOLUTE(.) == 0x800e6a08, "src/n64/frontend/selectionpanelrender.c");
        *libxg1_n64_frontend.a:selectionpanelrender.c.obj(.text)
        ASSERT(ABSOLUTE(.) == 0x800e7144, "src/n64/frontend/vehicleselectioninit.c");
        *libxg1_n64_frontend.a:vehicleselectioninit.c.obj(.text)
        ASSERT(ABSOLUTE(.) == 0x800e743c, "src/n64/frontend/vehicleselection.c");
        *libxg1_n64_frontend.a:vehicleselection.c.obj(.text)
        ASSERT(ABSOLUTE(.) == 0x800e74b0, "src/n64/frontend/vehicleselectionupdate.c");
        *libxg1_n64_frontend.a:vehicleselectionupdate.c.obj(.text)
        ASSERT(ABSOLUTE(.) == 0x800e7900, "src/n64/frontend/vehicleselectionrender.c");
        *libxg1_n64_frontend.a:vehicleselectionrender.c.obj(.text)
        ASSERT(ABSOLUTE(.) == 0x800e7ba8, "src/n64/save/postracesave.c");
        *libxg1_n64_save.a:postracesave.c.obj(.text)
        ASSERT(ABSOLUTE(.) == 0x800e8128, "src/n64/results/resultssaveprompt.c");
        *libxg1_n64_results.a:resultssaveprompt.c.obj(.text)
        ASSERT(ABSOLUTE(.) == 0x800e82a0, "src/n64/save/laprecords.c");
        *libxg1_n64_save.a:laprecords.c.obj(.text)
        ASSERT(ABSOLUTE(.) == 0x800e8604, "src/n64/save/scorerecord.c");
        *libxg1_n64_save.a:scorerecord.c.obj(.text)
        ASSERT(ABSOLUTE(.) == 0x800e87bc, "src/n64/results/resultsinit.c");
        *libxg1_n64_results.a:resultsinit.c.obj(.text)
        ASSERT(ABSOLUTE(.) == 0x800e9fe8, "src/n64/results/raceresults.c");
        *libxg1_n64_results.a:raceresults.c.obj(.text)
        ASSERT(ABSOLUTE(.) == 0x800ea054, "src/n64/results/resultscascade.c");
        *libxg1_n64_results.a:resultscascade.c.obj(.text)
        ASSERT(ABSOLUTE(.) == 0x800ea33c, "src/n64/results/resultsupdate.c");
        *libxg1_n64_results.a:resultsupdate.c.obj(.text)
        ASSERT(ABSOLUTE(.) == 0x800eaa80, "src/n64/results/resultsborder.c");
        *libxg1_n64_results.a:resultsborder.c.obj(.text)
        ASSERT(ABSOLUTE(.) == 0x800eace0, "src/n64/results/resultsrow.c");
        *libxg1_n64_results.a:resultsrow.c.obj(.text)
        ASSERT(ABSOLUTE(.) == 0x800eaf44, "src/n64/results/resultsrowend.c");
        *libxg1_n64_results.a:resultsrowend.c.obj(.text)
        ASSERT(ABSOLUTE(.) == 0x800eb0e0, "src/n64/results/resultscell.c");
        *libxg1_n64_results.a:resultscell.c.obj(.text)
        ASSERT(ABSOLUTE(.) == 0x800eb920, "src/n64/results/resultscelltext.c");
        *libxg1_n64_results.a:resultscelltext.c.obj(.text)
        ASSERT(ABSOLUTE(.) == 0x800eb970, "src/n64/results/resultsmodel.c");
        *libxg1_n64_results.a:resultsmodel.c.obj(.text)
        ASSERT(ABSOLUTE(.) == 0x800ec31c, "src/n64/results/postraceresults.c");
        *libxg1_n64_results.a:postraceresults.c.obj(.text)
        ASSERT(ABSOLUTE(.) == 0x800ee1ec, "src/n64/results/resultoutcomeinit.c");
        *libxg1_n64_results.a:resultoutcomeinit.c.obj(.text)
        ASSERT(ABSOLUTE(.) == 0x800ee2b4, "src/n64/results/resultoutcomerelease.c");
        *libxg1_n64_results.a:resultoutcomerelease.c.obj(.text)
        ASSERT(ABSOLUTE(.) == 0x800ee31c, "src/n64/results/resultoutcomeupdate.c");
        *libxg1_n64_results.a:resultoutcomeupdate.c.obj(.text)
        ASSERT(ABSOLUTE(.) == 0x800ee494, "src/n64/results/resultoutcomerender.c");
        *libxg1_n64_results.a:resultoutcomerender.c.obj(.text)
        ASSERT(ABSOLUTE(.) == 0x800ee540, "src/n64/results/resultnotificationinit.c");
        *libxg1_n64_results.a:resultnotificationinit.c.obj(.text)
        ASSERT(ABSOLUTE(.) == 0x800ee680, "src/n64/results/resultnotificationrelease.c");
        *libxg1_n64_results.a:resultnotificationrelease.c.obj(.text)
        ASSERT(ABSOLUTE(.) == 0x800ee6e8, "src/n64/results/resultnotificationupdate.c");
        *libxg1_n64_results.a:resultnotificationupdate.c.obj(.text)
        ASSERT(ABSOLUTE(.) == 0x800ee7fc, "src/n64/results/resultnotification.c");
        *libxg1_n64_results.a:resultnotification.c.obj(.text)
        ASSERT(ABSOLUTE(.) == 0x800eec44, "src/n64/results/tournamentresultsinit.c");
        *libxg1_n64_results.a:tournamentresultsinit.c.obj(.text)
        ASSERT(ABSOLUTE(.) == 0x800eeda4, "src/n64/results/tournamentresultsrelease.c");
        *libxg1_n64_results.a:tournamentresultsrelease.c.obj(.text)
        ASSERT(ABSOLUTE(.) == 0x800eeddc, "src/n64/results/tournament_results_update.c");
        *libxg1_n64_results.a:tournament_results_update.c.obj(.text)
        ASSERT(ABSOLUTE(.) == 0x800eeebc, "src/n64/results/tournamentresults.c");
        *libxg1_n64_results.a:tournamentresults.c.obj(.text)
        ASSERT(ABSOLUTE(.) == 0x800ef5ec, "src/n64/results/savepromptstage.c");
        *libxg1_n64_results.a:savepromptstage.c.obj(.text)
        ASSERT(ABSOLUTE(.) == 0x800ef604, "src/n64/results/postracenotification.c");
        *libxg1_n64_results.a:postracenotification.c.obj(.text)
        KEEP(*image.o(.image.800ef64c))
        ASSERT(ABSOLUTE(.) == 0x800ef650, "src/n64/transition/framebuffertransition.c");
        *libxg1_n64_transition.a:framebuffertransition.c.obj(.text)
        ASSERT(ABSOLUTE(.) == 0x800ef69c, "src/n64/transition/framebufferprepare.c");
        *libxg1_n64_transition.a:framebufferprepare.c.obj(.text)
        ASSERT(ABSOLUTE(.) == 0x800ef808, "src/n64/transition/framebuffertiles.c");
        *libxg1_n64_transition.a:framebuffertiles.c.obj(.text)
        ASSERT(ABSOLUTE(.) == 0x800efe78, "src/n64/transition/framebufferfold.c");
        *libxg1_n64_transition.a:framebufferfold.c.obj(.text)
        ASSERT(ABSOLUTE(.) == 0x800f005c, "src/n64/transition/framebufferfoldfade.c");
        *libxg1_n64_transition.a:framebufferfoldfade.c.obj(.text)
        ASSERT(ABSOLUTE(.) == 0x800f00d8, "src/n64/transition/scatterprepare.c");
        *libxg1_n64_transition.a:scatterprepare.c.obj(.text)
        ASSERT(ABSOLUTE(.) == 0x800f0260, "src/n64/transition/scatteredtile.c");
        *libxg1_n64_transition.a:scatteredtile.c.obj(.text)
        KEEP(*image.o(.image.800f06fc))
        ASSERT(ABSOLUTE(.) == 0x800f0700, "src/common/pointoscillatorinit.c");
        *libxg1_common.a:pointoscillatorinit.c.obj(.text)
        ASSERT(ABSOLUTE(.) == 0x800f0874, "src/common/pointoscillator.c");
        *libxg1_common.a:pointoscillator.c.obj(.text)
        ASSERT(ABSOLUTE(.) == 0x800f09fc, "src/n64/frontend/animatedtriangle.c");
        *libxg1_n64_frontend.a:animatedtriangle.c.obj(.text)
        ASSERT(ABSOLUTE(.) == 0x800f0ad8, "src/common/triangleraster.c");
        *libxg1_common.a:triangleraster.c.obj(.text)
        ASSERT(ABSOLUTE(.) == 0x800f0d74, "src/n64/frontend/menubackgroundinit.c");
        *libxg1_n64_frontend.a:menubackgroundinit.c.obj(.text)
        ASSERT(ABSOLUTE(.) == 0x800f0f74, "src/n64/frontend/menubackgroundrelease.c");
        *libxg1_n64_frontend.a:menubackgroundrelease.c.obj(.text)
        ASSERT(ABSOLUTE(.) == 0x800f0ff0, "src/n64/frontend/proceduralmenuadvance.c");
        *libxg1_n64_frontend.a:proceduralmenuadvance.c.obj(.text)
        ASSERT(ABSOLUTE(.) == 0x800f11a0, "src/n64/graphics/proceduraltexture.c");
        *libxg1_n64_graphics.a:proceduraltexture.c.obj(.text)
        ASSERT(ABSOLUTE(.) == 0x800f14f0, "src/n64/frontend/proceduralbackground.c");
        *libxg1_n64_frontend.a:proceduralbackground.c.obj(.text)
        ASSERT(ABSOLUTE(.) == 0x800f1af8, "src/n64/frontend/menuoverlay.c");
        *libxg1_n64_frontend.a:menuoverlay.c.obj(.text)
        ASSERT(ABSOLUTE(.) == 0x800f1d70, "src/n64/frontend/menubackground.c");
        *libxg1_n64_frontend.a:menubackground.c.obj(.text)
        ASSERT(ABSOLUTE(.) == 0x800f1de0, "src/n64/frontend/menuedgegradient.c");
        *libxg1_n64_frontend.a:menuedgegradient.c.obj(.text)
        ASSERT(ABSOLUTE(.) == 0x800f1fd4, "src/n64/frontend/menusceneanimationload.c");
        *libxg1_n64_frontend.a:menusceneanimationload.c.obj(.text)
        ASSERT(ABSOLUTE(.) == 0x800f2058, "src/n64/scene/standaloneanimation.c");
        *libxg1_n64_scene.a:standaloneanimation.c.obj(.text)
        ASSERT(ABSOLUTE(.) == 0x800f22a0, "src/n64/tournament/bracketleafentrants.c");
        *libxg1_n64_tournament.a:bracketleafentrants.c.obj(.text)
        ASSERT(ABSOLUTE(.) == 0x800f236c, "src/n64/tournament/tournamentbranch.c");
        *libxg1_n64_tournament.a:tournamentbranch.c.obj(.text)
        ASSERT(ABSOLUTE(.) == 0x800f253c, "src/n64/tournament/tournamententrantremove.c");
        *libxg1_n64_tournament.a:tournamententrantremove.c.obj(.text)
        ASSERT(ABSOLUTE(.) == 0x800f25f4, "src/n64/tournament/tournamentrosterinit.c");
        *libxg1_n64_tournament.a:tournamentrosterinit.c.obj(.text)
        ASSERT(ABSOLUTE(.) == 0x800f26e8, "src/n64/tournament/tournamentrosterrelease.c");
        *libxg1_n64_tournament.a:tournamentrosterrelease.c.obj(.text)
        ASSERT(ABSOLUTE(.) == 0x800f273c, "src/n64/tournament/tournamentroster.c");
        *libxg1_n64_tournament.a:tournamentroster.c.obj(.text)
        ASSERT(ABSOLUTE(.) == 0x800f2dcc, "src/n64/tournament/tournamentrosterrender.c");
        *libxg1_n64_tournament.a:tournamentrosterrender.c.obj(.text)
        ASSERT(ABSOLUTE(.) == 0x800f338c, "src/n64/tournament/rosterentry.c");
        *libxg1_n64_tournament.a:rosterentry.c.obj(.text)
        ASSERT(ABSOLUTE(.) == 0x800f361c, "src/n64/tournament/tournamentbracketinit.c");
        *libxg1_n64_tournament.a:tournamentbracketinit.c.obj(.text)
        ASSERT(ABSOLUTE(.) == 0x800f3680, "src/n64/tournament/bracketrelease.c");
        *libxg1_n64_tournament.a:bracketrelease.c.obj(.text)
        ASSERT(ABSOLUTE(.) == 0x800f36a8, "src/n64/tournament/bracketscreeninput.c");
        *libxg1_n64_tournament.a:bracketscreeninput.c.obj(.text)
        ASSERT(ABSOLUTE(.) == 0x800f37a0, "src/n64/tournament/bracketmatch.c");
        *libxg1_n64_tournament.a:bracketmatch.c.obj(.text)
        ASSERT(ABSOLUTE(.) == 0x800f3c80, "src/n64/tournament/bracketsubtree.c");
        *libxg1_n64_tournament.a:bracketsubtree.c.obj(.text)
        ASSERT(ABSOLUTE(.) == 0x800f40c4, "src/n64/tournament/bracketscreen.c");
        *libxg1_n64_tournament.a:bracketscreen.c.obj(.text)
        ASSERT(ABSOLUTE(.) == 0x800f42a4, "src/n64/tournament/bracketbackgroundload.c");
        *libxg1_n64_tournament.a:bracketbackgroundload.c.obj(.text)
        ASSERT(ABSOLUTE(.) == 0x800f42dc, "src/n64/tournament/tournamentbackgroundhook.c");
        *libxg1_n64_tournament.a:tournamentbackgroundhook.c.obj(.text)
        ASSERT(ABSOLUTE(.) == 0x800f42e4, "src/n64/tournament/bracketbackground.c");
        *libxg1_n64_tournament.a:bracketbackground.c.obj(.text)
        ASSERT(ABSOLUTE(.) == 0x800f4760, "src/n64/tournament/tournamentbracket.c");
        *libxg1_n64_tournament.a:tournamentbracket.c.obj(.text)
        ASSERT(ABSOLUTE(.) == 0x800f4820, "src/n64/effect/racerflash.c");
        *libxg1_n64_effect.a:racerflash.c.obj(.text)
        ASSERT(ABSOLUTE(.) == 0x800f485c, "src/n64/effect/radialflash.c");
        *libxg1_n64_effect.a:radialflash.c.obj(.text)
        ASSERT(ABSOLUTE(.) == 0x800f49bc, "src/n64/graphics/screenflashdecay.c");
        *libxg1_n64_graphics.a:screenflashdecay.c.obj(.text)
        ASSERT(ABSOLUTE(.) == 0x800f4a74, "src/n64/graphics/screenflash.c");
        *libxg1_n64_graphics.a:screenflash.c.obj(.text)
        ASSERT(ABSOLUTE(.) == 0x800f4c1c, "src/n64/effect/expandingflashcreate.c");
        *libxg1_n64_effect.a:expandingflashcreate.c.obj(.text)
        ASSERT(ABSOLUTE(.) == 0x800f4cb0, "src/n64/effect/expanding_flash_update.c");
        *libxg1_n64_effect.a:expanding_flash_update.c.obj(.text)
        ASSERT(ABSOLUTE(.) == 0x800f4d90, "src/n64/effect/expandingflash.c");
        *libxg1_n64_effect.a:expandingflash.c.obj(.text)
        ASSERT(ABSOLUTE(.) == 0x800f4f30, "src/n64/effect/collisiontrailcreate.c");
        *libxg1_n64_effect.a:collisiontrailcreate.c.obj(.text)
        ASSERT(ABSOLUTE(.) == 0x800f5090, "src/n64/effect/collisiontrailupdate.c");
        *libxg1_n64_effect.a:collisiontrailupdate.c.obj(.text)
        ASSERT(ABSOLUTE(.) == 0x800f568c, "src/n64/effect/collisiontrail.c");
        *libxg1_n64_effect.a:collisiontrail.c.obj(.text)
        KEEP(*image.o(.image.800f5e54))
        ASSERT(ABSOLUTE(.) == 0x800f5e58, "src/n64/results/presentation.c");
        *libxg1_n64_results.a:presentation.c.obj(.text)
        ASSERT(ABSOLUTE(.) == 0x800f5e60, "src/n64/scene/animationreset.c");
        *libxg1_n64_scene.a:animationreset.c.obj(.text)
        ASSERT(ABSOLUTE(.) == 0x800f5ec0, "src/common/animationinit.c");
        *libxg1_common.a:animationinit.c.obj(.text)
        ASSERT(ABSOLUTE(.) == 0x800f6148, "src/n64/scene/animationslotassign.c");
        *libxg1_n64_scene.a:animationslotassign.c.obj(.text)
        ASSERT(ABSOLUTE(.) == 0x800f62c4, "src/n64/scene/animationstateinit.c");
        *libxg1_n64_scene.a:animationstateinit.c.obj(.text)
        ASSERT(ABSOLUTE(.) == 0x800f6370, "src/common/animationposition.c");
        *libxg1_common.a:animationposition.c.obj(.text)
        ASSERT(ABSOLUTE(.) == 0x800f6558, "src/n64/scene/animationframeseek.c");
        *libxg1_n64_scene.a:animationframeseek.c.obj(.text)
        ASSERT(ABSOLUTE(.) == 0x800f669c, "src/n64/scene/animationstateadvance.c");
        *libxg1_n64_scene.a:animationstateadvance.c.obj(.text)
        ASSERT(ABSOLUTE(.) == 0x800f6818, "src/common/animationorientation.c");
        *libxg1_common.a:animationorientation.c.obj(.text)
        ASSERT(ABSOLUTE(.) == 0x800f7254, "src/n64/scene/animationframe.c");
        *libxg1_n64_scene.a:animationframe.c.obj(.text)
        ASSERT(ABSOLUTE(.) == 0x800f7408, "src/n64/scene/animationslotrelease.c");
        *libxg1_n64_scene.a:animationslotrelease.c.obj(.text)
        ASSERT(ABSOLUTE(.) == 0x800f7488, "src/common/vectorlengthdouble.c");
        *libxg1_common.a:vectorlengthdouble.c.obj(.text)
        ASSERT(ABSOLUTE(.) == 0x800f74b4, "src/common/vectordouble.c");
        *libxg1_common.a:vectordouble.c.obj(.text)
        ASSERT(ABSOLUTE(.) == 0x800f754c, "src/common/vectorcross3.c");
        *libxg1_common.a:vectorcross3.c.obj(.text)
        ASSERT(ABSOLUTE(.) == 0x800f75ac, "src/common/bezierevaluate.c");
        *libxg1_common.a:bezierevaluate.c.obj(.text)
        ASSERT(ABSOLUTE(.) == 0x800f7784, "src/common/beziertangent.c");
        *libxg1_common.a:beziertangent.c.obj(.text)
        ASSERT(ABSOLUTE(.) == 0x800f7a88, "src/common/bezierbuild.c");
        *libxg1_common.a:bezierbuild.c.obj(.text)
        ASSERT(ABSOLUTE(.) == 0x800f7b64, "src/common/beziersample.c");
        *libxg1_common.a:beziersample.c.obj(.text)
        ASSERT(ABSOLUTE(.) == 0x800f7ca8, "src/n64/results/presentationload.c");
        *libxg1_n64_results.a:presentationload.c.obj(.text)
        ASSERT(ABSOLUTE(.) == 0x800f7f7c, "src/n64/text/presentationtextline.c");
        *libxg1_n64_text.a:presentationtextline.c.obj(.text)
        ASSERT(ABSOLUTE(.) == 0x800f8018, "src/n64/scene/animatedbillboard.c");
        *libxg1_n64_scene.a:animatedbillboard.c.obj(.text)
        ASSERT(ABSOLUTE(.) == 0x800f8194, "src/n64/scene/animatedemitter.c");
        *libxg1_n64_scene.a:animatedemitter.c.obj(.text)
        ASSERT(ABSOLUTE(.) == 0x800f8390, "src/n64/graphics/animateddirectionalquad.c");
        *libxg1_n64_graphics.a:animateddirectionalquad.c.obj(.text)
        ASSERT(ABSOLUTE(.) == 0x800f8620, "src/n64/scene/animatedlensflare.c");
        *libxg1_n64_scene.a:animatedlensflare.c.obj(.text)
        ASSERT(ABSOLUTE(.) == 0x800f8770, "src/n64/scene/animationbound.c");
        *libxg1_n64_scene.a:animationbound.c.obj(.text)
        ASSERT(ABSOLUTE(.) == 0x800f8a48, "src/n64/scene/animationslothook.c");
        *libxg1_n64_scene.a:animationslothook.c.obj(.text)
        ASSERT(ABSOLUTE(.) == 0x800f8a50, "src/n64/scene/sceneanimation.c");
        *libxg1_n64_scene.a:sceneanimation.c.obj(.text)
        ASSERT(ABSOLUTE(.) == 0x800f8a84, "src/n64/scene/animationlighting.c");
        *libxg1_n64_scene.a:animationlighting.c.obj(.text)
        ASSERT(ABSOLUTE(.) == 0x800f8dd0, "src/n64/scene/animationtransform.c");
        *libxg1_n64_scene.a:animationtransform.c.obj(.text)
        ASSERT(ABSOLUTE(.) == 0x800f9104, "src/n64/scene/animationcamera.c");
        *libxg1_n64_scene.a:animationcamera.c.obj(.text)
        ASSERT(ABSOLUTE(.) == 0x800f963c, "src/n64/scene/animationlight.c");
        *libxg1_n64_scene.a:animationlight.c.obj(.text)
        ASSERT(ABSOLUTE(.) == 0x800f9798, "src/n64/graphics/layeredimage.c");
        *libxg1_n64_graphics.a:layeredimage.c.obj(.text)
        ASSERT(ABSOLUTE(.) == 0x800f99f8, "src/n64/frontend/cheatlabel.c");
        *libxg1_n64_frontend.a:cheatlabel.c.obj(.text)
        ASSERT(ABSOLUTE(.) == 0x800f9c60, "src/n64/scene/multipartmodel.c");
        *libxg1_n64_scene.a:multipartmodel.c.obj(.text)
        ASSERT(ABSOLUTE(.) == 0x800fa20c, "src/n64/effect/spinningmesh.c");
        *libxg1_n64_effect.a:spinningmesh.c.obj(.text)
        ASSERT(ABSOLUTE(.) == 0x800fa384, "src/n64/scene/scrollingquadpair.c");
        *libxg1_n64_scene.a:scrollingquadpair.c.obj(.text)
        ASSERT(ABSOLUTE(.) == 0x800fa634, "src/n64/scene/animationmodel.c");
        *libxg1_n64_scene.a:animationmodel.c.obj(.text)
        ASSERT(ABSOLUTE(.) == 0x800faf2c, "src/n64/scene/scrollingmesh.c");
        *libxg1_n64_scene.a:scrollingmesh.c.obj(.text)
        ASSERT(ABSOLUTE(.) == 0x800fb15c, "src/n64/scene/orderedanimation.c");
        *libxg1_n64_scene.a:orderedanimation.c.obj(.text)
        ASSERT(ABSOLUTE(.) == 0x800fb668, "src/n64/scene/scheduledanimationload.c");
        *libxg1_n64_scene.a:scheduledanimationload.c.obj(.text)
        ASSERT(ABSOLUTE(.) == 0x800fb9f0, "src/n64/scene/scheduledanimationupdate.c");
        *libxg1_n64_scene.a:scheduledanimationupdate.c.obj(.text)
        ASSERT(ABSOLUTE(.) == 0x800fbbd0, "src/n64/scene/scheduledanimationrender.c");
        *libxg1_n64_scene.a:scheduledanimationrender.c.obj(.text)
        KEEP(*image.o(.image.800fbdac))
        ASSERT(ABSOLUTE(.) == 0x800fbdb0, "src/n64/effect/rotatingbeamcreate.c");
        *libxg1_n64_effect.a:rotatingbeamcreate.c.obj(.text)
        ASSERT(ABSOLUTE(.) == 0x800fc14c, "src/n64/effect/rotatingbeamupdate.c");
        *libxg1_n64_effect.a:rotatingbeamupdate.c.obj(.text)
        ASSERT(ABSOLUTE(.) == 0x800fc518, "src/n64/effect/rotatingbeam.c");
        *libxg1_n64_effect.a:rotatingbeam.c.obj(.text)
        KEEP(*image.o(.image.800fc9f4))
        ASSERT(ABSOLUTE(.) == 0x800fc9f8, "src/n64/frontend/wavingpanelinit.c");
        *libxg1_n64_frontend.a:wavingpanelinit.c.obj(.text)
        ASSERT(ABSOLUTE(.) == 0x800fcb00, "src/n64/frontend/wavingpanelrelease.c");
        *libxg1_n64_frontend.a:wavingpanelrelease.c.obj(.text)
        ASSERT(ABSOLUTE(.) == 0x800fcb44, "src/n64/frontend/wavingpaneltexture.c");
        *libxg1_n64_frontend.a:wavingpaneltexture.c.obj(.text)
        ASSERT(ABSOLUTE(.) == 0x800fcb88, "src/n64/frontend/wavingoscillators.c");
        *libxg1_n64_frontend.a:wavingoscillators.c.obj(.text)
        ASSERT(ABSOLUTE(.) == 0x800fcf8c, "src/n64/frontend/wavingpanelmesh.c");
        *libxg1_n64_frontend.a:wavingpanelmesh.c.obj(.text)
        ASSERT(ABSOLUTE(.) == 0x800fd68c, "src/n64/frontend/wavingpanelsilhouette.c");
        *libxg1_n64_frontend.a:wavingpanelsilhouette.c.obj(.text)
        ASSERT(ABSOLUTE(.) == 0x800fd888, "src/n64/weapon/speedsiphoncreate.c");
        *libxg1_n64_weapon.a:speedsiphoncreate.c.obj(.text)
        ASSERT(ABSOLUTE(.) == 0x800fd950, "src/n64/weapon/speedsiphon.c");
        *libxg1_n64_weapon.a:speedsiphon.c.obj(.text)
        ASSERT(ABSOLUTE(.) == 0x800fdfb8, "src/n64/weapon/speedsiphonrender.c");
        *libxg1_n64_weapon.a:speedsiphonrender.c.obj(.text)
        KEEP(*image.o(.image.800fe414))
        ASSERT(ABSOLUTE(.) == 0x800fe418, "src/n64/weapon/guidedprojectilecreate.c");
        *libxg1_n64_weapon.a:guidedprojectilecreate.c.obj(.text)
        ASSERT(ABSOLUTE(.) == 0x800fe6f4, "src/n64/weapon/guidedprojectileupdate.c");
        *libxg1_n64_weapon.a:guidedprojectileupdate.c.obj(.text)
        ASSERT(ABSOLUTE(.) == 0x800feaa4, "src/n64/weapon/guidedprojectilerender.c");
        *libxg1_n64_weapon.a:guidedprojectilerender.c.obj(.text)
        KEEP(*image.o(.image.800fefa4))
        ASSERT(ABSOLUTE(.) == 0x800fefa8, "src/n64/scene/lensflarereset.c");
        *libxg1_n64_scene.a:lensflarereset.c.obj(.text)
        ASSERT(ABSOLUTE(.) == 0x800fefb8, "src/n64/scene/lensflareload.c");
        *libxg1_n64_scene.a:lensflareload.c.obj(.text)
        ASSERT(ABSOLUTE(.) == 0x800ff128, "src/n64/scene/lensflareupdate.c");
        *libxg1_n64_scene.a:lensflareupdate.c.obj(.text)
        ASSERT(ABSOLUTE(.) == 0x800ff1c4, "src/n64/scene/lensflareproject.c");
        *libxg1_n64_scene.a:lensflareproject.c.obj(.text)
        ASSERT(ABSOLUTE(.) == 0x800ff45c, "src/n64/scene/lensflareghost.c");
        *libxg1_n64_scene.a:lensflareghost.c.obj(.text)
        ASSERT(ABSOLUTE(.) == 0x800ff98c, "src/n64/scene/lensflarerender.c");
        *libxg1_n64_scene.a:lensflarerender.c.obj(.text)
        ASSERT(ABSOLUTE(.) == 0x80100488, "src/n64/scene/lensflare.c");
        *libxg1_n64_scene.a:lensflare.c.obj(.text)
        ASSERT(ABSOLUTE(.) == 0x80100560, "src/n64/scene/lensflareocclusion.c");
        *libxg1_n64_scene.a:lensflareocclusion.c.obj(.text)
        ASSERT(ABSOLUTE(.) == 0x80100760, "src/n64/scene/lensflarepoolinit.c");
        *libxg1_n64_scene.a:lensflarepoolinit.c.obj(.text)
        ASSERT(ABSOLUTE(.) == 0x80100818, "src/n64/scene/lensflarepoolhook.c");
        *libxg1_n64_scene.a:lensflarepoolhook.c.obj(.text)
        ASSERT(ABSOLUTE(.) == 0x80100820, "src/n64/scene/lensflareacquire.c");
        *libxg1_n64_scene.a:lensflareacquire.c.obj(.text)
        ASSERT(ABSOLUTE(.) == 0x80100888, "src/n64/scene/lensflareposition.c");
        *libxg1_n64_scene.a:lensflareposition.c.obj(.text)
        ASSERT(ABSOLUTE(.) == 0x801008dc, "src/n64/scene/lensflarerelease.c");
        *libxg1_n64_scene.a:lensflarerelease.c.obj(.text)
        ASSERT(ABSOLUTE(.) == 0x80100920, "src/n64/effect/trackflashcreate.c");
        *libxg1_n64_effect.a:trackflashcreate.c.obj(.text)
        ASSERT(ABSOLUTE(.) == 0x80100a6c, "src/n64/effect/trackflashupdate.c");
        *libxg1_n64_effect.a:trackflashupdate.c.obj(.text)
        ASSERT(ABSOLUTE(.) == 0x80100c4c, "src/n64/effect/trackflashrender.c");
        *libxg1_n64_effect.a:trackflashrender.c.obj(.text)
        KEEP(*image.o(.image.80100fa4))
        ASSERT(ABSOLUTE(.) == 0x80100fa8, "src/n64/weapon/racertrianglecreate.c");
        *libxg1_n64_weapon.a:racertrianglecreate.c.obj(.text)
        ASSERT(ABSOLUTE(.) == 0x80101134, "src/n64/weapon/racertriangleupdate.c");
        *libxg1_n64_weapon.a:racertriangleupdate.c.obj(.text)
        ASSERT(ABSOLUTE(.) == 0x80101298, "src/n64/effect/triangleparticles.c");
        *libxg1_n64_effect.a:triangleparticles.c.obj(.text)
        ASSERT(ABSOLUTE(.) == 0x80101704, "src/n64/weapon/racertriangleemit.c");
        *libxg1_n64_weapon.a:racertriangleemit.c.obj(.text)
        KEEP(*image.o(.image.801018b4))
        ASSERT(ABSOLUTE(.) == 0x801018b8, "src/n64/scene/scenebillboardload.c");
        *libxg1_n64_scene.a:scenebillboardload.c.obj(.text)
        ASSERT(ABSOLUTE(.) == 0x801019f4, "src/n64/scene/billboardhook.c");
        *libxg1_n64_scene.a:billboardhook.c.obj(.text)
        ASSERT(ABSOLUTE(.) == 0x801019fc, "src/n64/scene/scenebillboard.c");
        *libxg1_n64_scene.a:scenebillboard.c.obj(.text)
        KEEP(*image.o(.image.80101d6c))
        ASSERT(ABSOLUTE(.) == 0x80101d70, "src/n64/scene/trackparticleload.c");
        *libxg1_n64_scene.a:trackparticleload.c.obj(.text)
        ASSERT(ABSOLUTE(.) == 0x80101fa0, "src/n64/effect/spriteparticleupdate.c");
        *libxg1_n64_effect.a:spriteparticleupdate.c.obj(.text)
        ASSERT(ABSOLUTE(.) == 0x80102500, "src/n64/effect/spriteparticles.c");
        *libxg1_n64_effect.a:spriteparticles.c.obj(.text)
        ASSERT(ABSOLUTE(.) == 0x80102a78, "src/n64/effect/litparticlecreate.c");
        *libxg1_n64_effect.a:litparticlecreate.c.obj(.text)
        ASSERT(ABSOLUTE(.) == 0x80102d18, "src/n64/effect/litparticleupdate.c");
        *libxg1_n64_effect.a:litparticleupdate.c.obj(.text)
        ASSERT(ABSOLUTE(.) == 0x80103108, "src/n64/effect/litparticlerender.c");
        *libxg1_n64_effect.a:litparticlerender.c.obj(.text)
        ASSERT(ABSOLUTE(.) == 0x80103410, "src/n64/scene/swaypropcreate.c");
        *libxg1_n64_scene.a:swaypropcreate.c.obj(.text)
        ASSERT(ABSOLUTE(.) == 0x801036d8, "src/n64/scene/swaypropupdate.c");
        *libxg1_n64_scene.a:swaypropupdate.c.obj(.text)
        ASSERT(ABSOLUTE(.) == 0x80103a6c, "src/n64/scene/swayproprender.c");
        *libxg1_n64_scene.a:swayproprender.c.obj(.text)
        ASSERT(ABSOLUTE(.) == 0x80103e78, "src/n64/effect/spinningeffectload.c");
        *libxg1_n64_effect.a:spinningeffectload.c.obj(.text)
        ASSERT(ABSOLUTE(.) == 0x8010401c, "src/n64/effect/spinningeffect.c");
        *libxg1_n64_effect.a:spinningeffect.c.obj(.text)
        ASSERT(ABSOLUTE(.) == 0x8010403c, "src/n64/effect/spinningeffectrender.c");
        *libxg1_n64_effect.a:spinningeffectrender.c.obj(.text)
        KEEP(*image.o(.image.8010431c))
        ASSERT(ABSOLUTE(.) == 0x80104320, "src/n64/scene/scrollingdecorationcreate.c");
        *libxg1_n64_scene.a:scrollingdecorationcreate.c.obj(.text)
        ASSERT(ABSOLUTE(.) == 0x801043bc, "src/n64/scene/decorationscroll.c");
        *libxg1_n64_scene.a:decorationscroll.c.obj(.text)
        ASSERT(ABSOLUTE(.) == 0x801043d8, "src/n64/scene/scrollingdecoration.c");
        *libxg1_n64_scene.a:scrollingdecoration.c.obj(.text)
        ASSERT(ABSOLUTE(.) == 0x801045d8, "src/n64/pickup/scorepickupartwork.c");
        *libxg1_n64_pickup.a:scorepickupartwork.c.obj(.text)
        ASSERT(ABSOLUTE(.) == 0x801045e8, "src/n64/pickup/scorepickupinit.c");
        *libxg1_n64_pickup.a:scorepickupinit.c.obj(.text)
        ASSERT(ABSOLUTE(.) == 0x801047ec, "src/n64/pickup/scorepickupcreate.c");
        *libxg1_n64_pickup.a:scorepickupcreate.c.obj(.text)
        ASSERT(ABSOLUTE(.) == 0x80104914, "src/n64/pickup/scorecollectible.c");
        *libxg1_n64_pickup.a:scorecollectible.c.obj(.text)
        ASSERT(ABSOLUTE(.) == 0x80104974, "src/n64/pickup/scoredrop.c");
        *libxg1_n64_pickup.a:scoredrop.c.obj(.text)
        ASSERT(ABSOLUTE(.) == 0x80104aa8, "src/n64/pickup/scorepickup.c");
        *libxg1_n64_pickup.a:scorepickup.c.obj(.text)
        ASSERT(ABSOLUTE(.) == 0x80104b48, "src/n64/pickup/scorepickupupdate.c");
        *libxg1_n64_pickup.a:scorepickupupdate.c.obj(.text)
        ASSERT(ABSOLUTE(.) == 0x801052ac, "src/n64/pickup/scorepickuprender.c");
        *libxg1_n64_pickup.a:scorepickuprender.c.obj(.text)
        ASSERT(ABSOLUTE(.) == 0x801055ac, "src/n64/graphics/screenwaving.c");
        *libxg1_n64_graphics.a:screenwaving.c.obj(.text)
        KEEP(*image.o(.image.80105834))
        ASSERT(ABSOLUTE(.) == 0x80105838, "src/n64/scene/scrollingtrackcreate.c");
        *libxg1_n64_scene.a:scrollingtrackcreate.c.obj(.text)
        ASSERT(ABSOLUTE(.) == 0x80105994, "src/n64/scene/texturescroll.c");
        *libxg1_n64_scene.a:texturescroll.c.obj(.text)
        ASSERT(ABSOLUTE(.) == 0x801059b0, "src/n64/scene/scrollingtrackeffect.c");
        *libxg1_n64_scene.a:scrollingtrackeffect.c.obj(.text)
        ASSERT(ABSOLUTE(.) == 0x80105ba0, "src/n64/effect/contacteffect_create.c");
        *libxg1_n64_effect.a:contacteffect_create.c.obj(.text)
        ASSERT(ABSOLUTE(.) == 0x80105c8c, "src/n64/track/contactorientation.c");
        *libxg1_n64_track.a:contactorientation.c.obj(.text)
        ASSERT(ABSOLUTE(.) == 0x80105f44, "src/n64/effect/contacteffectupdate.c");
        *libxg1_n64_effect.a:contacteffectupdate.c.obj(.text)
        ASSERT(ABSOLUTE(.) == 0x80106098, "src/n64/effect/contacteffect.c");
        *libxg1_n64_effect.a:contacteffect.c.obj(.text)
        KEEP(*image.o(.image.8010640c))
        ASSERT(ABSOLUTE(.) == 0x8010d088, "src/n64/frontend/vehiclepreviewdata.c");
        *libxg1_n64_frontend.a:vehiclepreviewdata.c.obj(.data)
        KEEP(*image.o(.image.8010d180))
    }
    ASSERT(ADDR(.overlay) + SIZEOF(.overlay) == 0x801539b8, ".overlay size differs")

    .bss.n64_libultra_os_timerservicesinit 0x8015f628 (NOLOAD) : {
        *libxg1_n64_libultra_os.a:n64_libultra_os_timerservicesinit.c.o(.bss)
    }
    .bss.n64_libultra_vi_createmanager 0x80160868 (NOLOAD) : {
        *libxg1_n64_libultra_vi.a:n64_libultra_vi_createmanager.c.o(.bss)
    }
    .bss.n64_libultra_os_cartrominit 0x80161da8 (NOLOAD) : {
        *libxg1_n64_libultra_os.a:n64_libultra_os_cartrominit.c.o(.bss)
    }
    .bss.n64_libultra_os_leodiskinit 0x80161e28 (NOLOAD) : {
        *libxg1_n64_libultra_os.a:n64_libultra_os_leodiskinit.c.o(.bss)
    }

    /* Every section with contents is placed above, and the size assertions of the regions
     * fail when one is not. What remains are the empty sections that each unit declares. */
    /DISCARD/ : {
        *(.text .data .bss .rodata .rdata .sdata .sbss .lit4 .lit8 COMMON)
        *(.reginfo .options .MIPS.abiflags .pdr .mdebug* .gnu.attributes .gptab.*)
        *(.note* .comment .debug* .eh_frame)
    }
}

/* The overlay that the game expands from its LZHUF stream. */
g_adSecondaryRuntimeImage = ADDR(.overlay);
g_abSecondaryRuntimeImageSize = SIZEOF(.overlay);
/* The LZSS slot from cartridge offset 0x14a0 to the LZHUF stream, which the boot routine copies.
 * The packer requires the compressed stream to fit in it. */
g_nBootImageCopyBytes = 0x2dfe0;
