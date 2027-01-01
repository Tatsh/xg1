add_library(xg1_n64_libultra_audio STATIC
  cseqgetticks.c
  cspgetstate.c
  seqgetticks.c
  synclearplayers.c
  physicalvoice.c
  synallocvoice.c)
target_link_libraries(xg1_n64_libultra_audio PRIVATE xg1_options)
set_property(GLOBAL APPEND PROPERTY XG1_LIBRARIES xg1_n64_libultra_audio)

if(CMAKE_CROSSCOMPILING)
  target_sources(xg1_n64_libultra_audio PRIVATE rspcommands.s)
endif()

if(CMAKE_CROSSCOMPILING AND NOT XG1_LIBDRAGON_BUILD)
  set_source_files_properties(
    seqplayer.c envmixer.c cents2ratio.c cspmidimsg.c seqnext.c
    PROPERTIES XG1_IDO_OPTIMIZATION "-O3" XG1_IDO_OPTIONS "-Wab,-r4300_mul")
  set_source_files_properties(
    fxparamhdl.c cspnew.c auxbusnew.c evtqnext.c auxbusparam.c mainbusparam.c mainbusnew.c close.c
    copy.c evtqflush.c evtqnew.c cspplay.c csppostnext.c cspstop.c heapalloc.c heapinit.c init.c
    filternew.c fxparam.c resampleparam.c link.c loadnew.c savenew.c saveparam.c seqfilenew.c
    seqgetloc.c cseqgetloc.c cseqsetloc.c seqsetloc.c sndpsetpriority.c sndpallocate.c
    sndpdeallocate.c sndpgetstate.c sndpplay.c sndpsetpitch.c sndpsetsound.c sndpstop.c
    synaddplayer.c synsetpriority.c synsetpitch.c synsetpan.c synsetfxmix.c synsetvol.c
    synstopvoice.c synstartvoice.c unlink.c synstartvoiceparams.c
    PROPERTIES XG1_IDO_OPTIMIZATION "-O2")
  set_source_files_properties(
    sndplayer.c lowpassinit.c evtqpost.c cspsetbank.c cspsetchlpriority.c resample.c resamplenew.c
    envmixernew.c savepull.c cspsetseq.c cspsetvol.c sndpsetfxmix.c sndpsetpan.c sndpsetvol.c
    synfreevoice.c fxlowpass.c fxloadbuffer.c fxsavebuffer.c sndpnew.c fxoutput.c fxpull.c fxnew.c
    synallocfx.c adpcm.c auxbuspull.c bnkfnew.c loadparam.c cseqnewmarker.c cseqnext.c
    cseqnextdelta.c cseqtickstosec.c seqnew.c mainbuspull.c raw16.c synthesizer.c
    PROPERTIES XG1_IDO_OPTIMIZATION "-O3")
  set_source_files_properties(
    cseqgetticks.c cspgetstate.c seqgetticks.c synclearplayers.c
    PROPERTIES COMPILE_OPTIONS "-Wa,-O2")
  set_source_files_properties(
    fxmodulation.c cseqsectoticks.c
    PROPERTIES XG1_IDO_OPTIMIZATION "-O2" XG1_IDO_OPTIONS "-Wab,-r4300_mul")
endif()

xg1_add_ido_sources(xg1_n64_libultra_audio
  evtqpost.c
  cents2ratio.c
  fxoutput.c
  fxpull.c
  fxparamhdl.c
  fxnew.c
  synallocfx.c
  auxbusnew.c
  adpcm.c
  auxbuspull.c
  bnkfnew.c
  auxbusparam.c
  mainbusparam.c
  close.c
  copy.c
  cspmidimsg.c
  cspnew.c
  cspplay.c
  csppostnext.c
  cspsetbank.c
  cspsetchlpriority.c
  cspsetseq.c
  cspsetvol.c
  cspstop.c
  cseqgetloc.c
  cseqnewmarker.c
  cseqnext.c
  cseqnextdelta.c
  cseqtickstosec.c
  cseqsetloc.c
  envmixer.c
  envmixernew.c
  evtqflush.c
  evtqnew.c
  evtqnext.c
  filternew.c
  fxparam.c
  fxmodulation.c
  fxlowpass.c
  fxloadbuffer.c
  fxsavebuffer.c
  lowpassinit.c
  loadnew.c
  loadparam.c
  heapalloc.c
  heapinit.c
  init.c
  link.c
  mainbusnew.c
  mainbuspull.c
  raw16.c
  resample.c
  resamplenew.c
  resampleparam.c
  savenew.c
  saveparam.c
  savepull.c
  seqfilenew.c
  seqgetloc.c
  seqnext.c
  seqplayer.c
  synthesizer.c
  seqsetloc.c
  sndpallocate.c
  cseqsectoticks.c
  sndpdeallocate.c
  sndpgetstate.c
  sndpnew.c
  sndplayer.c
  sndpplay.c
  sndpsetfxmix.c
  sndpsetpan.c
  sndpsetpitch.c
  sndpsetpriority.c
  sndpsetsound.c
  sndpsetvol.c
  sndpstop.c
  synaddplayer.c
  synsetpriority.c
  synsetpitch.c
  synsetpan.c
  synsetfxmix.c
  synstopvoice.c
  synstartvoice.c
  synstartvoiceparams.c
  synfreevoice.c
  synsetvol.c
  unlink.c
  seqnew.c)
