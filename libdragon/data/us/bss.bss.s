.include "macro.inc"

.section .bss, "wa"

dlabel D_801539B8
    .space 0x408

dlabel g_RspGraphicsYieldBuffer
    .space 0xC00

dlabel g_abZeroedBssStart
    .space 0x1000

dlabel g_abMainGameThreadStackEnd
    .space 0x1000

dlabel g_abBootstrapThreadStackEnd
    .space 0x1000

dlabel g_abRomDmaAlignmentBuffer
    .space 0x48

dlabel g_adRaceSimulationThreadContext
    .space 0x04

dlabel D_80157A0C
    .space 0x04

dlabel g_nPendingResourceStreamDmaTransfers
    .space 0x10

dlabel g_awLzhufNodeFrequencies
    .space 0x4E4

dlabel D_80157F04
    .space 0x02

dlabel D_80157F06
    .space 0x0A

dlabel g_anLzhufNodeParents
    .space 0x4E4

dlabel D_801583F4
    .space 0x02

dlabel D_801583F6
    .space 0x27A

dlabel g_awLzhufNodeChildren
    .space 0x02

dlabel D_80158672
    .space 0x4E2

dlabel D_80158B54
    .space 0x02

dlabel g_wLzhufInputBitBuffer
    .space 0x02

dlabel g_bLzhufInputBitCount
    .space 0x04

dlabel g_pLzhufStreamTransferState
    .space 0x04

dlabel g_nLzhufMatchSourceIndex
    .space 0x02

dlabel g_nLzhufMatchLength
    .space 0x02

dlabel g_nLzhufMatchBytesEmitted
    .space 0x02

dlabel g_nLzhufDictionaryWriteIndex
    .space 0x0A

dlabel g_abLzhufByteWindow
    .space 0xFC3

dlabel D_80159B33
    .space 0x7D

dlabel g_sLzhufByteStreamState
    .space 0x04

dlabel D_80159BB4
    .space 0x04

dlabel D_80159BB8
    .space 0x04

dlabel D_80159BBC
    .space 0x04

dlabel D_80159BC0
    .space 0x04

dlabel D_80159BC4
    .space 0x04

dlabel g_sAudioDmaCompletionQueue
    .space 0x20

dlabel g_sMusicSequenceDmaCompletionQueue
    .space 0x20

dlabel g_apAudioDmaCompletionMessages
    .space 0x320

dlabel g_pMusicSequenceDmaCompletionMessage
    .space 0x10

dlabel g_sAudioBankDmaMessage
    .space 0x20

dlabel g_sMusicSequenceDmaMessage
    .space 0x18

dlabel g_apAudioTasks
    .space 0x04

dlabel D_80159F74
    .space 0x04

dlabel g_sAudioSampleHeap
    .space 0x10

dlabel g_sAudioSynthesizer
    .space 0x50

dlabel g_sAudioSynthConfig
    .space 0x04

dlabel D_80159FDC
    .space 0x04

dlabel D_80159FE0
    .space 0x08

dlabel D_80159FE8
    .space 0x04

dlabel D_80159FEC
    .space 0x04

dlabel D_80159FF0
    .space 0x04

dlabel D_80159FF4
    .space 0x04

dlabel D_80159FF8
    .space 0x10

dlabel g_sMusicSequencePlayerConfig
    .space 0x04

dlabel D_8015A00C
    .space 0x04

dlabel D_8015A010
    .space 0x04

dlabel D_8015A014
    .space 0x04

dlabel D_8015A018
    .space 0x04

dlabel D_8015A01C
    .space 0x04

dlabel D_8015A020
    .space 0x08

dlabel g_sSoundEffectPlayerConfig
    .space 0x04

dlabel D_8015A02C
    .space 0x04

dlabel D_8015A030
    .space 0x08

dlabel g_pAudioCommandBufferBase
    .space 0x10

dlabel g_apAudioOutputBuffers
    .space 0x04

dlabel D_8015A04C
    .space 0x04

dlabel D_8015A050
    .space 0x08

dlabel g_adAudioSampleDmaMessages
    .space 0x12C0

dlabel D_8015B318
    .space 0x80

dlabel D_8015B398
    .space 0xF8

dlabel g_pMusicSequenceFile
    .space 0x04

dlabel g_pAudioCommandWriteCursor
    .space 0x04

dlabel g_pCurrentAudioTask
    .space 0x10

dlabel D_8015B4A8
    .space 0x54

dlabel g_pSoundEffectInstrument
    .space 0x04

dlabel g_nAudioNominalFrameSampleCount
    .space 0x04

dlabel g_nAudioMinimumFrameSampleCount
    .space 0x04

dlabel g_pAudioPhysicalOutputSampleBuffer
    .space 0x04

dlabel g_pbMusicSequenceDmaBuffer
    .space 0x04

dlabel g_pMelodicCtl
    .space 0x04

dlabel g_pSfxCtl
    .space 0x04

dlabel g_adActiveSoundEffectSlots
    .space 0x300

dlabel g_adPendingSoundEffectSlots
    .space 0x300

dlabel g_adAudioRacerSnapshots
    .space 0x2C0

dlabel g_adAudioListenerSnapshots
    .space 0x1E0

dlabel g_anRacerSoundListeners
    .space 0x20

dlabel g_anRacerEngineSoundRequested
    .space 0x20

dlabel g_anRacerEngineSoundEnabled
    .space 0x20

dlabel g_anRacerWindSoundRequested
    .space 0x20

dlabel g_adMenuTaskThreadContext
    .space 0x04

dlabel D_8015C03C
    .space 0x0C

dlabel g_awNumberedStringSubstitutionBuffer
    .space 0x200

dlabel g_pMenuQuadBatchEntries
    .space 0x04

dlabel g_pMenuGraphicsFrameBuffer0
    .space 0x04

dlabel g_pMenuGraphicsFrameBuffer1
    .space 0x04

dlabel g_nFrontendExitVisualState
    .space 0x04

dlabel g_nFrontendExitVisualProgressFixed16
    .space 0x10

dlabel g_abNameCheatBillboardTexture
    .space 0x3C0

dlabel g_awNameCheatBillboardPalette
    .space 0x200

dlabel g_adFrontendScreenLayers
    .space 0x04

dlabel D_8015C82C
    .space 0x5C

dlabel g_nFrontendTransitionPhase
    .space 0x04

dlabel g_pFrontendTransitionTargetScreen
    .space 0x04

dlabel g_pFrontendTransitionScreenFactory
    .space 0x04

dlabel g_nFrontendTransitionOpacity
    .space 0x04

dlabel g_qwFrontendWipeRandomSeed
    .space 0x04

