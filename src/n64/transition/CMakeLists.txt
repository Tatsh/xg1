add_library(xg1_n64_transition STATIC framebuffertransition.c framebufferfoldfade.c)
target_link_libraries(xg1_n64_transition PRIVATE xg1_options)
set_property(GLOBAL APPEND PROPERTY XG1_LIBRARIES xg1_n64_transition)
if(CMAKE_CROSSCOMPILING AND NOT XG1_LIBDRAGON_BUILD)
  xg1_files_compile_options_no_force_addr(framebufferprepare.c)
  xg1_files_compile_options_force_addr(framebuffertransition.c framebufferfoldfade.c)
  set_source_files_properties(scatterwipe.c PROPERTIES COMPILE_OPTIONS "-fno-rerun-cse-after-loop")
  xg1_files_compile_options_fast_math(fadeoverlay.c)
endif()
xg1_add_sn64_sources(
  xg1_n64_transition framebufferfold.c framebufferprepare.c menutransition.c hingedstripwipe.c
  topbottomwipe.c topleftwipe.c transitionpattern.c scatterprepare.c bottomrightwipe.c
  scatteredtile.c scatterwipe.c framebuffertiles.c)
xg1_add_sn64_sources(
  xg1_n64_transition fadeoverlay.c FUNCTIONS RenderMenuScreenFadeOverlay
  BeginFrontendScreenTransition RequestMenuScreenTransition TransitionUsingFrontendScreenFactory
  SetMenuTransitionParameters DrawFullScreenColorOverlay DrawDiagonalRotatingBarWipe)
