/* Addresses recovered from the USA ROM disassembly. */
PROVIDE(g_dAudioMicrosecondsPerSecond = 0x8004CE98);
PROVIDE(g_asCartridgeMonitorMemoryRegions = 0x80097AB0);
PROVIDE(__cartridgeMonitorHighAddressBias = 0x8F15E9E8);
PROVIDE(g_adRaceViewportCameras = 0x80094b80);
PROVIDE(g_szTournamentBracketHeadingFormat = 0x8009ea0c);
PROVIDE(g_apProceduralHeatPalettes = 0x80107140);
PROVIDE(g_spPhysicalTaskDescriptor = 0x8015F648);
PROVIDE(g_RspAlternateGraphicsTextMicrocode = 0x8007B480);
PROVIDE(g_RspAlternateGraphicsDataMicrocode = 0x800995B8);
PROVIDE(g_RspGraphicsDramStack = 0x80184000);
PROVIDE(g_RspGraphicsOutputBuffer = 0x80186238);
PROVIDE(g_RspGraphicsOutputBufferEnd = 0x801A6238);
PROVIDE(g_RspGraphicsYieldBuffer = 0x80153DC0);
g_abProceduralHeatIntensityNibbles = 0x80107158;
PROVIDE(g_szProgressPasswordAlphabet = 0x80096804);
PROVIDE(g_szHudAsciiTextFormat = 0x8009cb70);
PROVIDE(g_szHudScoreFormat = 0x8009CB68);
PROVIDE(g_flTextHudSpeedScale = 0x8009cb7c);
PROVIDE(g_flRadialFlashDistanceLimit = 0x8009ea50);
PROVIDE(g_flRadialFlashFullIntensity = 0x8009ea54);
PROVIDE(g_flRadialFlashFalloffStart = 0x8009ea58);
PROVIDE(g_flCollisionTrailMaximumRadius = 0x8009ea90);
PROVIDE(g_dCollisionTrailRadiusRetraction = 0x8009ea98);
PROVIDE(g_flCollisionTrailRadiusGrowth = 0x8009eaa0);
PROVIDE(g_szHudHealthLabel = 0x8009cb80);
PROVIDE(g_dHudHealthPaletteScale = 0x8009cb88);
PROVIDE(g_pProceduralHeatPool = 0x8017a768);
PROVIDE(g_sDefaultReusableLensFlarePlacement = 0x8010E0A8);
PROVIDE(g_pReusableLensFlarePool = 0x8017F55C);
PROVIDE(g_anAudioOutputSampleCounts = 0x80095cf8);
PROVIDE(g_nAudioTaskIndex = 0x80095d04);
PROVIDE(g_nAudioFrameIndex = 0x80095d08);
PROVIDE(g_nAudioTaskFramePending = 0x80095d20);
PROVIDE(g_nMusicFadeOutStepFixed16 = 0x80095d34);
PROVIDE(g_nMusicFadeInStepFixed16 = 0x80095d38);
PROVIDE(g_nAudioQueuedSampleCount = 0x80095ef8);
PROVIDE(g_nOutstandingAudioSampleDmaCount = 0x80095d00);
PROVIDE(g_adAudioSampleDmaMessages = 0x8015a058);
PROVIDE(g_dwAudioDmaFrameCounter = 0x8016a550);
PROVIDE(g_adAudioDmaCacheBlocks = 0x8016a640);
PROVIDE(g_bAudioDmaCacheInitialized = 0x8016ea60);
PROVIDE(g_pActiveAudioDmaBlocks = 0x8016ea64);
PROVIDE(g_apAudioDmaCacheListHeads = 0x8016ea64);
PROVIDE(g_pFreeAudioDmaBlocks = 0x8016ea68);
PROVIDE(g_pAudioCommandWriteCursor = 0x8015b494);
PROVIDE(g_pCurrentAudioTask = 0x8015b498);
PROVIDE(g_pAudioPhysicalOutputSampleBuffer = 0x8015b508);
PROVIDE(g_adRspBootMicrocode = 0x80077830);
PROVIDE(g_adRspDefaultGraphicsTextMicrocode = 0x80077900);
PROVIDE(g_adRspAudioTextMicrocode = 0x80076a10);
PROVIDE(g_adRspAudioDataMicrocode = 0x80097af8);
PROVIDE(g_adRspDefaultGraphicsDataMicrocode = 0x80097db8);
g_anLapProgressRacerOrder = 0x801689f0;
g_apPiDomainTimingCache = 0x8009b7f8;
g_adMenuRenderSetupDisplayList = 0x80095f70;
g_nMenuFrameUseFirstBuffer = 0x80096040;
g_dwMenuTransitionRenderedFrames = 0x80096044;
g_flFixedEulerRadiansPerDegree = 0x80096058;
g_flFixedEulerHomogeneousUnit = 0x8004bf0c;
g_flScaledEulerHomogeneousUnit = 0x8004bf08;
g_pMenuGraphicsFrameBuffer0 = 0x8015c24c;
g_pMenuGraphicsFrameBuffer1 = 0x8015c250;
g_dEffectParameterModulationDepthDivisor = 0x8004cf88;
g_nPostRaceResultsTick = 0x8017aad8;
g_nPostRaceResultsX = 0x8017ab8c;
g_nPostRaceResultsY = 0x8017ab90;
g_nPostRaceResultsWidth = 0x8017ab94;
g_nPostRaceResultsHeight = 0x8017ab98;
g_adSceneAnimationScrollingQuadSettings = 0x8010dc18;
g_adSceneAnimationScrollingQuadVertices = 0x8010dbd8;
g_nPakDialogOpacity = 0x80097698;
g_szPakDialogMessageFormat = 0x8004c73c;
g_dwMenuWidgetDefaultTextColorRgb = 0x8016a500;
g_dwMenuWidgetSecondaryTextColorRgb = 0x80175390;
g_nMenuWidgetFontPixelHeight = 0x80168980;
g_nMenuWidgetTextOpacity = 0x8016a1b8;
g_adControllerPakOperations = 0x8016ec28;
g_nPakOperationRequestStackIndex = 0x8016ed30;
PROVIDE(g_adControllerPakDialogScreen = 0x800975b4);
g_nControllerPakFoundThisScan = 0x8016ed34;
g_nSelectedControllerPort = 0x80169cd0;
g_adPakSerialEventQueue = 0x80169cb0;
PROVIDE(g_pPakPreviousSerialEventQueue = 0x8015E9A8);
PROVIDE(g_pPakOperationCompletionMessage = 0x8015E9AC);
PROVIDE(g_apPakSerialEventMessages = 0x8015E9B8);
PROVIDE(g_adPakOperationWorkerThread = 0x8015D7F8);
PROVIDE(g_nControllerPakSessionComplete = 0x8016ED3C);
g_dwCartridgeMonitorSavedStatusHighWord = 0x8015eb60;
g_dwCartridgeMonitorSavedStatusLowWord = 0x8015eb64;
g_bCartridgeMonitorExceptionCode = 0x8015ed08;
g_bCartridgeMonitorResumeEnabled = 0x8015ed0a;
g_nRaceLocalPlayerCount = 0x80168814;
g_sLiveGameSave = 0x801676E0;
g_adRacerPhysicsStates = 0x80163130;
g_nCollisionRacerLimit = 0x80095340;
g_flChaseFormationInitialTargetGap = 0x8009BE44;
g_nLoadedRaceTrackIndex = 0x80095688;
g_sSavedGameState = 0x80176080;
g_sRacerShotPool = 0x801827D8;
g_nSceneMatrixCount = 0x801755A4;
g_adNameCheatBillboardDisplayList = 0x800960a0;
g_adScrollingDecorationSetup = 0x8010f6e8;
g_adScrollingDecorationFirstLayer = 0x8014bcb8;
g_adScrollingDecorationSecondLayer = 0x8014c018;
g_nSplitScreenLayout = 0x8009567C;
g_adRaceViewportRectangles = 0x801771C8;
g_sRacerBeamPool = 0x801806F8;
PROVIDE(g_nRacerBeamPoolResetWord = 0x801807C8);
PROVIDE(g_flRacerBeamInitialLength = 0x8009CC08);
g_adRacerShotBaseSetup = 0x80109678;
g_adRacerShotLargeMeshSetup = 0x801097B8;
g_adRacerShotSmallMeshSetup = 0x80109840;
g_adRacerBeamSetup = 0x801096E8;
g_adRacerShotImpactSetup = 0x80109750;
g_adRacerShotLargeMesh = 0x8010B220;
g_adRacerShotSmallMesh = 0x8010B1C0;
g_adRacerBeamMesh = 0x80139728;
g_apRacerShotImpactTextureSetup = 0x80109B68;
g_abRacerShotImpactTextureGroups = 0x80109B80;
g_abRacerShotImpactAlpha = 0x80109B94;
g_apRacerShotImpactMeshes = 0x80109BA8;
PROVIDE(g_flMatrixFloatToFixedScale = 0x8004BC74);
g_flDegenerateCrossProductX = 0x8004BC78;
g_bControllerChannelCount = 0x80160909;
g_nControllerInterfaceInitialized = 0x8009B6D8;
g_adOsEepromTimerQueue = 0x80160930;
g_pOsEepromTimerMessage = 0x80160948;
g_adOsPfsPifRam = 0x80160958;
g_adControllerStatus = 0x80186000;
g_adControllerPadState = 0x80186010;
g_bAiDmaAddressAdjustmentPending = 0x8009A908;
g_wBoundedRandomXorState = 0x8009578C;
g_wBoundedRandomAddState = 0x8009578E;
g_nRaceLapCount = 0x80095678;
g_sRumbleRequestState = 0x8016EF18;
g_adActiveRaceEntrantProfiles = 0x801687C0;
g_anRacerSoundListeners = 0x8015BFB8;
g_anRacerEngineSoundRequested = 0x8015BFD8;
g_anRacerEngineSoundEnabled = 0x8015BFF8;
g_anRacerWindSoundRequested = 0x8015C018;
g_adRaceSimulationThreadContext = 0x80157A08;
g_adMenuTaskThreadContext = 0x8015C038;
g_awNumberedStringSubstitutionBuffer = 0x8015C048;
g_adRaceSimulationCommandQueue = 0x8016A508;
g_adMenuTaskCommandQueue = 0x8016A0D8;
g_apRaceSimulationCommandMessages = 0x80175F50;
g_apMenuTaskCommandMessages = 0x80175CA0;
g_adRaceSimulationThread = 0x801753C0;
g_adMenuTaskThread = 0x8016EA78;
g_abRaceSimulationThreadStackEnd = 0x80175390;
g_abMenuTaskThreadStackEnd = 0x8016EA60;
RunRaceSimulationWorkerThread = 0x800524E8;
g_wProceduralMenuBackgroundHandle = 0x8017ABF8;
g_adOsControllerPifRam = 0x801608C8;
g_bOsControllerLastCommand = 0x80160908;
PROVIDE(g_qwOsCurrentTime = 0x8015F628);
PROVIDE(g_adWeaponMountConfigurations = 0x8010A328);
PROVIDE(g_apWeaponMountConfigurationsByType = 0x8010A6C4);
PROVIDE(g_adWeaponHingedGlowPoints = 0x8010A800);
PROVIDE(g_adWeaponMovingGlowPoints = 0x8010A830);
PROVIDE(g_adWeaponCounterRotatingGlowPoints = 0x8010A8A0);
PROVIDE(g_adWeaponRotatingBeamGlowPoints = 0x8010A960);
PROVIDE(g_adWeaponAimedGlowPoints = 0x8010A990);
PROVIDE(g_adWeaponScaledArticulatedGlowPoints = 0x8010A9F0);
PROVIDE(g_flWeaponDeploymentUpOffset = 0x8009DBB4);
PROVIDE(g_flWeaponDeploymentForwardOffset = 0x8009DBB8);
PROVIDE(g_dWeaponDeploymentArcAmplitude = 0x8009DBC0);
PROVIDE(g_dWeaponDeploymentWeightScale = 0x8009DBC8);
PROVIDE(g_dWeaponDeploymentForwardDistance = 0x8009DBD0);
PROVIDE(g_dwOsBaseCounter = 0x8015F630);
g_pScenePlaylistSoundChannels = 0x8017A928;
g_adGameOptionsMenuEntries = 0x80096858;
g_wGameOptionsLanguageTextureHandle = 0x8015D36C;
g_wGameOptionsSliderSpriteHandle = 0x8015D36E;
g_nBikeLabelDisplayMode = 0x80167C04;
PROVIDE(g_wBikeLabelDisplayModeChoice = 0x80167C06);
g_nWeaponsEnabled = 0x80167C1C;
g_adTextEntryKeyboardEntries = 0x8010B8AC;
g_sPortalTrackLights = 0x8010B618;
g_sPortalTeleportExitLights = 0x8010B640;
g_sPortalTeleportEntryLights = 0x8010B668;
g_sPortalRecoveryLights = 0x8010B690;
g_adPortalMembraneSetup = 0x8010B3A0;
g_adPortalMembraneTextureSetup = 0x8010B3F8;
g_adPortalMembraneTripleRowTriangles = 0x8010B470;
g_adPortalMembraneContinuingRowsTriangles = 0x8010B508;
g_adPortalMembraneFinalRowTriangles = 0x8010B5A0;
g_adPortalMembraneSurfaceSetup = 0x8010B5F0;
g_dwTextEntryPromptTextId = 0x8017A9A0;
g_dwTextEntryMaximumLength = 0x8017A9A4;
g_pTextEntryPromptArgument = 0x8017A9B8;
g_adTextEntryScreenDescriptor = 0x8010B898;
g_szTextEntryFullScreenPromptFormat = 0x8009E118;
g_szTextEntryWindowPromptFormat = 0x8009E120;
g_nTextEntryFullScreenLayout = 0x8017A9B4;
g_nTextEntryOpacity = 0x8017A9B0;
g_szTextEntryBuffer = 0x8017A950;
g_pTextEntryCompletionCallback = 0x8017A990;
g_pTextEntryCompletionContext = 0x8017A994;
g_nTextEntryDialogState = 0x8017A99C;
g_dTextEntryOpenAmount = 0x8017A9A8;
g_nTextEntryLength = 0x8017A9BC;
g_pTextEntryDestination = 0x8010C454;
g_nTextEntryCharacterPage = 0x8010C458;
g_abTextEntryCharacterPages = 0x8010C33C;
g_awTextEntryCharacterVariants = 0x8010C3A0;
ToggleCheatFromEnteredText = 0x800DB328;
g_adBootstrapThread = 0x80162EF8;
g_abBootstrapThreadStackEnd = 0x801569C0;
g_dwTvSystem = 0x80000300;
g_adViContexts = 0x8009A938;
g_adViNtscLan1Mode = 0x8009B6E8;
g_adViPalLan1Mode = 0x8009B738;
g_adViMpalLan1Mode = 0x8009B788;
g_adViNtscBootstrapMode = 0x8009AA48;
g_adViPalBootstrapMode = 0x8009AEA8;
g_adViMpalBootstrapMode = 0x8009B308;
g_adPiCommandQueue = 0x80175FE0;
g_apPiCommandMessages = 0x80177290;
g_adMainGameThread = 0x801775B8;
g_abMainGameThreadStackEnd = 0x801559C0;
g_adSerialEventQueue = 0x801688B0;
g_adGameEventQueue = 0x80169C90;
g_adPiDeviceManager = 0x8009B7D8;
g_adFrontendScreenLayers = 0x8015C828;
g_nExecutingFrontendScreenLayerIndex = 0x8009618C;
g_nNextFrontendTransitionOpeningStyle = 0x800961D4;
PROVIDE(g_nFrontendTransitionOpeningStyle = 0x800961C0);
PROVIDE(g_nFrontendTransitionClosingStyle = 0x800961C8);
PROVIDE(g_dwFrontendTransitionColor = 0x800961D0);
g_nNextFrontendTransitionOpeningStep = 0x800961D8;
g_nNextFrontendTransitionClosingStyle = 0x800961DC;
g_nNextFrontendTransitionClosingStep = 0x800961E0;
g_dwNextFrontendTransitionColor = 0x800961E4;
g_pAlternateDisplayListCursor = 0x8016F2C8;
PROVIDE(g_adRacerModelAssetDescriptors = 0x8004B6E8);
g_pSceneMatrixBufferBase = 0x80175D58;
g_pSceneMatrixBuffer = 0x80175C88;
g_siAccessQueue = 0x801608B0;
g_adPiAccessQueue = 0x80162EB0;
g_adOsThreadTail = 0x8009A5F8;
g_adSpriteDrawingSetupDisplayList = 0x80096600;
g_adFontDrawingSetupDisplayList = 0x80096588;
g_pCachedFontGlyph = 0x8015C8DC;
g_nCachedFontGlyphPalette = 0x8015C8EC;
g_pCachedSpritePalette = 0x8015D358;
g_nSiAccessQueueInitialized = 0x8009B6C8;
g_nPiAccessQueueInitialized = 0x8009B808;
g_nSpinDelayCounter = 0x8015E9E0;
g_nFocusedFrontendScreenLayerIndex = 0x80096190;
g_anControllerAccessoryTypes = 0x8016EEE8;
PROVIDE(g_dwOsGlobalInterruptMask = 0x8009A5E8);
g_adFramebufferTileTransitions = 0x8010D330;
g_pFramebufferTileTransition = 0x8010D36C;
g_nFramebufferTileTransitionProgress = 0x8017ABE8;
g_pSiAccessTokenMessage = 0x801608A8;
g_pPiAccessTokenMessage = 0x80162EA8;
g_wInterfaceStringTableResourceHandle = 0x80095F5C;
g_pGraphicsCommandWriteCursor = 0x801689EC;
PROVIDE(g_szFrontendStartupMessageFormat = 0x8004C078);
g_szHudGameOverTextFormat = 0x8009CAB8;
g_szHudBoostTextFormat = 0x8009CBB4;
g_szHudBoostLabel = 0x8009CBBC;
g_dWeaponEnergyPaletteScale = 0x8009CBA0;
g_anSpeedometerPreviousPaletteBanks = 0x8017f140;
g_aawSpeedometerPaletteBuffers = 0x8017f158;
g_awSpeedometerGradient = 0x80109000;
g_awSpeedometerBoostPalette = 0x801090e0;
g_flSpeedometerDisplayScale = 0x8009c920;
g_dSpeedometerGaugeScale = 0x8009c928;
g_nViewportMatrixBank = 0x80095690;
g_nHudViewportIndex = 0x80175fd8;
g_nRacePaused = 0x801771a0;
g_pRaceHudTextures = 0x80169cac;
g_adRaceHudTextureSetup = 0x80109550;
g_awHudHealthEnergyColors = 0x80109080;
g_awHealthGaugePaletteBuffers = 0x801802d8;
g_szHudIntegerFormat = 0x8009CB78;
g_szHudEnergyTextFormat = 0x8009CB90;
g_szHudEnergyLabel = 0x8009CB98;
PROVIDE(g_szHudLapTextFormat = 0x8009CBA8);
PROVIDE(g_szHudLapTotalLabel = 0x8009CBB0);
g_nResultsCellTextActive = 0x8017ABD0;
g_nSpriteQuadBatchEnabled = 0x8015D35C;
g_nSpriteQuadVertexDepth = 0x8015D360;
g_abRacerScreenFlashColors = 0x8010D988;
g_adPakDialogButtonDescriptors = 0x800975C8;
g_adPakFileManagerFileRowDescriptors = 0x800976B8;
g_wPakDialogBackgroundResourceHandle = 0x8015E9D8;
g_pDoubleBufferedGraphicsTaskMemory = 0x80177288;
g_dwFontPrimaryColor = 0x80169CA8;
g_dwFontSecondaryColor = 0x8016312C;
g_nFrontendExitVisualState = 0x8015C254;
g_nFrontendExitVisualProgressFixed16 = 0x8015C258;
g_bViewportAccumulatedFlashRed = 0x8015D7F4;
g_bViewportAccumulatedFlashGreen = 0x8015D7F5;
g_bViewportAccumulatedFlashBlue = 0x8015D7F6;
g_nViewportAccumulatedFlashOpacity = 0x8015D7F0;
g_dwMenuLocalizationIdentifier = 0x80095F58;
g_nFontBatchingEnabled = 0x80175F3C;
g_nFontFamily = 0x801676C0;
g_nFontCharacterSpacing = 0x8016A530;
g_nFontLineSpacing = 0x8016A560;
g_nFrontendStartupStage = 0x8015C8B0;
PROVIDE(g_apDefaultRacerNames = 0x8009677C);
PROVIDE(kSecondaryRuntimeCompressedRomOffset = 0x8004B898);
PROVIDE(g_adSecondaryRuntimeImage = 0x8009B898);
PROVIDE(g_abSecondaryRuntimeImageSize = 0xB8120);
g_adFrontendStartupScreen = 0x80096200;
g_nLensFlareSourceCount = 0x8017AF70;
g_adLensFlareDepthExpansion = 0x8010e068;
g_adLensFlareSources = 0x8017AF80;
g_nMenuScreenCount = 0x80096188;
g_nMusicVolumeRefreshRequested = 0x80095D3C;
g_nMusicVolumeScale = 0x80095D28;
g_nGeneralSoundEffectVolumeScale = 0x80095D40;
g_nRaceResultsSavePromptStage = 0x8017AB88;
g_nStopAllSoundEffects = 0x80095D48;
g_nSoundEffectVolumeRefreshRequested = 0x80095D44;
g_nNextSoundEffectRequestToken = 0x80095D4C;
g_abSoundEffectDefaultPriorities = 0x80095D51;
g_nMusicPlaybackControllerState = 0x80095D24;
g_adActiveSoundEffectSlots = 0x8015B518;
g_adPendingSoundEffectSlots = 0x8015B818;
g_nRequestedMusicSequenceIndex = 0x80095D2C;
g_pAudioDriver = 0x8009A628;
g_asAudioEqualPowerTable = 0x8009A7C8;
g_pCachedFontCharacterRange = 0x8015C8D4;
g_pCachedFontFaceStrike = 0x8015C8D8;
g_pQueuedTextGlyphRecords = 0x8015C8F0;
g_pQueuedTextGlyphGroups = 0x8015C8F8;
g_adQueuedTextGlyphColors = 0x8015C900;
g_pCurrentVideoContext = 0x8009A998;
g_pViNextContext = 0x8009A99C;
g_pOsRunningThread = 0x8009A608;
g_pOsActiveThreadList = 0x8009A604;
g_pOsRunQueue = 0x8009A600;
g_pResourceArchiveIndex = 0x80096218;
g_dwResourceArchiveEntryCount = 0x8015C8C8;
g_dwPermanentResourceArchiveRomOffset = 0x8004B650;
g_nPendingResourceStreamDmaTransfers = 0x80157A10;
g_awLzhufNodeFrequencies = 0x80157A20;
g_anLzhufNodeParents = 0x80157F10;
g_awLzhufNodeChildren = 0x80158670;
g_wLzhufInputBitBuffer = 0x80158B56;
g_bLzhufInputBitCount = 0x80158B58;
g_pLzhufStreamTransferState = 0x80158B5C;
g_sLzhufByteStreamState = 0x80159BB0;
g_abResourceStreamDmaBuffers = 0x80166CB0;
g_adResourceStreamIoMessage = 0x80168A28;
g_abLzhufPositionCodes = 0x80095AF8;
g_abLzhufPositionLengths = 0x80095BF8;
g_adPiDmaCompletionQueue = 0x801676C8;
g_pMovableResourceHandleEntries = 0x8015C8B8;
g_wMovableResourceFreeHandleHead = 0x8015C8BC;
g_adMovableResourceFreeListSentinel = 0x8015C8C0;
g_qwGameRandomState = 0x80096050;
g_nFrontendTransitionPhase = 0x8015C888;
g_nFrontendTransitionOpacity = 0x8015C894;
g_flGuRotateDegreesToRadians = 0x8015F398;
g_flGuRotateDegreesToRadiansConstant = 0x8004C868;
g_flInitialRacerCameraEyeX = 0x8004BA54;
g_flInitialTrackProbeForwardZ = 0x8004BA4C;
g_flInitialTrackProbeLateralX = 0x8004BA50;
g_flInitialRacerCameraEyeY = 0x8004BA58;
g_flInitialRacerCameraEyeZ = 0x8004BA5C;
g_flInitialRacerCameraTargetY = 0x8004BA60;
g_flInitialRacerCameraTargetZ = 0x8004BA64;
g_flInitialRacerCameraUpY = 0x8004BA68;
g_flInitialRacerCameraFlashDistanceSquared = 0x8004BA6C;
g_flInitialRacerCameraPathForwardZ = 0x8004BA70;
g_flInitialRacerCameraPathLateralX = 0x8004BA74;
g_qwFrontendWipeRandomSeed = 0x8015C898;
g_pSavedHeapTop = 0x80094B74;
g_pSharedScorePickupArtwork = 0x801101D0;
g_adTournamentBracketBackgroundAssets = 0x8004B688;
g_pTournamentBracketBackgroundModel = 0x8017AC10;
g_wResultsResourceHandle = 0x8017AAB4;
g_wStandaloneSceneAnimationStateHandle = 0x8017ABFA;
g_wStandaloneSceneAnimationDataHandle = 0x8017ABFC;
g_pWorkHeapCursor = 0x80094B6C;
PROVIDE(g_szFreeHeapByteCounterFormat = 0x8009C8C8);
PROVIDE(g_szScenePresentationTextLineFormat = 0x8009EC98);
g_pRomBaseAddress = 0x80000308;
g_dBezierBlendUnit = 0x8009EC88;
g_flLocalizedTextBannerPhase = 0x8015C8A4;
g_dLocalizedTextBannerPhaseStep = 0x8004C018;
g_flLocalizedTextBannerClosePhase = 0x8004C020;
g_dMidiMicrosecondsPerSecondToTicks = 0x8004CE48;
g_dMidiMicrosecondsPerSecondToSeconds = 0x8004CE50;
g_flPositiveCentPitchRatio = 0x8004CF98;
g_flNegativeCentPitchRatio = 0x8004CF9C;
g_dCompressedSequenceMicrosecondsPerSecondToTicks = 0x8004C9B8;
g_dCompressedSequenceMicrosecondsPerSecondToSeconds = 0x8004C9C0;
g_adOsEventStates = 0x8015F588;
g_wResultPresentationStateHandle = 0x8017ABD8;
g_nPostRaceProgressionPortrait = 0x8017AABC;
g_nPostRaceProgressionResult = 0x8017AAC0;
g_nPostRaceUnlockKind = 0x8017AAC8;
g_nPostRaceUnlockItem = 0x8017AACC;
g_nResultNotificationTextFullyVisible = 0x8017ABDC;
g_dwRaceHudRenderFrameCounter = 0x80175F40;
g_flXRotationReciprocalHalfTurn = 0x8004BC18;
g_dXRotationNegativePi = 0x8004BC20;
g_flXRotationIdentity = 0x8004BC28;
g_flYRotationReciprocalHalfTurn = 0x8004BC2C;
g_dYRotationNegativePi = 0x8004BC30;
g_flYRotationIdentity = 0x8004BC38;
g_flZRotationReciprocalHalfTurn = 0x8004BC3C;
g_dZRotationNegativePi = 0x8004BC40;
g_flZRotationIdentity = 0x8004BC48;
g_flEulerRotationReciprocalHalfTurn = 0x8004BC4C;
g_dEulerRotationNegativePi = 0x8004BC50;
g_flEulerRotationIdentity = 0x8004BC58;
g_flTranslationMatrixIdentity = 0x8004BC5C;
g_flScaleMatrixIdentity = 0x8004BC60;
UpdateAndDrawSceneAnimationSlots = 0x800F7254;
PROVIDE(g_nScreenTransitionPattern = 0x8017a938);
PROVIDE(g_nScreenTransitionDepthOnly = 0x8017a93c);
PROVIDE(g_pRaceDepthBuffer = 0x80175fd4);
PROVIDE(g_pRaceColorBuffer = 0x80162ef0);
g_szPlaylistTrademarkFormat = 0x8009DF5C;
g_szPlaylistTrademarkText = 0x8009DF64;
g_szPlaylistTitleStyleFormat = 0x8009DF68;
g_szPlaylistTitleGlyphFormat = 0x8009DF70;
g_awPlaylistFirstTitle = 0x8010B854;
g_awPlaylistSecondTitle = 0x8010B870;
g_wResultPresentationDataHandle = 0x8017ABDA;
g_pSceneAnimationBackgroundRenderer = 0x8010DBD0;
g_sSceneAnimationCamera = 0x8017AC48;
g_szTrackPreviewTitleFormat = 0x8009E270;
g_szTrackPreviewScoreFormat = 0x8009E278;
g_szTrackPreviewNameFormat = 0x8009E27C;
g_szTrackPreviewTimeFormat = 0x8009E280;
g_szTrackPreviewWideTimeFormat = 0x8009E28C;
g_pSceneAnimationViewContext = 0x8017AE38;
g_adScrollingTrackEffectSetup = 0x80110D50;
PROVIDE(g_apScrollingTrackEffectGeometry = 0x80110e24);
PROVIDE(g_asScrollingTrackEffectColors = 0x80110e40);
g_adRacerImpactVehicleParameters = 0x801075B0;
g_apRacerShadowTextures = 0x8010AD58;
g_apfnPakOperationCallbacks = 0x8009759C;
g_bControllerPakWorkerWaitingForOperation = 0x80097594;
g_bControllerPakWorkerWaitingForNotification = 0x80097598;
g_adControllerPakNotificationQueue = 0x8016A598;
g_nUpdateMessage = 0x801771A8;
g_pSceneAnimationViewProjection = 0x8017AE3C;
g_pSceneAnimationOriginProjection = 0x8017AE40;
g_adScenePlaylistAnimations = 0x8010B6CC;
g_pScenePlaylistOverlayAnimationState = 0x8017A91C;
g_wScenePlaylistOverlayAnimationStateHandle = 0x8017A918;
g_wScenePlaylistOverlayAnimationDataHandle = 0x8017A91A;
g_wScenePlaylistEntrySpriteHandle = 0x8017A920;
g_wScenePlaylistOverlaySpriteHandle = 0x8017A922;
g_wScenePlaylistSoundChannelsHandle = 0x8017A924;
g_dwFrontendSessionInitializationMarker = 0x8010B800;
g_adPostRaceResultsMenuEntries = 0x8010D204;
g_sTournamentResultsScreen = 0x8010D318;
g_sResultOutcomePresentationScreen = 0x8010D2F0;
g_sResultNotificationPresentationScreen = 0x8010D304;
g_sScenePlaylistPresentationScreen = 0x8010B6B8;
g_sControllerPakFileManagerScreen = 0x800976A4;
g_apVehicleSelectionModels = 0x8017AA50;
g_szSelectionPanelNameFormat = 0x8009E644;
g_szSelectionPanelReadyFormat = 0x8009E64C;
g_adWideHudProjectionMatrix = 0x8017A830;
g_adWideHudScaleMatrix = 0x8017A7F0;
g_adTallHudProjectionMatrix = 0x8017A8B0;
g_adTallHudScaleMatrix = 0x8017A870;
g_flTrackPathUpVectorScale = 0x8009BB64;
g_flTrackPathSideAverageScale = 0x8009BB68;
g_flTrackPathSideWidthScale = 0x8009BB6C;
g_flTrackPathTerminalProgress = 0x8009BB70;
g_wPostRaceResultsRowsHandle = 0x8017AA80;
g_wPostRaceResultsSpriteHandle = 0x8017AB3C;
g_anSineQuarterWave = 0x80099DB8;
g_adRaceModeSelectionMenuEntries = 0x8010C4D4;
g_abRaceModeCategories = 0x8010C4B4;
g_abRaceModeItemPositions = 0x8010C4C4;
g_adLitTrackPropSetup = 0x8010E598;
g_pSwayingTrackPropDisplayList = 0x801827D4;
g_adFirstProgressionStages = 0x80096638;
g_adSecondProgressionStages = 0x80096674;
g_adThirdProgressionStages = 0x800966E0;
g_nRaceProgressionStageIndex = 0x80167C2C;
g_sTournamentBracketScreen = 0x8010D87C;
g_pTournamentBracketReturnScreen = 0x8010D890;
g_sGameOptionsScreen = 0x80096824;
g_pMenuGraphicsFrame = 0x80095F54;
g_dRaceModeTitleFixedToFloatScale = 0x8009E1E8;
g_nRaceModeTitleYFixed16 = 0x8017A9CC;
g_nRaceModeSelectionFrame = 0x8017A9D0;
g_nRaceModeScrollingTextSpan = 0x8017A9D4;
g_flRaceModeTopTextScroll = 0x8017A9D8;
g_flRaceModeBottomTextScroll = 0x8017A9DC;
g_flRaceModeTopTextScrollSpeed = 0x8017A9E0;
g_flRaceModeBottomTextScrollSpeed = 0x8017A9E4;
g_flRaceModeTopTextHiddenOffset = 0x8009E1AC;
g_dRaceModeTopTextScrollSpeedStep = 0x8009E1B0;
g_dRaceModeTopTextScrollBaseSpeed = 0x8009E1B8;
g_flRaceModeBottomTextHiddenOffset = 0x8009E1C0;
g_dRaceModeBottomTextScrollSpeedStep = 0x8009E1C8;
g_dRaceModeBottomTextScrollBaseSpeed = 0x8009E1D0;
g_flRaceModeInactiveTextScroll = 0x8009E1D8;
g_wRaceModeSelectionItemSpriteHandle = 0x8017A9C0;
g_wRaceModeSelectionPanelSpriteHandle = 0x8017A9C2;
g_wRaceModeSelectionDecorationSpriteHandle = 0x8017A9C4;
g_dwOsTimerCounter = 0x8015F638;
g_apVehicleSelectionPreviewSoundPanels = 0x8017AA20;
g_wVehicleSelectionPanelsHandle = 0x8017AA10;
g_wVehicleSelectionTextureHandle = 0x8017AA78;
g_wVehicleSelectionStatsSpriteHandle = 0x8017AA7A;
g_nTournamentEntrantCount = 0x801682D0;
g_nTournamentStageIndex = 0x801682D4;
g_nTournamentRaceType = 0x801682D8;
g_nTournamentHistoryRoundCount = 0x8017ABE0;
g_szTournamentHistoryAsciiFormat = 0x8009E7A8;
g_szTournamentHistoryWideFormat = 0x8009E7AC;
g_szTournamentHistoryMissingOpponent = 0x8009E7D0;
g_szTournamentHistoryRoundFormat = 0x8009E8D4;
g_szTournamentHistoryTitleFormat = 0x8009E8D8;
RenderTournamentBracketBackgroundModel = 0x800F42E4;
g_nTournamentRosterEditAction = 0x8017AC00;
g_nTournamentRosterLastEditAction = 0x8017AC04;
g_nTournamentRosterMainVisibility = 0x8017AC08;
g_nTournamentRosterListVisibility = 0x8017AC0C;
g_adTournamentEntrantProfiles = 0x801682E0;
g_szTournamentRosterEntrantFormat = 0x8009E9C4;
g_adTournamentRosterMenuEntries = 0x8010D39C;
g_adTournamentRosterEntrantEntries = 0x8010D508;
g_nFontPixelHeight = 0x80175FF8;
g_nFontShadowOffset = 0x80175D40;
g_nFontQuadRenderingEnabled = 0x80169ADC;
g_nFontQuadVertexDepth = 0x801689E8;
g_nFrontendControllerPortOverride = 0x80096194;
g_pResultRecordNameEntryTarget = 0x8015D368;
g_bTextEntryControllerPort = 0x8017A998;
g_abUppercaseHexDigits = 0x800965F0;
g_adPreparedFontGlyphs = 0x8015C950;
g_wPreparedFontGlyphCount = 0x8015D350;
g_nFontCursorX = 0x80168988;
g_nFontCursorY = 0x80168998;
g_nFontRegionX = 0x801755AA;
g_nFontRegionY = 0x801755B8;
g_nFontRegionWidth = 0x801755A8;
g_nFontRegionHeight = 0x8017138C;
g_bFontLayoutFlags = 0x80175F38;
RenderPreparedTextLine = 0x80063820;
AppendWideTextToLayout = 0x800642A4;
FormatWideDecimalTwoPlaces = 0x80063330;
g_dVectorNormalizationMinimumLength = 0x8009EC18;
g_dVectorMinimumNormalizableLength = 0x8004BC10;
g_dVectorNormalizationUnit = 0x8009EC20;
g_dVectorForwardFallbackZ = 0x8009EC28;
g_nStandaloneAnimationTickDivider = 0x8010D370;
g_nSimulationTick = 0x80095694;
g_nTrackSelectionAdvanceRaceMode = 0x8010CACC;
g_adTrackSelectionMenuEntries = 0x8010CAD0;
g_wTrackSelectionItemSpriteHandle = 0x8017A9EC;
g_wTrackSelectionPanelSpriteHandle = 0x8017A9EE;
g_wTrackSelectionControlsSpriteHandle = 0x8017A9F0;
g_wTrackSelectionExtraTrackItemSpriteHandle = 0x8017A9F2;
g_pSceneObjectListRoot = 0x801833A8;
g_nSceneObjectDetachedAllocation = 0x80106410;
g_pLastAllocatedSceneObject = 0x80106414;
g_nFreeCombatEffectSlots = 0x8017F558;
PROVIDE(g_asCombatEffectPool = 0x8017B008);
PROVIDE(g_pActiveCombatEffects = 0x8017B000);
PROVIDE(g_nCombatEffectRemovalRequested = 0x801807CC);
PROVIDE(g_pFreeCombatEffects = 0x80183394);
PROVIDE(g_adRumbleMotorOffPifPackets = 0x80160998);
PROVIDE(g_adRumbleMotorOnPifPackets = 0x80160A98);
PROVIDE(g_abRumbleMotorOffWritePattern = 0x80160B98);
PROVIDE(g_abRumbleMotorOnWritePattern = 0x80160BB8);
g_apTrackPortalMembraneVertices = 0x80183398;
g_apRecoveryPortalMembraneVertices = 0x801833A0;
PROVIDE(g_pLevelRuntime = 0x8016F21C);
PROVIDE(g_nViewportReflectionCount = 0x801755a0);
PROVIDE(g_adViewportReflections = 0x80175648);
PROVIDE(g_adSceneAnimationReflectionEye = 0x8017aea0);
PROVIDE(g_adSceneAnimationReflectionUp = 0x8017aeac);
PROVIDE(g_adSceneAnimationReflectionTarget = 0x8017aeb8);
PROVIDE(g_apSceneAnimationRacerModels = 0x8017ac18);
PROVIDE(g_nSceneAnimationSelectedModel = 0x8010dbc8);
PROVIDE(g_pDeferredSceneAnimationModel = 0x8017ae9c);
PROVIDE(g_pSceneAnimationLightSets = 0x8017ae60);
PROVIDE(g_adSceneAnimationRenderLights = 0x8017ae68);
PROVIDE(g_nSceneAnimationLightingApplied = 0x8017ae98);
PROVIDE(g_nSceneAnimationWorldCoordinatesEnabled = 0x8010dbd4);
PROVIDE(g_adSceneAnimationCameraOffset = 0x8017ae50);
PROVIDE(g_flSceneAnimationCameraOffsetX = 0x8017ae50);
PROVIDE(g_flSceneAnimationCameraOffsetY = 0x8017ae54);
PROVIDE(g_flSceneAnimationCameraOffsetZ = 0x8017ae58);
PROVIDE(g_flSceneAnimationMaximumModelDistance = 0x8017ae5c);
PROVIDE(g_adGuidedProjectileMaterial = 0x8010dfc8);
PROVIDE(g_adGuidedProjectileMesh = 0x8014ccd0);
PROVIDE(g_dGuidedProjectileScaleDecay = 0x8009f008);
PROVIDE(g_adScenePlaylistSequence = 0x8010b720);
PROVIDE(g_nScenePlaylistSequenceIndex = 0x8017a8f0);
PROVIDE(g_nScenePlaylistTransitionStepFixed16 = 0x8017a904);
PROVIDE(g_nScenePlaylistUpdateCount = 0x8017a910);
PROVIDE(g_nClearFramebufferBeforeMenuDraw = 0x80095f40);
PROVIDE(g_flSpeedSiphonInitialScale = 0x8009ef60);
PROVIDE(UpdateRacerSpeedSiphonBeam = 0x800fd950);
PROVIDE(RenderRacerSpeedSiphonBeam = 0x800fdfb8);
PROVIDE(g_nScenePlaylistCurrentEntry = 0x8017a8f4);
PROVIDE(g_nScenePlaylistCurrentOverlayEnabled = 0x8017a8f8);
PROVIDE(g_nScenePlaylistOutgoingEntry = 0x8017a8fc);
PROVIDE(g_nScenePlaylistTransitionProgressFixed16 = 0x8017a900);
PROVIDE(g_nScenePlaylistOutgoingTransitionPattern = 0x8017a908);
PROVIDE(g_nScenePlaylistOutgoingOverlayEnabled = 0x8017a90c);
PROVIDE(g_nScenePlaylistTextClockFixed16 = 0x8017a914);
PROVIDE(g_nScenePlaylistCurrentSoundChannelOffset = 0x8017a92c);
PROVIDE(g_nScenePlaylistOutgoingSoundChannelOffset = 0x8017a930);
PROVIDE(g_flScenePlaylistProjectionX = 0x8009df28);
PROVIDE(g_flScenePlaylistProjectionY = 0x8009df2c);
PROVIDE(g_flScenePlaylistInitialPitch = 0x8009df30);
PROVIDE(g_abWeaponImpactAlphaFrames = 0x8012bbe0);
PROVIDE(g_abWeaponImpactColorFrames = 0x8012c5e0);
g_pTimerListSentinel = 0x8009A618;
g_adViDeviceManager = 0x8009A918;
g_adViManagerEventQueue = 0x80160838;
g_apViManagerEventMessages = 0x80160850;
g_adViRetraceEventMessage = 0x80160868;
g_adViCounterEventMessage = 0x80160880;
g_adViManagerThread = 0x8015F688;
g_adPiManagerThread = 0x80160BD8;
g_abPiManagerThreadStack = 0x80160D88;
g_adPiManagerEventQueue = 0x80161D88;
g_pPiManagerEventMessage = 0x80161DA0;
g_abViManagerThreadStack = 0x8015F838;
__osDisableInt_8007EFB0 = 0x8007EFB0;
__osRestoreInt_8007EFD0 = 0x8007EFD0;
PROVIDE(g_dwViRetraceCounter = 0x8015F634);
PROVIDE(g_wViRetracesUntilNotification = 0x80160898);
PROVIDE(g_piCartridgeHandle = 0x80161DA8);
PROVIDE(g_piDiskDriveHandle = 0x80161E28);
PROVIDE(g_pDiskInterruptHandle = 0x80161E9C);
g_pRegisteredPiHandleList = 0x8009B7F4;

