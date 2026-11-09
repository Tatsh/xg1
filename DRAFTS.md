# Partial C drafts

Drafts use [asm-differ](https://github.com/simonlindholm/asm-differ) at commit
`0dd09af8f8008f1f880327cf0aca3b26d2562ea2`,
with its default Levenshtein alignment and penalty weights. Similarity is
`100 * (1 - difference / maximum_difference)`. Stack, register, reordering,
insertion, and deletion differences retain their standard penalties.

Assembly similarity is separate from exact ROM-byte equality. Drafts do not
contribute to [exact-match progress](PROGRESS.md). Read-only compilation-unit
layout, unresolved fields, and numeric state identifiers remain unfinished.

Compilation-unit drafts preserve their compiled layout and internal calls. Function
boundaries follow compiler ELF or ECOFF records, including unreachable instructions.
Only proven trailing section-alignment bytes are excluded. Compiled addresses can
differ from ROM addresses while a draft layout remains unfinished.

| Function                                                                           | Address      | Assembly similarity | Original bytes | Compiled bytes | Exact bytes |
| ---------------------------------------------------------------------------------- | ------------ | ------------------- | -------------- | -------------- | ----------- |
| [UpdateSceneAnimationSlotOrientation](src/common/drafts/animationorientation.c)    | `0x800f6818` | 90.17%              | 2620           | 2640           | No          |
| [BuildDirectionUpOrientationMatrixF](src/common/drafts/orientationmatrix.c)        | `0x800560bc` | 93.55%              | 992            | 1048           | No          |
| [InterpolateTrackAmbientColorAtPosition](src/n64/drafts/ambientcolor.c)            | `0x800a1d9c` | 99.86%              | 1116           | 1116           | No          |
| [ApplySceneAnimationCamera](src/n64/drafts/animationcamera.c)                      | `0x800f9104` | 86.24%              | 1336           | 1316           | No          |
| [RenderSceneAnimationResourceModel](src/n64/drafts/animationmodel.c)               | `0x800fa634` | 94.92%              | 2296           | 2280           | No          |
| [RenderAreaExplosionWithDebris](src/n64/drafts/areaexplosion.c)                    | `0x800b7300` | 96.00%              | 2668           | 2620           | No          |
| [CreateAreaExplosionWithDebris](src/n64/drafts/areaexplosioncreate.c)              | `0x800b6a90` | 95.02%              | 856            | 848            | No          |
| [UpdateAreaExplosionWithDebris](src/n64/drafts/areaexplosionupdate.c)              | `0x800b6de8` | 85.41%              | 1304           | 1272           | No          |
| [RenderAnimatedMenuArtworkPanel](src/n64/drafts/artworkpanel.c)                    | `0x800e0b3c` | 92.54%              | 2840           | 2824           | No          |
| [HandleWavingArtworkMenuWidget](src/n64/drafts/artworkwidget.c)                    | `0x80069b98` | 98.31%              | 968            | 968            | No          |
| [InitializeGameAudioRuntime](src/n64/drafts/audioinit.c)                           | `0x80058890` | 99.81%              | 1260           | 1260           | No          |
| [CreateBallisticRacerProjectile](src/n64/drafts/ballisticcreate.c)                 | `0x800d1c48` | 88.50%              | 1080           | 1068           | No          |
| [RenderBallisticRacerProjectile](src/n64/drafts/ballisticrender.c)                 | `0x800d25ec` | 95.78%              | 1436           | 1436           | No          |
| [UpdateBallisticRacerProjectile](src/n64/drafts/ballisticupdate.c)                 | `0x800d2080` | 97.46%              | 1388           | 1372           | No          |
| [UpdateDeployableBeamEmitter](src/n64/drafts/beamemitter.c)                        | `0x800b4ca4` | 92.96%              | 2476           | 2476           | No          |
| [RenderDeployableBeamEmitter](src/n64/drafts/beamemitterrender.c)                  | `0x800b5650` | 98.84%              | 2044           | 2036           | No          |
| [RenderTournamentBracketBackgroundModel](src/n64/drafts/bracketbackground.c)       | `0x800f42e4` | 99.93%              | 1148           | 1148           | No          |
| [DrawTournamentBracketMatchBox](src/n64/drafts/bracketmatch.c)                     | `0x800f37a0` | 96.36%              | 1248           | 1244           | No          |
| [DrawTournamentBracketSubtree](src/n64/drafts/bracketsubtree.c)                    | `0x800f3c80` | 85.16%              | 1092           | 1064           | No          |
| [UpdateSixRacerChaseFormation](src/n64/drafts/chaseformation.c)                    | `0x800ab8fc` | 92.55%              | 2704           | 2700           | No          |
| [HandleMenuCyclingChoiceEvent](src/n64/drafts/choicewidget.c)                      | `0x8006fe70` | 90.34%              | 1228           | 1220           | No          |
| [RenderRacerCollisionTrail](src/n64/drafts/collisiontrail.c)                       | `0x800f568c` | 96.54%              | 1992           | 1996           | No          |
| [UpdateRacerCollisionTrail](src/n64/drafts/collisiontrailupdate.c)                 | `0x800f5090` | 95.26%              | 1532           | 1544           | No          |
| [RenderRacerContactEffect](src/n64/drafts/contacteffect.c)                         | `0x80106098` | 100.00%             | 884            | 884            | Yes         |
| [UpdateRacerContinuousSounds](src/n64/drafts/continuoussound.c)                    | `0x8005b3ac` | 95.56%              | 1068           | 1068           | No          |
| [DrawVehicleSelectionControllerSettings](src/n64/drafts/controllersettings.c)      | `0x800e607c` | 96.96%              | 2444           | 2428           | No          |
| [InitializeDefaultGameSettings](src/n64/drafts/defaultsettings.c)                  | `0x800662e0` | 88.76%              | 980            | 992            | No          |
| [DrawDiagonalRotatingBarWipe](src/n64/drafts/diagonalbarwipe.c)                    | `0x8005fba8` | 90.39%              | 1648           | 1636           | No          |
| [RenderDirectionalTexturedSceneQuad](src/n64/drafts/directionalquad.c)             | `0x800b1990` | 97.29%              | 1308           | 1308           | No          |
| [DeserializeDriverSaveRecord](src/n64/drafts/driversaveread.c)                     | `0x80067318` | 98.94%              | 1016           | 1012           | No          |
| [SerializeDriverSaveRecord](src/n64/drafts/driversavewrite.c)                      | `0x800666b4` | 91.53%              | 1056           | 1056           | No          |
| [DrawFadingRaceStatusPanel](src/n64/drafts/fadingracestatus.c)                     | `0x800bd038` | 94.83%              | 3652           | 3664           | No          |
| [BuildFixedOrientationFromDirectionAndUp](src/n64/drafts/fixedorientation.c)       | `0x80055be8` | 86.94%              | 1236           | 1300           | No          |
| [UpdateRacerFollowCamera](src/n64/drafts/followcamera.c)                           | `0x800a2e38` | 90.48%              | 8956           | 8920           | No          |
| [LookupFontGlyph](src/n64/drafts/fontlookup.c)                                     | `0x80061d04` | 92.10%              | 808            | 804            | No          |
| [RenderFramebufferTileTransition](src/n64/drafts/framebuffertiles.c)               | `0x800ef808` | 90.34%              | 1648           | 1632           | No          |
| [RenderFullViewportRaceHud](src/n64/drafts/fullracehud.c)                          | `0x800bfea0` | 93.64%              | 2116           | 2096           | No          |
| [DeserializeGameSave](src/n64/drafts/gamesaveread.c)                               | `0x80067710` | 97.81%              | 3152           | 3160           | No          |
| [RunGameTaskScheduler](src/n64/drafts/gamescheduler.c)                             | `0x80053978` | 91.57%              | 3308           | 3332           | No          |
| [CreateTrackGuidedProjectileFormation](src/n64/drafts/guidedformationcreate.c)     | `0x800c46b0` | 95.66%              | 816            | 812            | No          |
| [UpdateTrackGuidedAreaProjectile](src/n64/drafts/guidedprojectileupdate.c)         | `0x800fe6f4` | 91.57%              | 944            | 928            | No          |
| [DrawAlternatingHingedStripWipe](src/n64/drafts/hingedstripwipe.c)                 | `0x80060218` | 98.42%              | 1292           | 1288           | No          |
| [UpdatePostRaceLapRecords](src/n64/drafts/laprecords.c)                            | `0x800e82a0` | 94.35%              | 868            | 860            | No          |
| [RenderLensFlareGhostSprite](src/n64/drafts/lensflareghost.c)                      | `0x800ff45c` | 98.46%              | 1328           | 1324           | No          |
| [RenderLensFlareSourceForView](src/n64/drafts/lensflarerender.c)                   | `0x800ff98c` | 91.09%              | 2812           | 2720           | No          |
| [RelocateLevelPointers](src/n64/drafts/levelrelocate.c)                            | `0x8004f498` | 91.04%              | 920            | 932            | No          |
| [LoadLevelResources](src/n64/drafts/levelresources.c)                              | `0x8004f954` | 91.74%              | 8272           | 8200           | No          |
| [DecodeNextLzhufByte](src/n64/drafts/lzhufbyte.c)                                  | `0x80057f48` | 88.09%              | 1580           | 1592           | No          |
| [DecodeLzhufStream](src/n64/drafts/lzhufdecode.c)                                  | `0x80057698` | 90.30%              | 1864           | 1864           | No          |
| [DecodeLzssStream](src/n64/drafts/lzssdecode.c)                                    | `0x80056fac` | 92.77%              | 888            | 892            | No          |
| [RunMainGameStateThread](src/n64/drafts/mainthread.c)                              | `0x8004de78` | 100.00%             | 884            | 884            | Yes         |
| [UpdateMenuScreenFadeTransition](src/n64/drafts/menufade.c)                        | `0x8005f154` | 87.06%              | 980            | 964            | No          |
| [AnimateMenuPanelTransformAndFade](src/n64/drafts/menupanel.c)                     | `0x800e0734` | 77.21%              | 1032           | 916            | No          |
| [QueueMenuTexturedQuadWithUv](src/n64/drafts/menuquaduv.c)                         | `0x8005cd68` | 91.68%              | 964            | 956            | No          |
| [RenderModeCategoryPanel](src/n64/drafts/modecategory.c)                           | `0x800de0c0` | 93.89%              | 2928           | 2912           | No          |
| [HandleModeCategoryMenuItem](src/n64/drafts/modecategoryitem.c)                    | `0x800dec30` | 99.96%              | 980            | 980            | No          |
| [UpdateRaceModeSelectionMenu](src/n64/drafts/modeselection.c)                      | `0x800dd368` | 96.65%              | 1784           | 1756           | No          |
| [DrawOffscreenOpponentMarkers](src/n64/drafts/opponentmarkers.c)                   | `0x800be51c` | 82.50%              | 1536           | 1548           | No          |
| [RenderOrderedSceneAnimationSlots](src/n64/drafts/orderedanimation.c)              | `0x800fb15c` | 97.00%              | 1292           | 1276           | No          |
| [ProcessControllerPakOperations](src/n64/drafts/pakdispatcher.c)                   | `0x80070b48` | 94.87%              | 908            | 924            | No          |
| [UpdateControllerPakFileManagerScreen](src/n64/drafts/pakfilemanager.c)            | `0x80074298` | 96.50%              | 880            | 868            | No          |
| [HandleControllerPakFileRowEvent](src/n64/drafts/pakfilerow.c)                     | `0x800748e4` | 94.72%              | 864            | 860            | No          |
| [ListControllerPakFiles](src/n64/drafts/paklist.c)                                 | `0x800722f0` | 100.00%             | 812            | 812            | Yes         |
| [InitializeControllerPakPortWithRecovery](src/n64/drafts/pakport.c)                | `0x80071c18` | 95.07%              | 848            | 844            | No          |
| [LoadChecksummedControllerPakSave](src/n64/drafts/pakread.c)                       | `0x80072cac` | 91.40%              | 856            | 852            | No          |
| [WriteChecksummedControllerPakSave](src/n64/drafts/pakwrite.c)                     | `0x80073004` | 91.66%              | 880            | 876            | No          |
| [ResolveTrackPathProbeBranches](src/n64/drafts/pathresolve.c)                      | `0x800a63cc` | 91.14%              | 1424           | 1368           | No          |
| [DrawRacerPickupQueue](src/n64/drafts/pickupqueue.c)                               | `0x800ba4f8` | 87.20%              | 1256           | 1280           | No          |
| [RenderScenePlaylistEntry](src/n64/drafts/playlistentry.c)                         | `0x800d982c` | 90.30%              | 1796           | 1788           | No          |
| [RenderScenePlaylistPresentation](src/n64/drafts/playlistrender.c)                 | `0x800d9f30` | 95.62%              | 1932           | 1936           | No          |
| [UpdateScenePlaylistSpatialSoundParameters](src/n64/drafts/playlistsound.c)        | `0x800da73c` | 91.23%              | 1980           | 1968           | No          |
| [UpdateScenePlaylistPresentation](src/n64/drafts/playlistupdate.c)                 | `0x800d7b4c` | 96.55%              | 1268           | 1260           | No          |
| [SelectStrongestLocalPointLights](src/n64/drafts/pointlights.c)                    | `0x800a13e8` | 93.74%              | 2252           | 2240           | No          |
| [UpdatePooledRacerShots](src/n64/drafts/pooledshotupdate.c)                        | `0x800c2618` | 91.76%              | 2504           | 2512           | No          |
| [RenderPortalMembrane](src/n64/drafts/portalmembrane.c)                            | `0x800d6918` | 90.26%              | 1612           | 1640           | No          |
| [UpdatePortalMembraneVertexNormals](src/n64/drafts/portalnormals.c)                | `0x800d7494` | 91.54%              | 820            | 804            | No          |
| [UpdatePortalTransitState](src/n64/drafts/portaltransit.c)                         | `0x800d5b00` | 90.70%              | 3440           | 3476           | No          |
| [UpdatePortalMembraneWaves](src/n64/drafts/portalwaves.c)                          | `0x800d704c` | 93.30%              | 1096           | 1100           | No          |
| [BuildFixedFrameFromPositionTargetAndUp](src/n64/drafts/positiontargetframe.c)     | `0x80056704` | 98.09%              | 920            | 920            | No          |
| [RenderPostRaceResultsScreen](src/n64/drafts/postraceresults.c)                    | `0x800ec31c` | 90.28%              | 7888           | 7800           | No          |
| [QueuePostRaceSaveSnapshot](src/n64/drafts/postracesave.c)                         | `0x800e7ba8` | 97.78%              | 1408           | 1404           | No          |
| [RenderPreparedTextLine](src/n64/drafts/preparedtext.c)                            | `0x80063820` | 91.48%              | 1624           | 1644           | No          |
| [RenderProceduralMenuBackground](src/n64/drafts/proceduralbackground.c)            | `0x800f14f0` | 98.72%              | 1544           | 1544           | No          |
| [UpdateProceduralMenuTexture](src/n64/drafts/proceduraltexture.c)                  | `0x800f11a0` | 91.01%              | 848            | 824            | No          |
| [CreateRacerWeaponProjectile](src/n64/drafts/projectilecreate.c)                   | `0x800c4dcc` | 92.81%              | 948            | 932            | No          |
| [UpdateTrackGuidedProjectileFormation](src/n64/drafts/projectileformation.c)       | `0x800c49e0` | 96.59%              | 996            | 976            | No          |
| [RenderRacerWeaponProjectile](src/n64/drafts/projectilerender.c)                   | `0x800c5f9c` | 97.57%              | 2256           | 2268           | No          |
| [ConfigureRaceModeAndEntrants](src/n64/drafts/raceconfiguration.c)                 | `0x80068360` | 94.74%              | 2332           | 2312           | No          |
| [RenderRaceHudForViewportLayout](src/n64/drafts/racehud.c)                         | `0x8006dc64` | 94.47%              | 5388           | 5308           | No          |
| [InitializeRaceSession](src/n64/drafts/raceinit.c)                                 | `0x80051c28` | 91.20%              | 2240           | 2216           | No          |
| [HandleRaceModeMenuItem](src/n64/drafts/racemodeitem.c)                            | `0x800df004` | 93.74%              | 1044           | 1024           | No          |
| [DrawRaceProgressStrip](src/n64/drafts/raceprogressstrip.c)                        | `0x800beb40` | 94.91%              | 3788           | 3816           | No          |
| [GenerateRacerAiInput](src/n64/drafts/racerai.c)                                   | `0x800acca4` | 90.01%              | 6472           | 6508           | No          |
| [UpdateRacerImpactAndAreaField](src/n64/drafts/racerimpact.c)                      | `0x800b3b44` | 99.78%              | 2196           | 2196           | No          |
| [RenderRacerImpactAndAreaField](src/n64/drafts/racerimpactrender.c)                | `0x800b43d8` | 97.00%              | 1704           | 1688           | No          |
| [RenderProjectedRacerLabels](src/n64/drafts/racerlabels.c)                         | `0x8006ab30` | 90.68%              | 1620           | 1656           | No          |
| [InitializeRacerAheadAlongTrackPath](src/n64/drafts/racerpathplacement.c)          | `0x800a6dc0` | 90.54%              | 996            | 1012           | No          |
| [UpdateRacerPhysicsAndControl](src/n64/drafts/racerphysics.c)                      | `0x800a71a4` | 90.23%              | 15888          | 15956          | No          |
| [RepositionRacerAtNextFlaggedPathNode](src/n64/drafts/racerreposition.c)           | `0x800a695c` | 95.88%              | 1020           | 996            | No          |
| [InitializeRacerRaceState](src/n64/drafts/racerreset.c)                            | `0x8004ee58` | 90.21%              | 1600           | 1576           | No          |
| [RenderRacerProjectedShadow](src/n64/drafts/racershadow.c)                         | `0x800d4174` | 95.92%              | 2036           | 2016           | No          |
| [AdvanceRaceModeStage](src/n64/drafts/racestage.c)                                 | `0x80068c7c` | 97.10%              | 1028           | 1028           | No          |
| [RenderRaceSceneViewport](src/n64/drafts/raceviewport.c)                           | `0x8006b1ac` | 90.03%              | 9848           | 9844           | No          |
| [RunRaceSimulationWorkerThread](src/n64/drafts/raceworker.c)                       | `0x800524e8` | 92.64%              | 5108           | 5060           | No          |
| [DrawRearRacerRadar](src/n64/drafts/rearradar.c)                                   | `0x800bde7c` | 90.12%              | 1696           | 1692           | No          |
| [RenderResultNotificationPresentation](src/n64/drafts/resultnotification.c)        | `0x800ee7fc` | 94.01%              | 1096           | 1112           | No          |
| [DrawAnimatedResultsCell](src/n64/drafts/resultscell.c)                            | `0x800eb0e0` | 90.17%              | 2112           | 2072           | No          |
| [InitializePostRaceResultsScreen](src/n64/drafts/resultsinit.c)                    | `0x800e87bc` | 94.91%              | 6188           | 6220           | No          |
| [RenderRotatingResultsModelPreview](src/n64/drafts/resultsmodel.c)                 | `0x800eb970` | 99.67%              | 2476           | 2476           | No          |
| [UpdatePostRaceResultsScreen](src/n64/drafts/resultsupdate.c)                      | `0x800ea33c` | 99.96%              | 1860           | 1860           | No          |
| [UpdateRotatingCollisionBeam](src/n64/drafts/rotatingbeamupdate.c)                 | `0x800fc14c` | 97.61%              | 972            | 960            | No          |
| [UpdateControllerRumbleMotors](src/n64/drafts/rumbleupdate.c)                      | `0x80074c44` | 88.18%              | 968            | 928            | No          |
| [DrawScaledFontGlyph](src/n64/drafts/scaledglyph.c)                                | `0x8006202c` | 91.94%              | 2324           | 2360           | No          |
| [RenderScaledTiledSpriteFrame](src/n64/drafts/scaledsprite.c)                      | `0x80064c94` | 100.00%             | 5028           | 5028           | Yes         |
| [RenderScatteredFramebufferTile](src/n64/drafts/scatteredtile.c)                   | `0x800f0260` | 94.17%              | 1180           | 1176           | No          |
| [RenderEightParticleSceneEmitter](src/n64/drafts/sceneemitter.c)                   | `0x800b2b8c` | 98.60%              | 1544           | 1544           | No          |
| [LoadScheduledSceneAnimationSequences](src/n64/drafts/scheduledanimationload.c)    | `0x800fb668` | 100.00%             | 904            | 904            | Yes         |
| [UpdateScorePickupState](src/n64/drafts/scorepickupupdate.c)                       | `0x80104b48` | 96.86%              | 1892           | 1900           | No          |
| [ResolveSegmentAgainstTrackTriangleList](src/n64/drafts/segmentcollision.c)        | `0x800afb14` | 96.01%              | 2616           | 2640           | No          |
| [ResolveSegmentThroughTrackCollisionGrid](src/n64/drafts/segmentgrid.c)            | `0x800b054c` | 94.23%              | 960            | 940            | No          |
| [UpdateVehicleSelectionPanel](src/n64/drafts/selectionpanel.c)                     | `0x800e289c` | 93.72%              | 4780           | 4804           | No          |
| [RenderVehicleSelectionPanel](src/n64/drafts/selectionpanelrender.c)               | `0x800e6a08` | 99.96%              | 1852           | 1852           | No          |
| [RenderStaggeredShockwaveBurst](src/n64/drafts/shockwaveburst.c)                   | `0x800b8424` | 98.09%              | 2316           | 2304           | No          |
| [UpdateStaggeredShockwaveBurst](src/n64/drafts/shockwaveupdate.c)                  | `0x800b7f18` | 92.34%              | 1292           | 1260           | No          |
| [DispatchRacerShotOperation](src/n64/drafts/shotdispatch.c)                        | `0x800c3d08` | 99.71%              | 1964           | 1964           | No          |
| [UpdateSoundEffectSlots](src/n64/drafts/soundeffectupdate.c)                       | `0x80059898` | 91.68%              | 1952           | 1956           | No          |
| [SampleTrackSpatialVectorField](src/n64/drafts/spatialfield.c)                     | `0x800a28b4` | 96.30%              | 1396           | 1404           | No          |
| [UpdateRacerSpeedSiphonBeam](src/n64/drafts/speedsiphon.c)                         | `0x800fd950` | 92.26%              | 1640           | 1648           | No          |
| [RenderRacerSpeedSiphonBeam](src/n64/drafts/speedsiphonrender.c)                   | `0x800fdfb8` | 99.78%              | 1116           | 1116           | No          |
| [RenderSpinningAreaBlast](src/n64/drafts/spinningblast.c)                          | `0x800b9244` | 98.32%              | 1900           | 1892           | No          |
| [UpdateSpinningAreaBlast](src/n64/drafts/spinningblastupdate.c)                    | `0x800b8e64` | 93.77%              | 992            | 980            | No          |
| [RenderAnimatedSpriteParticles](src/n64/drafts/spriteparticles.c)                  | `0x80102500` | 98.73%              | 1400           | 1400           | No          |
| [RenderFormattedStyledText](src/n64/drafts/styledtext.c)                           | `0x80064404` | 92.24%              | 1764           | 1740           | No          |
| [RenderSwayingTrackProp](src/n64/drafts/swayproprender.c)                          | `0x80103a6c` | 91.54%              | 1036           | 1020           | No          |
| [UpdateSwayingTrackProp](src/n64/drafts/swaypropupdate.c)                          | `0x801036d8` | 99.39%              | 916            | 916            | No          |
| [QuerySweptTrackCollision](src/n64/drafts/sweptcollision.c)                        | `0x800af5a4` | 76.14%              | 1392           | 1388           | No          |
| [RenderTallSplitRaceHud](src/n64/drafts/tallracehud.c)                             | `0x800c0e14` | 93.89%              | 1832           | 1828           | No          |
| [HandleTextEntryCharacterKey](src/n64/drafts/textentrycharacter.c)                 | `0x800dc1d8` | 97.43%              | 1356           | 1352           | No          |
| [RenderTextEntryDialog](src/n64/drafts/textentryrender.c)                          | `0x800dbb88` | 98.76%              | 1616           | 1616           | No          |
| [UpdateTextEntryDialog](src/n64/drafts/textentryupdate.c)                          | `0x800db480` | 90.23%              | 1800           | 1824           | No          |
| [HandleTextEntryFieldWidget](src/n64/drafts/textentrywidget.c)                     | `0x800dc724` | 95.78%              | 2244           | 2244           | No          |
| [DrawTextRaceHudAndOverlays](src/n64/drafts/textracehud.c)                         | `0x800c1c14` | 90.45%              | 2416           | 2416           | No          |
| [RenderTournamentResultsScreen](src/n64/drafts/tournamentresults.c)                | `0x800eeebc` | 93.89%              | 1840           | 1820           | No          |
| [UpdateTournamentRosterScreen](src/n64/drafts/tournamentroster.c)                  | `0x800f273c` | 91.88%              | 1680           | 1676           | No          |
| [RenderTournamentRosterScreen](src/n64/drafts/tournamentrosterrender.c)            | `0x800f2dcc` | 92.66%              | 1472           | 1484           | No          |
| [HandleTrackCategoryMenuItem](src/n64/drafts/trackcategory.c)                      | `0x800e1654` | 92.47%              | 1448           | 1452           | No          |
| [TraverseTrackCollisionGeometry](src/n64/drafts/trackcollisiongeometry.c)          | `0x800ae828` | 90.23%              | 3452           | 3420           | No          |
| [RenderIntermittentTrackFlash](src/n64/drafts/trackflashrender.c)                  | `0x80100c4c` | 100.00%             | 856            | 856            | Yes         |
| [InterpolateTrackFogAtCamera](src/n64/drafts/trackfog.c)                           | `0x800a2244` | 99.78%              | 1092           | 1092           | No          |
| [HandleTrackSelectionItem](src/n64/drafts/trackitem.c)                             | `0x800e1bfc` | 99.97%              | 1264           | 1264           | No          |
| [IntegrateRacerTrackConstrainedMotion](src/n64/drafts/trackmotion.c)               | `0x800ac38c` | 99.83%              | 2060           | 2060           | No          |
| [UpdateTrackPickup](src/n64/drafts/trackpickup.c)                                  | `0x800a01d8` | 90.78%              | 2244           | 2260           | No          |
| [LoadTrackPickup](src/n64/drafts/trackpickupload.c)                                | `0x8009fc50` | 93.15%              | 1416           | 1424           | No          |
| [RenderTrackPickup](src/n64/drafts/trackpickuprender.c)                            | `0x800a0a9c` | 93.57%              | 1304           | 1308           | No          |
| [LoadLinkedTrackPortalPair](src/n64/drafts/trackportalload.c)                      | `0x800d4c34` | 91.57%              | 856            | 860            | No          |
| [DrawTrackHighScorePreview](src/n64/drafts/trackrecordpreview.c)                   | `0x800dfe94` | 85.68%              | 1332           | 1284           | No          |
| [UpdateTrackSelectionMenu](src/n64/drafts/trackselectionupdate.c)                  | `0x800df9bc` | 99.92%              | 1240           | 1240           | No          |
| [RenderScreenTransitionPattern](src/n64/drafts/transitionpattern.c)                | `0x800d8660` | 96.45%              | 3936           | 3884           | No          |
| [UpdateTrackTripwireTrap](src/n64/drafts/tripwire.c)                               | `0x800d2d5c` | 96.43%              | 2644           | 2628           | No          |
| [RenderTrackTripwireTrap](src/n64/drafts/tripwirerender.c)                         | `0x800d37b0` | 99.52%              | 2112           | 2112           | No          |
| [DrawTrackTurnDirectionIndicator](src/n64/drafts/turnindicator.c)                  | `0x800bad60` | 97.35%              | 1456           | 1456           | No          |
| [TestTwoSidedTrackTriangleCrossings](src/n64/drafts/twosidedcollision.c)           | `0x800b090c` | 93.27%              | 2528           | 2556           | No          |
| [QueryTwoSidedCrossingsInTrackGrid](src/n64/drafts/twosidedgrid.c)                 | `0x800b12ec` | 94.23%              | 960            | 940            | No          |
| [RenderVehicleSelectionModelPreview](src/n64/drafts/vehiclepreview.c)              | `0x800e3b48` | 64.12%              | 8736           | 8700           | No          |
| [UpdateVehicleSelectionScreen](src/n64/drafts/vehicleselectionupdate.c)            | `0x800e74b0` | 98.42%              | 1104           | 1104           | No          |
| [RenderVisibleSceneObjects](src/n64/drafts/visiblescene.c)                         | `0x8009f690` | 99.50%              | 1320           | 1320           | No          |
| [UpdateWavingPanelOscillators](src/n64/drafts/wavingoscillators.c)                 | `0x800fcb88` | 92.24%              | 1028           | 1032           | No          |
| [RenderWavingPanelMesh](src/n64/drafts/wavingpanelmesh.c)                          | `0x800fcf8c` | 92.13%              | 1792           | 1772           | No          |
| [ProcessRacerWeaponControls](src/n64/drafts/weaponcontrols.c)                      | `0x800b6320` | 95.88%              | 1904           | 1904           | No          |
| [UpdateRacerWeaponProjectile](src/n64/drafts/weaponprojectile.c)                   | `0x800c5180` | 90.75%              | 3612           | 3572           | No          |
| [RenderRacerWeaponController](src/n64/drafts/weaponrender.c)                       | `0x800c93a4` | 90.14%              | 32436          | 32616          | No          |
| [UpdateRacerWeaponController](src/n64/drafts/weaponupdate.c)                       | `0x800c6978` | 90.16%              | 10796          | 10816          | No          |
| [RenderWideSplitRaceHud](src/n64/drafts/wideracehud.c)                             | `0x800c06e4` | 94.38%              | 1840           | 1836           | No          |
| [AppendAdpcmDecodeCommands](src/n64/libultra/drafts/audio/adpcm.c)                 | `0x80086400` | 100.00%             | 300            | 300            | Yes         |
| [alAdpcmPull](src/n64/libultra/drafts/audio/adpcm.c)                               | `0x8008652c` | 90.12%              | 1184           | 1172           | No          |
| [HandleCompressedSequenceMidiMessage](src/n64/libultra/drafts/audio/cspmidimsg.c)  | `0x800815dc` | 94.39%              | 2088           | 2072           | No          |
| [HandleCompressedSequencePlayerEvents](src/n64/libultra/drafts/audio/cspmidimsg.c) | `0x80081e0c` | 94.38%              | 1556           | 1536           | No          |
| [HandleCompressedSequenceTempoEvent](src/n64/libultra/drafts/audio/cspmidimsg.c)   | `0x8008140c` | 94.40%              | 464            | 452            | No          |
| [SetSequencePlayerTempo](src/n64/libultra/drafts/audio/cspmidimsg.c)               | `0x800813d0` | 99.23%              | 52             | 52             | No          |
| [AppendEnvelopeMixCommands](src/n64/libultra/drafts/audio/envmixer.c)              | `0x80086ea4` | 96.45%              | 664            | 664            | No          |
| [CalculateEnvelopeRateFixed16](src/n64/libultra/drafts/audio/envmixer.c)           | `0x80086cd4` | 80.60%              | 464            | 428            | No          |
| [ScaleEnvelopeGainForSamples](src/n64/libultra/drafts/audio/envmixer.c)            | `0x8008713c` | 100.00%             | 176            | 176            | Yes         |
| [alEnvmixerPull](src/n64/libultra/drafts/audio/envmixer.c)                         | `0x800871ec` | 91.42%              | 1352           | 1356           | No          |
| [alFxPull](src/n64/libultra/drafts/audio/fxpull.c)                                 | `0x800884bc` | 90.36%              | 832            | 828            | No          |
| [alRaw16Pull](src/n64/libultra/drafts/audio/raw16.c)                               | `0x80086054` | 84.30%              | 940            | 952            | No          |
| [HandleStandardSequenceMidiMessage](src/n64/libultra/drafts/audio/seqmidimsg.c)    | `0x80082dec` | 92.49%              | 2072           | 2032           | No          |
| [HandleStandardSequencePlayerEvents](src/n64/libultra/drafts/audio/seqmidimsg.c)   | `0x8008360c` | 92.01%              | 1572           | 1556           | No          |
| [HandleSoundPlayerEvent](src/n64/libultra/drafts/audio/sndplayer.c)                | `0x800845d4` | 100.00%             | 8              | 8              | Yes         |
| [ProcessSoundPlayerEvents](src/n64/libultra/drafts/audio/sndplayer.c)              | `0x800845dc` | 94.44%              | 1352           | 1364           | No          |
| [RemoveAudioEventsForVoice](src/n64/libultra/drafts/audio/sndplayer.c)             | `0x80084550` | 100.00%             | 124            | 124            | Yes         |
| [ScaleSoundEnvelopeTime](src/n64/libultra/drafts/audio/sndplayer.c)                | `0x800845cc` | 100.00%             | 8              | 8              | Yes         |
| [AssemblePrintfFloatingField](src/n64/libultra/drafts/libc/xldtob.c)               | `0x80093290` | 97.93%              | 1384           | 1384           | No          |
| [ClassifyPrintfFloatingValue](src/n64/libultra/drafts/libc/xldtob.c)               | `0x800937f8` | 100.00%             | 8              | 8              | Yes         |
| [_Ldtob](src/n64/libultra/drafts/libc/xldtob.c)                                    | `0x80093800` | 96.34%              | 1356           | 1352           | No          |
| [_Printf](src/n64/libultra/drafts/libc/xprintf.c)                                  | `0x80092810` | 98.17%              | 1608           | 1600           | No          |
| [_Putfld](src/n64/libultra/drafts/libc/xprintf.c)                                  | `0x800921a0` | 99.99%              | 1648           | 1648           | No          |

Regenerate with `.sbclaude-venv/bin/python tools/draft-score.py`.
Detailed scores, linked objects, and assembly diffs are under `.wiswa-ci/drafts/`.
