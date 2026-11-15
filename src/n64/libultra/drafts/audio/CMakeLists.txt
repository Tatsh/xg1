add_library(xg1_n64_libultra_drafts_audio STATIC)
target_link_libraries(xg1_n64_libultra_drafts_audio PRIVATE xg1_options)
set_property(GLOBAL APPEND PROPERTY XG1_LIBRARIES xg1_n64_libultra_drafts_audio)

if(CMAKE_CROSSCOMPILING)
  set_source_files_properties(lowpassinit.c PROPERTIES XG1_IDO_OPTIMIZATION "-O2")
  set_source_files_properties(bnkfnew.c PROPERTIES XG1_IDO_OPTIMIZATION "-O2")
  set_source_files_properties(bnkfpatchinst.c PROPERTIES XG1_IDO_OPTIMIZATION "-O3")
  set_source_files_properties(synnew.c PROPERTIES XG1_IDO_OPTIMIZATION "-O2")
  set_source_files_properties(seqpnew.c PROPERTIES XG1_IDO_OPTIMIZATION "-O2")
  set_source_files_properties(seqnew.c PROPERTIES XG1_IDO_OPTIMIZATION "-O3")
  set_source_files_properties(seqnextdelta.c PROPERTIES XG1_IDO_OPTIMIZATION "-O3")
  set_source_files_properties(evtqpost.c PROPERTIES XG1_IDO_OPTIMIZATION "-O3")
  set_source_files_properties(cspnew.c PROPERTIES XG1_IDO_OPTIMIZATION "-O2")
  set_source_files_properties(sndpnew.c PROPERTIES XG1_IDO_OPTIMIZATION "-O3")
  set_source_files_properties(
    audioframe.c
    adpcm.c
    cseqnext.c
    cspmidimsg.c
    envmixer.c
    handlemetamsg.c
    fxpull.c
    mainbuspull.c
    raw16.c
    resample.c
    seqmidimsg.c
    seqnext.c
    seqnewmarker.c
    sndplayer.c
    PROPERTIES
      XG1_IDO_OPTIMIZATION "-O3")
  set_source_files_properties(fxloadbuffer.c PROPERTIES XG1_IDO_OPTIMIZATION "-O3")
  set_source_files_properties(fxsavebuffer.c PROPERTIES XG1_IDO_OPTIMIZATION "-O3")
  set_source_files_properties(seqpreleasevoice.c PROPERTIES XG1_IDO_OPTIMIZATION "-O3")
  set_source_files_properties(envmixer.c PROPERTIES XG1_IDO_OPTIONS "-Wab,-r4300_mul")
  set_source_files_properties(mantissa_exponent.c PROPERTIES XG1_IDO_OPTIMIZATION "-O3")
endif()

xg1_add_ido_sources(xg1_n64_libultra_drafts_audio
  audioframe.c
  lowpassinit.c
  bnkfnew.c
  bnkfpatchinst.c
  cseqnext.c
  synnew.c
  fxpull.c
  mainbuspull.c
  fxloadbuffer.c
  fxsavebuffer.c
  adpcm.c
  cspmidimsg.c
  envmixer.c
  handlemetamsg.c
  mantissa_exponent.c
  evtqpost.c
  raw16.c
  resample.c
  seqmidimsg.c
  seqpnew.c
  seqpreleasevoice.c
  cspnew.c
  seqnext.c
  seqnextdelta.c
  seqnewmarker.c
  seqnew.c
  sndplayer.c
  sndpnew.c)