SECTIONS {
  .rdata.litparticleupdate 0x8009F1B4 : SUBALIGN(4) {
    *litparticleupdate.c.obj(.rdata)
  }
  .rdata.chaseformationinit 0x8009BE48 : SUBALIGN(8) {
    *chaseformationinit.c.obj(.rdata)
  }
  .rdata.racemoderender 0x8009E1DC : SUBALIGN(4) {
    *racemoderender.c.obj(.rdata)
  }
  .rdata.menuworker 0x8004BEA0 : SUBALIGN(8) {
    *menuworker.c.obj(.rdata)
  }
  .rdata.healthgauge 0x8009C930 : SUBALIGN(8) {
    *healthgauge.c.obj(.rdata)
  }
  .rodata.fxnew 0x8004CEA8 : SUBALIGN(8) {
    *n64_libultra_audio_fxnew.c.o(.rodata)
  }
  .rodata.fxparamhdl 0x8004CF68 : SUBALIGN(8) {
    *n64_libultra_audio_fxparamhdl.c.o(.rodata)
  }
  .rdata.lookatreflectf 0x8004C848 : SUBALIGN(8) {
    *n64_libultra_gu_lookatreflectf.c.o(.rodata)
  }
  .rodata.perspectivef 0x8004C858 : SUBALIGN(8) {
    *common_libultra_gu_perspective.c.o(.rodata)
  }
  .rdata.triangleparticles 0x8009F10C : SUBALIGN(4) {
    *triangleparticles.c.obj(.rdata)
  }
  .rodata.devmgr 0x8004CFA8 : SUBALIGN(4) {
    *n64_libultra_io_devmgr.c.o(.rodata)
  }
  .rdata.splitscreen 0x8004B9A0 : SUBALIGN(4) {
    *splitscreen.c.obj(.rdata)
  }
  .rdata.rotatingbeam 0x8009EE78 : SUBALIGN(8) {
    *rotatingbeam.c.obj(.rdata)
  }
  .rdata.savedpathframe 0x8009BB74 : SUBALIGN(4) {
    *savedpathframe.c.obj(.rdata)
  }
  .rdata.pooledshots 0x8009CC54 : SUBALIGN(4) {
    *pooledshots.c.obj(.rdata)
  }
  .rdata.recoveryportal 0x8009DDF0 : SUBALIGN(4) {
    *recoveryportal.c.obj(.rdata)
  }
  .rdata.countdownsprite 0x8009C950 : SUBALIGN(4) {
    *countdownsprite.c.obj(.rdata)
  }
  .rdata.multipartmodel 0x8009EDA8 : SUBALIGN(4) {
    *multipartmodel.c.obj(.rdata)
  }
  .rdata.spriteparticleupdate 0x8009F148 : SUBALIGN(4) {
    *spriteparticleupdate.c.obj(.rdata)
  }
  .rodata.resampleparam 0x8004CF28 : SUBALIGN(4) {
    *libultra_audio_resampleparam.c.o(.rodata)
  }
  .bss.osCartRom 0x80161DA8 : SUBALIGN(4) {
    *libultra_os_cartrominit.c.o(.bss)
  }
  .bss.osLeoDisk 0x80161E28 : SUBALIGN(4) {
    *libultra_os_leodiskinit.c.o(.bss)
  }
  .rodata.controllerpakfont 0x8004C4B8 : SUBALIGN(4) {
    *controllerpakfont.c.obj(.rodata)
  }
  .bss.osTime 0x8015F628 : SUBALIGN(8) {
    *libultra_os_timerservicesinit.c.o(.bss)
  }
  .data.osInitialize 0x8009A5D8 : SUBALIGN(8) {
    *libultra_os_initialize.c.o(.data)
  }
}

