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

| Function                                                                         | Address      | Assembly similarity | Original bytes | Compiled bytes | Exact bytes |
| -------------------------------------------------------------------------------- | ------------ | ------------------- | -------------- | -------------- | ----------- |
| [UpdateSceneAnimationSlotOrientation](src/common/drafts/animationorientation.c)  | `0x800f6818` | 100.00%             | 2620           | 2620           | Yes         |
| [ApplySceneAnimationCamera](src/n64/drafts/animationcamera.c)                    | `0x800f9104` | 100.00%             | 1336           | 1336           | Yes         |
| [RenderAnimatedMenuArtworkPanel](src/n64/drafts/artworkpanel.c)                  | `0x800e0b3c` | 100.00%             | 2840           | 2840           | Yes         |
| [UpdateDeployableBeamEmitter](src/n64/drafts/beamemitter.c)                      | `0x800b4ca4` | 100.00%             | 2476           | 2476           | Yes         |
| [UpdateSixRacerChaseFormation](src/n64/drafts/chaseformation.c)                  | `0x800ab8fc` | 100.00%             | 2704           | 2704           | Yes         |
| [DeserializeDriverSaveRecord](src/n64/drafts/driversaveread.c)                   | `0x80067318` | 100.00%             | 1016           | 1016           | Yes         |
| [UpdateRacerFollowCamera](src/n64/drafts/followcamera.c)                         | `0x800a2e38` | 100.00%             | 8956           | 8956           | Yes         |
| [RenderFramebufferTileTransition](src/n64/drafts/framebuffertiles.c)             | `0x800ef808` | 100.00%             | 1648           | 1648           | Yes         |
| [RunGameTaskScheduler](src/n64/drafts/gamescheduler.c)                           | `0x80053978` | 100.00%             | 3308           | 3308           | Yes         |
| [AcquireProceduralTextureStyle](src/n64/drafts/heatstyle.c)                      | `0x800b2324` | 100.00%             | 484            | 484            | Yes         |
| [RenderLensFlareSourceForView](src/n64/drafts/lensflarerender.c)                 | `0x800ff98c` | 100.00%             | 2812           | 2812           | Yes         |
| [LoadLevelResources](src/n64/drafts/levelresources.c)                            | `0x8004f954` | 100.00%             | 8272           | 8272           | Yes         |
| [RenderModeCategoryPanel](src/n64/drafts/modecategory.c)                         | `0x800de0c0` | 100.00%             | 2928           | 2928           | Yes         |
| [DrawOffscreenOpponentMarkers](src/n64/drafts/opponentmarkers.c)                 | `0x800be51c` | 100.00%             | 1536           | 1536           | Yes         |
| [DrawRacerPickupQueue](src/n64/drafts/pickupqueue.c)                             | `0x800ba4f8` | 100.00%             | 1256           | 1256           | Yes         |
| [RenderScenePlaylistEntry](src/n64/drafts/playlistentry.c)                       | `0x800d982c` | 100.00%             | 1796           | 1796           | Yes         |
| [SelectStrongestLocalPointLights](src/n64/drafts/pointlights.c)                  | `0x800a13e8` | 100.00%             | 2252           | 2252           | Yes         |
| [UpdatePooledRacerShots](src/n64/drafts/pooledshotupdate.c)                      | `0x800c2618` | 100.00%             | 2504           | 2504           | Yes         |
| [UpdatePortalTransitState](src/n64/drafts/portaltransit.c)                       | `0x800d5b00` | 100.00%             | 3440           | 3440           | Yes         |
| [RenderPostRaceResultsScreen](src/n64/drafts/postraceresults.c)                  | `0x800ec31c` | 100.00%             | 7888           | 7888           | Yes         |
| [DrawRaceProgressStrip](src/n64/drafts/raceprogressstrip.c)                      | `0x800beb40` | 100.00%             | 3788           | 3788           | Yes         |
| [GenerateRacerAiInput](src/n64/drafts/racerai.c)                                 | `0x800acca4` | 100.00%             | 6472           | 6472           | Yes         |
| [InitializeRacerAheadAlongTrackPath](src/n64/drafts/racerphysics.c)              | `0x800a6dc0` | 100.00%             | 996            | 996            | Yes         |
| [UpdateRacerPhysicsAndControl](src/n64/drafts/racerphysics.c)                    | `0x800a71a4` | 100.00%             | 15888          | 15888          | Yes         |
| [RenderRaceSceneViewport](src/n64/drafts/raceviewport.c)                         | `0x8006b1ac` | 100.00%             | 9848           | 9848           | Yes         |
| [RunRaceSimulationWorkerThread](src/n64/drafts/raceworker.c)                     | `0x800524e8` | 100.00%             | 5108           | 5108           | Yes         |
| [DrawRearRacerRadar](src/n64/drafts/rearradar.c)                                 | `0x800bde7c` | 100.00%             | 1696           | 1696           | Yes         |
| [DrawAnimatedResultsCell](src/n64/drafts/resultscell.c)                          | `0x800eb0e0` | 100.00%             | 2112           | 2112           | Yes         |
| [DrawScaledFontGlyph](src/n64/drafts/scaledglyph.c)                              | `0x8006202c` | 100.00%             | 2324           | 2324           | Yes         |
| [HandleVehicleSelectionPreviewSound](src/n64/drafts/selectionpanel.c)            | `0x800e2608` | 100.00%             | 660            | 660            | Yes         |
| [RenderVehicleSelectionModelPreview](src/n64/drafts/selectionpanel.c)            | `0x800e3b48` | 65.42%              | 8736           | 8720           | No          |
| [UpdateVehicleSelectionPanel](src/n64/drafts/selectionpanel.c)                   | `0x800e289c` | 100.00%             | 4780           | 4780           | Yes         |
| [RenderFormattedStyledText](src/n64/drafts/styledtext.c)                         | `0x80064404` | 100.00%             | 1764           | 1764           | Yes         |
| [QuerySweptTrackCollision](src/n64/drafts/sweptcollision.c)                      | `0x800af5a4` | 100.00%             | 1392           | 1392           | Yes         |
| [DrawTextRaceHudAndOverlays](src/n64/drafts/textracehud.c)                       | `0x800c1c14` | 100.00%             | 2416           | 2416           | Yes         |
| [TraverseTrackCollisionGeometry](src/n64/drafts/trackcollisiongeometry.c)        | `0x800ae828` | 100.00%             | 3452           | 3452           | Yes         |
| [UpdateTrackPickup](src/n64/drafts/trackpickup.c)                                | `0x800a01d8` | 100.00%             | 2244           | 2244           | Yes         |
| [DrawTrackHighScorePreview](src/n64/drafts/trackrecordpreview.c)                 | `0x800dfe94` | 100.00%             | 1332           | 1332           | Yes         |
| [TestTwoSidedTrackTriangleCrossings](src/n64/drafts/twosidedcollision.c)         | `0x800b090c` | 100.00%             | 2528           | 2528           | Yes         |
| [UpdateRacerWeaponProjectile](src/n64/drafts/weaponprojectile.c)                 | `0x800c5180` | 100.00%             | 3612           | 3612           | Yes         |
| [CreateRacerWeaponController](src/n64/drafts/weaponupdate.c)                     | `0x800c6884` | 100.00%             | 244            | 244            | Yes         |
| [RenderRacerWeaponController](src/n64/drafts/weaponupdate.c)                     | `0x800c93a4` | 100.00%             | 32436          | 32436          | Yes         |
| [UpdateRacerWeaponController](src/n64/drafts/weaponupdate.c)                     | `0x800c6978` | 100.00%             | 10796          | 10796          | Yes         |
| [__nextSampleTime](src/n64/libultra/drafts/audio/audioframe.c)                   | `0x80085000` | 100.00%             | 8              | 8              | Yes         |
| [_timeToSamplesNoRound](src/n64/libultra/drafts/audio/audioframe.c)              | `0x80085140` | 100.00%             | 8              | 8              | Yes         |
| [alAudioFrame](src/n64/libultra/drafts/audio/audioframe.c)                       | `0x80085148` | 100.00%             | 664            | 664            | Yes         |
| [AppendEnvelopeMixCommands](src/n64/libultra/drafts/audio/envmixer.c)            | `0x80086ea4` | 100.00%             | 664            | 664            | Yes         |
| [CalculateEnvelopeRateFixed16](src/n64/libultra/drafts/audio/envmixer.c)         | `0x80086cd4` | 100.00%             | 464            | 464            | Yes         |
| [ExtractDoubleMantissaExponent](src/n64/libultra/drafts/audio/envmixer.c)        | `0x80086b08` | 100.00%             | 236            | 236            | Yes         |
| [ScaleDoubleByIntegerPowerOfTwo](src/n64/libultra/drafts/audio/envmixer.c)       | `0x80086ae0` | 100.00%             | 40             | 40             | Yes         |
| [ScaleEnvelopeGainForSamples](src/n64/libultra/drafts/audio/envmixer.c)          | `0x8008713c` | 100.00%             | 176            | 176            | Yes         |
| [alEnvmixerParam](src/n64/libultra/drafts/audio/envmixer.c)                      | `0x80086bf4` | 100.00%             | 224            | 224            | Yes         |
| [alEnvmixerPull](src/n64/libultra/drafts/audio/envmixer.c)                       | `0x800871ec` | 100.00%             | 1352           | 1352           | Yes         |
| [HandleStandardSequenceMidiMessage](src/n64/libultra/drafts/audio/seqmidimsg.c)  | `0x80082dec` | 100.00%             | 2072           | 2072           | Yes         |
| [HandleStandardSequencePlayerEvents](src/n64/libultra/drafts/audio/seqmidimsg.c) | `0x8008360c` | 99.95%              | 1572           | 1572           | No          |
| [__handleMetaMsg](src/n64/libultra/drafts/audio/seqmidimsg.c)                    | `0x80082b4c` | 100.00%             | 120            | 120            | Yes         |
| [__handleNextSeqEvent](src/n64/libultra/drafts/audio/seqmidimsg.c)               | `0x80083604` | 100.00%             | 8              | 8              | Yes         |
| [__setUsptFromTempo](src/n64/libultra/drafts/audio/seqmidimsg.c)                 | `0x80082778` | 100.00%             | 8              | 8              | Yes         |
| [__vsDelta](src/n64/libultra/drafts/audio/seqmidimsg.c)                          | `0x80082780` | 100.00%             | 36             | 36             | Yes         |

Regenerate with `.sbclaude-venv/bin/python .wiswa-ci/draft-score.py`.
Detailed scores, linked objects, and assembly diffs are under `.wiswa-ci/drafts/`.
