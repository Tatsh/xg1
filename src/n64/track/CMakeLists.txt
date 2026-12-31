add_library(xg1_n64_track STATIC pathnode.c portal.c trackmovementprobe.c)
target_link_libraries(xg1_n64_track PRIVATE xg1_options)
set_property(GLOBAL APPEND PROPERTY XG1_LIBRARIES xg1_n64_track)
if(CMAKE_CROSSCOMPILING AND NOT XG1_LIBDRAGON_BUILD)
  set_source_files_properties(
    trackplane.c PROPERTIES COMPILE_OPTIONS "-fno-schedule-insns;-Wa,-O00")
  set_source_files_properties(portalnormals.c PROPERTIES COMPILE_OPTIONS "-fno-strength-reduce")
  set_source_files_properties(segmentcollision.c PROPERTIES COMPILE_OPTIONS "-fno-cse-skip-blocks")
  set_source_files_properties(
    pathprobeahead.c pathselect.c PROPERTIES COMPILE_OPTIONS "-ffast-math")
endif()
if(CMAKE_CROSSCOMPILING AND NOT XG1_LIBDRAGON_BUILD)
  set_source_files_properties(closestpathnode.c PROPERTIES COMPILE_OPTIONS "-ffast-math")
  set_source_files_properties(fixedorientation.c PROPERTIES COMPILE_OPTIONS "-ffast-math")
  set_source_files_properties(positiontargetframe.c PROPERTIES COMPILE_OPTIONS "-ffast-math")
  set_source_files_properties(portaltransit.c PROPERTIES COMPILE_OPTIONS "-ffast-math")
endif()
xg1_add_sn64_sources(xg1_n64_track ASSEMBLER_RELEASE 2.56 portalwaves.c)
xg1_add_sn64_sources(
  xg1_n64_track segmentgrid.c twosidedgrid.c trackplane.c collisioncontact.c pathprobeahead.c
  pathselect.c trackpathprobeinit.c recoveryportal.c racerportalupdate.c portalrenderracer.c
  portalrendertrack.c portalgrid.c portalmembrane.c portalnormals.c portal_membrane_create.c
  pathframe.c pathresolve.c pathclassify.c pathweightcompare.c spatialfield.c vectorfieldnext.c
  vectorfieldprevious.c contactorientation.c teleportpair.c trackfog.c trackinfluencelink.c
  closestpathnode.c trackmotion.c fixedscaledeuler.c fixedslider.c fixedorientation.c
  positiontargetframe.c trackportalload.c segmentcollision.c savedpathframe.c portaltransit.c
  sweptcollision.c trackcollisiongeometry.c twosidedcollision.c)