ASSERT(SIZEOF(.rdata.litparticleupdate) == 0 || SIZEOF(.rdata.litparticleupdate) == 20,
       "Lit particle updater literal section extent differs");
ASSERT(SIZEOF(.rdata.chaseformationinit) == 0 || SIZEOF(.rdata.chaseformationinit) == 120,
       "Chase formation initialiser literal section extent differs");
ASSERT(SIZEOF(.rdata.racemoderender) == 0 || SIZEOF(.rdata.racemoderender) == 9,
       "Race mode renderer format string section extent differs");
ASSERT(SIZEOF(.rdata.healthgauge) == 0 || SIZEOF(.rdata.healthgauge) == 24,
       "Health gauge literal section extent differs");
ASSERT(SIZEOF(.rdata.menuworker) == 0 || SIZEOF(.rdata.menuworker) == 104,
       "Menu worker jump tables and literal section extent differs");

ASSERT(SIZEOF(.rodata.devmgr) == 0 || SIZEOF(.rodata.devmgr) == 32,
       "PI manager jump table size differs");
ASSERT(SIZEOF(.rodata.fxnew) == 0 || SIZEOF(.rodata.fxnew) == 32,
       "Effect constructor jump table and literal extent differs");
ASSERT(SIZEOF(.rdata.lookatreflectf) == 0 || SIZEOF(.rdata.lookatreflectf) == 16,
       "Reflection direction conversion literal extent differs");
