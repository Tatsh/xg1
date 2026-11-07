add_library(xg1_n64_libultra_drafts_audio STATIC)
target_link_libraries(xg1_n64_libultra_drafts_audio PRIVATE xg1_options)
set_property(GLOBAL APPEND PROPERTY XG1_LIBRARIES xg1_n64_libultra_drafts_audio)

if(CMAKE_CROSSCOMPILING)
  set_source_files_properties(
    cspmidimsg.c
    seqmidimsg.c
    sndplayer.c
    PROPERTIES
      XG1_IDO_OPTIMIZATION "-O3")
endif()

xg1_add_ido_sources(xg1_n64_libultra_drafts_audio
  cspmidimsg.c
  seqmidimsg.c
  sndplayer.c)
