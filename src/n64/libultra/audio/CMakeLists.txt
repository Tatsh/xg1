add_library(xg1_n64_libultra_audio STATIC
  sequence.c
  physicalvoice.c
  synallocvoice.c
  noophooks.c)
target_link_libraries(xg1_n64_libultra_audio PRIVATE xg1_options)
set_property(GLOBAL APPEND PROPERTY XG1_LIBRARIES xg1_n64_libultra_audio)

if(CMAKE_CROSSCOMPILING)
  target_sources(xg1_n64_libultra_audio PRIVATE rspcommands.s)
endif()

if(CMAKE_CROSSCOMPILING AND NOT XG1_LIBDRAGON_BUILD)
  set_source_files_properties(cents2ratio.c PROPERTIES
    XG1_IDO_OPTIMIZATION "-O3"
    XG1_IDO_OPTIONS "-Wab,-r4300_mul")
  set_source_files_properties(mantissa_exponent.c PROPERTIES
    XG1_IDO_OPTIMIZATION "-O3"
    XG1_IDO_OPTIONS "-Wab,-r4300_mul")
  set_source_files_properties(fxparamhdl.c PROPERTIES XG1_IDO_OPTIMIZATION "-O2")
  set_source_files_properties(sndplayer.c PROPERTIES XG1_IDO_OPTIMIZATION "-O3")
  set_source_files_properties(lowpassinit.c PROPERTIES XG1_IDO_OPTIMIZATION "-O2")
  set_source_files_properties(cspmidimsg.c PROPERTIES
    XG1_IDO_OPTIMIZATION "-O3"
    XG1_IDO_OPTIONS "-Wab,-r4300_mul")
  set_source_files_properties(cspnew.c PROPERTIES XG1_IDO_OPTIMIZATION "-O2")
  set_source_files_properties(seqpnew.c PROPERTIES XG1_IDO_OPTIMIZATION "-O2")
  set_source_files_properties(synnew.c PROPERTIES XG1_IDO_OPTIMIZATION "-O2")
  set_source_files_properties(evtqpost.c PROPERTIES XG1_IDO_OPTIMIZATION "-O3")
  set_source_files_properties(seqpreleasevoice.c PROPERTIES XG1_IDO_OPTIMIZATION "-O3")
  set_source_files_properties(seqnext.c PROPERTIES
    XG1_IDO_OPTIMIZATION "-O3"
    XG1_IDO_OPTIONS "-Wab,-r4300_mul")
  set_source_files_properties(
    sequence.c
    PROPERTIES
      COMPILE_OPTIONS "-Wa,-O2")
  set_source_files_properties(
    allocparam.c
    auxbusnew.c
    evtqnext.c
    busparam.c
    mainbusnew.c
    close.c
    copy.c
    evtqflush.c
    evtqnew.c
    cspplay.c
    csppostnext.c
    cspstop.c
    heapalloc.c
    heapinit.c
    init.c
    initchanstate.c
    filternew.c
    freeparam.c
    fxparam.c
    envmixerparam.c
    resampleparam.c
    link.c
    loadnew.c
    mapvoice.c
    lookupvoice.c
    resetperfchanstate.c
    initfrombank.c
    savenew.c
    saveparam.c
    seqfilenew.c
    seqgetloc.c
    cseqgetloc.c
    cseqsetloc.c
    setchannelinstrument.c
    seqsetloc.c
    seqpostnext.c
    seqpstoposc.c
    sndpsetpriority.c
    sndpallocate.c
    sndpdeallocate.c
    sndpgetstate.c
    sndpplay.c
    sndpsetpitch.c
    sndpsetsound.c
    sndpstop.c
    synaddplayer.c
    synsetpriority.c
    synsetpitch.c
    synsetpan.c
    synsetfxmix.c
    synsetvol.c
    synstopvoice.c
    synstartvoice.c
    unlink.c
    unmapvoice.c
    voiceeventdelay.c
    voicepan.c
    voicequeue.c
    voicevolume.c
    synstartvoiceparams.c
    PROPERTIES
      XG1_IDO_OPTIMIZATION "-O2")
  set_source_files_properties(
    fxmodulation.c
    cseqsectoticks.c
    PROPERTIES
      XG1_IDO_OPTIMIZATION "-O2"
      XG1_IDO_OPTIONS "-Wab,-r4300_mul")
  set_source_files_properties(
    cspsetbank.c
    cspsetchlpriority.c
    lookupsoundquick.c
    voiceneedsnotekill.c
    resample.c
    resamplenew.c
    envmixernew.c
    savepull.c
    cspsetseq.c
    cspsetvol.c
    sndpsetfxmix.c
    sndpsetpan.c
    sndpsetvol.c
    synfreevoice.c
    fxlowpass.c
    fxloadbuffer.c
    fxsavebuffer.c
    sndpnew.c
    lowpassinit.c
    fxoutput.c
    fxpull.c
    fxnew.c
    synallocfx.c
    adpcm.c
    auxbuspull.c
    bnkfnew.c
    loadparam.c
    cseqnewmarker.c
    cseqnext.c
    cseqnextdelta.c
    cseqtickstosec.c
    seqnew.c
    mainbuspull.c
    raw16.c
    timetosamples.c
    PROPERTIES
      XG1_IDO_OPTIMIZATION "-O3")
endif()

xg1_add_ido_sources(xg1_n64_libultra_audio
  evtqpost.c
  cents2ratio.c
  fxoutput.c
  fxpull.c
  fxparamhdl.c
  fxnew.c
  synallocfx.c
  allocparam.c
  auxbusnew.c
  adpcm.c
  auxbuspull.c
  bnkfnew.c
  busparam.c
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
  envmixernew.c
  envmixerparam.c
  mantissa_exponent.c
  evtqflush.c
  evtqnew.c
  evtqnext.c
  filternew.c
  freeparam.c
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
  initchanstate.c
  initfrombank.c
  link.c
  lookupvoice.c
  lookupsoundquick.c
  mainbusnew.c
  mainbuspull.c
  mapvoice.c
  raw16.c
  resetperfchanstate.c
  resample.c
  resamplenew.c
  resampleparam.c
  savenew.c
  saveparam.c
  savepull.c
  seqfilenew.c
  setchannelinstrument.c
  seqgetloc.c
  seqnext.c
  seqpostnext.c
  seqpreleasevoice.c
  timetosamples.c
  seqsetloc.c
  seqpnew.c
  seqpstoposc.c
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
  synnew.c
  synsetvol.c
  unlink.c
  unmapvoice.c
  voiceeventdelay.c
  voicepan.c
  voicequeue.c
  voicevolume.c
  voiceneedsnotekill.c
  seqnew.c)