ASSERT(SIZEOF(.rodata.perspectivef) == 0 || SIZEOF(.rodata.perspectivef) == 16,
       "Perspective degree conversion literal extent differs");
ASSERT(SIZEOF(.rdata.triangleparticles) == 0 || SIZEOF(.rdata.triangleparticles) == 24,
       "Triangle particle texture coordinate literals differ");
ASSERT(SIZEOF(.rdata.splitscreen) == 0 || SIZEOF(.rdata.splitscreen) == 172,
       "Split-screen jump table and literal section extent differs");
ASSERT(SIZEOF(.rdata.savedpathframe) == 0 || SIZEOF(.rdata.savedpathframe) == 8,
       "Saved path frame constants must retain their original eight-byte extent");
ASSERT(SIZEOF(.rdata.rotatingbeam) == 0 || SIZEOF(.rdata.rotatingbeam) == 24,
       "Rotating beam literal section extent differs");

ASSERT(SIZEOF(.rdata.recoveryportal) == 0 || SIZEOF(.rdata.recoveryportal) == 16,
       "Recovery portal literal section extent differs");

ASSERT(SIZEOF(.rdata.countdownsprite) == 0 || SIZEOF(.rdata.countdownsprite) == 68,
       "Countdown sprite literal section extent differs");

ASSERT(SIZEOF(.rdata.multipartmodel) == 0 || SIZEOF(.rdata.multipartmodel) == 12,
       "Multipart model literal section extent differs");

