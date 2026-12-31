add_library(xg1_common STATIC
  bezierbuild.c
  checksum.c
  interpolate.c
  memfill.c
  memorymove.c
  numberedwidestring.c
  random.c
  randomnext.c
  stringcompare.c
  stringutil.c
  trianglecross.c
  vector.c
  vectordouble.c
  vectornormalizeunchecked.c
  vectortrackdot.c
  wideformat.c
  widestring.c
  widestringsubstitute.c)
target_link_libraries(xg1_common PRIVATE xg1_options)
set_property(GLOBAL APPEND PROPERTY XG1_LIBRARIES xg1_common)

if(CMAKE_CROSSCOMPILING AND NOT XG1_LIBDRAGON_BUILD)
  set_source_files_properties(beziertangent.c PROPERTIES COMPILE_OPTIONS "-ffast-math")
  set_source_files_properties(orientationmatrix.c PROPERTIES COMPILE_OPTIONS "-ffast-math")
  set_source_files_properties(viewrotation.c PROPERTIES COMPILE_OPTIONS "-ffast-math")
  set_source_files_properties(matrixrotate.c PROPERTIES COMPILE_OPTIONS "-O3")
  set_source_files_properties(
    bezierbuild.c
    PROPERTIES
      COMPILE_OPTIONS "-mcpu=r4000")
  set_source_files_properties(interpolate.c PROPERTIES COMPILE_OPTIONS "-mcpu=r4000;-Wa,-O2")
  set_source_files_properties(
    wideformat.c
    randomnext.c
    PROPERTIES
      COMPILE_OPTIONS "-fforce-addr;-Wa,-O2")
  set_source_files_properties(
    trianglecross.c
    vector.c
    vectornormalizeunchecked.c
    vectortrackdot.c
    PROPERTIES
      COMPILE_OPTIONS "-ffast-math")
  set_source_files_properties(vectornormalize.c PROPERTIES COMPILE_OPTIONS "-ffast-math")
  set_source_files_properties(trianglenormal.c PROPERTIES COMPILE_OPTIONS "-ffast-math")
  set_source_files_properties(vectorlengthdouble.c PROPERTIES COMPILE_OPTIONS "-ffast-math")
  set_source_files_properties(
    vectordouble.c
    PROPERTIES
      COMPILE_OPTIONS "-ffast-math;-fno-delayed-branch")
endif()

xg1_add_sn64_sources(xg1_common trianglenormal.c affinepoint.c bytewideformat.c animationinit.c animationposition.c lzhufrebuild.c
  animationorientation.c
  bezierevaluate.c
  beziersample.c
  beziertangent.c
  lzhuftreeinit.c
  floatapproach.c
  vectorcrossfallback.c
  vectorcross3.c
  orientationmatrix.c
  viewrotation.c
  widedecimal.c
  pointoscillator.c
  boundedrandom.c
  triangleraster.c
  vectornormalize.c vectorlengthdouble.c interpolateinteger.c gravityinit.c pointoscillatorinit.c scaledeuler.c)
xg1_add_sn64_sources(xg1_common matrixrotate.c FUNCTIONS
  BuildXRotationMatrixDegrees
  BuildYRotationMatrixDegrees
  BuildZRotationMatrixDegrees
  BuildClockwiseEulerZYXRotationMatrix)

if(CMAKE_CROSSCOMPILING AND NOT XG1_LIBDRAGON_BUILD)
  set_source_files_properties(bytewideformat.c widesignedinteger.c PROPERTIES
    COMPILE_OPTIONS "-finline-functions")
endif()
xg1_add_sn64_sources(xg1_common widesignedinteger.c FUNCTIONS
  FormatWideSignedInteger
  FormatWideTwoDigitInteger)

add_subdirectory(libultra)
