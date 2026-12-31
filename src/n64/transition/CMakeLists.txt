add_library(xg1_n64_transition STATIC framebuffertransition.c framebufferfoldfade.c)
target_link_libraries(xg1_n64_transition PRIVATE xg1_options)
set_property(GLOBAL APPEND PROPERTY XG1_LIBRARIES xg1_n64_transition)
if(CMAKE_CROSSCOMPILING AND NOT XG1_LIBDRAGON_BUILD)
  set_source_files_properties(framebufferprepare.c PROPERTIES COMPILE_OPTIONS "-fno-force-addr")
endif()
if(CMAKE_CROSSCOMPILING AND NOT XG1_LIBDRAGON_BUILD)
  set_source_files_properties(
    framebuffertransition.c framebufferfoldfade.c PROPERTIES COMPILE_OPTIONS "-fforce-addr")
  set_source_files_properties(scatterwipe.c PROPERTIES COMPILE_OPTIONS "-fno-rerun-cse-after-loop")
  set_source_files_properties(fadeoverlay.c PROPERTIES COMPILE_OPTIONS "-ffast-math")
endif()
xg1_add_sn64_sources(
  xg1_n64_transition framebufferfold.c framebufferprepare.c menutransition.c hingedstripwipe.c
  topbottomwipe.c topleftwipe.c transitionpattern.c scatterprepare.c bottomrightwipe.c
  scatteredtile.c scatterwipe.c framebuffertiles.c)
xg1_add_sn64_sources(
  xg1_n64_transition fadeoverlay.c FUNCTIONS RenderMenuScreenFadeOverlay
  BeginFrontendScreenTransition RequestMenuScreenTransition TransitionUsingFrontendScreenFactory
  SetMenuTransitionParameters DrawFullScreenColorOverlay DrawDiagonalRotatingBarWipe)