ASSERT(SIZEOF(.rdata.spriteparticleupdate) == 0 || SIZEOF(.rdata.spriteparticleupdate) == 64,
       "Animated particle updater literal section extent differs");

ASSERT(SIZEOF(.rodata.resampleparam) == 0 || SIZEOF(.rodata.resampleparam) == 48,
       "Resampler parameter table section extent differs");

ASSERT(SIZEOF(.rdata.pooledshots) == 0 || SIZEOF(.rdata.pooledshots) == 52,
       "Racer shot renderer literal section extent differs");

ASSERT(g_piCartridgeHandle == 0x80161DA8, "Cartridge PI handle address differs");
ASSERT(g_piDiskDriveHandle == 0x80161E28, "Disk PI handle address differs");
ASSERT(g_pDiskInterruptHandle == 0x80161E9C, "Disk interrupt handle address differs");
ASSERT(SIZEOF(.bss.osLeoDisk) == 0 || SIZEOF(.bss.osLeoDisk) == 128,
       "Disk PI handle storage extent differs");
ASSERT(SIZEOF(.bss.osCartRom) == 0 || SIZEOF(.bss.osCartRom) == 128,
       "Cartridge PI handle storage extent differs");

ASSERT(SIZEOF(.rodata.controllerpakfont) == 0 || SIZEOF(.rodata.controllerpakfont) == 528,
       "Controller Pak font table extent differs");

