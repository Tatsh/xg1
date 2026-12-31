add_library(xg1_n64_text STATIC font.c fontheight.c fontend.c fontfamily.c)
target_link_libraries(xg1_n64_text PRIVATE xg1_options)
set_property(GLOBAL APPEND PROPERTY XG1_LIBRARIES xg1_n64_text)
if(CMAKE_CROSSCOMPILING AND NOT XG1_LIBDRAGON_BUILD)
  set_source_files_properties(fontwidth.c PROPERTIES COMPILE_OPTIONS "-fno-schedule-insns")
endif()
if(CMAKE_CROSSCOMPILING AND NOT XG1_LIBDRAGON_BUILD)
  set_source_files_properties(
    fontheight.c PROPERTIES COMPILE_OPTIONS "-fforce-addr;-fno-schedule-insns")
endif()
xg1_add_sn64_sources(
  xg1_n64_text presentationtextline.c fontbatchflush.c fontbegin.c fontload.c fontlookup.c
  fontwidth.c appendwidetext.c fontbatchqueue.c scaledglyph.c styledtext.c)
xg1_add_sn64_sources(xg1_n64_text textwrap.c FUNCTIONS RenderPreparedTextLine WrapPreparedTextLine)