dlabel D_8015C89C
    .space 0x04

dlabel g_nLocalizedTextBannerTextId
    .space 0x04

dlabel g_flLocalizedTextBannerPhase
    .space 0x04

dlabel g_bLocalizedTextBannerFromRed
    .space 0x01

dlabel g_bLocalizedTextBannerFromGreen
    .space 0x01

dlabel g_bLocalizedTextBannerFromBlue
    .space 0x01

dlabel g_bLocalizedTextBannerToRed
    .space 0x01

dlabel g_bLocalizedTextBannerToGreen
    .space 0x01

dlabel g_bLocalizedTextBannerToBlue
    .space 0x03

dlabel g_nFrontendStartupStage
    .space 0x08

dlabel g_pMovableResourceHandleEntries
    .space 0x04

dlabel g_wMovableResourceFreeHandleHead
    .space 0x04

dlabel g_adMovableResourceFreeListSentinel
    .space 0x04

dlabel D_8015C8C4
    .space 0x04

dlabel g_dwResourceArchiveEntryCount
    .space 0x08

dlabel g_pFontDatabase
    .space 0x04

dlabel g_pCachedFontCharacterRange
    .space 0x04

dlabel g_pCachedFontFaceStrike
    .space 0x04

dlabel g_pCachedFontGlyph
    .space 0x04

dlabel g_dwCachedImmediateFontColor
    .space 0x04

dlabel g_dwLastQueuedGlyphColor
    .space 0x04

dlabel g_nLastQueuedGlyphColorIndex
    .space 0x04

dlabel g_nCachedFontGlyphPalette
    .space 0x04

dlabel g_pQueuedTextGlyphRecords
    .space 0x04

dlabel g_wNextQueuedTextGlyphIndex
    .space 0x04

dlabel g_pQueuedTextGlyphGroups
    .space 0x04

dlabel g_wQueuedTextGlyphGroupCount
    .space 0x04

dlabel g_adQueuedTextGlyphColors
    .space 0x40

dlabel g_wQueuedTextGlyphColorCount
    .space 0x10

dlabel g_adPreparedFontGlyphs
    .space 0xA00

dlabel g_wPreparedFontGlyphCount
    .space 0x08

dlabel g_pCachedSpritePalette
    .space 0x04

dlabel g_nSpriteQuadBatchEnabled
    .space 0x04

dlabel g_nSpriteQuadVertexDepth
    .space 0x02

dlabel D_8015D362
    .space 0x06

dlabel g_pResultRecordNameEntryTarget
    .space 0x04

dlabel g_wGameOptionsLanguageTextureHandle
    .space 0x02

dlabel g_wGameOptionsSliderSpriteHandle
    .space 0x02

dlabel g_abScreenshotBgrScanline
    .space 0x3C0

dlabel g_adViewportIdentityMatrix
    .space 0x40

dlabel g_adViewportUnscaledProjection
    .space 0x80

dlabel g_nViewportAccumulatedFlashOpacity
    .space 0x04

dlabel g_bViewportAccumulatedFlashRed
    .space 0x01

dlabel g_bViewportAccumulatedFlashGreen
    .space 0x01

dlabel g_bViewportAccumulatedFlashBlue
    .space 0x02

dlabel g_adPakOperationWorkerThread
    .space 0x11B0

dlabel g_pPakPreviousSerialEventQueue
    .space 0x04

dlabel g_pPakOperationCompletionMessage
    .space 0x0C

dlabel g_apPakSerialEventMessages
    .space 0x20

dlabel g_wPakDialogBackgroundResourceHandle
    .space 0x08

dlabel g_nSpinDelayCounter
    .space 0x08

dlabel g_adCartridgeMonitorContext
    .space 0x178

dlabel g_dwCartridgeMonitorSavedStatusHighWord
    .space 0x04

dlabel g_dwCartridgeMonitorSavedStatusLowWord
    .space 0x1A4

dlabel g_bCartridgeMonitorExceptionCode
    .space 0x02

dlabel g_bCartridgeMonitorResumeEnabled
    .space 0x16

dlabel g_dwCartridgeMonitorExceptionFilter
    .space 0x648

dlabel g_abCartridgeMonitorStackTop
    .space 0x20

dlabel g_fGuAlignRadiansPerDegree
    .space 0x10

dlabel g_flGuRotateDegreesToRadians
    .space 0x10

dlabel g_flGuRotateRPYRadiansPerDegree
    .space 0x10

dlabel g_flGuPositionFAngleConversionScratch
    .space 0x10

dlabel g_nOsFinalRomInitialized
    .space 0x10

dlabel __osThreadSave
    .space 0x1B0

dlabel __osEventStateTab
    .space 0x80

dlabel D_8015F608
    .space 0x20

dlabel g_dwOsTimerCounter
    .space 0x10

dlabel g_spPhysicalTaskDescriptor
    .space 0x40

dlabel g_adViManagerThread
    .space 0x1B0

dlabel g_abViManagerThreadStack
    .space 0x1000

dlabel g_adViManagerEventQueue
    .space 0x18

dlabel g_apViManagerEventMessages
    .space 0x18

dlabel g_adViRetraceEventMessage
    .space 0x02

dlabel D_8016086A
    .space 0x02

dlabel D_8016086C
    .space 0x14

dlabel g_adViCounterEventMessage
    .space 0x02

dlabel D_80160882
    .space 0x02

dlabel D_80160884
    .space 0x14

dlabel g_wViRetracesUntilNotification
    .space 0x10

dlabel g_pSiAccessTokenMessage
    .space 0x08

dlabel g_siAccessQueue
    .space 0x18

dlabel g_adOsControllerPifRam
    .space 0x3C

dlabel D_80160904
    .space 0x04

dlabel g_bOsControllerLastCommand
    .space 0x01

dlabel g_bControllerChannelCount
    .space 0x27

dlabel g_adOsEepromTimerQueue
    .space 0x18

dlabel g_pOsEepromTimerMessage
    .space 0x10

dlabel g_adOsPfsPifRam
    .space 0x3C

dlabel D_80160994
    .space 0x04

dlabel g_adRumbleMotorOffPifPackets
    .space 0x100

dlabel g_adRumbleMotorOnPifPackets
    .space 0x100

dlabel g_abRumbleMotorOffWritePattern
    .space 0x20

dlabel g_abRumbleMotorOnWritePattern
    .space 0x20

dlabel g_adPiManagerThread
    .space 0x1B0

dlabel g_abPiManagerThreadStack
    .space 0x1000

dlabel g_adPiManagerEventQueue
    .space 0x18

dlabel g_pPiManagerEventMessage
    .space 0x08