ASSERT(g_qwOsCurrentTime == 0x8015F628, "System time address differs");
ASSERT(g_dwOsBaseCounter == 0x8015F630, "Base counter address differs");
ASSERT(g_dwViRetraceCounter == 0x8015F634, "VI counter address differs");
ASSERT(SIZEOF(.bss.osTime) == 0 || SIZEOF(.bss.osTime) == 16, "System time storage extent differs");
PROVIDE(g_pMenuQuadBatchVertices = 0x80095f48);
PROVIDE(g_dwMenuQuadBatchVertexCount = 0x80095f4c);
PROVIDE(g_dwMenuQuadBatchQuadCount = 0x80095f50);
PROVIDE(g_dwMenuQuadBatchNeedsInitialization = 0x80096048);
PROVIDE(g_pMenuQuadBatchEntries = 0x8015c248);
g_nSceneEmitterDepthComparison = 0x80107238;
g_adSceneEmitterSetup = 0x80107240;
g_adDirectionalQuadSetup = 0x80107188;
g_adDirectionalQuadVertices = 0x801071F8;
g_adTrackPickupModelSetup = 0x80106418;
PROVIDE(g_adReusableTrackPickupTemplate = 0x80106DA4);
PROVIDE(g_pReusableTrackPickupPool = 0x801806EC);
g_adTrackPickupHaloTextures = 0x80106478;
g_adTrackPickupHaloQuad = 0x801064F0;
g_adAreaExplosionDebrisSpin = 0x80108F50;
g_adRotatingCollisionBeamBaseMaterial = 0x8010DCC8;
g_adRotatingCollisionBeamMesh = 0x8010DE20;
g_adRotatingCollisionBeamFlare = 0x8010DDB0;
g_adWeaponGlowSetup = 0x8010A070;
g_adWeaponRotatingBeamCenter = 0x80120F08;
PROVIDE(g_nActiveRaceViewportCount = 0x801771b0);
PROVIDE(g_nSplitScreenLayout = 0x8009567c);
PROVIDE(g_nAudioSnapshotBank = 0x80095dec);
PROVIDE(g_adAudioListenerSnapshots = 0x8015bdd8);
PROVIDE(g_abAudioListenerPanOffsets = 0x80095efc);
PROVIDE(g_flSpatialSoundSearchDistance = 0x8004bd6c);
PROVIDE(g_dSpatialSoundAttachedTolerance = 0x8004bd70);
PROVIDE(g_flSpatialSoundCutoffDistance = 0x8004bd78);
PROVIDE(g_flSpatialSoundDistanceScale = 0x8004bd7c);
PROVIDE(g_dSpatialSoundUnity = 0x8004bd80);
PROVIDE(g_dSpatialSoundDopplerScale = 0x8004bd88);
PROVIDE(g_dSpatialSoundDopplerMaximum = 0x8004bd90);
PROVIDE(g_dSpatialSoundDopplerMinimum = 0x8004bd98);
PROVIDE(g_flSpatialSoundDopplerMinimum = 0x8004bda0);
PROVIDE(g_dSpatialSoundPitchMaximum = 0x8004bda8);
PROVIDE(g_dSpatialSoundPitchMinimum = 0x8004bdb0);
PROVIDE(g_dDecayingPositionalSoundVolumeGain = 0x8004BDD8);
PROVIDE(g_dDecayingPositionalSoundVolumeOffset = 0x8004BDE0);
PROVIDE(g_flSpatialSoundPitchMinimum = 0x8004bdb8);
PROVIDE(g_flSpatialSoundPanScale = 0x8004bdbc);
PROVIDE(g_flSpatialSoundPanMaximum = 0x8004bdc0);
PROVIDE(g_flSpatialSoundInitialPitch = 0x8004bdc4);
PROVIDE(g_adMenuOrthographicProjection = 0x8016a138);
PROVIDE(g_sMenuPerspectiveViewProjection = 0x801630a8);
PROVIDE(g_sMenuIdentityMatrix = 0x801630e8);
PROVIDE(g_wMenuPerspectiveNormalization = 0x80175fd0);
PROVIDE(g_awRacerTriangleParticleRing = 0x8017f560);
PROVIDE(g_flRacerTriangleParticleInitialVerticalAcceleration = 0x8009f108);
PROVIDE(g_anAlFxSmallRoomParameters = 0x8009a638);
PROVIDE(g_anAlFxBigRoomParameters = 0x8009a6a0);
PROVIDE(g_anAlFxEchoParameters = 0x8009a728);
PROVIDE(g_anAlFxChorusParameters = 0x8009a750);
PROVIDE(g_anAlFxFlangeParameters = 0x8009a778);
PROVIDE(g_anAlFxNullParameters = 0x8009a7a0);
PROVIDE(g_adRacerTriangleParticleMaterial = 0x8010e1d8);
PROVIDE(g_nFrontendRaceSettingsOverride = 0x80095f64);
PROVIDE(g_nClearDepthBufferAtFrameStart = 0x80095674);
PROVIDE(g_nMenuInitializedMessage = 0x80168990);
PROVIDE(g_nRaceNeedsInitializationMessage = 0x80175c98);
PROVIDE(g_nInitializeRaceMessage = 0x8016ea70);
PROVIDE(g_nResumeRaceMessage = 0x80168808);
PROVIDE(g_nMenuNeedsInitializationMessage = 0x801712e0);
PROVIDE(g_nMenuUpdateCompleteMessage = 0x801712f8);
PROVIDE(g_nMenuWorkerFrameCounter = 0x80095f44);
PROVIDE(g_nPauseFrontendTransitionRequested = 0x8016a634);
PROVIDE(g_nPauseRestartRequested = 0x80168824);
PROVIDE(g_dwRacerInputOptions = 0x80095f68);
PROVIDE(g_nNameCheatBillboardRacerIndex = 0x8009605c);
PROVIDE(g_apNameCheatBillboardNames = 0x80096140);
PROVIDE(g_abNameCheatBillboardTexture = 0x8015c268);
PROVIDE(g_awNameCheatBillboardPalette = 0x8015c628);
PROVIDE(g_nConfiguredSoundEffectVolume = 0x80167bf4);
PROVIDE(g_nRenderCompleteMessage = 0x80168868);
PROVIDE(g_nSchedulerBlackoutRetraces = 0x801676ac);
PROVIDE(g_nControllerBusAvailableMessage = 0x80175570);
PROVIDE(g_dRotatingBeamSurfaceCastScale = 0x8009ee28);
PROVIDE(g_flRotatingBeamUnrestrictedExtent = 0x8009ee30);
PROVIDE(g_flRotatingBeamMinimumExtent = 0x8009ee34);
PROVIDE(g_dRotatingBeamRadiusFraction = 0x8009ee38);
PROVIDE(g_flRotatingBeamInitialScale = 0x8009ee40);
PROVIDE(g_nFinishDetectionDisabled = 0x801771b8);
PROVIDE(g_flPositionTargetFrameRightFallbackX = 0x8004bcc8);
PROVIDE(g_flPositionTargetFrameUpFallbackX = 0x8004bccc);
PROVIDE(g_flPositionTargetFrameFixedScale = 0x8004bcd0);
PROVIDE(g_adSceneParticleDrift = 0x801806e0);
PROVIDE(g_flSceneParticleDriftStepX = 0x8009c22c);
PROVIDE(g_flRandomDriftInitialPositionY = 0x8009C220);
PROVIDE(g_flRandomDriftInitialPositionZ = 0x8009C224);
PROVIDE(g_flRandomDriftInitialTargetX = 0x8009C228);
PROVIDE(g_flSceneParticleDriftStepY = 0x8009c230);
PROVIDE(g_flSceneParticleDriftStepZ = 0x8009c234);
PROVIDE(g_flSwayPropSearchDistanceSquared = 0x8009f1f4);
PROVIDE(g_flSwayPropRepulsionDistanceSquared = 0x8009f1f8);
PROVIDE(g_dSwayPropProximityRetention = 0x8009f200);
PROVIDE(g_flSwayPropRepulsionRadius = 0x8009f208);
PROVIDE(g_dSwayPropRepulsionScale = 0x8009f210);
PROVIDE(g_dSwayPropDeflectionRetention = 0x8009f218);
PROVIDE(g_dSwayPropAxialPhaseRate = 0x8009f220);
PROVIDE(g_flSwayPropAxialAmplitude = 0x8009f228);
PROVIDE(g_flSwayPropBillboardOffset = 0x8009f22c);
PROVIDE(LoadScenePresentationResources = 0x800f7ca8);
PROVIDE(ResetSceneAnimationState = 0x800f5e60);
PROVIDE(InitializeSceneAnimationState = 0x800f62c4);
PROVIDE(CreateLitTrackParticleEmitter = 0x80102a78);
PROVIDE(g_adSceneEmitterInitialVertices = 0x80107328);
PROVIDE(g_flSceneEmitterDefaultScale = 0x8009c200);
PROVIDE(g_dSceneEmitterAxialScalePerDirectionUnit = 0x8009c208);
PROVIDE(g_dSceneEmitterDriftParameterScale = 0x8009c210);
PROVIDE(g_apScheduledSceneAnimationStates = 0x8017aec8);
PROVIDE(g_apScheduledSceneAnimationDescriptors = 0x8017aee8);
PROVIDE(g_anScheduledSceneAnimationPlaybackEnabled = 0x8017af08);
PROVIDE(g_anScheduledSceneAnimationLastVisibleTick = 0x8017af28);
PROVIDE(g_anScheduledSceneAnimationLastUpdateTick = 0x8017af48);
PROVIDE(g_apScheduledSceneAnimationEmitters = 0x8017af60);
PROVIDE(g_nScheduledSceneAnimationCount = 0x8017af68);
PROVIDE(g_adScheduledAnimationEmitterTemplate = 0x8009edf0);
PROVIDE(g_dScheduledAnimationEmitterVelocityScale = 0x8009ee10);
PROVIDE(g_dScheduledAnimationEmitterForwardOffset = 0x8009ee18);
PROVIDE(g_dWeaponHudYRotationFrequency = 0x8009c8f0);
PROVIDE(g_dWeaponHudZRotationFrequency = 0x8009c8f8);
PROVIDE(g_dWeaponHudRotationAmplitude = 0x8009c900);
PROVIDE(g_adTurnIndicatorSetup = 0x801095d0);
PROVIDE(g_adWeaponActivationConfigurations = 0x80106b04);
PROVIDE(g_adArticulatedWeaponMountSides = 0x8009d8ac);
PROVIDE(g_flArticulatedMountNegativeBaseX = 0x8009dbd8);
PROVIDE(g_flArticulatedMountBaseY = 0x8009dbdc);
PROVIDE(g_flArticulatedMountBaseZ = 0x8009dbe0);
PROVIDE(g_flArticulatedMountTipY = 0x8009dbe4);
PROVIDE(g_flArticulatedMountTipZ = 0x8009dbe8);
PROVIDE(g_flArticulatedMountPositiveBaseX = 0x8009dbec);
PROVIDE(g_flCompoundMountFirstScale = 0x8009dbf8);
PROVIDE(g_flHalfScaleWeaponMountScale = 0x8009DBF0);
PROVIDE(g_flHalfScaleWeaponMountLocalHeight = 0x8009DBF4);
PROVIDE(g_flCompoundMountSecondScale = 0x8009dbfc);
PROVIDE(g_dVerticallySeparatedWeaponMountSpacing = 0x8009dc10);
PROVIDE(g_adCompoundMountLocalPoint = 0x8009dc00);
PROVIDE(g_adRacerContactEffectSetup = 0x80111670);
PROVIDE(g_adRacerContactEffectGeometry = 0x80111748);
PROVIDE(g_adControllerPakIoState = 0x8016ed38);
PROVIDE(g_wPakSaveCompanyCode = 0x80097578);
PROVIDE(g_dwPakSaveGameCode = 0x8009757c);
PROVIDE(g_adPakSaveExtensionName = 0x80097580);
PROVIDE(g_adPakSaveGameName = 0x80097584);
PROVIDE(g_nPakFileManagerOpacity = 0x80097a94);
PROVIDE(g_nPakFileManagerOpacityStep = 0x80097a98);
PROVIDE(g_nPakFileManagerPort = 0x80097a9c);
PROVIDE(g_adControllerPakOperationState = 0x8016ec28);
PROVIDE(g_adCameraBillboardSetup = 0x8010e2c0);
PROVIDE(g_adCameraBillboardGeometry = 0x8010b360);
PROVIDE(g_adSpinningTrackEffectSetup = 0x8010f608);
PROVIDE(g_abCameraBillboardDetailTexture = 0x8013fcd8);
PROVIDE(g_aabCameraBillboardTextures = 0x8013f6d8);
PROVIDE(g_dTrackSelectionTitleFixedToPixels = 0x8009e2a0);
PROVIDE(g_sRaceModeSelectionScreen = 0x8010c4a0);
PROVIDE(g_sVehicleSelectionScreen = 0x8010d1dc);
PROVIDE(g_sTrackSelectionScreen = 0x8010cab8);
PROVIDE(g_sTournamentRosterScreen = 0x8010d378);
PROVIDE(g_nRaceDifficulty = 0x80167c18);
PROVIDE(g_adRaceProgressionUnlocks = 0x80167C08);
PROVIDE(g_sPhysicsRaceConfiguration = 0x801687a4);
PROVIDE(g_szProgressPasswordEntryBuffer = 0x80169cc8);
PROVIDE(g_nExpandedModeCategory = 0x8017a9c8);
PROVIDE(g_pFrontendScreenBeforeTransition = 0x8009619c);
PROVIDE(g_nTrackSelectionOutgoingPreviewTrack = 0x8017a9e8);
PROVIDE(g_nTrackSelectionTitleYFixed16 = 0x8017a9f8);
PROVIDE(g_nTrackSelectionPreviewTrack = 0x8017aa00);
PROVIDE(g_nTrackSelectionPreviewOpacity = 0x8017aa04);
PROVIDE(g_nTrackSelectionOutgoingPreviewOpacity = 0x8017aa08);
g_adControllerPakDirectoryRuntime = 0x8016ec28;
g_pFontDatabase = 0x8015c8d0;
g_dwFontDatabaseRomAddress = 0x8004B648;
g_dwFontDatabaseRomSize = 0x8004B64C;
g_dwCachedImmediateFontColor = 0x8015C8E0;
g_nFontDropShadowEnabled = 0x80168A90;
g_dwLastQueuedGlyphColor = 0x8015C8E4;
g_nLastQueuedGlyphColorIndex = 0x8015C8E8;
g_wNextQueuedTextGlyphIndex = 0x8015C8F4;
g_wQueuedTextGlyphGroupCount = 0x8015C8FC;
g_wQueuedTextGlyphColorCount = 0x8015C940;
g_adFontCharacterFallbacks = 0x80096420;
g_flScatteredWipeMatrixScale = 0x8004c010;
g_flWindSoundInitialPitch = 0x8004be14;
g_dWindSoundNormalPitchScale = 0x8004be18;
g_dWindSoundNormalPitchMaximum = 0x8004be20;
g_flWindSoundNormalPitchMinimum = 0x8004be28;
g_dWindSoundNormalPitchOffset = 0x8004be30;
g_dWindSoundNormalVolumeScale = 0x8004be38;
g_dWindSoundEarlyPitchScale = 0x8004be40;
g_dWindSoundEarlyPitchMaximum = 0x8004be48;
g_flWindSoundEarlyPitchMinimum = 0x8004be50;
g_dWindSoundEarlyPitchOffset = 0x8004be58;
g_dWindSoundEarlyVolumeScale = 0x8004be60;
g_dWindSoundVolumeMaximum = 0x8004be68;
g_flWindSoundPitchHistoryWeight = 0x8004be70;
g_flWindSoundPitchResponseScale = 0x8004be74;
g_awWeaponEnergyGaugePaletteBuffers = 0x801804d8;
g_anSelectionStatisticsClassTextOffsets = 0x8010cf40;
g_abSelectionStatisticsLabelFrames = 0x8010d180;
g_apSelectionStatisticsVehicleNames = 0x8010d188;
g_szSelectionStatisticsClassFormat = 0x8009e560;
g_szSelectionStatisticsNameFormat = 0x8009e568;
g_dSelectionStatisticsBottomScale = 0x8009e570;
g_dSelectionStatisticsRowOffset = 0x8009e578;
g_dSelectionStatisticsNameOffset = 0x8009e580;
g_dBezierIncomingMinimumLength = 0x8009ec48;
g_dBezierIncomingUnitLength = 0x8009ec50;
g_dBezierIncomingFallbackZ = 0x8009ec58;
g_dBezierOutgoingMinimumLength = 0x8009ec60;
g_dBezierOutgoingUnitLength = 0x8009ec68;
g_dBezierOutgoingFallbackZ = 0x8009ec70;
g_dBezierTangentBlendUnit = 0x8009ec78;
g_dBezierBlendedMinimumLength = 0x8009ec80;
g_flEngineSoundInitialPitch = 0x8004bde8;
g_flEngineSoundVolumeScale = 0x8004bdec;
g_flEngineSoundVolumeMaximum = 0x8004bdf0;
g_dEngineSoundPitchScale = 0x8004bdf8;
g_dEngineSoundPitchMaximum = 0x8004be00;
g_dEngineSoundPitchOffset = 0x8004be08;
g_flEngineSoundPitchMinimum = 0x8004be10;
g_adRacerControlInputs = 0x80177248;
g_adFrontendControllerInputs = 0x8016a470;
g_nFrontendActiveControllerPort = 0x80096198;
g_abPakFileManagerRequests = 0x800961a0;
g_nFrontendInputUpdateCount = 0x800961a4;
g_adScorePickupArtworkSetup = 0x801101d8;
g_dScorePickupProgressScale = 0x8009f2d8;
g_flScorePickupCollectedScale = 0x8009f2e0;
g_flScorePickupAvailableScale = 0x8009f2e4;
g_szPakFilePanelTitleFormat = 0x8004c744;
g_szPakFilePanelFreeFormat = 0x8004c754;
g_szPakFilePanelSeparator = 0x8004c75c;
g_szPakFilePanelRequiredFormat = 0x8004c760;
g_awRaceStagePlacementMessage = 0x80176000;
g_szRaceDemoTextFormat = 0x8009c994;
g_szRaceDemoLabel = 0x8009c99c;
g_flGuidedProjectileInitialScale = 0x8009efd0;
g_dGuidedProjectileLaunchForwardDistance = 0x8009efd8;
g_flGuidedProjectileLaunchPositionWeight = 0x8009efe0;
g_awRaceGameOverText = 0x80175578;
g_adAnimationBillboardInitialExtents = 0x8009eca0;
g_adAnimationBillboardInitialPositions = 0x8009eca8;
g_adAnimationEmitterPlacement = 0x8009ecb4;
g_adAnimationDirectionalPlacement = 0x8009ece0;
g_adAnimationFlarePlacement = 0x8009ed08;
g_anVehicleSelectionSingleLayout = 0x8010cf68;
g_anVehicleSelectionHorizontalLayout = 0x8010cf78;
g_anVehicleSelectionVerticalLayout = 0x8010cf98;
g_anVehicleSelectionThreeQuadrantsLayout = 0x8010cfb8;
g_anVehicleSelectionThreeVerticalLayout = 0x8010cfe8;
g_anVehicleSelectionThreeHorizontalLayout = 0x8010d018;
g_anVehicleSelectionFourLayout = 0x8010d048;
g_flVehicleSelectionPanelMidpointScale = 0x8009e314;
g_adScenePresentationCommonAsset = 0x8004b6a8;
g_adScenePresentationExpandedAsset = 0x8004b6b8;
g_adScenePresentationSpinningAsset = 0x8004b6c8;
g_adScenePresentationSwayAsset = 0x8004b6d8;
g_pSceneAnimationHeatSimulation = 0x8017ae44;
g_nSceneAnimationHeatUpdateTick = 0x8017ae48;
g_pSceneAnimationScrollingImages = 0x8017ac40;
g_pRaceGraphicsSegmentBase = 0x80095680;
g_pRaceFrameCommandStart = 0x80175f44;
g_pRaceFrameScratchBase = 0x801676b0;
g_adRaceGraphicsRspSetup = 0x800973d0;
g_adRaceGraphicsRdpSetup = 0x80097148;
g_awRaceDepthBuffer = 0x803da400;
g_adSceneAnimationScrollingMeshDisplayList = 0x8010dc70;
g_adViewportRotatingModel = 0x80153678;
PROVIDE(g_adExpandingRacerFlashMaterial = 0x8010d8d0);
PROVIDE(g_flExpandingFlashInitialScale = 0x8009EA70);
PROVIDE(g_flExpandingFlashFadeStep = 0x8009EA74);
PROVIDE(g_flExpandingFlashFadeLimit = 0x8009EA78);
PROVIDE(g_flExpandingFlashInitialRadius = 0x8009EA7C);
PROVIDE(g_flExpandingFlashFinalRadius = 0x8009EA80);
PROVIDE(g_dExpandingFlashScreenRadiusScale = 0x8009EA88);
PROVIDE(g_adExpandingRacerFlashGeometry = 0x801156b0);
g_pSceneAnimationLayeredAtlas = 0x8017ac44;
g_nScreenshotSequenceNumber = 0x80097404;
g_nScreenshotCapturePhase = 0x80167664;
g_adScreenshotCaptureFullScreenFill = 0x80097528;
g_szScreenshotFilenameFormat = 0x8004c390;
g_abScreenshotTgaHeader = 0x800973f0;
g_abScreenshotBgrScanline = 0x8015d370;
g_nSwayPropCreationSequence = 0x8010e600;
g_szPrintfDigitsLower = 0x8009b868;
g_szPrintfDigitsUpper = 0x8009b87c;
g_nOsFinalRomInitialized = 0x8015f3c8;
PROVIDE(g_qwSystemClockRate = 0x8009a5d8);
PROVIDE(g_dwVideoClockHz = 0x8009a5e0);
PROVIDE(g_dwOsPreNmiInterruptHandled = 0x8009a5e4);
g_dwOsResetType = 0x8000030c;
g_abOsAppNmiBuffer = 0x8000031c;
g_dAnimationInitialForwardY = 0x8009eb00;
g_dAnimationInitialCurvePositionScale = 0x8009eb08;
g_dAnimationInitialSamplePositionScale = 0x8009eb10;
g_dAnimationInitialFrameFractionScale = 0x8009eb18;
g_dAnimationInitialFixedPositionScale = 0x8009eb20;
g_dAnimationInitialDirectionMinimumSquared = 0x8009eb28;
PROVIDE(g_adCheatCodeNames = 0x8010c45c);
PROVIDE(g_nSceneAnimationCheatCodeIndex = 0x8010dbcc);
PROVIDE(g_szCheatCodeLabelFormat = 0x8009ed98);
PROVIDE(g_flCheatCodeLabelScale = 0x8009eda0);
PROVIDE(g_pProceduralMenuWaveTable = 0x80095f60);
PROVIDE(g_nPreviousRaceMode = 0x800967f4);
PROVIDE(g_nPreviousRaceSetupTrackIndex = 0x800967f8);
PROVIDE(g_nPreviousRaceDifficulty = 0x800967fc);
PROVIDE(g_nPreviousTwoPlayerViewportLayout = 0x80096800);
PROVIDE(g_dwSavedRuntimeFeatureFlags = 0x80095f6c);
PROVIDE(g_sPostRaceResultsScreen = 0x8010d1f0);
PROVIDE(g_nRumbleSuppressed = 0x80097aa4);
PROVIDE(__OSGlobalIntMask = 0x8009a5e8);
PROVIDE(__osEventStateTab = 0x8015f588);
PROVIDE(__osFaultedThread = 0x8009a60c);
PROVIDE(__osHwIntTable = 0x8009a5b8);
PROVIDE(__osIntOffTable = 0x8004c8e8);
PROVIDE(__osRcpImTable = 0x8004c938);
PROVIDE(__osRunQueue = 0x8009a600);
PROVIDE(__osRunningThread = 0x8009a608);
PROVIDE(__osShutdown = 0x8009a5e4);
PROVIDE(__osThreadSave = 0x8015f3d8);
PROVIDE(leoDiskStack = 0x80161ea8);
ASSERT(SIZEOF(.data.osInitialize) == 0 || SIZEOF(.data.osInitialize) == 32,
       "OS initialisation data extent differs");
