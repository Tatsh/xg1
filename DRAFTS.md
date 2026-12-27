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
| [BuildAndSampleCubicBezierSegment](src/common/drafts/beziersample.c)               | `0x800f7b64` | 90.80%              | 324            | 316            | No          |
| [FormatWideTextFromByteFormatString](src/common/drafts/bytewideformat.c)           | `0x80063518` | 96.91%              | 776            | 776            | No          |
| [guAlignF](src/common/libultra/drafts/gu/alignf.c)                                 | `0x8007c3f0` | 93.48%              | 448            | 448            | No          |
| [ApplySceneAnimationCamera](src/n64/drafts/animationcamera.c)                      | `0x800f9104` | 86.24%              | 1336           | 1316           | No          |
| [UpdateAndDrawSceneAnimationSlots](src/n64/drafts/animationframe.c)                | `0x800f7254` | 85.14%              | 436            | 436            | No          |
| [RenderSceneAnimationResourceModel](src/n64/drafts/animationmodel.c)               | `0x800fa634` | 96.72%              | 2296           | 2296           | No          |
| [RenderAreaExplosionWithDebris](src/n64/drafts/areaexplosion.c)                    | `0x800b7300` | 96.33%              | 2668           | 2628           | No          |
| [CreateAreaExplosionWithDebris](src/n64/drafts/areaexplosioncreate.c)              | `0x800b6a90` | 95.12%              | 856            | 848            | No          |
| [UpdateAreaExplosionWithDebris](src/n64/drafts/areaexplosionupdate.c)              | `0x800b6de8` | 87.65%              | 1304           | 1292           | No          |
| [RenderAnimatedMenuArtworkPanel](src/n64/drafts/artworkpanel.c)                    | `0x800e0b3c` | 92.54%              | 2840           | 2824           | No          |
| [GetCachedAudioSampleDmaAddress](src/n64/drafts/audiodmacache.c)                   | `0x800585b8` | 91.82%              | 384            | 380            | No          |
| [BuildNextAudioFrameTask](src/n64/drafts/audioframetask.c)                         | `0x80058f58` | 92.24%              | 536            | 528            | No          |
| [SnapshotRacerAudioMotion](src/n64/drafts/audiosnapshot.c)                         | `0x8005b7d8` | 95.64%              | 596            | 612            | No          |
| [SubmitAudioFrameAndRecycleDma](src/n64/drafts/audiosubmit.c)                      | `0x80058d7c` | 92.35%              | 476            | 476            | No          |
| [CreateBallisticRacerProjectile](src/n64/drafts/ballisticcreate.c)                 | `0x800d1c48` | 88.50%              | 1080           | 1068           | No          |
| [RenderBallisticRacerProjectile](src/n64/drafts/ballisticrender.c)                 | `0x800d25ec` | 95.78%              | 1436           | 1436           | No          |
| [UpdateBallisticRacerProjectile](src/n64/drafts/ballisticupdate.c)                 | `0x800d2080` | 97.46%              | 1388           | 1372           | No          |
| [UpdateDeployableBeamEmitter](src/n64/drafts/beamemitter.c)                        | `0x800b4ca4` | 93.19%              | 2476           | 2476           | No          |
| [CreateDeployableBeamEmitter](src/n64/drafts/beamemittercreate.c)                  | `0x800b5e4c` | 94.65%              | 456            | 452            | No          |
| [DrawBottomRightDiagonalScreenWipe](src/n64/drafts/bottomrightwipe.c)              | `0x800d8348` | 88.79%              | 792            | 792            | No          |
| [DrawTournamentBracketMatchBox](src/n64/drafts/bracketmatch.c)                     | `0x800f37a0` | 97.61%              | 1248           | 1244           | No          |
| [DrawTournamentBracketSubtree](src/n64/drafts/bracketsubtree.c)                    | `0x800f3c80` | 85.16%              | 1092           | 1064           | No          |
| [RenderCenteredViewportMessage](src/n64/drafts/centeredviewportmessage.c)          | `0x800bfd7c` | 93.15%              | 292            | 292            | No          |
| [UpdateSixRacerChaseFormation](src/n64/drafts/chaseformation.c)                    | `0x800ab8fc` | 94.09%              | 2704           | 2700           | No          |
| [HandleMenuCyclingChoiceEvent](src/n64/drafts/choicewidget.c)                      | `0x8006fe70` | 91.63%              | 1228           | 1220           | No          |
| [RenderRacerCollisionTrail](src/n64/drafts/collisiontrail.c)                       | `0x800f568c` | 96.54%              | 1992           | 1996           | No          |
| [UpdateRacerCollisionTrail](src/n64/drafts/collisiontrailupdate.c)                 | `0x800f5090` | 96.31%              | 1532           | 1544           | No          |
| [UpdateRacerContinuousSounds](src/n64/drafts/continuoussound.c)                    | `0x8005b3ac` | 95.56%              | 1068           | 1068           | No          |
| [DrawVehicleSelectionControllerSettings](src/n64/drafts/controllersettings.c)      | `0x800e607c` | 96.96%              | 2444           | 2428           | No          |
| [InitializeDefaultGameSettings](src/n64/drafts/defaultsettings.c)                  | `0x800662e0` | 88.76%              | 980            | 992            | No          |
| [DrawDiagonalRotatingBarWipe](src/n64/drafts/diagonalbarwipe.c)                    | `0x8005fba8` | 90.69%              | 1648           | 1636           | No          |
| [DeserializeDriverSaveRecord](src/n64/drafts/driversaveread.c)                     | `0x80067318` | 100.00%             | 1016           | 1016           | Yes         |
| [SerializeDriverSaveRecord](src/n64/drafts/driversavewrite.c)                      | `0x800666b4` | 91.53%              | 1056           | 1056           | No          |
| [BuildFixedOrientationFromDirectionAndUp](src/n64/drafts/fixedorientation.c)       | `0x80055be8` | 86.94%              | 1236           | 1300           | No          |
| [UpdateRacerFollowCamera](src/n64/drafts/followcamera.c)                           | `0x800a2e38` | 96.82%              | 8956           | 8960           | No          |
| [LookupFontGlyph](src/n64/drafts/fontlookup.c)                                     | `0x80061d04` | 92.10%              | 808            | 804            | No          |
| [PrepareFramebufferTileTransition](src/n64/drafts/framebufferprepare.c)            | `0x800ef69c` | 83.63%              | 364            | 356            | No          |
| [RenderFramebufferTileTransition](src/n64/drafts/framebuffertiles.c)               | `0x800ef808` | 90.34%              | 1648           | 1632           | No          |
| [RenderFullViewportRaceHud](src/n64/drafts/fullracehud.c)                          | `0x800bfea0` | 93.64%              | 2116           | 2096           | No          |
| [DeserializeGameSave](src/n64/drafts/gamesaveread.c)                               | `0x80067710` | 98.15%              | 3152           | 3152           | No          |
| [RunGameTaskScheduler](src/n64/drafts/gamescheduler.c)                             | `0x80053978` | 91.87%              | 3308           | 3332           | No          |
| [CreateTrackGuidedProjectileFormation](src/n64/drafts/guidedformationcreate.c)     | `0x800c46b0` | 95.66%              | 816            | 812            | No          |
| [UpdateTrackGuidedAreaProjectile](src/n64/drafts/guidedprojectileupdate.c)         | `0x800fe6f4` | 91.57%              | 944            | 928            | No          |
| [AcquireProceduralTextureStyle](src/n64/drafts/heatstyle.c)                        | `0x800b2324` | 100.00%             | 484            | 484            | Yes         |
| [ConvertHeatIntensityToRenderTextures](src/n64/drafts/heattextureconvert.c)        | `0x800b1eac` | 63.82%              | 288            | 288            | No          |
| [DrawAlternatingHingedStripWipe](src/n64/drafts/hingedstripwipe.c)                 | `0x80060218` | 98.42%              | 1292           | 1288           | No          |
| [LoadSceneLensFlareSource](src/n64/drafts/lensflareload.c)                         | `0x800fefb8` | 92.72%              | 368            | 368            | No          |
| [ProjectLensFlareSourceForView](src/n64/drafts/lensflareproject.c)                 | `0x800ff1c4` | 91.84%              | 664            | 664            | No          |
| [RenderLensFlareSourceForView](src/n64/drafts/lensflarerender.c)                   | `0x800ff98c` | 91.14%              | 2812           | 2720           | No          |
| [RelocateLevelPointers](src/n64/drafts/levelrelocate.c)                            | `0x8004f498` | 91.54%              | 920            | 932            | No          |
| [LoadLevelResources](src/n64/drafts/levelresources.c)                              | `0x8004f954` | 92.51%              | 8272           | 8220           | No          |
| [DecodeNextLzhufByte](src/n64/drafts/lzhufbyte.c)                                  | `0x80057f48` | 88.09%              | 1580           | 1592           | No          |
| [DecodeLzhufStream](src/n64/drafts/lzhufdecode.c)                                  | `0x80057698` | 90.30%              | 1864           | 1864           | No          |
| [InitializeLzhufByteStream](src/n64/drafts/lzhufinit.c)                            | `0x80057de0` | 82.67%              | 360            | 352            | No          |
| [DecodeLzssStream](src/n64/drafts/lzssdecode.c)                                    | `0x80056fac` | 92.97%              | 888            | 892            | No          |
| [UpdateMenuScreenFadeTransition](src/n64/drafts/menufade.c)                        | `0x8005f154` | 88.35%              | 980            | 1012           | No          |
| [MoveMenuSelectionByDirection](src/n64/drafts/menunavigation.c)                    | `0x8006f5e4` | 95.19%              | 732            | 732            | No          |
| [AnimateMenuPanelTransformAndFade](src/n64/drafts/menupanel.c)                     | `0x800e0734` | 77.21%              | 1032           | 916            | No          |
| [QueueMenuTexturedQuadWithUv](src/n64/drafts/menuquaduv.c)                         | `0x8005cd68` | 91.68%              | 964            | 956            | No          |
| [QueueMenuTexturedQuadXY](src/n64/drafts/menuquadxy.c)                             | `0x8005c858` | 90.19%              | 648            | 628            | No          |
| [QueueMenuTexturedQuadXZ](src/n64/drafts/menuquadxz.c)                             | `0x8005cae0` | 90.19%              | 648            | 628            | No          |
| [BeginFrontendScreenTransition](src/n64/drafts/menutransitionbegin.c)              | `0x8005f6bc` | 63.82%              | 408            | 368            | No          |
| [RenderModeCategoryPanel](src/n64/drafts/modecategory.c)                           | `0x800de0c0` | 94.04%              | 2928           | 2916           | No          |
| [UpdateRaceModeSelectionMenu](src/n64/drafts/modeselection.c)                      | `0x800dd368` | 96.65%              | 1784           | 1756           | No          |
| [DrawOffscreenOpponentMarkers](src/n64/drafts/opponentmarkers.c)                   | `0x800be51c` | 84.48%              | 1536           | 1548           | No          |
| [InitializeControllerPakDialogScreen](src/n64/drafts/pakdialoginit.c)              | `0x80073a0c` | 93.59%              | 440            | 432            | No          |
| [ProcessControllerPakOperations](src/n64/drafts/pakdispatcher.c)                   | `0x80070b48` | 95.13%              | 908            | 924            | No          |
| [RenderControllerPakFileManagerScreen](src/n64/drafts/pakfilemanagerrender.c)      | `0x80074608` | 92.40%              | 732            | 740            | No          |
| [HandleControllerPakFileRowEvent](src/n64/drafts/pakfilerow.c)                     | `0x800748e4` | 96.83%              | 864            | 860            | No          |
| [LoadChecksummedControllerPakSave](src/n64/drafts/pakread.c)                       | `0x80072cac` | 92.45%              | 856            | 852            | No          |
| [WriteChecksummedControllerPakSave](src/n64/drafts/pakwrite.c)                     | `0x80073004` | 92.68%              | 880            | 876            | No          |
| [InitializePathProbeAheadOfRacer](src/n64/drafts/pathprobeahead.c)                 | `0x800aafb4` | 89.92%              | 788            | 792            | No          |
| [ResolveTrackPathProbeBranches](src/n64/drafts/pathresolve.c)                      | `0x800a63cc` | 91.14%              | 1424           | 1368           | No          |
| [DrawRacerPickupQueue](src/n64/drafts/pickupqueue.c)                               | `0x800ba4f8` | 87.20%              | 1256           | 1280           | No          |
| [RenderScenePlaylistEntry](src/n64/drafts/playlistentry.c)                         | `0x800d982c` | 92.03%              | 1796           | 1796           | No          |
| [RenderScenePlaylistPresentation](src/n64/drafts/playlistrender.c)                 | `0x800d9f30` | 96.23%              | 1932           | 1932           | No          |
| [UpdateScenePlaylistSpatialSoundParameters](src/n64/drafts/playlistsound.c)        | `0x800da73c` | 96.35%              | 1980           | 1976           | No          |
| [UpdateScenePlaylistPresentation](src/n64/drafts/playlistupdate.c)                 | `0x800d7b4c` | 97.54%              | 1268           | 1260           | No          |
| [SelectStrongestLocalPointLights](src/n64/drafts/pointlights.c)                    | `0x800a13e8` | 93.74%              | 2252           | 2240           | No          |
| [UpdatePooledRacerShots](src/n64/drafts/pooledshotupdate.c)                        | `0x800c2618` | 91.76%              | 2504           | 2512           | No          |
| [RenderPortalMembrane](src/n64/drafts/portalmembrane.c)                            | `0x800d6918` | 95.98%              | 1612           | 1636           | No          |
| [UpdatePortalMembraneVertexNormals](src/n64/drafts/portalnormals.c)                | `0x800d7494` | 91.54%              | 820            | 804            | No          |
| [UpdatePortalTransitState](src/n64/drafts/portaltransit.c)                         | `0x800d5b00` | 91.86%              | 3440           | 3484           | No          |
| [UpdatePortalMembraneWaves](src/n64/drafts/portalwaves.c)                          | `0x800d704c` | 94.87%              | 1096           | 1096           | No          |
| [RenderPostRaceResultsScreen](src/n64/drafts/postraceresults.c)                    | `0x800ec31c` | 95.21%              | 7888           | 7824           | No          |
| [RenderPreparedTextLine](src/n64/drafts/preparedtext.c)                            | `0x80063820` | 91.66%              | 1624           | 1648           | No          |
| [RenderProceduralMenuBackground](src/n64/drafts/proceduralbackground.c)            | `0x800f14f0` | 98.72%              | 1544           | 1544           | No          |
| [UpdateProceduralMenuTexture](src/n64/drafts/proceduraltexture.c)                  | `0x800f11a0` | 91.96%              | 848            | 824            | No          |
| [CreateRacerWeaponProjectile](src/n64/drafts/projectilecreate.c)                   | `0x800c4dcc` | 94.16%              | 948            | 940            | No          |
| [UpdateTrackGuidedProjectileFormation](src/n64/drafts/projectileformation.c)       | `0x800c49e0` | 97.11%              | 996            | 988            | No          |
| [RenderRacerWeaponProjectile](src/n64/drafts/projectilerender.c)                   | `0x800c5f9c` | 97.68%              | 2256           | 2268           | No          |
| [ConfigureRaceModeAndEntrants](src/n64/drafts/raceconfiguration.c)                 | `0x80068360` | 94.74%              | 2332           | 2312           | No          |
| [DrawRaceStartCountdown](src/n64/drafts/racecountdown.c)                           | `0x800bcd5c` | 93.88%              | 732            | 716            | No          |
| [InitializeRaceSession](src/n64/drafts/raceinit.c)                                 | `0x80051c28` | 92.71%              | 2240           | 2240           | No          |
| [HandleRaceModeMenuItem](src/n64/drafts/racemodeitem.c)                            | `0x800df004` | 93.74%              | 1044           | 1024           | No          |
| [DrawRaceProgressStrip](src/n64/drafts/raceprogressstrip.c)                        | `0x800beb40` | 94.91%              | 3788           | 3816           | No          |
| [LoadRacerStartPosition](src/n64/drafts/racer_start_load.c)                        | `0x800a5138` | 84.21%              | 228            | 220            | No          |
| [GenerateRacerAiInput](src/n64/drafts/racerai.c)                                   | `0x800acca4` | 93.02%              | 6472           | 6536           | No          |
| [RenderRacerImpactAndAreaField](src/n64/drafts/racerimpactrender.c)                | `0x800b43d8` | 97.00%              | 1704           | 1688           | No          |
| [RenderProjectedRacerLabels](src/n64/drafts/racerlabels.c)                         | `0x8006ab30` | 96.43%              | 1620           | 1636           | No          |
| [InitializeRacerAheadAlongTrackPath](src/n64/drafts/racerpathplacement.c)          | `0x800a6dc0` | 90.54%              | 996            | 1012           | No          |
| [UpdateRacerPhysicsAndControl](src/n64/drafts/racerphysics.c)                      | `0x800a71a4` | 96.41%              | 15888          | 15840          | No          |
| [UpdateRacerProgressRankings](src/n64/drafts/racerrankings.c)                      | `0x800a521c` | 96.46%              | 548            | 536            | No          |
| [InitializeRacerRaceState](src/n64/drafts/racerreset.c)                            | `0x8004ee58` | 91.35%              | 1600           | 1580           | No          |
| [RenderRacerProjectedShadow](src/n64/drafts/racershadow.c)                         | `0x800d4174` | 97.01%              | 2036           | 2016           | No          |
| [RenderRaceSceneViewport](src/n64/drafts/raceviewport.c)                           | `0x8006b1ac` | 97.08%              | 9848           | 9848           | No          |
| [RunRaceSimulationWorkerThread](src/n64/drafts/raceworker.c)                       | `0x800524e8` | 92.68%              | 5108           | 5060           | No          |
| [ApplyRadialRacerScreenFlash](src/n64/drafts/radialflash.c)                        | `0x800f485c` | 89.38%              | 352            | 352            | No          |
| [DrawRearRacerRadar](src/n64/drafts/rearradar.c)                                   | `0x800bde7c` | 90.35%              | 1696           | 1688           | No          |
| [RenderResultNotificationPresentation](src/n64/drafts/resultnotification.c)        | `0x800ee7fc` | 95.58%              | 1096           | 1104           | No          |
| [DrawAnimatedResultsCell](src/n64/drafts/resultscell.c)                            | `0x800eb0e0` | 93.18%              | 2112           | 2072           | No          |
| [ReadRomWithDoubleBufferedDma](src/n64/drafts/romdmabuffered.c)                    | `0x80056d74` | 90.00%              | 568            | 568            | No          |
| [UpdateControllerRumbleMotors](src/n64/drafts/rumbleupdate.c)                      | `0x80074c44` | 88.18%              | 968            | 928            | No          |
| [DrawScaledFontGlyph](src/n64/drafts/scaledglyph.c)                                | `0x8006202c` | 92.27%              | 2324           | 2360           | No          |
| [RenderScatteredFramebufferTile](src/n64/drafts/scatteredtile.c)                   | `0x800f0260` | 94.17%              | 1180           | 1176           | No          |
| [PrepareFramebufferScatterFade](src/n64/drafts/scatterprepare.c)                   | `0x800f00d8` | 93.06%              | 392            | 384            | No          |
| [DrawScatteredTileScreenWipe](src/n64/drafts/scatterwipe.c)                        | `0x80060724` | 88.01%              | 804            | 804            | No          |
| [LoadCameraFacingSceneBillboard](src/n64/drafts/scenebillboardload.c)              | `0x801018b8` | 92.66%              | 316            | 316            | No          |
| [InitializeScorePickupPlacement](src/n64/drafts/scorepickupinit.c)                 | `0x801045e8` | 94.30%              | 516            | 508            | No          |
| [UpdateScorePickupState](src/n64/drafts/scorepickupupdate.c)                       | `0x80104b48` | 97.48%              | 1892           | 1892           | No          |
| [ExportMaskedBlurScreenshotTga](src/n64/drafts/screenshot.c)                       | `0x8006a3d8` | 91.83%              | 712            | 712            | No          |
| [ResolveSegmentAgainstTrackTriangleList](src/n64/drafts/segmentcollision.c)        | `0x800afb14` | 96.06%              | 2616           | 2640           | No          |
| [ResolveSegmentThroughTrackCollisionGrid](src/n64/drafts/segmentgrid.c)            | `0x800b054c` | 95.27%              | 960            | 952            | No          |
| [HandleVehicleSelectionPreviewSound](src/n64/drafts/selectionpanel.c)              | `0x800e2608` | 92.06%              | 660            | 660            | No          |
| [RenderVehicleSelectionModelPreview](src/n64/drafts/selectionpanel.c)              | `0x800e3b48` | 65.42%              | 8736           | 8720           | No          |
| [UpdateVehicleSelectionPanel](src/n64/drafts/selectionpanel.c)                     | `0x800e289c` | 100.00%             | 4780           | 4780           | Yes         |
| [DrawVehicleSelectionStatistics](src/n64/drafts/selectionstats.c)                  | `0x800e5d68` | 94.24%              | 788            | 788            | No          |
| [CreateStaggeredShockwaveBurst](src/n64/drafts/shockwaveburst.c)                   | `0x800b7d6c` | 96.68%              | 428            | 428            | No          |
| [RenderStaggeredShockwaveBurst](src/n64/drafts/shockwaveburst.c)                   | `0x800b8424` | 98.09%              | 2316           | 2304           | No          |
| [UpdateStaggeredShockwaveBurst](src/n64/drafts/shockwaveburst.c)                   | `0x800b7f18` | 95.31%              | 1292           | 1280           | No          |
| [UpdateSoundEffectSlots](src/n64/drafts/soundeffectupdate.c)                       | `0x80059898` | 91.68%              | 1952           | 1956           | No          |
| [SampleTrackSpatialVectorField](src/n64/drafts/spatialfield.c)                     | `0x800a28b4` | 96.98%              | 1396           | 1404           | No          |
| [UpdateRacerSpeedSiphonBeam](src/n64/drafts/speedsiphon.c)                         | `0x800fd950` | 95.88%              | 1640           | 1656           | No          |
| [RenderSpinningAreaBlast](src/n64/drafts/spinningblast.c)                          | `0x800b9244` | 98.32%              | 1900           | 1892           | No          |
| [UpdateSpinningAreaBlast](src/n64/drafts/spinningblastupdate.c)                    | `0x800b8e64` | 93.77%              | 992            | 980            | No          |
| [RenderFormattedStyledText](src/n64/drafts/styledtext.c)                           | `0x80064404` | 93.98%              | 1764           | 1744           | No          |
| [RenderSwayingTrackProp](src/n64/drafts/swayproprender.c)                          | `0x80103a6c` | 91.54%              | 1036           | 1020           | No          |
| [QuerySweptTrackCollision](src/n64/drafts/sweptcollision.c)                        | `0x800af5a4` | 81.38%              | 1392           | 1376           | No          |
| [RenderTallSplitRaceHud](src/n64/drafts/tallracehud.c)                             | `0x800c0e14` | 95.98%              | 1832           | 1836           | No          |
| [HandleMenuTextButtonEvent](src/n64/drafts/textbutton.c)                           | `0x8006fcf8` | 92.07%              | 376            | 372            | No          |
| [HandleTextEntryCharacterKey](src/n64/drafts/textentrycharacter.c)                 | `0x800dc1d8` | 97.43%              | 1356           | 1352           | No          |
| [UpdateTextEntryDialog](src/n64/drafts/textentryupdate.c)                          | `0x800db480` | 93.59%              | 1800           | 1828           | No          |
| [HandleTextEntryFieldWidget](src/n64/drafts/textentrywidget.c)                     | `0x800dc724` | 96.32%              | 2244           | 2248           | No          |
| [DrawTextRaceHudAndOverlays](src/n64/drafts/textracehud.c)                         | `0x800c1c14` | 90.90%              | 2416           | 2408           | No          |
| [DrawTopLeftDiagonalScreenWipe](src/n64/drafts/topleftwipe.c)                      | `0x800d8040` | 86.65%              | 776            | 776            | No          |
| [RenderTournamentResultsScreen](src/n64/drafts/tournamentresults.c)                | `0x800eeebc` | 94.11%              | 1840           | 1820           | No          |
| [UpdateTournamentRosterScreen](src/n64/drafts/tournamentroster.c)                  | `0x800f273c` | 94.85%              | 1680           | 1664           | No          |
| [RenderTournamentRosterScreen](src/n64/drafts/tournamentrosterrender.c)            | `0x800f2dcc` | 93.29%              | 1472           | 1488           | No          |
| [HandleTrackCategoryMenuItem](src/n64/drafts/trackcategory.c)                      | `0x800e1654` | 92.71%              | 1448           | 1452           | No          |
| [TraverseTrackCollisionGeometry](src/n64/drafts/trackcollisiongeometry.c)          | `0x800ae828` | 90.23%              | 3452           | 3420           | No          |
| [UpdateTrackPickup](src/n64/drafts/trackpickup.c)                                  | `0x800a01d8` | 91.29%              | 2244           | 2260           | No          |
| [LoadTrackPickup](src/n64/drafts/trackpickupload.c)                                | `0x8009fc50` | 93.83%              | 1416           | 1412           | No          |
| [SpawnReusableTrackPickupOnSegment](src/n64/drafts/trackpickupspawn.c)             | `0x800a114c` | 91.84%              | 608            | 608            | No          |
| [LoadLinkedTrackPortalPair](src/n64/drafts/trackportalload.c)                      | `0x800d4c34` | 92.83%              | 856            | 856            | No          |
| [DrawTrackHighScorePreview](src/n64/drafts/trackrecordpreview.c)                   | `0x800dfe94` | 87.61%              | 1332           | 1288           | No          |
| [UpdateTrackTripwireTrap](src/n64/drafts/tripwire.c)                               | `0x800d2d5c` | 96.75%              | 2644           | 2636           | No          |
| [TestTwoSidedTrackTriangleCrossings](src/n64/drafts/twosidedcollision.c)           | `0x800b090c` | 93.35%              | 2528           | 2556           | No          |
| [QueryTwoSidedCrossingsInTrackGrid](src/n64/drafts/twosidedgrid.c)                 | `0x800b12ec` | 95.27%              | 960            | 952            | No          |
| [InitializeVehicleSelectionScreen](src/n64/drafts/vehicleselectioninit.c)          | `0x800e7144` | 91.61%              | 760            | 752            | No          |
| [UpdateVehicleSelectionScreen](src/n64/drafts/vehicleselectionupdate.c)            | `0x800e74b0` | 98.42%              | 1104           | 1104           | No          |
| [UpdateWavingPanelOscillators](src/n64/drafts/wavingoscillators.c)                 | `0x800fcb88` | 92.24%              | 1028           | 1032           | No          |
| [RenderWavingPanelMesh](src/n64/drafts/wavingpanelmesh.c)                          | `0x800fcf8c` | 94.41%              | 1792           | 1800           | No          |
| [DrawWavingPanelSilhouette](src/n64/drafts/wavingpanelsilhouette.c)                | `0x800fd68c` | 90.98%              | 508            | 504            | No          |
| [ProcessRacerWeaponControls](src/n64/drafts/weaponcontrols.c)                      | `0x800b6320` | 95.88%              | 1904           | 1904           | No          |
| [UpdateRacerWeaponProjectile](src/n64/drafts/weaponprojectile.c)                   | `0x800c5180` | 90.75%              | 3612           | 3572           | No          |
| [RenderRacerWeaponController](src/n64/drafts/weaponrender.c)                       | `0x800c93a4` | 97.69%              | 32436          | 32404          | No          |
| [UpdateRacerWeaponController](src/n64/drafts/weaponupdate.c)                       | `0x800c6978` | 92.91%              | 10796          | 10952          | No          |
| [RenderWideSplitRaceHud](src/n64/drafts/wideracehud.c)                             | `0x800c06e4` | 96.49%              | 1840           | 1844           | No          |
| [AppendAdpcmDecodeCommands](src/n64/libultra/drafts/audio/adpcm.c)                 | `0x80086400` | 100.00%             | 300            | 300            | Yes         |
| [alAdpcmPull](src/n64/libultra/drafts/audio/adpcm.c)                               | `0x8008652c` | 90.57%              | 1184           | 1172           | No          |
| [__nextSampleTime](src/n64/libultra/drafts/audio/audioframe.c)                     | `0x80085000` | 100.00%             | 8              | 8              | Yes         |
| [_timeToSamplesNoRound](src/n64/libultra/drafts/audio/audioframe.c)                | `0x80085140` | 100.00%             | 8              | 8              | Yes         |
| [alAudioFrame](src/n64/libultra/drafts/audio/audioframe.c)                         | `0x80085148` | 100.00%             | 664            | 664            | Yes         |
| [HandleCompressedSequenceMidiMessage](src/n64/libultra/drafts/audio/cspmidimsg.c)  | `0x800815dc` | 94.39%              | 2088           | 2072           | No          |
| [HandleCompressedSequencePlayerEvents](src/n64/libultra/drafts/audio/cspmidimsg.c) | `0x80081e0c` | 98.66%              | 1556           | 1556           | No          |
| [HandleCompressedSequenceTempoEvent](src/n64/libultra/drafts/audio/cspmidimsg.c)   | `0x8008140c` | 100.00%             | 464            | 464            | Yes         |
| [SetSequencePlayerTempo](src/n64/libultra/drafts/audio/cspmidimsg.c)               | `0x800813d0` | 100.00%             | 52             | 52             | Yes         |
| [AppendEnvelopeMixCommands](src/n64/libultra/drafts/audio/envmixer.c)              | `0x80086ea4` | 96.45%              | 664            | 664            | No          |
| [CalculateEnvelopeRateFixed16](src/n64/libultra/drafts/audio/envmixer.c)           | `0x80086cd4` | 80.86%              | 464            | 432            | No          |
| [ScaleEnvelopeGainForSamples](src/n64/libultra/drafts/audio/envmixer.c)            | `0x8008713c` | 100.00%             | 176            | 176            | Yes         |
| [alEnvmixerPull](src/n64/libultra/drafts/audio/envmixer.c)                         | `0x800871ec` | 91.45%              | 1352           | 1356           | No          |
| [alFxPull](src/n64/libultra/drafts/audio/fxpull.c)                                 | `0x800884bc` | 90.36%              | 832            | 828            | No          |
| [alRaw16Pull](src/n64/libultra/drafts/audio/raw16.c)                               | `0x80086054` | 84.30%              | 940            | 952            | No          |
| [HandleStandardSequenceMidiMessage](src/n64/libultra/drafts/audio/seqmidimsg.c)    | `0x80082dec` | 92.49%              | 2072           | 2032           | No          |
| [HandleStandardSequencePlayerEvents](src/n64/libultra/drafts/audio/seqmidimsg.c)   | `0x8008360c` | 91.98%              | 1572           | 1556           | No          |
| [__handleMetaMsg](src/n64/libultra/drafts/audio/seqmidimsg.c)                      | `0x80082b4c` | 100.00%             | 120            | 120            | Yes         |
| [HandleSoundPlayerEvent](src/n64/libultra/drafts/audio/sndplayer.c)                | `0x800845d4` | 100.00%             | 8              | 8              | Yes         |
| [ProcessSoundPlayerEvents](src/n64/libultra/drafts/audio/sndplayer.c)              | `0x800845dc` | 94.44%              | 1352           | 1364           | No          |
| [RemoveAudioEventsForVoice](src/n64/libultra/drafts/audio/sndplayer.c)             | `0x80084550` | 100.00%             | 124            | 124            | Yes         |
| [ScaleSoundEnvelopeTime](src/n64/libultra/drafts/audio/sndplayer.c)                | `0x800845cc` | 100.00%             | 8              | 8              | Yes         |
| [guRotateF](src/n64/libultra/drafts/gu/rotatef.c)                                  | `0x8007d9c0` | 97.23%              | 404            | 404            | No          |
| [AssemblePrintfFloatingField](src/n64/libultra/drafts/libc/xldtob.c)               | `0x80093290` | 100.00%             | 1384           | 1384           | Yes         |
| [ClassifyPrintfFloatingValue](src/n64/libultra/drafts/libc/xldtob.c)               | `0x800937f8` | 100.00%             | 8              | 8              | Yes         |
| [_Ldtob](src/n64/libultra/drafts/libc/xldtob.c)                                    | `0x80093800` | 96.34%              | 1356           | 1352           | No          |
| [viMgrMain](src/n64/libultra/drafts/vi/vimgrmain.c)                                | `0x800897a8` | 95.19%              | 416            | 436            | No          |

Regenerate with `.sbclaude-venv/bin/python .wiswa-ci/draft-score.py`.
Detailed scores, linked objects, and assembly diffs are under `.wiswa-ci/drafts/`.