dlabel leoDiskStack
    .space 0x1000

dlabel g_pPiAccessTokenMessage
    .space 0x08

dlabel g_adPiAccessQueue
    .space 0x20

dlabel g_awPauseQuitLabel
    .space 0x20

dlabel g_pRaceColorBuffer
    .space 0x08

dlabel g_adBootstrapThread
    .space 0x1B0

dlabel g_sMenuPerspectiveViewProjection
    .space 0x40

dlabel g_sMenuIdentityMatrix
    .space 0x40

dlabel g_nSavedSceneMatrixCount
    .space 0x04

dlabel g_dwFontSecondaryColor
    .space 0x04

dlabel g_adRacerPhysicsStates
    .space 0x1F0

dlabel D_80163320
    .space 0x8C

dlabel D_801633AC
    .space 0x04

dlabel D_801633B0
    .space 0x04

dlabel D_801633B4
    .space 0xC4

dlabel D_80163478
    .space 0x13C

dlabel D_801635B4
    .space 0x15C

dlabel D_80163710
    .space 0x02

dlabel D_80163712
    .space 0xEA

dlabel D_801637FC
    .space 0x2C

dlabel D_80163828
    .space 0x78

dlabel D_801638A0
    .space 0x71C

dlabel D_80163FBC
    .space 0x04

dlabel D_80163FC0
    .space 0x50

dlabel D_80164010
    .space 0x71C

dlabel D_8016472C
    .space 0x04

dlabel D_80164730
    .space 0x50

dlabel D_80164780
    .space 0x71C

dlabel D_80164E9C
    .space 0x04

dlabel D_80164EA0
    .space 0x76C

dlabel D_8016560C
    .space 0x04

dlabel D_80165610
    .space 0x76C

dlabel D_80165D7C
    .space 0x04

dlabel D_80165D80
    .space 0x76C

dlabel D_801664EC
    .space 0x04

dlabel D_801664F0
    .space 0x7C0

dlabel g_abResourceStreamDmaBuffers
    .space 0x9B4

dlabel g_nScreenshotCapturePhase
    .space 0x04

dlabel g_nRacerMovementMode
    .space 0x08

dlabel g_adAiControlInputs
    .space 0x3C

dlabel g_nSchedulerBlackoutRetraces
    .space 0x04

dlabel g_pRaceFrameScratchBase
    .space 0x08

dlabel g_nSchedulerControllerPort
    .space 0x04

dlabel g_nChaseFormationEnabled
    .space 0x04

dlabel g_nFontFamily
    .space 0x08

dlabel g_adPiDmaCompletionQueue
    .space 0x18

dlabel g_adPhysicsTrackRecords
    .space 0x514

dlabel g_nConfiguredSoundEffectVolume
    .space 0x04

dlabel g_nConfiguredMusicVolume
    .space 0x04

dlabel g_nMultiplayerVerticalSplit
    .space 0x04

dlabel g_nThreePlayerWidePanel
    .space 0x04

dlabel g_nBikeLabelDisplayMode
    .space 0x02

dlabel g_wBikeLabelDisplayModeChoice
    .space 0x02

dlabel g_adRaceProgressionUnlocks
    .space 0x04

dlabel D_80167C0C
    .space 0x04

dlabel D_80167C10
    .space 0x04

dlabel D_80167C14
    .space 0x04

dlabel g_nRaceDifficulty
    .space 0x03

dlabel D_80167C1B
    .space 0x01

dlabel g_nWeaponsEnabled
    .space 0x03

dlabel D_80167C1F
    .space 0x01

dlabel g_flAccelerationRaceScale
    .space 0x04

dlabel D_80167C24
    .space 0x04

dlabel D_80167C28
    .space 0x04

dlabel g_nRaceProgressionStageIndex
    .space 0x04

dlabel D_80167C30
    .space 0x04

dlabel D_80167C34
    .space 0x130

dlabel D_80167D64
    .space 0x130

dlabel D_80167E94
    .space 0x28

dlabel g_sPlayerControlResetMapping
    .space 0x400

dlabel D_801682BC
    .space 0x04

dlabel D_801682C0
    .space 0x04

dlabel D_801682C4
    .space 0x04

dlabel D_801682C8
    .space 0x04

dlabel D_801682CC
    .space 0x04

dlabel g_nTournamentEntrantCount
    .space 0x04

dlabel g_nTournamentStageIndex
    .space 0x04

dlabel g_nTournamentRaceType
    .space 0x02

dlabel D_801682DA
    .space 0x02

dlabel g_nTournamentResumeFlag
    .space 0x04

dlabel g_adTournamentEntrantProfiles
    .space 0x04

dlabel D_801682E4
    .space 0x04

dlabel D_801682E8
    .space 0x0D

dlabel D_801682F5
    .space 0x4AB

dlabel D_801687A0
    .space 0x04

dlabel g_sPhysicsRaceConfiguration
    .space 0x04

dlabel D_801687A8
    .space 0x04

dlabel D_801687AC
    .space 0x04

dlabel g_nRaceSetupLocalPlayerCount
    .space 0x04

dlabel D_801687B4
    .space 0x04

dlabel D_801687B8
    .space 0x04

dlabel D_801687BC
    .space 0x04

dlabel g_adActiveRaceEntrantProfiles
    .space 0x04

dlabel D_801687C4
    .space 0x1C

dlabel g_anLiveRaceGridSlotMap
    .space 0x04

dlabel D_801687E4
    .space 0x08

dlabel D_801687EC
    .space 0x04

dlabel D_801687F0
    .space 0x08

dlabel D_801687F8
    .space 0x04

dlabel D_801687FC
    .space 0x04

dlabel g_nDemoRaceSequenceIndex
    .space 0x08

dlabel g_nResumeRaceMessage
    .space 0x08

dlabel g_bSchedulerControllerReadEnabled
    .space 0x04

dlabel g_nRaceLocalPlayerCount
    .space 0x0C

dlabel g_nRaceSimulationRacerIndex
    .space 0x04

dlabel g_nPauseRestartRequested
    .space 0x44

dlabel g_nRenderCompleteMessage
    .space 0x10

dlabel g_anRacerPreviousButtons
    .space 0x30

dlabel g_pSharedLevelResource
    .space 0x08

dlabel g_adSerialEventQueue
    .space 0x1C

dlabel g_pLevelSecondaryResource
    .space 0x1C

dlabel g_anRacerPreviousStickX
    .space 0x28

dlabel g_anRacerPreviousStickY
    .space 0x30

dlabel D_80168940
    .space 0x18

dlabel g_anMainThreadInitialWords
    .space 0x04

