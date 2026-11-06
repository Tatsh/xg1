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

| Function                                                                  | Address      | Assembly similarity | Original bytes | Compiled bytes | Exact bytes |
| ------------------------------------------------------------------------- | ------------ | ------------------- | -------------- | -------------- | ----------- |
| [RenderSceneAnimationResourceModel](src/drafts/animationmodel.c)          | `0x800fa634` | 94.92%              | 2296           | 2280           | No          |
| [UpdateSceneAnimationSlotOrientation](src/drafts/animationorientation.c)  | `0x800f6818` | 90.17%              | 2620           | 2640           | No          |
| [RenderAreaExplosionWithDebris](src/drafts/areaexplosion.c)               | `0x800b7300` | 96.00%              | 2668           | 2620           | No          |
| [RenderAnimatedMenuArtworkPanel](src/drafts/artworkpanel.c)               | `0x800e0b3c` | 92.54%              | 2840           | 2824           | No          |
| [UpdateDeployableBeamEmitter](src/drafts/beamemitter.c)                   | `0x800b4ca4` | 92.96%              | 2476           | 2476           | No          |
| [RenderDeployableBeamEmitter](src/drafts/beamemitterrender.c)             | `0x800b5650` | 98.84%              | 2044           | 2036           | No          |
| [UpdateSixRacerChaseFormation](src/drafts/chaseformation.c)               | `0x800ab8fc` | 92.55%              | 2704           | 2700           | No          |
| [RenderRacerCollisionTrail](src/drafts/collisiontrail.c)                  | `0x800f568c` | 96.54%              | 1992           | 1996           | No          |
| [DrawVehicleSelectionControllerSettings](src/drafts/controllersettings.c) | `0x800e607c` | 96.96%              | 2444           | 2428           | No          |
| [HandleCompressedSequenceMidiMessage](src/drafts/cspmidimsg.c)            | `0x800815dc` | 94.39%              | 2088           | 2072           | No          |
| [HandleCompressedSequencePlayerEvents](src/drafts/cspmidimsg.c)           | `0x80081e0c` | 94.38%              | 1556           | 1536           | No          |
| [HandleCompressedSequenceTempoEvent](src/drafts/cspmidimsg.c)             | `0x8008140c` | 94.40%              | 464            | 452            | No          |
| [SetSequencePlayerTempo](src/drafts/cspmidimsg.c)                         | `0x800813d0` | 99.23%              | 52             | 52             | No          |
| [DrawFadingRaceStatusPanel](src/drafts/fadingracestatus.c)                | `0x800bd038` | 94.83%              | 3652           | 3664           | No          |
| [UpdateRacerFollowCamera](src/drafts/followcamera.c)                      | `0x800a2e38` | 90.48%              | 8956           | 8920           | No          |
| [RenderFullViewportRaceHud](src/drafts/fullracehud.c)                     | `0x800bfea0` | 93.64%              | 2116           | 2096           | No          |
| [DeserializeGameSave](src/drafts/gamesaveread.c)                          | `0x80067710` | 97.81%              | 3152           | 3160           | No          |
| [RunGameTaskScheduler](src/drafts/gamescheduler.c)                        | `0x80053978` | 91.57%              | 3308           | 3332           | No          |
| [RenderLensFlareSourceForView](src/drafts/lensflarerender.c)              | `0x800ff98c` | 91.09%              | 2812           | 2720           | No          |
| [LoadLevelResources](src/drafts/levelresources.c)                         | `0x8004f954` | 91.74%              | 8272           | 8200           | No          |
| [DecodeLzhufStream](src/drafts/lzhufdecode.c)                             | `0x80057698` | 90.30%              | 1864           | 1864           | No          |
| [RenderModeCategoryPanel](src/drafts/modecategory.c)                      | `0x800de0c0` | 93.89%              | 2928           | 2912           | No          |
| [UpdateRaceModeSelectionMenu](src/drafts/modeselection.c)                 | `0x800dd368` | 96.65%              | 1784           | 1756           | No          |
| [RenderScenePlaylistEntry](src/drafts/playlistentry.c)                    | `0x800d982c` | 90.30%              | 1796           | 1788           | No          |
| [RenderScenePlaylistPresentation](src/drafts/playlistrender.c)            | `0x800d9f30` | 95.62%              | 1932           | 1936           | No          |
| [UpdateScenePlaylistSpatialSoundParameters](src/drafts/playlistsound.c)   | `0x800da73c` | 91.23%              | 1980           | 1968           | No          |
| [SelectStrongestLocalPointLights](src/drafts/pointlights.c)               | `0x800a13e8` | 93.74%              | 2252           | 2240           | No          |
| [UpdatePooledRacerShots](src/drafts/pooledshotupdate.c)                   | `0x800c2618` | 91.76%              | 2504           | 2512           | No          |
| [UpdatePortalTransitState](src/drafts/portaltransit.c)                    | `0x800d5b00` | 90.70%              | 3440           | 3476           | No          |
| [RenderPostRaceResultsScreen](src/drafts/postraceresults.c)               | `0x800ec31c` | 90.28%              | 7888           | 7800           | No          |
| [RenderRacerWeaponProjectile](src/drafts/projectilerender.c)              | `0x800c5f9c` | 97.57%              | 2256           | 2268           | No          |
| [ConfigureRaceModeAndEntrants](src/drafts/raceconfiguration.c)            | `0x80068360` | 94.74%              | 2332           | 2312           | No          |
| [RenderRaceHudForViewportLayout](src/drafts/racehud.c)                    | `0x8006dc64` | 94.47%              | 5388           | 5308           | No          |
| [InitializeRaceSession](src/drafts/raceinit.c)                            | `0x80051c28` | 91.20%              | 2240           | 2216           | No          |
| [DrawRaceProgressStrip](src/drafts/raceprogressstrip.c)                   | `0x800beb40` | 94.91%              | 3788           | 3816           | No          |
| [GenerateRacerAiInput](src/drafts/racerai.c)                              | `0x800acca4` | 90.01%              | 6472           | 6508           | No          |
| [UpdateRacerImpactAndAreaField](src/drafts/racerimpact.c)                 | `0x800b3b44` | 99.78%              | 2196           | 2196           | No          |
| [UpdateRacerPhysicsAndControl](src/drafts/racerphysics.c)                 | `0x800a71a4` | 90.23%              | 15888          | 15956          | No          |
| [RenderRacerProjectedShadow](src/drafts/racershadow.c)                    | `0x800d4174` | 95.92%              | 2036           | 2016           | No          |
| [RenderRaceSceneViewport](src/drafts/raceviewport.c)                      | `0x8006b1ac` | 90.03%              | 9848           | 9844           | No          |
| [RunRaceSimulationWorkerThread](src/drafts/raceworker.c)                  | `0x800524e8` | 92.64%              | 5108           | 5060           | No          |
| [DrawAnimatedResultsCell](src/drafts/resultscell.c)                       | `0x800eb0e0` | 90.17%              | 2112           | 2072           | No          |
| [InitializePostRaceResultsScreen](src/drafts/resultsinit.c)               | `0x800e87bc` | 94.91%              | 6188           | 6220           | No          |
| [RenderRotatingResultsModelPreview](src/drafts/resultsmodel.c)            | `0x800eb970` | 99.67%              | 2476           | 2476           | No          |
| [UpdatePostRaceResultsScreen](src/drafts/resultsupdate.c)                 | `0x800ea33c` | 99.96%              | 1860           | 1860           | No          |
| [DrawScaledFontGlyph](src/drafts/scaledglyph.c)                           | `0x8006202c` | 91.94%              | 2324           | 2360           | No          |
| [RenderScaledTiledSpriteFrame](src/drafts/scaledsprite.c)                 | `0x80064c94` | 100.00%             | 5028           | 5028           | Yes         |
| [UpdateScorePickupState](src/drafts/scorepickupupdate.c)                  | `0x80104b48` | 96.86%              | 1892           | 1900           | No          |
| [ResolveSegmentAgainstTrackTriangleList](src/drafts/segmentcollision.c)   | `0x800afb14` | 96.01%              | 2616           | 2640           | No          |
| [UpdateVehicleSelectionPanel](src/drafts/selectionpanel.c)                | `0x800e289c` | 93.72%              | 4780           | 4804           | No          |
| [RenderVehicleSelectionPanel](src/drafts/selectionpanelrender.c)          | `0x800e6a08` | 99.96%              | 1852           | 1852           | No          |
| [HandleStandardSequenceMidiMessage](src/drafts/seqmidimsg.c)              | `0x80082dec` | 92.49%              | 2072           | 2032           | No          |
| [HandleStandardSequencePlayerEvents](src/drafts/seqmidimsg.c)             | `0x8008360c` | 92.01%              | 1572           | 1556           | No          |
| [RenderStaggeredShockwaveBurst](src/drafts/shockwaveburst.c)              | `0x800b8424` | 98.09%              | 2316           | 2304           | No          |
| [DispatchRacerShotOperation](src/drafts/shotdispatch.c)                   | `0x800c3d08` | 99.71%              | 1964           | 1964           | No          |
| [UpdateSoundEffectSlots](src/drafts/soundeffectupdate.c)                  | `0x80059898` | 91.68%              | 1952           | 1956           | No          |
| [RenderSpinningAreaBlast](src/drafts/spinningblast.c)                     | `0x800b9244` | 98.32%              | 1900           | 1892           | No          |
| [RenderTallSplitRaceHud](src/drafts/tallracehud.c)                        | `0x800c0e14` | 93.89%              | 1832           | 1828           | No          |
| [UpdateTextEntryDialog](src/drafts/textentryupdate.c)                     | `0x800db480` | 90.23%              | 1800           | 1824           | No          |
| [HandleTextEntryFieldWidget](src/drafts/textentrywidget.c)                | `0x800dc724` | 95.78%              | 2244           | 2244           | No          |
| [DrawTextRaceHudAndOverlays](src/drafts/textracehud.c)                    | `0x800c1c14` | 90.45%              | 2416           | 2416           | No          |
| [RenderTournamentResultsScreen](src/drafts/tournamentresults.c)           | `0x800eeebc` | 93.89%              | 1840           | 1820           | No          |
| [TraverseTrackCollisionGeometry](src/drafts/trackcollisiongeometry.c)     | `0x800ae828` | 90.23%              | 3452           | 3420           | No          |
| [IntegrateRacerTrackConstrainedMotion](src/drafts/trackmotion.c)          | `0x800ac38c` | 99.83%              | 2060           | 2060           | No          |
| [UpdateTrackPickup](src/drafts/trackpickup.c)                             | `0x800a01d8` | 90.78%              | 2244           | 2260           | No          |
| [RenderScreenTransitionPattern](src/drafts/transitionpattern.c)           | `0x800d8660` | 96.45%              | 3936           | 3884           | No          |
| [UpdateTrackTripwireTrap](src/drafts/tripwire.c)                          | `0x800d2d5c` | 96.43%              | 2644           | 2628           | No          |
| [RenderTrackTripwireTrap](src/drafts/tripwirerender.c)                    | `0x800d37b0` | 99.52%              | 2112           | 2112           | No          |
| [TestTwoSidedTrackTriangleCrossings](src/drafts/twosidedcollision.c)      | `0x800b090c` | 93.27%              | 2528           | 2556           | No          |
| [RenderVehicleSelectionModelPreview](src/drafts/vehiclepreview.c)         | `0x800e3b48` | 64.12%              | 8736           | 8700           | No          |
| [RenderWavingPanelMesh](src/drafts/wavingpanelmesh.c)                     | `0x800fcf8c` | 92.13%              | 1792           | 1772           | No          |
| [ProcessRacerWeaponControls](src/drafts/weaponcontrols.c)                 | `0x800b6320` | 95.88%              | 1904           | 1904           | No          |
| [UpdateRacerWeaponProjectile](src/drafts/weaponprojectile.c)              | `0x800c5180` | 90.75%              | 3612           | 3572           | No          |
| [RenderRacerWeaponController](src/drafts/weaponrender.c)                  | `0x800c93a4` | 90.14%              | 32436          | 32616          | No          |
| [UpdateRacerWeaponController](src/drafts/weaponupdate.c)                  | `0x800c6978` | 90.16%              | 10796          | 10816          | No          |
| [RenderWideSplitRaceHud](src/drafts/wideracehud.c)                        | `0x800c06e4` | 94.38%              | 1840           | 1836           | No          |

Regenerate with `.sbclaude-venv/bin/python tools/draft-score.py`.
Detailed scores, linked objects, and assembly diffs are under `.wiswa-ci/drafts/`.
