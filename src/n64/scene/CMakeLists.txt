add_library(
  xg1_n64_scene STATIC lensflare.c lensflarerelease.c scene.c sceneanimation.c sceneplaylist.c
  sceneplaylistrelease.c standaloneanimation.c texturescroll.c animationslothook.c billboardhook.c
  decorationscroll.c formationrenderhook.c lensflarepoolhook.c sceneobjectsuccessors.c
  trackcollisionhook.c lensflarereset.c)
target_link_libraries(xg1_n64_scene PRIVATE xg1_options)
set_property(GLOBAL APPEND PROPERTY XG1_LIBRARIES xg1_n64_scene)
if(CMAKE_CROSSCOMPILING AND NOT XG1_LIBDRAGON_BUILD)
  set_source_files_properties(
    animationstateadvance.c PROPERTIES COMPILE_OPTIONS "-fno-strength-reduce;-fno-force-addr")
  set_source_files_properties(lensflareproject.c PROPERTIES COMPILE_OPTIONS "-ffast-math")
  set_source_files_properties(proceduralquadload.c PROPERTIES COMPILE_OPTIONS "-ffast-math")
  set_source_files_properties(
    scenebillboardload.c PROPERTIES COMPILE_OPTIONS "-ffast-math;-mmips-as")
endif()
if(CMAKE_CROSSCOMPILING AND NOT XG1_LIBDRAGON_BUILD)
  set_source_files_properties(
    lensflare.c standaloneanimation.c sceneplaylist.c sceneplaylistrelease.c lensflarereset.c
    PROPERTIES COMPILE_OPTIONS "-fforce-addr")
  set_source_files_properties(sceneemitterload.c PROPERTIES COMPILE_OPTIONS "-ffast-math")
  set_source_files_properties(swaypropupdate.c PROPERTIES COMPILE_OPTIONS "-ffast-math")
  set_source_files_properties(trackparticleload.c PROPERTIES COMPILE_OPTIONS "-fno-force-addr")
  set_source_files_properties(playlistrender.c PROPERTIES COMPILE_OPTIONS "-ffast-math")
  set_source_files_properties(
    lensflareload.c PROPERTIES COMPILE_OPTIONS "-fno-schedule-insns;-fno-cse-follow-jumps")
endif()
xg1_add_sn64_sources(xg1_n64_scene FRONTEND_RELEASE 0006 proceduralquadload.c scenebillboardload.c)
xg1_add_sn64_sources(
  xg1_n64_scene animationslotassign.c animationstateadvance.c sceneobjectallocate.c
  lensflarepoolinit.c lensflareacquire.c lensflareposition.c scheduledanimationrender.c
  scheduledanimationupdate.c scrollingmesh.c racercheatbillboard.c playlistoverlay.c
  animationtransform.c animationlight.c animationlighting.c animationmodel.c animatedbillboard.c
  animatedemitter.c animatedlensflare.c scenebillboard.c swaypropcreate.c scrollingquadpair.c
  playlistinit.c multipartmodel.c sceneemitterupdate.c sceneemitterload.c sceneobjectload.c
  scheduledanimationload.c swaypropupdate.c animationframe.c animationframeseek.c
  animationstateinit.c animationreset.c sceneemitter.c visiblescene.c animationslotrelease.c
  orderedanimation.c scrollingdecoration.c scrollingdecorationcreate.c scrollingtrackcreate.c
  scrollingtrackeffect.c trackparticleload.c lensflareupdate.c playlistrender.c
  lensflareocclusion.c animationbound.c lensflareghost.c lensflareload.c lensflareproject.c
  playlistupdate.c swayproprender.c animationcamera.c lensflarerender.c playlistentry.c)