dlabel D_8016895C
    .space 0x04

dlabel D_80168960
    .space 0x04

dlabel D_80168964
    .space 0x04

dlabel D_80168968
    .space 0x04

dlabel D_8016896C
    .space 0x04

dlabel D_80168970
    .space 0x04

dlabel D_80168974
    .space 0x04

dlabel D_80168978
    .space 0x04

dlabel D_8016897C
    .space 0x04

dlabel g_nMenuWidgetFontPixelHeight
    .space 0x08

dlabel g_nFontCursorX
    .space 0x08

dlabel g_nMenuInitializedMessage
    .space 0x08

dlabel g_nFontCursorY
    .space 0x08

dlabel g_adRaceSessionModelCache
    .space 0x44

dlabel D_801689E4
    .space 0x04

dlabel g_nFontQuadVertexDepth
    .space 0x02

dlabel D_801689EA
    .space 0x02

dlabel g_pGraphicsCommandWriteCursor
    .space 0x04

dlabel g_anLapProgressRacerOrder
    .space 0x04

dlabel D_801689F4
    .space 0x1C

dlabel g_adSchedulerAuxiliaryQueue
    .space 0x18

dlabel g_adResourceStreamIoMessage
    .space 0x18

dlabel g_awPauseRestartQuestion
    .space 0x40

dlabel g_nControllerReadCompleteMessage
    .space 0x08

dlabel g_nSchedulerRetraceCounter
    .space 0x04

dlabel g_pViewportSecondTextureTileCommand
    .space 0x04

dlabel g_nFontDropShadowEnabled
    .space 0x08

dlabel g_adRaceFinishRecords
    .space 0x04

dlabel D_80168A9C
    .space 0x103C

dlabel g_abSerialRelayThreadStackEnd
    .space 0x04

dlabel g_nFontQuadRenderingEnabled
    .space 0x04

dlabel g_adSerialRelayThread
    .space 0x1B0

dlabel g_adGameEventQueue
    .space 0x18

dlabel g_dwFontPrimaryColor
    .space 0x04

dlabel g_pRaceHudTextures
    .space 0x04

dlabel g_adPakSerialEventQueue
    .space 0x18

dlabel g_szProgressPasswordEntryBuffer
    .space 0x08

dlabel g_nSelectedControllerPort
    .space 0x408

dlabel g_adMenuTaskCommandQueue
    .space 0x18

dlabel g_awPauseHeading
    .space 0x40

dlabel g_nRaceInitializedMessage
    .space 0x08

dlabel g_adMenuOrthographicProjection
    .space 0x80

dlabel g_nMenuWidgetTextOpacity
    .space 0x08

dlabel g_awPauseResumeLabel
    .space 0x2B0

dlabel g_adFrontendControllerInputs
    .space 0x90

dlabel g_dwMenuWidgetDefaultTextColorRgb
    .space 0x08

dlabel g_adRaceSimulationCommandQueue
    .space 0x18

dlabel g_pViewportFirstTextureTileCommand
    .space 0x04

dlabel g_nPauseOverlayHidden
    .space 0x04

dlabel g_nRaceExitRequestedMessage
    .space 0x08

dlabel g_nFontCharacterSpacing
    .space 0x04

dlabel g_dwSpriteTopLeftColor
    .space 0x04

dlabel g_dwSpriteTopRightColor
    .space 0x04

dlabel g_dwSpriteBottomRightColor
    .space 0x04

dlabel g_dwSpriteBottomLeftColor
    .space 0x08

dlabel g_nRenderMessage
    .space 0x08

dlabel g_dwAudioDmaFrameCounter
    .space 0x08

dlabel g_nUpdateRaceAndMarkActiveMessage
    .space 0x08

dlabel g_nFontLineSpacing
    .space 0x08

dlabel g_nInitializeSessionMessage
    .space 0x08

dlabel g_nPauseConfirmationSelectionSmoothed
    .space 0x08

dlabel g_awPauseNoLabel
    .space 0x20

dlabel g_adControllerPakNotificationQueue
    .space 0x18

dlabel g_apPiDmaMessages
    .space 0x80

dlabel g_nPauseOwnerRacerIndex
    .space 0x04

dlabel g_nPauseFrontendTransitionRequested
    .space 0x04

dlabel g_nControllerReadRequestMessage
    .space 0x08

dlabel g_adAudioDmaCacheBlocks
    .space 0x3C0

dlabel g_nPauseMenuSelectionSmoothed
    .space 0x08

dlabel g_dwUnboundMainEventMessage
    .space 0x08

dlabel g_awPauseQuitQuestion
    .space 0x40

dlabel g_nRaceCountdownStartTick
    .space 0x04

dlabel g_pCurrentRacerInput
    .space 0x04

dlabel g_nUnrecoveredRaceSessionState
    .space 0x4008

dlabel g_abMenuTaskThreadStackEnd
    .space 0x04

dlabel g_apAudioDmaCacheListHeads
    .space 0x04

dlabel g_pFreeAudioDmaBlocks
    .space 0x08

dlabel g_nInitializeRaceMessage
    .space 0x08

dlabel g_adMenuTaskThread
    .space 0x1B0

dlabel g_adControllerPakDirectoryRuntime
    .space 0x04

dlabel D_8016EC2C
    .space 0x04

dlabel D_8016EC30
    .space 0x04

dlabel D_8016EC34
    .space 0x04

dlabel D_8016EC38
    .space 0x04

dlabel D_8016EC3C
    .space 0x08

dlabel D_8016EC44
    .space 0x04

dlabel D_8016EC48
    .space 0x08

dlabel D_8016EC50
    .space 0xE0

dlabel g_nPakOperationRequestStackIndex
    .space 0x04

dlabel g_nControllerPakFoundThisScan
    .space 0x04

dlabel g_adControllerPakIoState
    .space 0x04

dlabel g_nControllerPakSessionComplete
    .space 0x04

dlabel D_8016ED40
    .space 0x04

dlabel D_8016ED44
    .space 0x04

dlabel g_adControllerAccessoryPfs
    .space 0x174

dlabel D_8016EEBC
    .space 0x2C

dlabel g_anControllerAccessoryTypes
    .space 0x0C

dlabel D_8016EEF4
    .space 0x04

dlabel g_adControllerRumbleEffects
    .space 0x10

dlabel g_anRumbleMotorNeedsInitialization
    .space 0x10

dlabel g_anRumbleFramesRemaining
    .space 0x10

dlabel g_anRumbleRandomActivationPeriod
    .space 0x10

dlabel g_anRumbleDecayFrameThreshold
    .space 0x10

dlabel g_adControllerPakFileRows
    .space 0x2C0