ASSERT(g_qwSystemClockRate == 0x8009a5d8, "OS count clock address differs");
ASSERT(g_dwVideoClockHz == 0x8009a5e0, "OS video clock address differs");
ASSERT(g_dwOsPreNmiInterruptHandled == 0x8009a5e4, "OS shutdown latch address differs");
ASSERT(g_dwOsGlobalInterruptMask == 0x8009a5e8, "OS global interrupt mask address differs");
PROVIDE(g_adSinfPolynomial = 0x8004C888);
PROVIDE(g_adCosfPolynomial = 0x8004C7E8);
PROVIDE(g_dCosfReciprocalPi = 0x8004C810);
PROVIDE(g_dCosfPiHigh = 0x8004C818);
PROVIDE(g_dCosfPiLow = 0x8004C820);
PROVIDE(g_flCosfZero = 0x8004C828);
PROVIDE(g_dSinfReciprocalPi = 0x8004C8B0);
PROVIDE(g_dSinfPiHigh = 0x8004C8B8);
PROVIDE(g_dSinfPiLow = 0x8004C8C0);
PROVIDE(g_fSinfZero = 0x8004C8C8);
PROVIDE(__libm_qnan_f = 0x8004C838);
PROVIDE(g_szGameOptionsHeadingFormat = 0x8004C34C);
PROVIDE(g_dImpactDirectionBias = 0x8009C248);
PROVIDE(g_dRacerScoreDropHealthThreshold = 0x8009C250);
PROVIDE(g_dImpactDamageReducedScale = 0x8009C258);
PROVIDE(g_flRacerImpactSoundInitialPitch = 0x8009C260);
PROVIDE(g_dRacerImpactSoundFreePitchStep = 0x8009C268);
PROVIDE(g_flWeaponSoundBasePitch = 0x8009C398);
PROVIDE(g_flSustainedWeaponSoundInitialPitch = 0x8009C37C);
PROVIDE(g_dSustainedWeaponSoundFadePitchStep = 0x8009C380);
PROVIDE(g_dSustainedWeaponSoundActivePitchFloor = 0x8009C388);
PROVIDE(g_dSustainedWeaponSoundActivePitchStep = 0x8009C390);
PROVIDE(g_dWeaponSoundPitchRandomScale = 0x8009C3A0);
PROVIDE(g_dWeaponSoundPitchRandomOffset = 0x8009C3A8);
PROVIDE(CalculateRacerSpatialSoundParameters = 0x8005A5C0);
PROVIDE(HandleSustainedRacerWeaponSound = 0x800B6014);
PROVIDE(g_szResultsScoreFormat = 0x8009E6A0);
PROVIDE(g_adPhysicsTrackRecords = 0x801676E0);
PROVIDE(g_pPostRaceResults = 0x8017AA84);
PROVIDE(g_awPostRaceRecordPrompt = 0x8017AB70);
PROVIDE(g_adRacerScreenFlashSetup = 0x8010D930);
PROVIDE(g_adHudFullViewportSetup = 0x800971D8);
PROVIDE(osWritebackDCacheAll = 0x8007E4F0);
