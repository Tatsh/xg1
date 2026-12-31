add_library(xg1_n64_weapon STATIC racerweapon.c)
target_link_libraries(xg1_n64_weapon PRIVATE xg1_options)
set_property(GLOBAL APPEND PROPERTY XG1_LIBRARIES xg1_n64_weapon)
if(CMAKE_CROSSCOMPILING AND NOT XG1_LIBDRAGON_BUILD)
  set_source_files_properties(ballisticcreate.c PROPERTIES COMPILE_OPTIONS "-ffast-math")
  set_source_files_properties(projectilecreate.c PROPERTIES COMPILE_OPTIONS "-ffloat-store")
  set_source_files_properties(
    guidedprojectileupdate.c PROPERTIES COMPILE_OPTIONS "-ffast-math;-fno-force-addr")
  set_source_files_properties(
    speedsiphon.c PROPERTIES COMPILE_OPTIONS "-ffast-math;-fno-force-addr")
endif()
if(CMAKE_CROSSCOMPILING AND NOT XG1_LIBDRAGON_BUILD)
  set_source_files_properties(tripwire.c PROPERTIES COMPILE_OPTIONS "-ffast-math")
  set_source_files_properties(shotdispatch.c PROPERTIES COMPILE_OPTIONS "-ffast-math")
  set_source_files_properties(
    chaseformation.c pooledshotupdate.c weaponprojectile.c weaponupdate.c PROPERTIES
    COMPILE_OPTIONS "-ffast-math")
endif()
xg1_add_sn64_sources(
  xg1_n64_weapon pooledshotsreset.c racerboostreserve.c speedsiphon.c speedsiphoncreate.c
  speedsiphonrender.c spreadvolley.c shotdispatch.c articulatedmounts.c guidedprojectilerender.c
  chaseformationinit.c chaseformationdetach.c pooledshots.c weapondisplacement.c
  guidedformationcreate.c guidedprojectilecreate.c guidedprojectileupdate.c racertriangleupdate.c
  racertrianglecreate.c tripwire.c tripwirecreate.c tripwirerender.c racertriangleemit.c
  ballisticcreate.c ballisticrender.c ballisticupdate.c projectileformation.c weaponcontrols.c
  projectilecreate.c projectilerender.c chaseformation.c pooledshotupdate.c weaponprojectile.c)
xg1_add_sn64_sources(
  xg1_n64_weapon compoundmount.c FUNCTIONS UpdateHalfScaleWeaponMount
  UpdateCompoundScaleWeaponMount UpdateVerticallySeparatedWeaponMounts)
xg1_add_sn64_sources(
  xg1_n64_weapon weaponupdate.c FUNCTIONS CreateRacerWeaponController UpdateRacerWeaponController
  RenderRacerWeaponController)