dlabel D_8016F208
    .space 0x04

dlabel g_pExtraViewportMatrixBuffer
    .space 0x04

dlabel g_anUnrecoveredRaceResetState
    .space 0x04

dlabel D_8016F214
    .space 0x04

dlabel g_flUnrecoveredRaceResetState
    .space 0x04

dlabel g_pLevelRuntime
    .space 0x04

dlabel g_apSerialEventMessages
    .space 0x80

dlabel g_pMainSchedulerReceivedMessage
    .space 0x08

dlabel g_awPauseRestartLabel
    .space 0x20

dlabel g_pAlternateDisplayListCursor
    .space 0x2008

dlabel g_anUnrecoveredRaceResetWords
    .space 0x04

dlabel D_801712D4
    .space 0x04

dlabel D_801712D8
    .space 0x08

dlabel g_nMenuNeedsInitializationMessage
    .space 0x08

dlabel g_pLevelInitialTextureState
    .space 0x08

dlabel g_dwPreNmiMessage
    .space 0x08

dlabel g_nMenuUpdateCompleteMessage
    .space 0x08

dlabel g_nFinishRecordCount
    .space 0x88

dlabel g_nPauseTransitionOpacity
    .space 0x03

dlabel D_8017138B
    .space 0x01

dlabel g_nFontRegionHeight
    .space 0x4004

dlabel g_abRaceSimulationThreadStackEnd
    .space 0x08

dlabel g_awHudLapRecordText
    .space 0x28

dlabel g_adRaceSimulationThread
    .space 0x1B0

dlabel g_nControllerBusAvailableMessage
    .space 0x08

dlabel g_awRaceGameOverText
    .space 0x28

dlabel g_nViewportReflectionCount
    .space 0x04

dlabel g_nSceneMatrixCount
    .space 0x04

dlabel g_nFontRegionWidth
    .space 0x02

dlabel g_nFontRegionX
    .space 0x06

dlabel g_nScreenshotCompleteMessage
    .space 0x08

dlabel g_nFontRegionY
    .space 0x08

dlabel g_apMainEventMessages
    .space 0x80

dlabel g_nPauseConfirmationSelection
    .space 0x08

dlabel g_adViewportReflections
    .space 0x640

dlabel g_pSceneMatrixBuffer
    .space 0x10

dlabel g_nRaceNeedsInitializationMessage
    .space 0x08

dlabel g_apMenuTaskCommandMessages
    .space 0x80

dlabel g_awPauseYesLabel
    .space 0x20

dlabel g_nFontShadowOffset
    .space 0x08

dlabel g_dwSerialInterruptMessage
    .space 0x08

dlabel g_nRaceUpdateCompleteMessage
    .space 0x08

dlabel g_pSceneMatrixBufferBase
    .space 0x08

dlabel g_sChaseFormationState
    .space 0x1D8

dlabel g_bFontLayoutFlags
    .space 0x04

dlabel g_nFontBatchingEnabled
    .space 0x04

dlabel g_dwRaceHudRenderFrameCounter
    .space 0x04

dlabel g_pRaceFrameCommandStart
    .space 0x04

dlabel g_nRaceExitRequested
    .space 0x08

dlabel g_apRaceSimulationCommandMessages
    .space 0x80

dlabel g_wMenuPerspectiveNormalization
    .space 0x04

dlabel g_pRaceDepthBuffer
    .space 0x04

dlabel g_nHudViewportIndex
    .space 0x08

dlabel g_adPiCommandQueue
    .space 0x18

dlabel g_nFontPixelHeight
    .space 0x08

dlabel g_awRaceStagePlacementMessage
    .space 0x80

dlabel g_sSavedGameState
    .space 0x514

dlabel D_80176594
    .space 0x04

dlabel D_80176598
    .space 0x04

dlabel D_8017659C
    .space 0x04

dlabel D_801765A0
    .space 0x04

dlabel D_801765A4
    .space 0x04

dlabel D_801765A8
    .space 0x04

dlabel D_801765AC
    .space 0x04

dlabel D_801765B0
    .space 0x04

dlabel D_801765B4
    .space 0x04

dlabel D_801765B8
    .space 0x04

dlabel D_801765BC
    .space 0x08

dlabel D_801765C4
    .space 0x04

dlabel D_801765C8
    .space 0x04

dlabel D_801765CC
    .space 0x04

dlabel D_801765D0
    .space 0x04

dlabel D_801765D4
    .space 0x130

dlabel D_80176704
    .space 0x130

dlabel D_80176834
    .space 0x428

dlabel D_80176C5C
    .space 0x04

dlabel D_80176C60
    .space 0x04

dlabel D_80176C64
    .space 0x04

dlabel D_80176C68
    .space 0x04

dlabel D_80176C6C
    .space 0x04

dlabel D_80176C70
    .space 0x03

dlabel D_80176C73
    .space 0x01

dlabel D_80176C74
    .space 0x03

dlabel D_80176C77
    .space 0x01

dlabel D_80176C78
    .space 0x03

dlabel D_80176C7B
    .space 0x01

dlabel D_80176C7C
    .space 0x03

dlabel D_80176C7F
    .space 0x01

dlabel D_80176C80
    .space 0x4C0

dlabel D_80177140
    .space 0x03

dlabel D_80177143
    .space 0x01

dlabel D_80177144
    .space 0x03

dlabel D_80177147
    .space 0x01

dlabel D_80177148
    .space 0x03

dlabel D_8017714B
    .space 0x35

dlabel D_80177180
    .space 0x20

dlabel g_nRacePaused
    .space 0x08

dlabel g_nUpdateMessage
    .space 0x08

dlabel g_nActiveRaceViewportCount
    .space 0x04

dlabel g_nPauseMenuSelection
    .space 0x04

dlabel g_nFinishDetectionDisabled
    .space 0x08

dlabel g_nGraphicsFrameAvailableMessage
    .space 0x08

dlabel g_adRaceViewportRectangles
    .space 0x04

dlabel D_801771CC
    .space 0x04

dlabel D_801771D0
    .space 0x04

dlabel D_801771D4
    .space 0x04

dlabel D_801771D8
    .space 0x04

dlabel D_801771DC
    .space 0x04

dlabel D_801771E0
    .space 0x04

dlabel D_801771E4
    .space 0x04

dlabel D_801771E8
    .space 0x04

dlabel D_801771EC
    .space 0x04

dlabel D_801771F0
    .space 0x04

dlabel D_801771F4
    .space 0x04

dlabel D_801771F8
    .space 0x04

dlabel D_801771FC
    .space 0x04

dlabel D_80177200
    .space 0x04

dlabel D_80177204
    .space 0x04

dlabel D_80177208
    .space 0x04

dlabel D_8017720C
    .space 0x04

dlabel D_80177210
    .space 0x04

dlabel D_80177214
    .space 0x04

dlabel D_80177218
    .space 0x04

dlabel D_8017721C
    .space 0x04

dlabel D_80177220
    .space 0x04

dlabel D_80177224
    .space 0x04

dlabel D_80177228
    .space 0x04

dlabel D_8017722C
    .space 0x04

dlabel D_80177230
    .space 0x04

dlabel D_80177234
    .space 0x04

dlabel D_80177238
    .space 0x04

dlabel D_8017723C
    .space 0x04

dlabel D_80177240
    .space 0x04

dlabel D_80177244
    .space 0x04

dlabel g_adRacerControlInputs
    .space 0x18

dlabel g_nRaceSimulationUpdateActive
    .space 0x08

dlabel g_dwDpCompleteMessage
    .space 0x08

dlabel g_dwVideoRetraceMessage
    .space 0x08

dlabel g_dwAudioInterruptMessage
    .space 0x08

dlabel g_nExportScreenshotMessage
    .space 0x08

dlabel g_pDoubleBufferedGraphicsTaskMemory
    .space 0x08

dlabel g_apPiCommandMessages
    .space 0x320

dlabel g_dwSpCompleteMessage
    .space 0x08

dlabel g_adMainGameThread
    .space 0x1B0

dlabel g_adTrackInfluenceLinks
    .space 0x3000

dlabel g_pProceduralHeatPool
    .space 0x08

dlabel g_adFullHudScaleMatrix
    .space 0x40

dlabel g_adFullHudProjectionMatrix
    .space 0x40

dlabel g_adWideHudScaleMatrix
    .space 0x40

dlabel g_adWideHudProjectionMatrix
    .space 0x40

dlabel g_adTallHudScaleMatrix
    .space 0x40

dlabel g_adTallHudProjectionMatrix
    .space 0x40

dlabel g_nScenePlaylistSequenceIndex
    .space 0x04

dlabel g_nScenePlaylistCurrentEntry
    .space 0x04

dlabel g_nScenePlaylistCurrentOverlayEnabled
    .space 0x04

dlabel g_nScenePlaylistOutgoingEntry
    .space 0x04

dlabel g_nScenePlaylistTransitionProgressFixed16
    .space 0x04

dlabel g_nScenePlaylistTransitionStepFixed16
    .space 0x04

dlabel g_nScenePlaylistOutgoingTransitionPattern
    .space 0x04

dlabel g_nScenePlaylistOutgoingOverlayEnabled
    .space 0x04

dlabel g_nScenePlaylistUpdateCount
    .space 0x04

dlabel g_nScenePlaylistTextClockFixed16
    .space 0x04

dlabel g_wScenePlaylistOverlayAnimationStateHandle
    .space 0x02

dlabel g_wScenePlaylistOverlayAnimationDataHandle
    .space 0x02

dlabel g_pScenePlaylistOverlayAnimationState
    .space 0x04

dlabel g_wScenePlaylistEntrySpriteHandle
    .space 0x02

dlabel g_wScenePlaylistOverlaySpriteHandle
    .space 0x02

dlabel g_wScenePlaylistSoundChannelsHandle
    .space 0x04

dlabel g_pScenePlaylistSoundChannels
    .space 0x04

dlabel g_nScenePlaylistCurrentSoundChannelOffset
    .space 0x04

dlabel g_nScenePlaylistOutgoingSoundChannelOffset
    .space 0x04

dlabel g_nScreenTransitionProgressFixed16
    .space 0x04

dlabel g_nScreenTransitionPattern
    .space 0x04

dlabel g_nScreenTransitionDepthOnly
    .space 0x04

dlabel g_nTextEntryCursorWidth
    .space 0x04

dlabel g_nTextEntryTextWidth
    .space 0x04

dlabel g_nTextEntryCharacterWidth
    .space 0x08

dlabel g_szTextEntryBuffer
    .space 0x01

dlabel D_8017A951
    .space 0x3F

dlabel g_pTextEntryCompletionCallback
    .space 0x04

dlabel g_pTextEntryCompletionContext
    .space 0x04

dlabel g_bTextEntryControllerPort
    .space 0x04

dlabel g_nTextEntryDialogState
    .space 0x04

dlabel g_dwTextEntryPromptTextId
    .space 0x04

dlabel g_dwTextEntryMaximumLength
    .space 0x04

dlabel g_dTextEntryOpenAmount
    .space 0x08

dlabel g_nTextEntryOpacity
    .space 0x04

dlabel g_nTextEntryFullScreenLayout
    .space 0x04

dlabel g_pTextEntryPromptArgument
    .space 0x04

dlabel g_nTextEntryLength
    .space 0x04

dlabel g_wRaceModeSelectionItemSpriteHandle
    .space 0x02

dlabel g_wRaceModeSelectionPanelSpriteHandle
    .space 0x02

dlabel g_wRaceModeSelectionDecorationSpriteHandle
    .space 0x04

dlabel g_nExpandedModeCategory
    .space 0x04

dlabel g_nRaceModeTitleYFixed16
    .space 0x04

dlabel g_nRaceModeSelectionFrame
    .space 0x04

dlabel g_nRaceModeScrollingTextSpan
    .space 0x04

dlabel g_flRaceModeTopTextScroll
    .space 0x04

dlabel g_flRaceModeBottomTextScroll
    .space 0x04

dlabel g_flRaceModeTopTextScrollSpeed
    .space 0x04

dlabel g_flRaceModeBottomTextScrollSpeed
    .space 0x04

dlabel g_nTrackSelectionOutgoingPreviewTrack
    .space 0x04

dlabel g_wTrackSelectionItemSpriteHandle
    .space 0x02

dlabel g_wTrackSelectionPanelSpriteHandle
    .space 0x02

dlabel g_wTrackSelectionControlsSpriteHandle
    .space 0x02

dlabel g_wTrackSelectionExtraTrackItemSpriteHandle
    .space 0x02

dlabel g_nExpandedTrackCategory
    .space 0x04

dlabel g_nTrackSelectionTitleYFixed16
    .space 0x04

dlabel g_nTrackSelectionFrame
    .space 0x04

dlabel g_nTrackSelectionPreviewTrack
    .space 0x04

dlabel g_nTrackSelectionPreviewOpacity
    .space 0x04

dlabel g_nTrackSelectionOutgoingPreviewOpacity
    .space 0x08

dlabel g_wVehicleSelectionPanelsHandle
    .space 0x04

dlabel g_pVehicleSelectionPanels
    .space 0x0C

dlabel g_apVehicleSelectionPreviewSoundPanels
    .space 0x0C

dlabel D_8017AA2C
    .space 0x04

dlabel g_nVehicleSelectionControlsHintTicks
    .space 0x04

dlabel g_nVehicleSelectionLayoutHintTicks
    .space 0x04

dlabel g_nVehicleSelectionPlayerCount
    .space 0x04

dlabel g_nVehicleSelectionMinimumPlayers
    .space 0x04

dlabel g_nVehicleSelectionAvailableVehicles
    .space 0x04

dlabel g_nVehicleSelectionUnusedPanelOpacity
    .space 0x0C

dlabel g_apVehicleSelectionModels
    .space 0x28

dlabel g_wVehicleSelectionTextureHandle
    .space 0x02

dlabel g_wVehicleSelectionStatsSpriteHandle
    .space 0x06

dlabel g_wPostRaceResultsRowsHandle
    .space 0x04

dlabel g_pPostRaceResults
    .space 0x0C

dlabel g_adRankedPostRaceResults
    .space 0x20

dlabel g_nPostRaceResultCount
    .space 0x04

dlabel g_wResultsResourceHandle
    .space 0x04

dlabel g_pPostRaceResultsModel
    .space 0x04

dlabel g_nPostRaceProgressionPortrait
    .space 0x04

dlabel g_nPostRaceProgressionResult
    .space 0x04

dlabel g_nPostRaceUnlockTextId
    .space 0x04

dlabel g_nPostRaceUnlockKind
    .space 0x04

dlabel g_nPostRaceUnlockItem
    .space 0x04

dlabel g_nPostRaceTargetPoints
    .space 0x04

dlabel g_nPostRacePasswordVisible
    .space 0x04

dlabel g_nPostRaceResultsTick
    .space 0x04

dlabel g_nPostRacePointsNextTick
    .space 0x04

dlabel g_nPostRaceLapHighlightStartTick
    .space 0x10

dlabel g_adPostRaceResultRowStyles
    .space 0x02

dlabel D_8017AAF2
    .space 0x0E

dlabel g_anPostRaceTargetRowStyles
    .space 0x10

dlabel g_anPostRaceRowFlipAngles
    .space 0x10

dlabel g_nPostRaceMaxRowStyle
    .space 0x04

dlabel g_nPostRaceLapTimesViewed
    .space 0x04

dlabel g_nPostRacePointsViewed
    .space 0x04

dlabel g_nPostRaceCanContinue
    .space 0x04

dlabel g_nPostRaceResultsAnimationPhase
    .space 0x04

dlabel g_nPostRacePendingMenuChoice
    .space 0x04

dlabel g_nPostRaceExitConfirmationActive
    .space 0x04

dlabel g_wPostRaceResultsSpriteHandle
    .space 0x04

dlabel g_nPostRaceSpriteOpacity
    .space 0x04

dlabel g_nPostRaceMenuOpacity
    .space 0x04

dlabel g_nPostRaceSessionSavePending
    .space 0x04

dlabel g_nPostRaceTournamentSavePending
    .space 0x04

dlabel g_nPostRaceProgressSavePending
    .space 0x04

dlabel g_nPostRacePendingSaveRequest
    .space 0x0C

dlabel g_anPostRaceRumblePakPresent
    .space 0x10

dlabel g_awPostRaceRecordPrompt
    .space 0x18

dlabel g_nRaceResultsSavePromptStage
    .space 0x04

dlabel g_nPostRaceResultsX
    .space 0x04

dlabel g_nPostRaceResultsY
    .space 0x04

dlabel g_nPostRaceResultsWidth
    .space 0x02

dlabel D_8017AB96
    .space 0x02

dlabel g_nPostRaceResultsHeight
    .space 0x04

dlabel g_nPostRaceResultsRowHeight
    .space 0x02

dlabel D_8017AB9E
    .space 0x02

dlabel g_nResultsRowIndex
    .space 0x04

dlabel g_nResultsCellX
    .space 0x04

dlabel g_nResultsCellY
    .space 0x02

dlabel D_8017ABAA
    .space 0x02

dlabel g_nResultsCellIndex
    .space 0x04

dlabel g_nResultsFirstRevealColumn
    .space 0x04

dlabel g_nResultsLastRevealColumn
    .space 0x04

dlabel g_nResultsFlipStartColumn
    .space 0x04

dlabel g_nResultsRowFlipAngle
    .space 0x04

dlabel g_nResultsRowRevealTick
    .space 0x04

dlabel g_nResultsRowOpacity
    .space 0x04

dlabel g_nResultsRowSlideOffsetX
    .space 0x04

dlabel g_dwResultsRowTextColor
    .space 0x04

dlabel g_nResultsCellTextActive
    .space 0x04

dlabel g_pResultsRowFlipMatrix
    .space 0x04

dlabel g_wResultPresentationStateHandle
    .space 0x02

dlabel g_wResultPresentationDataHandle
    .space 0x02

dlabel g_nResultNotificationTextFullyVisible
    .space 0x04

dlabel g_nTournamentHistoryRoundCount
    .space 0x08

dlabel g_nFramebufferTileTransitionProgress
    .space 0x08

dlabel g_qwFramebufferScatterSeed
    .space 0x04

dlabel D_8017ABF4
    .space 0x04

dlabel g_wProceduralMenuBackgroundHandle
    .space 0x02

dlabel g_wStandaloneSceneAnimationStateHandle
    .space 0x02

dlabel g_wStandaloneSceneAnimationDataHandle
    .space 0x04

dlabel g_nTournamentRosterEditAction
    .space 0x04

dlabel g_nTournamentRosterLastEditAction
    .space 0x04

dlabel g_nTournamentRosterMainVisibility
    .space 0x04

dlabel g_nTournamentRosterListVisibility
    .space 0x04

dlabel g_pTournamentBracketBackgroundModel
    .space 0x08

dlabel g_apSceneAnimationRacerModels
    .space 0x28

dlabel g_pSceneAnimationScrollingImages
    .space 0x04

dlabel g_pSceneAnimationLayeredAtlas
    .space 0x04

dlabel g_sSceneAnimationCamera
    .space 0x04

dlabel D_8017AC4C
    .space 0x04

dlabel D_8017AC50
    .space 0x04

dlabel D_8017AC54
    .space 0x04

dlabel D_8017AC58
    .space 0x04

dlabel D_8017AC5C
    .space 0x04

dlabel D_8017AC60
    .space 0x04

dlabel D_8017AC64
    .space 0x04

dlabel D_8017AC68
    .space 0x90

dlabel D_8017ACF8
    .space 0x04

dlabel D_8017ACFC
    .space 0x1C

dlabel D_8017AD18
    .space 0x120

dlabel g_pSceneAnimationViewContext
    .space 0x04

dlabel g_pSceneAnimationViewProjection
    .space 0x04

dlabel g_pSceneAnimationOriginProjection
    .space 0x04

dlabel g_pSceneAnimationHeatSimulation
    .space 0x04

dlabel g_nSceneAnimationHeatUpdateTick
    .space 0x04

dlabel g_nSceneAnimationRenderFrame
    .space 0x04

dlabel g_adSceneAnimationCameraOffset
    .space 0x04

dlabel g_flSceneAnimationCameraOffsetY
    .space 0x02

dlabel D_8017AE56
    .space 0x02

dlabel g_flSceneAnimationCameraOffsetZ
    .space 0x04

dlabel g_flSceneAnimationMaximumModelDistance
    .space 0x04

dlabel g_pSceneAnimationLightSets
    .space 0x08

dlabel g_adSceneAnimationRenderLights
    .space 0x03

dlabel D_8017AE6B
    .space 0x01

dlabel D_8017AE6C
    .space 0x01

dlabel D_8017AE6D
    .space 0x2B

dlabel g_nSceneAnimationLightingApplied
    .space 0x04

dlabel g_pDeferredSceneAnimationModel
    .space 0x04

dlabel g_flSceneAnimationReflectionEyeX
    .space 0x04

dlabel g_flSceneAnimationReflectionEyeY
    .space 0x04

dlabel g_flSceneAnimationReflectionEyeZ
    .space 0x04

dlabel g_flSceneAnimationReflectionUpX
    .space 0x04

dlabel g_flSceneAnimationReflectionUpY
    .space 0x04

dlabel g_flSceneAnimationReflectionUpZ
    .space 0x04

dlabel g_flSceneAnimationReflectionTargetX
    .space 0x04

dlabel g_flSceneAnimationReflectionTargetY
    .space 0x04

dlabel g_flSceneAnimationReflectionTargetZ
    .space 0x08

dlabel g_apScheduledSceneAnimationStates
    .space 0x20

dlabel g_apScheduledSceneAnimationDescriptors
    .space 0x20

dlabel g_anScheduledSceneAnimationPlaybackEnabled
    .space 0x20

dlabel g_anScheduledSceneAnimationLastVisibleTick
    .space 0x20

dlabel g_anScheduledSceneAnimationLastUpdateTick
    .space 0x18

dlabel g_apScheduledSceneAnimationEmitters
    .space 0x04

dlabel D_8017AF64
    .space 0x04

dlabel g_nScheduledSceneAnimationCount
    .space 0x08

dlabel g_nLensFlareSourceCount
    .space 0x10

dlabel g_adLensFlareSources
    .space 0x80

dlabel g_pActiveCombatEffects
    .space 0x08

dlabel g_asCombatEffectPool
    .space 0x3CDC

dlabel D_8017ECE4
    .space 0x14

dlabel g_pTrackCollisionTriangles
    .space 0x08

dlabel g_aflTrackCollisionDisplacement
    .space 0x04

dlabel D_8017ED04
    .space 0x04

dlabel D_8017ED08
    .space 0x08

dlabel g_sTrackCollisionContext
    .space 0x04

dlabel D_8017ED14
    .space 0x04

dlabel D_8017ED18
    .space 0x04

dlabel D_8017ED1C
    .space 0x08

dlabel D_8017ED24
    .space 0x04

dlabel D_8017ED28
    .space 0x04

dlabel D_8017ED2C
    .space 0x04

dlabel D_8017ED30
    .space 0x04

dlabel D_8017ED34
    .space 0x04

dlabel D_8017ED38
    .space 0x08

dlabel g_adIndexedObjectCacheSlots
    .space 0x3F8

dlabel D_8017F138
    .space 0x08

dlabel g_anSpeedometerPreviousPaletteBanks
    .space 0x10

dlabel g_pTrackCollisionVertexBatches
    .space 0x08

dlabel g_aawSpeedometerPaletteBuffers
    .space 0x400

dlabel g_nFreeCombatEffectSlots
    .space 0x04

dlabel g_pReusableLensFlarePool
    .space 0x04

dlabel g_awRacerTriangleParticleRing
    .space 0xC70

dlabel g_aawPickupQueuePaletteBuffers
    .space 0x100

dlabel g_nVehicleSelectionExitRequested
    .space 0x08

dlabel g_awHealthGaugePaletteBuffers
    .space 0x200

dlabel g_awWeaponEnergyGaugePaletteBuffers
    .space 0x200

dlabel g_nVehicleSelectionExitAllowed
    .space 0x08

dlabel g_adSceneParticleDrift
    .space 0x04

dlabel D_801806E4
    .space 0x04

dlabel D_801806E8
    .space 0x04

dlabel g_pReusableTrackPickupPool
    .space 0x04

dlabel g_pTrackCollisionNormals
    .space 0x08

dlabel g_sRacerBeamPool
    .space 0x60

dlabel D_80180758
    .space 0x40

dlabel D_80180798
    .space 0x20

dlabel D_801807B8
    .space 0x10

dlabel g_nRacerBeamPoolResetWord
    .space 0x04

dlabel g_nCombatEffectRemovalRequested
    .space 0x04

dlabel g_aavFramebufferTransitionVertices
    .space 0x2004

dlabel g_pSwayingTrackPropDisplayList
    .space 0x04

dlabel g_sRacerShotPool
    .space 0xA28

dlabel D_80183200
    .space 0x64

dlabel D_80183264
    .space 0x62

dlabel D_801832C6
    .space 0x66

dlabel D_8018332C
    .space 0x64

dlabel D_80183390
    .space 0x04

dlabel g_pFreeCombatEffects
    .space 0x04

dlabel g_apTrackPortalMembraneVertices
    .space 0x04

dlabel D_8018339C
    .space 0x04

dlabel g_apRecoveryPortalMembraneVertices
    .space 0x04

dlabel D_801833A4
    .space 0x04

dlabel g_pSceneObjectListRoot
    .space 0x08

dlabel g_abZeroedBssEnd
    .space 0xC50

dlabel g_RspGraphicsDramStack
    .space 0x2000

dlabel g_adControllerStatus
    .space 0x10

dlabel g_adControllerPadState
    .space 0x18

dlabel g_adRumbleControllerQueryStatus
    .space 0x210

dlabel g_RspGraphicsOutputBuffer
    .space 0x20000

dlabel g_RspGraphicsOutputBufferEnd
    .space 0xDC8
