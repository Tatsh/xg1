.include "macro.inc"

.section .data, "wa"
.balign 16
.space 0xC

dlabel D_8010640C
    .incbin "xg1-us-image.bin", 0xBB00C, 0x4

dlabel g_nSceneObjectDetachedAllocation
    .incbin "xg1-us-image.bin", 0xBB010, 0x4

dlabel g_pLastAllocatedSceneObject
    .incbin "xg1-us-image.bin", 0xBB014, 0x4

dlabel g_adTrackPickupModelSetup
    .incbin "xg1-us-image.bin", 0xBB018, 0x60

dlabel g_adTrackPickupHaloTextures
    .incbin "xg1-us-image.bin", 0xBB078, 0x4
    .word D_80146160
    .incbin "xg1-us-image.bin", 0xBB080, 0x34
    .word D_80146360
    .incbin "xg1-us-image.bin", 0xBB0B8, 0x38

dlabel g_adTrackPickupHaloQuad
    .incbin "xg1-us-image.bin", 0xBB0F0, 0x64
    .word D_80146120
    .incbin "xg1-us-image.bin", 0xBB158, 0x8

dlabel D_80106560
    .incbin "xg1-us-image.bin", 0xBB160, 0x4

dlabel D_80106564
    .incbin "xg1-us-image.bin", 0xBB164, 0xC

dlabel D_80106570
    .incbin "xg1-us-image.bin", 0xBB170, 0xC

dlabel D_8010657C
    .incbin "xg1-us-image.bin", 0xBB17C, 0xC

dlabel D_80106588
    .incbin "xg1-us-image.bin", 0xBB188, 0x4

dlabel D_8010658C
    .incbin "xg1-us-image.bin", 0xBB18C, 0x4

dlabel D_80106590
    .incbin "xg1-us-image.bin", 0xBB190, 0xC

dlabel D_8010659C
    .incbin "xg1-us-image.bin", 0xBB19C, 0xC

dlabel D_801065A8
    .incbin "xg1-us-image.bin", 0xBB1A8, 0xC

dlabel D_801065B4
    .incbin "xg1-us-image.bin", 0xBB1B4, 0xC

dlabel D_801065C0
    .incbin "xg1-us-image.bin", 0xBB1C0, 0xC

dlabel D_801065CC
    .incbin "xg1-us-image.bin", 0xBB1CC, 0xC

dlabel D_801065D8
    .incbin "xg1-us-image.bin", 0xBB1D8, 0xC

dlabel D_801065E4
    .incbin "xg1-us-image.bin", 0xBB1E4, 0xC

dlabel D_801065F0
    .incbin "xg1-us-image.bin", 0xBB1F0, 0xC

dlabel D_801065FC
    .incbin "xg1-us-image.bin", 0xBB1FC, 0xC

dlabel D_80106608
    .incbin "xg1-us-image.bin", 0xBB208, 0x4

dlabel D_8010660C
    .incbin "xg1-us-image.bin", 0xBB20C, 0xC

dlabel D_80106618
    .incbin "xg1-us-image.bin", 0xBB218, 0xC

dlabel D_80106624
    .incbin "xg1-us-image.bin", 0xBB224, 0x4

dlabel D_80106628
    .incbin "xg1-us-image.bin", 0xBB228, 0xC

dlabel D_80106634
    .incbin "xg1-us-image.bin", 0xBB234, 0xC

dlabel D_80106640
    .incbin "xg1-us-image.bin", 0xBB240, 0xC

dlabel D_8010664C
    .incbin "xg1-us-image.bin", 0xBB24C, 0xC

dlabel D_80106658
    .incbin "xg1-us-image.bin", 0xBB258, 0xC

dlabel D_80106664
    .incbin "xg1-us-image.bin", 0xBB264, 0xC

dlabel D_80106670
    .incbin "xg1-us-image.bin", 0xBB270, 0xC

dlabel D_8010667C
    .incbin "xg1-us-image.bin", 0xBB27C, 0xC

dlabel D_80106688
    .incbin "xg1-us-image.bin", 0xBB288, 0xC

dlabel D_80106694
    .incbin "xg1-us-image.bin", 0xBB294, 0xC

dlabel D_801066A0
    .incbin "xg1-us-image.bin", 0xBB2A0, 0xC

dlabel D_801066AC
    .incbin "xg1-us-image.bin", 0xBB2AC, 0xC

dlabel D_801066B8
    .incbin "xg1-us-image.bin", 0xBB2B8, 0xC

dlabel D_801066C4
    .incbin "xg1-us-image.bin", 0xBB2C4, 0xC

dlabel D_801066D0
    .incbin "xg1-us-image.bin", 0xBB2D0, 0xC

dlabel D_801066DC
    .incbin "xg1-us-image.bin", 0xBB2DC, 0xC

dlabel D_801066E8
    .incbin "xg1-us-image.bin", 0xBB2E8, 0xC

dlabel D_801066F4
    .incbin "xg1-us-image.bin", 0xBB2F4, 0xC

dlabel D_80106700
    .incbin "xg1-us-image.bin", 0xBB300, 0xC

dlabel D_8010670C
    .incbin "xg1-us-image.bin", 0xBB30C, 0xC

dlabel D_80106718
    .incbin "xg1-us-image.bin", 0xBB318, 0xC

dlabel D_80106724
    .incbin "xg1-us-image.bin", 0xBB324, 0xC

dlabel D_80106730
    .incbin "xg1-us-image.bin", 0xBB330, 0xC

dlabel D_8010673C
    .incbin "xg1-us-image.bin", 0xBB33C, 0xC

dlabel D_80106748
    .incbin "xg1-us-image.bin", 0xBB348, 0xC

dlabel D_80106754
    .incbin "xg1-us-image.bin", 0xBB354, 0xC

dlabel D_80106760
    .incbin "xg1-us-image.bin", 0xBB360, 0xC

dlabel D_8010676C
    .incbin "xg1-us-image.bin", 0xBB36C, 0xC

dlabel D_80106778
    .incbin "xg1-us-image.bin", 0xBB378, 0xC

dlabel D_80106784
    .incbin "xg1-us-image.bin", 0xBB384, 0xC

dlabel D_80106790
    .incbin "xg1-us-image.bin", 0xBB390, 0xC

dlabel D_8010679C
    .incbin "xg1-us-image.bin", 0xBB39C, 0xC

dlabel D_801067A8
    .incbin "xg1-us-image.bin", 0xBB3A8, 0xC

dlabel D_801067B4
    .incbin "xg1-us-image.bin", 0xBB3B4, 0xC

dlabel D_801067C0
    .incbin "xg1-us-image.bin", 0xBB3C0, 0xC

dlabel D_801067CC
    .incbin "xg1-us-image.bin", 0xBB3CC, 0xC

dlabel D_801067D8
    .incbin "xg1-us-image.bin", 0xBB3D8, 0xC

dlabel D_801067E4
    .incbin "xg1-us-image.bin", 0xBB3E4, 0xC

dlabel D_801067F0
    .incbin "xg1-us-image.bin", 0xBB3F0, 0xC

dlabel D_801067FC
    .incbin "xg1-us-image.bin", 0xBB3FC, 0xC

dlabel D_80106808
    .incbin "xg1-us-image.bin", 0xBB408, 0xC

dlabel D_80106814
    .incbin "xg1-us-image.bin", 0xBB414, 0xC

dlabel D_80106820
    .incbin "xg1-us-image.bin", 0xBB420, 0xC

dlabel D_8010682C
    .incbin "xg1-us-image.bin", 0xBB42C, 0xC

dlabel D_80106838
    .incbin "xg1-us-image.bin", 0xBB438, 0xC

dlabel D_80106844
    .incbin "xg1-us-image.bin", 0xBB444, 0xC

dlabel D_80106850
    .incbin "xg1-us-image.bin", 0xBB450, 0xC

dlabel D_8010685C
    .incbin "xg1-us-image.bin", 0xBB45C, 0xC

dlabel D_80106868
    .incbin "xg1-us-image.bin", 0xBB468, 0x4

dlabel D_8010686C
    .incbin "xg1-us-image.bin", 0xBB46C, 0xC

dlabel D_80106878
    .incbin "xg1-us-image.bin", 0xBB478, 0xC

dlabel D_80106884
    .incbin "xg1-us-image.bin", 0xBB484, 0xC

dlabel D_80106890
    .incbin "xg1-us-image.bin", 0xBB490, 0xC

dlabel D_8010689C
    .incbin "xg1-us-image.bin", 0xBB49C, 0xC

dlabel D_801068A8
    .incbin "xg1-us-image.bin", 0xBB4A8, 0xC

dlabel D_801068B4
    .incbin "xg1-us-image.bin", 0xBB4B4, 0xC

dlabel D_801068C0
    .incbin "xg1-us-image.bin", 0xBB4C0, 0xC

dlabel D_801068CC
    .incbin "xg1-us-image.bin", 0xBB4CC, 0xC

dlabel D_801068D8
    .incbin "xg1-us-image.bin", 0xBB4D8, 0xC

dlabel D_801068E4
    .incbin "xg1-us-image.bin", 0xBB4E4, 0xC

dlabel D_801068F0
    .incbin "xg1-us-image.bin", 0xBB4F0, 0xC

dlabel D_801068FC
    .incbin "xg1-us-image.bin", 0xBB4FC, 0xC

dlabel D_80106908
    .incbin "xg1-us-image.bin", 0xBB508, 0xC

dlabel D_80106914
    .incbin "xg1-us-image.bin", 0xBB514, 0xC

dlabel D_80106920
    .incbin "xg1-us-image.bin", 0xBB520, 0xC

dlabel D_8010692C
    .incbin "xg1-us-image.bin", 0xBB52C, 0xC

dlabel D_80106938
    .incbin "xg1-us-image.bin", 0xBB538, 0xC

dlabel D_80106944
    .incbin "xg1-us-image.bin", 0xBB544, 0x4

dlabel D_80106948
    .incbin "xg1-us-image.bin", 0xBB548, 0xC

dlabel D_80106954
    .incbin "xg1-us-image.bin", 0xBB554, 0xC

dlabel D_80106960
    .incbin "xg1-us-image.bin", 0xBB560, 0xC

dlabel D_8010696C
    .incbin "xg1-us-image.bin", 0xBB56C, 0x28

dlabel g_apTrackPickupVariantSets
    .word D_80106560
    .word D_80106564
    .word D_80106570
    .word D_8010657C
    .word D_80106588
    .word D_8010658C
    .word D_80106590
    .word D_8010659C
    .word D_801065A8
    .word D_801065B4
    .word D_801065C0
    .word D_801065CC
    .word D_801065D8
    .word D_801065E4
    .word D_801065F0
    .word D_801065FC
    .word D_80106608
    .word D_8010660C
    .word D_80106618
    .word D_80106624
    .word D_80106628
    .word D_80106634
    .word D_80106640
    .word D_8010664C
    .word D_80106658
    .word D_80106664
    .word D_80106670
    .word D_8010667C
    .word D_80106688
    .word D_80106694
    .word D_801066A0
    .word D_801066AC
    .word D_801066B8
    .word D_801066C4
    .word D_801066D0
    .word D_801066DC
    .word D_801066E8
    .word D_801066F4
    .word D_80106700
    .word D_8010670C
    .word D_80106718
    .word D_80106724
    .word D_80106730
    .word D_8010673C
    .word D_80106748
    .word D_80106754
    .word D_80106760
    .word D_8010676C
    .word D_80106778
    .word D_80106784
    .word D_80106790
    .word D_8010679C
    .word D_801067A8
    .word D_801067B4
    .word D_801067C0
    .word D_801067CC
    .word D_801067D8
    .word D_801067E4
    .word D_801067F0
    .word D_801067FC
    .word D_80106808
    .word D_80106814
    .word D_80106820
    .word D_8010682C
    .word D_80106838
    .word D_80106844
    .word D_80106850
    .word D_8010685C
    .word D_80106868
    .word D_8010686C
    .word D_80106878
    .word D_80106884
    .word D_80106890
    .word D_8010689C
    .word D_801068A8
    .word D_801068B4
    .word D_801068C0
    .word D_801068CC
    .word D_801068D8
    .word D_801068E4
    .word D_801068F0
    .word D_801068FC
    .word D_80106908
    .word D_80106914
    .word D_80106920
    .word D_8010692C
    .word D_80106938
    .word D_80106944
    .word D_80106948
    .word D_80106954
    .word D_80106960
    .word D_8010696C

dlabel g_adWeaponActivationConfigurations
    .word D_80144F78

dlabel D_80106B08
    .incbin "xg1-us-image.bin", 0xBB708, 0x4

dlabel D_80106B0C
    .incbin "xg1-us-image.bin", 0xBB70C, 0x4
    .word D_80145090
    .incbin "xg1-us-image.bin", 0xBB714, 0x8
    .word D_801454F0
    .incbin "xg1-us-image.bin", 0xBB720, 0x8
    .word D_80145160
    .incbin "xg1-us-image.bin", 0xBB72C, 0x8
    .word D_80145C00
    .incbin "xg1-us-image.bin", 0xBB738, 0x8
    .word D_801457A8
    .incbin "xg1-us-image.bin", 0xBB744, 0x8
    .word D_801457A8
    .incbin "xg1-us-image.bin", 0xBB750, 0x8
    .word D_80145AD8
    .incbin "xg1-us-image.bin", 0xBB75C, 0x8
    .word D_80145AD8
    .incbin "xg1-us-image.bin", 0xBB768, 0x8
    .word D_80145AD8
    .incbin "xg1-us-image.bin", 0xBB774, 0x8
    .word D_80145AD8
    .incbin "xg1-us-image.bin", 0xBB780, 0x8
    .word D_80145AD8
    .incbin "xg1-us-image.bin", 0xBB78C, 0x8
    .word D_801455B8
    .incbin "xg1-us-image.bin", 0xBB798, 0x8
    .word D_801455B8
    .incbin "xg1-us-image.bin", 0xBB7A4, 0x8
    .word D_801455B8
    .incbin "xg1-us-image.bin", 0xBB7B0, 0x8
    .word D_801455B8
    .incbin "xg1-us-image.bin", 0xBB7BC, 0x8
    .word D_801455B8
    .incbin "xg1-us-image.bin", 0xBB7C8, 0x8
    .word D_801456B0
    .incbin "xg1-us-image.bin", 0xBB7D4, 0x8
    .word D_801456B0
    .incbin "xg1-us-image.bin", 0xBB7E0, 0x8
    .word D_801456B0
    .incbin "xg1-us-image.bin", 0xBB7EC, 0x8
    .word D_801456B0
    .incbin "xg1-us-image.bin", 0xBB7F8, 0x8
    .word D_801456B0
    .incbin "xg1-us-image.bin", 0xBB804, 0x8
    .word D_801459A0
    .incbin "xg1-us-image.bin", 0xBB810, 0x8
    .word D_801459A0
    .incbin "xg1-us-image.bin", 0xBB81C, 0x8
    .word D_801459A0
    .incbin "xg1-us-image.bin", 0xBB828, 0x8
    .word D_801459A0
    .incbin "xg1-us-image.bin", 0xBB834, 0x8
    .word D_80145E90
    .incbin "xg1-us-image.bin", 0xBB840, 0x8
    .word D_80145FD0
    .incbin "xg1-us-image.bin", 0xBB84C, 0x8
    .word D_80145CD0
    .incbin "xg1-us-image.bin", 0xBB858, 0x8
    .word D_80145BA0
    .incbin "xg1-us-image.bin", 0xBB864, 0x8
    .word D_80145378
    .incbin "xg1-us-image.bin", 0xBB870, 0x8
    .word D_801452A0
    .incbin "xg1-us-image.bin", 0xBB87C, 0x8
    .word D_801452A0
    .incbin "xg1-us-image.bin", 0xBB888, 0x8
    .word D_80145D98
    .incbin "xg1-us-image.bin", 0xBB894, 0x8
    .word D_80145928
    .incbin "xg1-us-image.bin", 0xBB8A0, 0x8
    .word D_80145928
    .incbin "xg1-us-image.bin", 0xBB8AC, 0x8
    .word D_80145928
    .incbin "xg1-us-image.bin", 0xBB8B8, 0x8
    .word D_80145928
    .incbin "xg1-us-image.bin", 0xBB8C4, 0x8
    .word D_80145928
    .incbin "xg1-us-image.bin", 0xBB8D0, 0x8
    .word D_80145928
    .incbin "xg1-us-image.bin", 0xBB8DC, 0x8
    .word D_80145928
    .incbin "xg1-us-image.bin", 0xBB8E8, 0x8
    .word D_80145928
    .incbin "xg1-us-image.bin", 0xBB8F4, 0x8
    .word D_80145928
    .incbin "xg1-us-image.bin", 0xBB900, 0x8
    .word D_80145928
    .incbin "xg1-us-image.bin", 0xBB90C, 0x8
    .word D_80145928
    .incbin "xg1-us-image.bin", 0xBB918, 0x8
    .word D_80145928
    .incbin "xg1-us-image.bin", 0xBB924, 0x8
    .word D_80145928
    .incbin "xg1-us-image.bin", 0xBB930, 0x8
    .word D_80145928
    .incbin "xg1-us-image.bin", 0xBB93C, 0x8
    .word D_80145928
    .incbin "xg1-us-image.bin", 0xBB948, 0x8
    .word D_80145928
    .incbin "xg1-us-image.bin", 0xBB954, 0x8
    .word D_80145928
    .incbin "xg1-us-image.bin", 0xBB960, 0x8
    .word D_80145928
    .incbin "xg1-us-image.bin", 0xBB96C, 0x8
    .word D_80145928
    .incbin "xg1-us-image.bin", 0xBB978, 0x8
    .word D_80145928
    .incbin "xg1-us-image.bin", 0xBB984, 0x8
    .word D_80145928
    .incbin "xg1-us-image.bin", 0xBB990, 0x8
    .word D_80145928
    .incbin "xg1-us-image.bin", 0xBB99C, 0x8

dlabel g_adReusableTrackPickupTemplate
    .incbin "xg1-us-image.bin", 0xBB9A4, 0x24

dlabel g_pTrackInfluenceLinkFreeHead
    .incbin "xg1-us-image.bin", 0xBB9C8, 0xC

dlabel g_nSelectedPointLightCount
    .incbin "xg1-us-image.bin", 0xBB9D4, 0x4

dlabel g_abCameraViewportKinds
    .incbin "xg1-us-image.bin", 0xBB9D8, 0x20

dlabel g_afContactTraction
    .incbin "xg1-us-image.bin", 0xBB9F8, 0x40

dlabel g_afContactLongitudinalDrag
    .incbin "xg1-us-image.bin", 0xBBA38, 0x80

dlabel g_dwLastRacerInputButtons
    .incbin "xg1-us-image.bin", 0xBBAB8, 0x4

dlabel g_awChasePickupVariants
    .incbin "xg1-us-image.bin", 0xBBABC, 0x24

dlabel g_nSchedulerShutdownState
    .incbin "xg1-us-image.bin", 0xBBAE0, 0x4

dlabel g_nTrackCollisionCulledWords
    .incbin "xg1-us-image.bin", 0xBBAE4, 0x4

dlabel g_nTrackCollisionProjectedTriangles
    .incbin "xg1-us-image.bin", 0xBBAE8, 0x4

dlabel g_dwIndexedObjectCacheState
    .incbin "xg1-us-image.bin", 0xBBAEC, 0x4

dlabel g_nTrackCollisionTraversalCalls
    .incbin "xg1-us-image.bin", 0xBBAF0, 0x4

dlabel g_nTrackSegmentTriangleListCalls
    .incbin "xg1-us-image.bin", 0xBBAF4, 0x4

dlabel g_nTrackTwoSidedTriangleListCalls
    .incbin "xg1-us-image.bin", 0xBBAF8, 0x8

dlabel D_80106F00
    .incbin "xg1-us-image.bin", 0xBBB00, 0x60

dlabel D_80106F60
    .incbin "xg1-us-image.bin", 0xBBB60, 0x60

dlabel D_80106FC0
    .incbin "xg1-us-image.bin", 0xBBBC0, 0x60

dlabel D_80107020
    .incbin "xg1-us-image.bin", 0xBBC20, 0x60

dlabel D_80107080
    .incbin "xg1-us-image.bin", 0xBBC80, 0x60

dlabel D_801070E0
    .incbin "xg1-us-image.bin", 0xBBCE0, 0x60

dlabel g_apProceduralHeatPalettes
    .word D_80106F00
    .word D_80106F60
    .word D_80106FC0
    .word D_80107020
    .word D_80107080
    .word D_801070E0

dlabel g_abProceduralHeatIntensityNibbles
    .incbin "xg1-us-image.bin", 0xBBD58, 0x30

dlabel g_adDirectionalQuadSetup
    .incbin "xg1-us-image.bin", 0xBBD88, 0x70

dlabel g_adDirectionalQuadVertices
    .incbin "xg1-us-image.bin", 0xBBDF8, 0x40

dlabel g_nSceneEmitterDepthComparison
    .incbin "xg1-us-image.bin", 0xBBE38, 0x8

dlabel g_adSceneEmitterSetup
    .incbin "xg1-us-image.bin", 0xBBE40, 0x74
    .word D_8014C610
    .incbin "xg1-us-image.bin", 0xBBEB8, 0x34
    .word D_8014C810
    .incbin "xg1-us-image.bin", 0xBBEF0, 0x38

dlabel g_adSceneEmitterInitialVertices
    .incbin "xg1-us-image.bin", 0xBBF28, 0x40

dlabel g_adRacerImpactTransformSetup
    .incbin "xg1-us-image.bin", 0xBBF68, 0x78

dlabel g_adRacerImpactFlashSetup
    .incbin "xg1-us-image.bin", 0xBBFE0, 0x14
    .word D_80148888
    .incbin "xg1-us-image.bin", 0xBBFF8, 0x38

dlabel g_adProtectiveRacerFieldSetup
    .incbin "xg1-us-image.bin", 0xBC030, 0x4
    .word D_80149588
    .incbin "xg1-us-image.bin", 0xBC038, 0x2C
    .word D_80149B88
    .incbin "xg1-us-image.bin", 0xBC068, 0x34
    .word D_80149788
    .incbin "xg1-us-image.bin", 0xBC0A0, 0x50

dlabel g_adAreaDamageRacerFieldSetup
    .incbin "xg1-us-image.bin", 0xBC0F0, 0x4
    .word D_80148B88
    .incbin "xg1-us-image.bin", 0xBC0F8, 0x2C
    .word D_80149188
    .incbin "xg1-us-image.bin", 0xBC128, 0x34
    .word D_80148D88
    .incbin "xg1-us-image.bin", 0xBC160, 0x50

dlabel g_adRacerImpactVehicleParameters
    .incbin "xg1-us-image.bin", 0xBC1B0, 0x4

dlabel D_801075B4
    .incbin "xg1-us-image.bin", 0xBC1B4, 0x4

dlabel D_801075B8
    .incbin "xg1-us-image.bin", 0xBC1B8, 0x4

dlabel D_801075BC
    .incbin "xg1-us-image.bin", 0xBC1BC, 0x4

dlabel D_801075C0
    .incbin "xg1-us-image.bin", 0xBC1C0, 0x4

dlabel D_801075C4
    .incbin "xg1-us-image.bin", 0xBC1C4, 0x4

dlabel D_801075C8
    .incbin "xg1-us-image.bin", 0xBC1C8, 0x4

dlabel D_801075CC
    .incbin "xg1-us-image.bin", 0xBC1CC, 0x224

dlabel g_adAreaExplosionDebrisSetup
    .incbin "xg1-us-image.bin", 0xBC3F0, 0x60

dlabel g_adBeamEmitterFieldSetup
    .incbin "xg1-us-image.bin", 0xBC450, 0x64
    .word D_8014F130
    .incbin "xg1-us-image.bin", 0xBC4B8, 0x8

dlabel g_anRandomRefillWeaponChoices
    .incbin "xg1-us-image.bin", 0xBC4C0, 0x10

dlabel D_801078D0
    .incbin "xg1-us-image.bin", 0xBC4D0, 0x820

dlabel D_801080F0
    .incbin "xg1-us-image.bin", 0xBCCF0, 0x200

dlabel D_801082F0
    .incbin "xg1-us-image.bin", 0xBCEF0, 0x820

dlabel D_80108B10
    .incbin "xg1-us-image.bin", 0xBD710, 0x200

dlabel g_adAreaExplosionSetup
    .incbin "xg1-us-image.bin", 0xBD910, 0x60

dlabel g_adAreaExplosionProjectileMaterial
    .incbin "xg1-us-image.bin", 0xBD970, 0x4
    .word D_8013E4D8
    .incbin "xg1-us-image.bin", 0xBD978, 0x34
    .word D_8013E2D8
    .incbin "xg1-us-image.bin", 0xBD9B0, 0x38

dlabel g_adAreaExplosionBeamMaterial
    .incbin "xg1-us-image.bin", 0xBD9E8, 0x4
    .word D_801082F0
    .incbin "xg1-us-image.bin", 0xBD9F0, 0x34
    .word D_80108B10
    .incbin "xg1-us-image.bin", 0xBDA28, 0x38

dlabel g_adShockwavePulseMaterial
    .incbin "xg1-us-image.bin", 0xBDA60, 0x4
    .word D_801078D0
    .incbin "xg1-us-image.bin", 0xBDA68, 0x34
    .word D_801080F0
    .incbin "xg1-us-image.bin", 0xBDAA0, 0x38

dlabel g_adAreaExplosionDebrisLaunchDirections
    .incbin "xg1-us-image.bin", 0xBDAD8, 0x78

dlabel g_adAreaExplosionDebrisSpin
    .incbin "xg1-us-image.bin", 0xBDB50, 0x78

dlabel g_apAreaExplosionDebrisModels
    .word D_8013B8E0
    .word D_8013B9E8
    .word D_8013BB00
    .word D_8013B8E0
    .word D_8013B9E8
    .word D_8013BB00
    .word D_8013B8E0
    .word D_8013B9E8
    .word D_8013BB00
    .word D_8013B8E0
    .word D_8013B9E8
    .word D_8013BB00
    .word D_8013B8E0
    .incbin "xg1-us-image.bin", 0xBDBFC, 0x4

dlabel g_awSpeedometerGradient
    .incbin "xg1-us-image.bin", 0xBDC00, 0x7E

dlabel D_8010907E
dlabel D_8010907E
    .incbin "xg1-us-image.bin", 0xBDC7E, 0x2

dlabel g_awHudHealthEnergyColors
    .incbin "xg1-us-image.bin", 0xBDC80, 0x60

dlabel g_awSpeedometerBoostPalette
    .incbin "xg1-us-image.bin", 0xBDCE0, 0x20

dlabel g_aabPickupQueuePaletteColors
    .incbin "xg1-us-image.bin", 0xBDD00, 0x40

.align 2

dlabel D_80109140
    .incbin "xg1-us-image.bin", 0xBDD40, 0x4
    /* 32323200 */
.align 2
.align 2
    .incbin "xg1-us-image.bin", 0xBDD44, 0x4
    /* 32323200 */
.align 2

dlabel D_80109148
    .incbin "xg1-us-image.bin", 0xBDD48, 0x10

dlabel g_adTextRaceHudRenderState
    .incbin "xg1-us-image.bin", 0xBDD58, 0x7C
    .word D_80109148
    .incbin "xg1-us-image.bin", 0xBDDD8, 0x4
    .word D_80109140
    .incbin "xg1-us-image.bin", 0xBDDE0, 0x8

dlabel D_801091E8
    .incbin "xg1-us-image.bin", 0xBDDE8, 0x1F0

dlabel D_801093D8
    .incbin "xg1-us-image.bin", 0xBDFD8, 0xB0

dlabel g_adTurnIndicatorModel
    .incbin "xg1-us-image.bin", 0xBE088, 0x4
    .word D_801091E8
    .incbin "xg1-us-image.bin", 0xBE090, 0x5C
    .word D_801093D8
    .incbin "xg1-us-image.bin", 0xBE0F0, 0x4C
    .word g_adTurnIndicatorModel
    .incbin "xg1-us-image.bin", 0xBE140, 0x10

dlabel g_adRaceHudTextureSetup
    .incbin "xg1-us-image.bin", 0xBE150, 0x68

.align 2

dlabel D_801095B8
    .incbin "xg1-us-image.bin", 0xBE1B8, 0x4
    /* 20202000 */
.align 2
.align 2
    .incbin "xg1-us-image.bin", 0xBE1BC, 0x4
    /* 20202000 */
.align 2

dlabel D_801095C0
    .incbin "xg1-us-image.bin", 0xBE1C0, 0x10

dlabel g_adTurnIndicatorSetup
    .incbin "xg1-us-image.bin", 0xBE1D0, 0x24
    .word D_801095C0
    .incbin "xg1-us-image.bin", 0xBE1F8, 0x4
    .word D_801095B8
    .incbin "xg1-us-image.bin", 0xBE200, 0x70

dlabel g_dwFullViewportHudDrawCount
    .incbin "xg1-us-image.bin", 0xBE270, 0x8

dlabel g_adRacerShotBaseSetup
    .incbin "xg1-us-image.bin", 0xBE278, 0x70

dlabel g_adRacerBeamSetup
    .incbin "xg1-us-image.bin", 0xBE2E8, 0x68

dlabel g_adRacerShotImpactSetup
    .incbin "xg1-us-image.bin", 0xBE350, 0x68

dlabel g_adRacerShotLargeMeshSetup
    .incbin "xg1-us-image.bin", 0xBE3B8, 0x4
    .word g_aabCameraBillboardTextures
    .incbin "xg1-us-image.bin", 0xBE3C0, 0x34
    .word g_abCameraBillboardDetailTexture
    .incbin "xg1-us-image.bin", 0xBE3F8, 0x48

dlabel g_adRacerShotSmallMeshSetup
    .incbin "xg1-us-image.bin", 0xBE440, 0x4
    .word D_80139860
    .incbin "xg1-us-image.bin", 0xBE448, 0x34
    .word D_80139A60
    .incbin "xg1-us-image.bin", 0xBE480, 0x48

dlabel D_801098C8
    .incbin "xg1-us-image.bin", 0xBE4C8, 0x4
    .word D_80139C60
    .incbin "xg1-us-image.bin", 0xBE4D0, 0x2C
    .word D_80139C80
    .incbin "xg1-us-image.bin", 0xBE500, 0x38

dlabel D_80109938
    .incbin "xg1-us-image.bin", 0xBE538, 0x4
    .word D_80139E80
    .incbin "xg1-us-image.bin", 0xBE540, 0x2C
    .word D_80139EA0
    .incbin "xg1-us-image.bin", 0xBE570, 0x38

dlabel D_801099A8
    .incbin "xg1-us-image.bin", 0xBE5A8, 0x4
    .word D_8013A0A0
    .incbin "xg1-us-image.bin", 0xBE5B0, 0x2C
    .word D_8013A0C0
    .incbin "xg1-us-image.bin", 0xBE5E0, 0x38

dlabel D_80109A18
    .incbin "xg1-us-image.bin", 0xBE618, 0x4
    .word D_8013A2C0
    .incbin "xg1-us-image.bin", 0xBE620, 0x2C
    .word D_8013A2E0
    .incbin "xg1-us-image.bin", 0xBE650, 0x38

dlabel D_80109A88
    .incbin "xg1-us-image.bin", 0xBE688, 0x4
    .word D_8013A4E0
    .incbin "xg1-us-image.bin", 0xBE690, 0x2C
    .word D_8013A500
    .incbin "xg1-us-image.bin", 0xBE6C0, 0x38

dlabel D_80109AF8
    .incbin "xg1-us-image.bin", 0xBE6F8, 0x4
    .word D_8013A700
    .incbin "xg1-us-image.bin", 0xBE700, 0x2C
    .word D_8013A720
    .incbin "xg1-us-image.bin", 0xBE730, 0x38

dlabel g_apRacerShotImpactTextureSetup
    .word D_801098C8
    .word D_80109938
    .word D_801099A8
    .word D_80109A18
    .word D_80109A88
    .word D_80109AF8

dlabel g_abRacerShotImpactTextureGroups
    .incbin "xg1-us-image.bin", 0xBE780, 0x14

dlabel g_abRacerShotImpactAlpha
    .incbin "xg1-us-image.bin", 0xBE794, 0x14

dlabel g_apRacerShotImpactMeshes
    .word D_8010B380
    .word D_8010B380
    .word D_8010B380
    .word g_adCameraBillboardGeometry
    .word D_8010B340
    .word D_8010B320
    .word D_8010B300
    .word D_8010B2E0
    .word D_8010B2C0
    .word D_8010B2A0
    .word D_8010B280
    .word g_adWeaponImpactQuad
    .word D_8010B240
    .word g_adRacerShotLargeMesh
    .word D_8010B200
    .word D_8010B1E0
    .word g_adRacerShotSmallMesh
    .word D_8010B1A0

dlabel g_adProjectileModelMaterial
    .incbin "xg1-us-image.bin", 0xBE7F0, 0x68

dlabel g_adProjectileTrailSetup
    .incbin "xg1-us-image.bin", 0xBE858, 0x70

dlabel D_80109CC8
    .incbin "xg1-us-image.bin", 0xBE8C8, 0x40

dlabel g_adProjectileHaloQuad
    .incbin "xg1-us-image.bin", 0xBE908, 0x4
    .word D_80109CC8
    .incbin "xg1-us-image.bin", 0xBE910, 0x20

dlabel g_adTrackImpactProjectileTrailMaterial
    .incbin "xg1-us-image.bin", 0xBE930, 0x4
    .word D_801385E8
    .incbin "xg1-us-image.bin", 0xBE938, 0x34
    .word D_80135BE8
    .incbin "xg1-us-image.bin", 0xBE970, 0x38

dlabel g_adHomingProjectileTrailMaterial
    .incbin "xg1-us-image.bin", 0xBE9A8, 0x4
    .word D_801361E8
    .incbin "xg1-us-image.bin", 0xBE9B0, 0x34
    .word D_80135EE8
    .incbin "xg1-us-image.bin", 0xBE9E8, 0x38

dlabel g_adStraightProjectileTrailMaterial
    .incbin "xg1-us-image.bin", 0xBEA20, 0x4
    .word D_80136DE8
    .incbin "xg1-us-image.bin", 0xBEA28, 0x34
    .word D_80135BE8
    .incbin "xg1-us-image.bin", 0xBEA60, 0x38

dlabel g_adFormationProjectileTrailMaterial
    .incbin "xg1-us-image.bin", 0xBEA98, 0x4
    .word D_801379E8
    .incbin "xg1-us-image.bin", 0xBEAA0, 0x34
    .word D_80135BE8
    .incbin "xg1-us-image.bin", 0xBEAD8, 0x38

dlabel g_avWeaponFadingGlowVertices
    .incbin "xg1-us-image.bin", 0xBEB10, 0x80

dlabel D_80109F90
    .incbin "xg1-us-image.bin", 0xBEB90, 0x40

dlabel g_adWeaponGlowQuad
    .incbin "xg1-us-image.bin", 0xBEBD0, 0xC
    .word g_avWeaponFadingGlowVertices
    .incbin "xg1-us-image.bin", 0xBEBE0, 0x10

dlabel g_adWeaponFlareQuad
    .incbin "xg1-us-image.bin", 0xBEBF0, 0xC
    .word D_80109F90
    .incbin "xg1-us-image.bin", 0xBEC00, 0x10

dlabel g_adWeaponRenderSetup
    .incbin "xg1-us-image.bin", 0xBEC10, 0x60

dlabel g_adWeaponGlowSetup
    .incbin "xg1-us-image.bin", 0xBEC70, 0x5C
    .word g_aabCameraBillboardTextures
    .incbin "xg1-us-image.bin", 0xBECD0, 0x34
    .word g_abCameraBillboardDetailTexture
    .incbin "xg1-us-image.bin", 0xBED08, 0x48

dlabel g_adWeaponTwinBeamSetup
    .incbin "xg1-us-image.bin", 0xBED50, 0x5C
    .word D_8012B7E0
    .incbin "xg1-us-image.bin", 0xBEDB0, 0x40

dlabel g_adWeaponReflectionSetup
    .incbin "xg1-us-image.bin", 0xBEDF0, 0x24
    .word g_adExpandingRacerFlashGeometry
    .incbin "xg1-us-image.bin", 0xBEE18, 0xC
    .word D_8012ADE0
    .incbin "xg1-us-image.bin", 0xBEE28, 0x58

dlabel g_adWeaponRotatingReflectionSetup
    .incbin "xg1-us-image.bin", 0xBEE80, 0x14
    .word D_8014D880
    .incbin "xg1-us-image.bin", 0xBEE98, 0x34
    .word D_8014DA80
    .incbin "xg1-us-image.bin", 0xBEED0, 0x58

dlabel g_adWeaponMountConfigurations
    .incbin "xg1-us-image.bin", 0xBEF28, 0x18
    .word g_adWeaponDefaultAttachment

dlabel D_8010A344
    .incbin "xg1-us-image.bin", 0xBEF44, 0x18
    .word g_adWeaponDefaultAttachment

dlabel D_8010A360
    .incbin "xg1-us-image.bin", 0xBEF60, 0x18
    .word g_adWeaponDefaultAttachment

dlabel D_8010A37C
    .incbin "xg1-us-image.bin", 0xBEF7C, 0x18
    .word g_adWeaponDefaultAttachment

dlabel D_8010A398
    .incbin "xg1-us-image.bin", 0xBEF98, 0x18
    .word g_adWeaponDefaultAttachment

dlabel D_8010A3B4
    .incbin "xg1-us-image.bin", 0xBEFB4, 0x18
    .word g_adStraightProjectileModel

dlabel D_8010A3D0
    .incbin "xg1-us-image.bin", 0xBEFD0, 0x18
    .word g_adStraightProjectileModel

dlabel D_8010A3EC
    .incbin "xg1-us-image.bin", 0xBEFEC, 0x18
    .word g_adHomingProjectileModel

dlabel D_8010A408
    .incbin "xg1-us-image.bin", 0xBF008, 0x18
    .word g_adHomingProjectileModel

dlabel D_8010A424
    .incbin "xg1-us-image.bin", 0xBF024, 0x18
    .word g_adHomingProjectileModel

dlabel D_8010A440
    .incbin "xg1-us-image.bin", 0xBF040, 0x18
    .word g_adHomingProjectileModel

dlabel D_8010A45C
    .incbin "xg1-us-image.bin", 0xBF05C, 0x18
    .word g_adHomingProjectileModel

dlabel D_8010A478
    .incbin "xg1-us-image.bin", 0xBF078, 0x18
    .word g_adTrackImpactProjectileModel

dlabel D_8010A494
    .incbin "xg1-us-image.bin", 0xBF094, 0x18
    .word g_adTrackImpactProjectileModel

dlabel D_8010A4B0
    .incbin "xg1-us-image.bin", 0xBF0B0, 0x18
    .word g_adTrackImpactProjectileModel

dlabel D_8010A4CC
    .incbin "xg1-us-image.bin", 0xBF0CC, 0x18
    .word g_adTrackImpactProjectileModel

dlabel D_8010A4E8
    .incbin "xg1-us-image.bin", 0xBF0E8, 0x18
    .word g_adTrackImpactProjectileModel

dlabel D_8010A504
    .incbin "xg1-us-image.bin", 0xBF104, 0x18
    .word g_adFormationProjectileModel

dlabel D_8010A520
    .incbin "xg1-us-image.bin", 0xBF120, 0x18
    .word g_adFormationProjectileModel

dlabel D_8010A53C
    .incbin "xg1-us-image.bin", 0xBF13C, 0x18
    .word g_adFormationProjectileModel

dlabel D_8010A558
    .incbin "xg1-us-image.bin", 0xBF158, 0x18
    .word g_adFormationProjectileModel

dlabel D_8010A574
    .incbin "xg1-us-image.bin", 0xBF174, 0x18
    .word g_adFormationProjectileModel

dlabel D_8010A590
    .incbin "xg1-us-image.bin", 0xBF190, 0x18
    .word g_adWeaponLauncherSlot

dlabel D_8010A5AC
    .incbin "xg1-us-image.bin", 0xBF1AC, 0x18
    .word g_adWeaponLauncherSlot

dlabel D_8010A5C8
    .incbin "xg1-us-image.bin", 0xBF1C8, 0x18
    .word g_adWeaponLauncherSlot

dlabel D_8010A5E4
    .incbin "xg1-us-image.bin", 0xBF1E4, 0x18
    .word g_adWeaponLauncherSlot

dlabel D_8010A600
    .incbin "xg1-us-image.bin", 0xBF200, 0x18
    .word g_adWeaponLauncherSlot

dlabel D_8010A61C
    .incbin "xg1-us-image.bin", 0xBF21C, 0x18
    .word g_adWeaponLauncherSlot

dlabel D_8010A638
    .incbin "xg1-us-image.bin", 0xBF238, 0x18
    .word g_adWeaponLauncherSlot

dlabel D_8010A654
    .incbin "xg1-us-image.bin", 0xBF254, 0x18
    .word g_adWeaponLauncherSlot

dlabel D_8010A670
    .incbin "xg1-us-image.bin", 0xBF270, 0x18
    .word g_adWeaponDefaultAttachment

dlabel D_8010A68C
    .incbin "xg1-us-image.bin", 0xBF28C, 0x18
    .word g_adWeaponDefaultAttachment

dlabel D_8010A6A8
    .incbin "xg1-us-image.bin", 0xBF2A8, 0x18
    .word g_adWeaponDefaultAttachment

dlabel g_apWeaponMountConfigurationsByType
    .word g_adWeaponMountConfigurations
    .word D_8010A344
    .word D_8010A360
    .word D_8010A37C
    .word D_8010A398
    .word D_8010A3B4
    .word D_8010A3D0
    .word D_8010A3EC
    .word D_8010A408
    .word D_8010A424
    .word D_8010A440
    .word D_8010A45C
    .word D_8010A478
    .word D_8010A494
    .word D_8010A4B0
    .word D_8010A4CC
    .word D_8010A4E8
    .word D_8010A504
    .word D_8010A520
    .word D_8010A53C
    .word D_8010A558
    .word D_8010A574
    .word D_8010A590
    .word D_8010A5AC
    .word D_8010A5C8
    .word D_8010A5E4
    .word D_8010A600
    .word D_8010A61C
    .word D_8010A638
    .word D_8010A654
    .word D_8010A670
    .word D_8010A68C
    .word D_8010A68C
    .word D_8010A6A8
    .incbin "xg1-us-image.bin", 0xBF34C, 0xB4

dlabel g_adWeaponHingedGlowPoints
    .incbin "xg1-us-image.bin", 0xBF400, 0x30

dlabel g_adWeaponMovingGlowPoints
    .incbin "xg1-us-image.bin", 0xBF430, 0x70

dlabel g_adWeaponCounterRotatingGlowPoints
    .incbin "xg1-us-image.bin", 0xBF4A0, 0xC0

dlabel g_adWeaponRotatingBeamGlowPoints
    .incbin "xg1-us-image.bin", 0xBF560, 0x30

dlabel g_adWeaponAimedGlowPoints
    .incbin "xg1-us-image.bin", 0xBF590, 0x60

dlabel g_adWeaponScaledArticulatedGlowPoints
    .incbin "xg1-us-image.bin", 0xBF5F0, 0x50

dlabel g_adBallisticProjectileModelSetup
    .incbin "xg1-us-image.bin", 0xBF640, 0x58

dlabel g_adBallisticProjectileTrailSetup
    .incbin "xg1-us-image.bin", 0xBF698, 0x68

dlabel g_adBallisticProjectileTrailTextures
    .incbin "xg1-us-image.bin", 0xBF700, 0x4
    .word D_801408D8
    .incbin "xg1-us-image.bin", 0xBF708, 0x34
    .word D_80135BE8
    .incbin "xg1-us-image.bin", 0xBF740, 0x40

dlabel g_adTripwireEndpointSetup
    .incbin "xg1-us-image.bin", 0xBF780, 0x60

dlabel g_adTripwireBeamSetup
    .incbin "xg1-us-image.bin", 0xBF7E0, 0x34
    .word D_8013FED8
    .incbin "xg1-us-image.bin", 0xBF818, 0x34
    .word D_801406D8
    .incbin "xg1-us-image.bin", 0xBF850, 0x38

dlabel D_8010AC88
    .incbin "xg1-us-image.bin", 0xBF888, 0x40

dlabel g_adRacerShadowSetup
    .incbin "xg1-us-image.bin", 0xBF8C8, 0x64
    .word D_8010AC88
    .incbin "xg1-us-image.bin", 0xBF930, 0x28

dlabel g_apRacerShadowTextures
    .word D_80146960
    .word D_80147160
    .word D_80146560
    .word D_80146D60
    .word D_80146B60
    .word D_80147560
    .word D_80146760
    .word D_80147760
    .word D_80146F60
    .word D_80147360
    .word D_80147960
    .word D_80147960
    .word D_80147960
    .word D_80147960
    .word D_80147B60
    .word D_80147B60
    .word D_80147B60
    .word D_80147D60

dlabel D_8010ADA0
    .incbin "xg1-us-image.bin", 0xBF9A0, 0x40

dlabel D_8010ADE0
    .incbin "xg1-us-image.bin", 0xBF9E0, 0x40

dlabel D_8010AE20
    .incbin "xg1-us-image.bin", 0xBFA20, 0x40

dlabel D_8010AE60
    .incbin "xg1-us-image.bin", 0xBFA60, 0x40

dlabel D_8010AEA0
    .incbin "xg1-us-image.bin", 0xBFAA0, 0x40

dlabel D_8010AEE0
    .incbin "xg1-us-image.bin", 0xBFAE0, 0x40

dlabel D_8010AF20
    .incbin "xg1-us-image.bin", 0xBFB20, 0x40

dlabel D_8010AF60
    .incbin "xg1-us-image.bin", 0xBFB60, 0x40

dlabel D_8010AFA0
    .incbin "xg1-us-image.bin", 0xBFBA0, 0x40

dlabel D_8010AFE0
    .incbin "xg1-us-image.bin", 0xBFBE0, 0x40

dlabel D_8010B020
    .incbin "xg1-us-image.bin", 0xBFC20, 0x40

dlabel D_8010B060
    .incbin "xg1-us-image.bin", 0xBFC60, 0x40

dlabel D_8010B0A0
    .incbin "xg1-us-image.bin", 0xBFCA0, 0x40

dlabel D_8010B0E0
    .incbin "xg1-us-image.bin", 0xBFCE0, 0x40

dlabel D_8010B120
    .incbin "xg1-us-image.bin", 0xBFD20, 0x40

dlabel D_8010B160
    .incbin "xg1-us-image.bin", 0xBFD60, 0x40

dlabel D_8010B1A0
    .incbin "xg1-us-image.bin", 0xBFDA0, 0x4
    .word D_8010ADA0
    .incbin "xg1-us-image.bin", 0xBFDA8, 0x18

dlabel g_adRacerShotSmallMesh
    .incbin "xg1-us-image.bin", 0xBFDC0, 0x4
    .word D_8010ADE0
    .incbin "xg1-us-image.bin", 0xBFDC8, 0x18

dlabel D_8010B1E0
    .incbin "xg1-us-image.bin", 0xBFDE0, 0x4
    .word D_8010AE20
    .incbin "xg1-us-image.bin", 0xBFDE8, 0x18

dlabel D_8010B200
    .incbin "xg1-us-image.bin", 0xBFE00, 0x4
    .word D_8010AE60
    .incbin "xg1-us-image.bin", 0xBFE08, 0x18

dlabel g_adRacerShotLargeMesh
    .incbin "xg1-us-image.bin", 0xBFE20, 0x4
    .word D_8010AEA0
    .incbin "xg1-us-image.bin", 0xBFE28, 0x18

dlabel D_8010B240
    .incbin "xg1-us-image.bin", 0xBFE40, 0x4
    .word D_8010AEE0
    .incbin "xg1-us-image.bin", 0xBFE48, 0x18

dlabel g_adWeaponImpactQuad
    .incbin "xg1-us-image.bin", 0xBFE60, 0x4
    .word D_8010AF20
    .incbin "xg1-us-image.bin", 0xBFE68, 0x18

dlabel D_8010B280
    .incbin "xg1-us-image.bin", 0xBFE80, 0x4
    .word D_8010AF60
    .incbin "xg1-us-image.bin", 0xBFE88, 0x18

dlabel D_8010B2A0
    .incbin "xg1-us-image.bin", 0xBFEA0, 0x4
    .word D_8010AFA0
    .incbin "xg1-us-image.bin", 0xBFEA8, 0x18

dlabel D_8010B2C0
    .incbin "xg1-us-image.bin", 0xBFEC0, 0x4
    .word D_8010AFE0
    .incbin "xg1-us-image.bin", 0xBFEC8, 0x18

dlabel D_8010B2E0
    .incbin "xg1-us-image.bin", 0xBFEE0, 0x4
    .word D_8010B020
    .incbin "xg1-us-image.bin", 0xBFEE8, 0x18

dlabel D_8010B300
    .incbin "xg1-us-image.bin", 0xBFF00, 0x4
    .word D_8010B060
    .incbin "xg1-us-image.bin", 0xBFF08, 0x18

dlabel D_8010B320
    .incbin "xg1-us-image.bin", 0xBFF20, 0x4
    .word D_8010B0A0
    .incbin "xg1-us-image.bin", 0xBFF28, 0x18

dlabel D_8010B340
    .incbin "xg1-us-image.bin", 0xBFF40, 0x4
    .word D_8010B0E0
    .incbin "xg1-us-image.bin", 0xBFF48, 0x18

dlabel g_adCameraBillboardGeometry
    .incbin "xg1-us-image.bin", 0xBFF60, 0x4
    .word D_8010B120
    .incbin "xg1-us-image.bin", 0xBFF68, 0x18

dlabel D_8010B380
    .incbin "xg1-us-image.bin", 0xBFF80, 0x4
    .word D_8010B160
    .incbin "xg1-us-image.bin", 0xBFF88, 0x18

dlabel g_adPortalMembraneSetup
    .incbin "xg1-us-image.bin", 0xBFFA0, 0x58

dlabel g_adPortalMembraneTextureSetup
    .incbin "xg1-us-image.bin", 0xBFFF8, 0x4
    .word D_8014D880
    .incbin "xg1-us-image.bin", 0xC0000, 0x34
    .word D_8014DA80
    .incbin "xg1-us-image.bin", 0xC0038, 0x38

dlabel g_adPortalMembraneTripleRowTriangles
    .incbin "xg1-us-image.bin", 0xC0070, 0x98

dlabel g_adPortalMembraneContinuingRowsTriangles
    .incbin "xg1-us-image.bin", 0xC0108, 0x98

dlabel g_adPortalMembraneFinalRowTriangles
    .incbin "xg1-us-image.bin", 0xC01A0, 0x50

dlabel g_adPortalMembraneSurfaceSetup
    .incbin "xg1-us-image.bin", 0xC01F0, 0x28

dlabel g_sPortalTrackLights
    .incbin "xg1-us-image.bin", 0xC0218, 0x8

dlabel D_8010B620
    .incbin "xg1-us-image.bin", 0xC0220, 0x20

dlabel g_sPortalTeleportExitLights
    .incbin "xg1-us-image.bin", 0xC0240, 0x8

dlabel D_8010B648
    .incbin "xg1-us-image.bin", 0xC0248, 0x20

dlabel g_sPortalTeleportEntryLights
    .incbin "xg1-us-image.bin", 0xC0268, 0x8

dlabel D_8010B670
    .incbin "xg1-us-image.bin", 0xC0270, 0x20

dlabel g_sPortalRecoveryLights
    .incbin "xg1-us-image.bin", 0xC0290, 0x4
    .word D_A0000000

dlabel D_8010B698
    .incbin "xg1-us-image.bin", 0xC0298, 0x20

dlabel g_sScenePlaylistPresentationScreen
    .word InitializeScenePlaylistPresentation
    .word ReleaseScenePlaylistPresentation
    .word UpdateScenePlaylistPresentation
    .word RenderScenePlaylistPresentation
    .incbin "xg1-us-image.bin", 0xC02C8, 0x4

dlabel g_adScenePlaylistAnimations
    .incbin "xg1-us-image.bin", 0xC02CC, 0x8

dlabel D_8010B6D4
    .incbin "xg1-us-image.bin", 0xC02D4, 0xC

dlabel D_8010B6E0
    .incbin "xg1-us-image.bin", 0xC02E0, 0x3C

dlabel D_8010B71C
    .incbin "xg1-us-image.bin", 0xC031C, 0x4

dlabel g_adScenePlaylistSequence
    .incbin "xg1-us-image.bin", 0xC0320, 0xE0

dlabel g_dwFrontendSessionInitializationMarker
    .incbin "xg1-us-image.bin", 0xC0400, 0x4

dlabel g_aabScreenTransitionTileOrder
    .incbin "xg1-us-image.bin", 0xC0404, 0x50

dlabel g_awPlaylistFirstTitle
    .incbin "xg1-us-image.bin", 0xC0454, 0x1C

dlabel g_awPlaylistSecondTitle
    .incbin "xg1-us-image.bin", 0xC0470, 0x28

dlabel g_adTextEntryScreenDescriptor
    .word InitializeTextEntryKeyboard
    .word ReleaseTextEntryKeyboard
    .word UpdateTextEntryDialog
    .word RenderTextEntryDialog
    .incbin "xg1-us-image.bin", 0xC04A8, 0x4

dlabel g_adTextEntryKeyboardEntries
    .word HandleTextEntryCharacterKey
    .incbin "xg1-us-image.bin", 0xC04B0, 0x30
    .word HandleTextEntryCharacterKey
    .incbin "xg1-us-image.bin", 0xC04E4, 0x30
    .word HandleTextEntryCharacterKey
    .incbin "xg1-us-image.bin", 0xC0518, 0x30
    .word HandleTextEntryCharacterKey
    .incbin "xg1-us-image.bin", 0xC054C, 0x30
    .word HandleTextEntryCharacterKey
    .incbin "xg1-us-image.bin", 0xC0580, 0x30
    .word HandleTextEntryCharacterKey
    .incbin "xg1-us-image.bin", 0xC05B4, 0x30
    .word HandleTextEntryCharacterKey
    .incbin "xg1-us-image.bin", 0xC05E8, 0x30
    .word HandleTextEntryCharacterKey
    .incbin "xg1-us-image.bin", 0xC061C, 0x30
    .word HandleTextEntryCharacterKey
    .incbin "xg1-us-image.bin", 0xC0650, 0x30
    .word HandleTextEntryCharacterKey
    .incbin "xg1-us-image.bin", 0xC0684, 0x30
    .word HandleTextEntryCharacterKey
    .incbin "xg1-us-image.bin", 0xC06B8, 0x30
    .word HandleTextEntryCharacterKey
    .incbin "xg1-us-image.bin", 0xC06EC, 0x30
    .word HandleTextEntryCharacterKey
    .incbin "xg1-us-image.bin", 0xC0720, 0x30
    .word HandleTextEntryCharacterKey
    .incbin "xg1-us-image.bin", 0xC0754, 0x30
    .word HandleTextEntryCharacterKey
    .incbin "xg1-us-image.bin", 0xC0788, 0x30
    .word HandleTextEntryCharacterKey
    .incbin "xg1-us-image.bin", 0xC07BC, 0x30
    .word HandleTextEntryCharacterKey
    .incbin "xg1-us-image.bin", 0xC07F0, 0x30
    .word HandleTextEntryCharacterKey
    .incbin "xg1-us-image.bin", 0xC0824, 0x30
    .word HandleTextEntryCharacterKey
    .incbin "xg1-us-image.bin", 0xC0858, 0x30
    .word HandleTextEntryCharacterKey
    .incbin "xg1-us-image.bin", 0xC088C, 0x30
    .word HandleTextEntryCharacterKey
    .incbin "xg1-us-image.bin", 0xC08C0, 0x30
    .word HandleTextEntryCharacterKey
    .incbin "xg1-us-image.bin", 0xC08F4, 0x30
    .word HandleTextEntryCharacterKey
    .incbin "xg1-us-image.bin", 0xC0928, 0x30
    .word HandleTextEntryCharacterKey
    .incbin "xg1-us-image.bin", 0xC095C, 0x30
    .word HandleTextEntryCharacterKey
    .incbin "xg1-us-image.bin", 0xC0990, 0x30
    .word HandleTextEntryCharacterKey
    .incbin "xg1-us-image.bin", 0xC09C4, 0x30
    .word HandleTextEntryCharacterKey
    .incbin "xg1-us-image.bin", 0xC09F8, 0x30
    .word HandleTextEntryCharacterKey
    .incbin "xg1-us-image.bin", 0xC0A2C, 0x30
    .word HandleTextEntryCharacterKey
    .incbin "xg1-us-image.bin", 0xC0A60, 0x30
    .word HandleTextEntryCharacterKey
    .incbin "xg1-us-image.bin", 0xC0A94, 0x30
    .word HandleTextEntryCharacterKey
    .incbin "xg1-us-image.bin", 0xC0AC8, 0x30
    .word HandleTextEntryCharacterKey
    .incbin "xg1-us-image.bin", 0xC0AFC, 0x30
    .word HandleTextEntryCharacterKey
    .incbin "xg1-us-image.bin", 0xC0B30, 0x30
    .word HandleTextEntryCharacterKey
    .incbin "xg1-us-image.bin", 0xC0B64, 0x30
    .word HandleTextEntryCharacterKey
    .incbin "xg1-us-image.bin", 0xC0B98, 0x30
    .word HandleTextEntryCharacterKey
    .incbin "xg1-us-image.bin", 0xC0BCC, 0x30
    .word HandleTextEntryCharacterKey
    .incbin "xg1-us-image.bin", 0xC0C00, 0x30
    .word HandleTextEntryCharacterKey
    .incbin "xg1-us-image.bin", 0xC0C34, 0x30
    .word HandleTextEntryCharacterKey
    .incbin "xg1-us-image.bin", 0xC0C68, 0x30
    .word HandleTextEntryCharacterKey
    .incbin "xg1-us-image.bin", 0xC0C9C, 0x30
    .word HandleTextEntryCharacterKey
    .incbin "xg1-us-image.bin", 0xC0CD0, 0x30
    .word HandleTextEntryCharacterKey
    .incbin "xg1-us-image.bin", 0xC0D04, 0x30
    .word HandleTextEntryCharacterKey
    .incbin "xg1-us-image.bin", 0xC0D38, 0x30
    .word HandleTextEntryCharacterKey
    .incbin "xg1-us-image.bin", 0xC0D6C, 0x30
    .word HandleTextEntryCharacterKey
    .incbin "xg1-us-image.bin", 0xC0DA0, 0x30
    .word HandleTextEntryCharacterKey
    .incbin "xg1-us-image.bin", 0xC0DD4, 0x30
    .word HandleTextEntryCharacterKey
    .incbin "xg1-us-image.bin", 0xC0E08, 0x30
    .word HandleTextEntryCharacterKey
    .incbin "xg1-us-image.bin", 0xC0E3C, 0x30
    .word HandleTextEntryCharacterKey
    .incbin "xg1-us-image.bin", 0xC0E70, 0x30
    .word HandleTextEntryCharacterKey
    .incbin "xg1-us-image.bin", 0xC0EA4, 0x30
    .word HandleTextEntryFieldWidget
    .incbin "xg1-us-image.bin", 0xC0ED8, 0x10

dlabel D_8010C2E8
    .incbin "xg1-us-image.bin", 0xC0EE8, 0x4

dlabel D_8010C2EC
    .incbin "xg1-us-image.bin", 0xC0EEC, 0x50

dlabel g_abTextEntryCharacterPages
    .incbin "xg1-us-image.bin", 0xC0F3C, 0x64

dlabel g_awTextEntryCharacterVariants
    .incbin "xg1-us-image.bin", 0xC0FA0, 0xB4

dlabel g_pTextEntryDestination
    .incbin "xg1-us-image.bin", 0xC1054, 0x4

dlabel g_nTextEntryCharacterPage
    .incbin "xg1-us-image.bin", 0xC1058, 0x4

dlabel g_adCheatCodeNames
    .word D_8009E0E0
    .word D_8009E0D8
    .word D_8009E0D0
    .word D_8009E0C4
    .word D_8009E0BC
    .word D_8009E0B4
    .word D_8009E0AC
    .word D_8009E0A0
    .word D_8009E098
    .word D_8009E090
    .word D_8009E088
    .word D_8009E080
    .word D_8009E078
    .word D_8009E070
    .word D_8009E068
    .word D_8009E060
    .incbin "xg1-us-image.bin", 0xC109C, 0x4

dlabel g_sRaceModeSelectionScreen
    .word InitializeRaceModeSelectionMenu
    .word ReleaseRaceModeSelectionMenu
    .word UpdateRaceModeSelectionMenu
    .word RenderRaceModeSelectionMenu
    .incbin "xg1-us-image.bin", 0xC10B0, 0x4

dlabel g_abRaceModeCategories
    .incbin "xg1-us-image.bin", 0xC10B4, 0x10

dlabel g_abRaceModeItemPositions
    .incbin "xg1-us-image.bin", 0xC10C4, 0x10

dlabel g_adRaceModeSelectionMenuEntries
    .word HandleModeCategoryMenuItem
    .incbin "xg1-us-image.bin", 0xC10D8, 0x10

dlabel D_8010C4E8
    .incbin "xg1-us-image.bin", 0xC10E8, 0x20
    .word HandleModeCategoryMenuItem
    .incbin "xg1-us-image.bin", 0xC110C, 0x30
    .word HandleModeCategoryMenuItem
    .incbin "xg1-us-image.bin", 0xC1140, 0x30
    .word HandleModeCategoryMenuItem
    .incbin "xg1-us-image.bin", 0xC1174, 0x30
    .word HandleRaceModeMenuItem
    .incbin "xg1-us-image.bin", 0xC11A8, 0x30
    .word HandleRaceModeMenuItem
    .incbin "xg1-us-image.bin", 0xC11DC, 0x30
    .word HandleRaceModeMenuItem
    .incbin "xg1-us-image.bin", 0xC1210, 0x30
    .word HandleRaceModeMenuItem
    .incbin "xg1-us-image.bin", 0xC1244, 0x30
    .word HandleRaceModeMenuItem
    .incbin "xg1-us-image.bin", 0xC1278, 0x30
    .word HandleRaceModeMenuItem
    .incbin "xg1-us-image.bin", 0xC12AC, 0x30
    .word HandleRaceModeMenuItem
    .incbin "xg1-us-image.bin", 0xC12E0, 0x30
    .word HandleRaceModeMenuItem
    .incbin "xg1-us-image.bin", 0xC1314, 0x30
    .word HandleRaceModeMenuItem
    .incbin "xg1-us-image.bin", 0xC1348, 0x30
    .word HandleRaceModeMenuItem
    .incbin "xg1-us-image.bin", 0xC137C, 0x30
    .word HandleRaceModeMenuItem
    .incbin "xg1-us-image.bin", 0xC13B0, 0x30
    .word HandleRaceModeMenuItem
    .incbin "xg1-us-image.bin", 0xC13E4, 0x30
    .word HandleRaceDifficultyMenuItem
    .incbin "xg1-us-image.bin", 0xC1418, 0x30
    .word HandleRaceDifficultyMenuItem
    .incbin "xg1-us-image.bin", 0xC144C, 0x30
    .word HandleRaceDifficultyMenuItem
    .incbin "xg1-us-image.bin", 0xC1480, 0x64

dlabel g_anModeCategoryRestingX
    .incbin "xg1-us-image.bin", 0xC14E4, 0x10

dlabel g_anModeCategoryRestingY
    .incbin "xg1-us-image.bin", 0xC14F4, 0x10

dlabel D_8010C904
    .incbin "xg1-us-image.bin", 0xC1504, 0x40

dlabel D_8010C944
    .incbin "xg1-us-image.bin", 0xC1544, 0x60

dlabel D_8010C9A4
    .incbin "xg1-us-image.bin", 0xC15A4, 0x80

dlabel D_8010CA24
    .incbin "xg1-us-image.bin", 0xC1624, 0x80

dlabel g_apModeCategoryDecorations
    .word D_8010C904
    .word D_8010C944
    .word D_8010C9A4
    .word D_8010CA24
    .incbin "xg1-us-image.bin", 0xC16B4, 0x4

dlabel g_sTrackSelectionScreen
    .word InitializeTrackSelectionMenu
    .word ReleaseTrackSelectionMenu
    .word UpdateTrackSelectionMenu
    .word RenderTrackSelectionMenu
    .incbin "xg1-us-image.bin", 0xC16C8, 0x4

dlabel g_nTrackSelectionAdvanceRaceMode
    .incbin "xg1-us-image.bin", 0xC16CC, 0x4

dlabel g_adTrackSelectionMenuEntries
    .word HandleTrackCategoryMenuItem
    .incbin "xg1-us-image.bin", 0xC16D4, 0x10

dlabel D_8010CAE4
    .incbin "xg1-us-image.bin", 0xC16E4, 0x20
    .word HandleTrackCategoryMenuItem
    .incbin "xg1-us-image.bin", 0xC1708, 0x30
    .word HandleTrackCategoryMenuItem
    .incbin "xg1-us-image.bin", 0xC173C, 0x30
    .word HandleTrackCategoryMenuItem
    .incbin "xg1-us-image.bin", 0xC1770, 0x30
    .word HandleTrackSelectionItem
    .incbin "xg1-us-image.bin", 0xC17A4, 0x30
    .word HandleTrackSelectionItem
    .incbin "xg1-us-image.bin", 0xC17D8, 0x30
    .word HandleTrackSelectionItem
    .incbin "xg1-us-image.bin", 0xC180C, 0x30
    .word HandleTrackSelectionItem
    .incbin "xg1-us-image.bin", 0xC1840, 0x30
    .word HandleTrackSelectionItem
    .incbin "xg1-us-image.bin", 0xC1874, 0x30
    .word HandleTrackSelectionItem
    .incbin "xg1-us-image.bin", 0xC18A8, 0x30
    .word HandleTrackSelectionItem
    .incbin "xg1-us-image.bin", 0xC18DC, 0x30
    .word HandleTrackSelectionItem
    .incbin "xg1-us-image.bin", 0xC1910, 0x30
    .word HandleTrackSelectionItem
    .incbin "xg1-us-image.bin", 0xC1944, 0x30
    .word HandleTrackSelectionItem
    .incbin "xg1-us-image.bin", 0xC1978, 0x30
    .word HandleTrackSelectionItem
    .incbin "xg1-us-image.bin", 0xC19AC, 0x30
    .word HandleTrackSelectionItem
    .incbin "xg1-us-image.bin", 0xC19E0, 0x30

dlabel D_8010CE10
    .word HandleTrackSelectionItem
    .incbin "xg1-us-image.bin", 0xC1A14, 0x64

dlabel g_aanVehicleSelectionStatistics
    .incbin "xg1-us-image.bin", 0xC1A78, 0xC8

dlabel g_anSelectionStatisticsClassTextOffsets
    .incbin "xg1-us-image.bin", 0xC1B40, 0x28

dlabel g_anVehicleSelectionSingleLayout
    .incbin "xg1-us-image.bin", 0xC1B68, 0x10

dlabel g_anVehicleSelectionHorizontalLayout
    .incbin "xg1-us-image.bin", 0xC1B78, 0x20

dlabel g_anVehicleSelectionVerticalLayout
    .incbin "xg1-us-image.bin", 0xC1B98, 0x20

dlabel g_anVehicleSelectionThreeQuadrantsLayout
    .incbin "xg1-us-image.bin", 0xC1BB8, 0x30

dlabel g_anVehicleSelectionThreeVerticalLayout
    .incbin "xg1-us-image.bin", 0xC1BE8, 0x30

dlabel g_anVehicleSelectionThreeHorizontalLayout
    .incbin "xg1-us-image.bin", 0xC1C18, 0x30

dlabel g_anVehicleSelectionFourLayout
    .incbin "xg1-us-image.bin", 0xC1C48, 0x40

dlabel g_abSelectionStatisticsLabelFrames
    .incbin "xg1-us-image.bin", 0xC1D80, 0x8

dlabel g_apSelectionStatisticsVehicleNames
    .word D_8009E558
    .word D_8009E550
    .word D_8009E548
    .word D_8009E540
    .word D_8009E538
    .word D_8009E530
    .word D_8009E528
    .word D_8009E51C
    .word D_8009E514
    .word D_8009E50C

dlabel g_adControllerSettingsTextIds
    .incbin "xg1-us-image.bin", 0xC1DB0, 0x2C

dlabel g_sVehicleSelectionScreen
    .word InitializeVehicleSelectionScreen
    .word ReleaseVehicleSelectionScreen
    .word UpdateVehicleSelectionScreen
    .word RenderVehicleSelectionScreen
    .incbin "xg1-us-image.bin", 0xC1DEC, 0x4

dlabel g_sPostRaceResultsScreen
    .word InitializePostRaceResultsScreen
    .word ReleasePostRaceResultsScreen
    .word UpdatePostRaceResultsScreen
    .word RenderPostRaceResultsScreen
    .incbin "xg1-us-image.bin", 0xC1E00, 0x4

dlabel g_adPostRaceResultsMenuEntries
    .word HandleMenuTextButtonEvent

dlabel D_8010D208
    .incbin "xg1-us-image.bin", 0xC1E08, 0x18

dlabel D_8010D220
    .incbin "xg1-us-image.bin", 0xC1E20, 0xA

dlabel D_8010D22A
dlabel D_8010D22A
    .incbin "xg1-us-image.bin", 0xC1E2A, 0xE
    .word HandleMenuTextButtonEvent

dlabel D_8010D23C
    .incbin "xg1-us-image.bin", 0xC1E3C, 0x18

dlabel D_8010D254
    .incbin "xg1-us-image.bin", 0xC1E54, 0xA

dlabel D_8010D25E
dlabel D_8010D25E
    .incbin "xg1-us-image.bin", 0xC1E5E, 0xE
    .word HandleMenuTextButtonEvent

dlabel D_8010D270
    .incbin "xg1-us-image.bin", 0xC1E70, 0x18

dlabel D_8010D288
    .incbin "xg1-us-image.bin", 0xC1E88, 0xA

dlabel D_8010D292
dlabel D_8010D292
    .incbin "xg1-us-image.bin", 0xC1E92, 0x46

dlabel g_sResultsModelLights
    .incbin "xg1-us-image.bin", 0xC1ED8, 0x8

dlabel D_8010D2E0
    .incbin "xg1-us-image.bin", 0xC1EE0, 0x10

dlabel g_sResultOutcomePresentationScreen
    .word InitializeResultOutcomePresentation
    .word ReleaseResultOutcomePresentation
    .word UpdateResultOutcomePresentation
    .word RenderResultOutcomePresentation
    .incbin "xg1-us-image.bin", 0xC1F00, 0x4

dlabel g_sResultNotificationPresentationScreen
    .word InitializeResultNotificationPresentation
    .word ReleaseResultNotificationPresentation
    .word UpdateResultNotificationPresentation
    .word RenderResultNotificationPresentation
    .incbin "xg1-us-image.bin", 0xC1F14, 0x4

dlabel g_sTournamentResultsScreen
    .word InitializeTournamentResultsScreen
    .word ReleaseTournamentResultsScreen
    .word UpdateTournamentResultsScreen
    .word RenderTournamentResultsScreen
    .incbin "xg1-us-image.bin", 0xC1F28, 0x8

dlabel g_adFramebufferTileTransitions
    .incbin "xg1-us-image.bin", 0xC1F30, 0x4
    .word BuildFramebufferFoldTransform
    .word SetFramebufferFoldFade
    .incbin "xg1-us-image.bin", 0xC1F3C, 0x10
    .word PrepareFramebufferScatterFade
    .word RenderScatteredFramebufferTile
    .incbin "xg1-us-image.bin", 0xC1F54, 0x18

dlabel g_pFramebufferTileTransition
    .incbin "xg1-us-image.bin", 0xC1F6C, 0x4

dlabel g_nStandaloneAnimationTickDivider
    .incbin "xg1-us-image.bin", 0xC1F70, 0x8

dlabel g_sTournamentRosterScreen
    .word InitializeTournamentRosterScreen
    .word ReleaseTournamentRosterScreen
    .word UpdateTournamentRosterScreen
    .word RenderTournamentRosterScreen
    .incbin "xg1-us-image.bin", 0xC1F88, 0x4

dlabel D_8010D38C
    .incbin "xg1-us-image.bin", 0xC1F8C, 0x10

dlabel g_adTournamentRosterMenuEntries
    .word HandleMenuTextButtonEvent
    .incbin "xg1-us-image.bin", 0xC1FA0, 0x22

dlabel D_8010D3C2
dlabel D_8010D3C2
    .incbin "xg1-us-image.bin", 0xC1FC2, 0xE
    .word HandleMenuTextButtonEvent
    .incbin "xg1-us-image.bin", 0xC1FD4, 0x22

dlabel D_8010D3F6
dlabel D_8010D3F6
    .incbin "xg1-us-image.bin", 0xC1FF6, 0xE
    .word HandleMenuTextButtonEvent
    .incbin "xg1-us-image.bin", 0xC2008, 0x22

dlabel D_8010D42A
dlabel D_8010D42A
    .incbin "xg1-us-image.bin", 0xC202A, 0xE
    .word HandleMenuCyclingChoiceEvent
    .incbin "xg1-us-image.bin", 0xC203C, 0x10

dlabel D_8010D44C
    .incbin "xg1-us-image.bin", 0xC204C, 0x8
    .word D_8010D38C
    .incbin "xg1-us-image.bin", 0xC2058, 0x2

dlabel D_8010D45A
dlabel D_8010D45A
    .incbin "xg1-us-image.bin", 0xC205A, 0x12
    .word HandleMenuTextButtonEvent
    .incbin "xg1-us-image.bin", 0xC2070, 0x22

dlabel D_8010D492
dlabel D_8010D492
    .incbin "xg1-us-image.bin", 0xC2092, 0xE
    .word HandleMenuTextButtonEvent
    .incbin "xg1-us-image.bin", 0xC20A4, 0x64

dlabel g_adTournamentRosterEntrantEntries
    .word HandleTournamentRosterEntryEvent
    .incbin "xg1-us-image.bin", 0xC210C, 0x30
    .word HandleTournamentRosterEntryEvent
    .incbin "xg1-us-image.bin", 0xC2140, 0x30
    .word HandleTournamentRosterEntryEvent
    .incbin "xg1-us-image.bin", 0xC2174, 0x30
    .word HandleTournamentRosterEntryEvent
    .incbin "xg1-us-image.bin", 0xC21A8, 0x30
    .word HandleTournamentRosterEntryEvent
    .incbin "xg1-us-image.bin", 0xC21DC, 0x30
    .word HandleTournamentRosterEntryEvent
    .incbin "xg1-us-image.bin", 0xC2210, 0x30
    .word HandleTournamentRosterEntryEvent
    .incbin "xg1-us-image.bin", 0xC2244, 0x30
    .word HandleTournamentRosterEntryEvent
    .incbin "xg1-us-image.bin", 0xC2278, 0x30
    .word HandleTournamentRosterEntryEvent
    .incbin "xg1-us-image.bin", 0xC22AC, 0x30
    .word HandleTournamentRosterEntryEvent
    .incbin "xg1-us-image.bin", 0xC22E0, 0x30
    .word HandleTournamentRosterEntryEvent
    .incbin "xg1-us-image.bin", 0xC2314, 0x30
    .word HandleTournamentRosterEntryEvent
    .incbin "xg1-us-image.bin", 0xC2348, 0x30
    .word HandleTournamentRosterEntryEvent
    .incbin "xg1-us-image.bin", 0xC237C, 0x30
    .word HandleTournamentRosterEntryEvent
    .incbin "xg1-us-image.bin", 0xC23B0, 0x30
    .word HandleTournamentRosterEntryEvent
    .incbin "xg1-us-image.bin", 0xC23E4, 0x30
    .word HandleTournamentRosterEntryEvent
    .incbin "xg1-us-image.bin", 0xC2418, 0x64

dlabel g_sTournamentBracketScreen
    .word InitializeTournamentBracketScreen
    .word ReleaseTournamentBracketScreen
    .word UpdateTournamentBracketScreenInput
    .word RenderTournamentBracketScreen
    .incbin "xg1-us-image.bin", 0xC248C, 0x4

dlabel g_pTournamentBracketReturnScreen
    .incbin "xg1-us-image.bin", 0xC2490, 0x4

dlabel g_anTournamentBracketChildOffsets
    .incbin "xg1-us-image.bin", 0xC2494, 0x14

dlabel g_adTournamentBracketBackgroundLights
    .incbin "xg1-us-image.bin", 0xC24A8, 0x8

dlabel D_8010D8B0
    .incbin "xg1-us-image.bin", 0xC24B0, 0x20

dlabel g_adExpandingRacerFlashMaterial
    .incbin "xg1-us-image.bin", 0xC24D0, 0x60

dlabel g_adRacerScreenFlashSetup
    .incbin "xg1-us-image.bin", 0xC2530, 0x58

dlabel g_abRacerScreenFlashColors
    .incbin "xg1-us-image.bin", 0xC2588, 0x1

dlabel D_8010D989
dlabel D_8010D989
    .incbin "xg1-us-image.bin", 0xC2589, 0x1

dlabel D_8010D98A
dlabel D_8010D98A
    .incbin "xg1-us-image.bin", 0xC258A, 0x1

dlabel D_8010D98B
dlabel D_8010D98B
    .incbin "xg1-us-image.bin", 0xC258B, 0xD

dlabel g_adCollisionTrailSetup
    .incbin "xg1-us-image.bin", 0xC2598, 0x68

dlabel g_adCollisionTrailMaterial
    .incbin "xg1-us-image.bin", 0xC2600, 0x4
    .word D_8013ECD8
    .incbin "xg1-us-image.bin", 0xC2608, 0x34
    .word D_8013F4D8
    .incbin "xg1-us-image.bin", 0xC2640, 0x40

dlabel g_adProjectileTrailBatchTriangles
    .incbin "xg1-us-image.bin", 0xC2680, 0xB0

dlabel g_adProjectileTrailFinalTriangles
    .incbin "xg1-us-image.bin", 0xC2730, 0x20

dlabel g_adSceneAnimationModelResources
    .incbin "xg1-us-image.bin", 0xC2750, 0x8

dlabel D_8010DB58
    .incbin "xg1-us-image.bin", 0xC2758, 0x8

dlabel D_8010DB60
    .incbin "xg1-us-image.bin", 0xC2760, 0x8

dlabel D_8010DB68
    .incbin "xg1-us-image.bin", 0xC2768, 0x8

dlabel D_8010DB70
    .incbin "xg1-us-image.bin", 0xC2770, 0x8

dlabel D_8010DB78
    .incbin "xg1-us-image.bin", 0xC2778, 0x8

dlabel D_8010DB80
    .incbin "xg1-us-image.bin", 0xC2780, 0x8

dlabel D_8010DB88
    .incbin "xg1-us-image.bin", 0xC2788, 0x8

dlabel D_8010DB90
    .incbin "xg1-us-image.bin", 0xC2790, 0x8

dlabel D_8010DB98
    .incbin "xg1-us-image.bin", 0xC2798, 0x8

dlabel D_8010DBA0
    .incbin "xg1-us-image.bin", 0xC27A0, 0x8

dlabel D_8010DBA8
    .incbin "xg1-us-image.bin", 0xC27A8, 0x8

dlabel D_8010DBB0
    .incbin "xg1-us-image.bin", 0xC27B0, 0x8

dlabel D_8010DBB8
    .incbin "xg1-us-image.bin", 0xC27B8, 0x8

dlabel D_8010DBC0
    .incbin "xg1-us-image.bin", 0xC27C0, 0x8

dlabel g_nSceneAnimationSelectedModel
    .incbin "xg1-us-image.bin", 0xC27C8, 0x4

dlabel g_nSceneAnimationCheatCodeIndex
    .incbin "xg1-us-image.bin", 0xC27CC, 0x4

dlabel g_pSceneAnimationBackgroundRenderer
    .incbin "xg1-us-image.bin", 0xC27D0, 0x4

dlabel g_nSceneAnimationWorldCoordinatesEnabled
    .incbin "xg1-us-image.bin", 0xC27D4, 0x4

dlabel g_adSceneAnimationScrollingQuadVertices
    .incbin "xg1-us-image.bin", 0xC27D8, 0x40

dlabel g_adSceneAnimationScrollingQuadSettings
    .incbin "xg1-us-image.bin", 0xC2818, 0x18

dlabel D_8010DC30
    .incbin "xg1-us-image.bin", 0xC2830, 0x40

dlabel g_adSceneAnimationScrollingMeshDisplayList
    .incbin "xg1-us-image.bin", 0xC2870, 0x3C
    .word D_8010DC30
    .incbin "xg1-us-image.bin", 0xC28B0, 0x18

dlabel g_adRotatingCollisionBeamBaseMaterial
    .incbin "xg1-us-image.bin", 0xC28C8, 0x68

dlabel D_8010DD30
    .incbin "xg1-us-image.bin", 0xC2930, 0x80

dlabel g_adRotatingCollisionBeamFlare
    .incbin "xg1-us-image.bin", 0xC29B0, 0xC
    .word D_8010DD30
    .incbin "xg1-us-image.bin", 0xC29C0, 0x20

dlabel D_8010DDE0
    .incbin "xg1-us-image.bin", 0xC29E0, 0x40

dlabel g_adRotatingCollisionBeamMesh
    .incbin "xg1-us-image.bin", 0xC2A20, 0x3C
    .word D_8013FED8
    .incbin "xg1-us-image.bin", 0xC2A60, 0x34
    .word D_801406D8
    .incbin "xg1-us-image.bin", 0xC2A98, 0x34
    .word D_8010DDE0
    .incbin "xg1-us-image.bin", 0xC2AD0, 0x18

dlabel g_adSpeedSiphonSetup
    .incbin "xg1-us-image.bin", 0xC2AE8, 0x60

dlabel g_adSpeedSiphonBodyTexture
    .incbin "xg1-us-image.bin", 0xC2B48, 0x4
    .word D_8014CFD0
    .incbin "xg1-us-image.bin", 0xC2B50, 0x38

dlabel g_adSpeedSiphonCoreTexture
    .incbin "xg1-us-image.bin", 0xC2B88, 0x4
    .word D_8014CDD0
    .incbin "xg1-us-image.bin", 0xC2B90, 0x38

dlabel g_adGuidedProjectileMaterial
    .incbin "xg1-us-image.bin", 0xC2BC8, 0x60

dlabel g_adLensFlareHaloVertices
    .incbin "xg1-us-image.bin", 0xC2C28, 0x40

dlabel g_adLensFlareDepthExpansion
    .incbin "xg1-us-image.bin", 0xC2C68, 0x40

dlabel g_sDefaultReusableLensFlarePlacement
    .incbin "xg1-us-image.bin", 0xC2CA8, 0x20

dlabel D_8010E0C8
    .incbin "xg1-us-image.bin", 0xC2CC8, 0x40

dlabel g_adIntermittentTrackFlashDisplayList
    .incbin "xg1-us-image.bin", 0xC2D08, 0x64
    .word D_801511F8
    .incbin "xg1-us-image.bin", 0xC2D70, 0x34
    .word D_8010E0C8
    .incbin "xg1-us-image.bin", 0xC2DA8, 0x28

dlabel g_nTrackFlashCreationSequence
    .incbin "xg1-us-image.bin", 0xC2DD0, 0x8

dlabel g_adRacerTriangleParticleMaterial
    .incbin "xg1-us-image.bin", 0xC2DD8, 0x6C
    .word D_801414D8
    .incbin "xg1-us-image.bin", 0xC2E48, 0x38

dlabel g_aRacerTriangleParticleColors
    .incbin "xg1-us-image.bin", 0xC2E80, 0x40

dlabel g_adCameraBillboardSetup
    .incbin "xg1-us-image.bin", 0xC2EC0, 0x70

dlabel g_adAnimatedParticleFrames
    .incbin "xg1-us-image.bin", 0xC2F30, 0x200

dlabel g_adAnimatedParticleSetup
    .incbin "xg1-us-image.bin", 0xC3130, 0x68

dlabel g_adLitTrackPropSetup
    .incbin "xg1-us-image.bin", 0xC3198, 0x68

dlabel g_nSwayPropCreationSequence
    .incbin "xg1-us-image.bin", 0xC3200, 0x8

dlabel D_8010E608
    .incbin "xg1-us-image.bin", 0xC3208, 0x800

dlabel D_8010EE08
    .incbin "xg1-us-image.bin", 0xC3A08, 0x800

dlabel g_adSpinningTrackEffectSetup
    .incbin "xg1-us-image.bin", 0xC4208, 0x6C
    .word D_8010E608
    .incbin "xg1-us-image.bin", 0xC4278, 0x34
    .word D_8010EE08
    .incbin "xg1-us-image.bin", 0xC42B0, 0x38

dlabel g_adScrollingDecorationSetup
    .incbin "xg1-us-image.bin", 0xC42E8, 0x74
    .word D_8014C210
    .incbin "xg1-us-image.bin", 0xC4360, 0x34
    .word D_8014C410
    .incbin "xg1-us-image.bin", 0xC4398, 0x38

dlabel D_8010F7D0
    .incbin "xg1-us-image.bin", 0xC43D0, 0x800

dlabel D_8010FFD0
    .incbin "xg1-us-image.bin", 0xC4BD0, 0x200

dlabel g_pSharedScorePickupArtwork
    .incbin "xg1-us-image.bin", 0xC4DD0, 0x8

dlabel g_adScorePickupArtworkSetup
    .incbin "xg1-us-image.bin", 0xC4DD8, 0x64
    .word D_8010F7D0
    .incbin "xg1-us-image.bin", 0xC4E40, 0x34
    .word D_8010FFD0
    .incbin "xg1-us-image.bin", 0xC4E78, 0x30

dlabel D_801102A8
    .incbin "xg1-us-image.bin", 0xC4EA8, 0x40

dlabel D_801102E8
    .incbin "xg1-us-image.bin", 0xC4EE8, 0x40

dlabel D_80110328
    .incbin "xg1-us-image.bin", 0xC4F28, 0x40

dlabel D_80110368
    .incbin "xg1-us-image.bin", 0xC4F68, 0x40

dlabel D_801103A8
    .incbin "xg1-us-image.bin", 0xC4FA8, 0x40

dlabel D_801103E8
    .incbin "xg1-us-image.bin", 0xC4FE8, 0x80

dlabel D_80110468
    .incbin "xg1-us-image.bin", 0xC5068, 0x4
    .word D_801102A8
    .incbin "xg1-us-image.bin", 0xC5070, 0x18

dlabel D_80110488
    .incbin "xg1-us-image.bin", 0xC5088, 0x4
    .word D_801102E8
    .incbin "xg1-us-image.bin", 0xC5090, 0x18

dlabel D_801104A8
    .incbin "xg1-us-image.bin", 0xC50A8, 0x4
    .word D_80110328
    .incbin "xg1-us-image.bin", 0xC50B0, 0x18

dlabel D_801104C8
    .incbin "xg1-us-image.bin", 0xC50C8, 0x4
    .word D_80110368
    .incbin "xg1-us-image.bin", 0xC50D0, 0x18

dlabel D_801104E8
    .incbin "xg1-us-image.bin", 0xC50E8, 0x4
    .word D_801103A8
    .incbin "xg1-us-image.bin", 0xC50F0, 0x18

dlabel D_80110508
    .incbin "xg1-us-image.bin", 0xC5108, 0x4
    .word D_801103E8
    .incbin "xg1-us-image.bin", 0xC5110, 0x40

dlabel D_80110550
    .incbin "xg1-us-image.bin", 0xC5150, 0x800

dlabel g_adScrollingTrackEffectSetup
    .incbin "xg1-us-image.bin", 0xC5950, 0x64
    .word D_80110550
    .incbin "xg1-us-image.bin", 0xC59B8, 0x34
    .word D_80110550
    .incbin "xg1-us-image.bin", 0xC59F0, 0x34

dlabel g_apScrollingTrackEffectGeometry
    .incbin "xg1-us-image.bin", 0xC5A24, 0x4
    .word D_80110468
    .word D_80110488
    .word D_801104A8
    .word D_801104C8
    .word D_801104E8
    .word D_80110508

dlabel g_asScrollingTrackEffectColors
    .incbin "xg1-us-image.bin", 0xC5A40, 0x1

dlabel D_80110E41
dlabel D_80110E41
    .incbin "xg1-us-image.bin", 0xC5A41, 0x1

dlabel D_80110E42
dlabel D_80110E42
    .incbin "xg1-us-image.bin", 0xC5A42, 0x2

dlabel D_80110E44
    .incbin "xg1-us-image.bin", 0xC5A44, 0x1

dlabel D_80110E45
dlabel D_80110E45
    .incbin "xg1-us-image.bin", 0xC5A45, 0x1

dlabel D_80110E46
dlabel D_80110E46
    .incbin "xg1-us-image.bin", 0xC5A46, 0x2A

dlabel D_80110E70
    .incbin "xg1-us-image.bin", 0xC5A70, 0x800

dlabel g_adRacerContactEffectSetup
    .incbin "xg1-us-image.bin", 0xC6270, 0x5C
    .word D_80110E70
    .incbin "xg1-us-image.bin", 0xC62D0, 0x38

dlabel D_80111708
    .incbin "xg1-us-image.bin", 0xC6308, 0x40

dlabel g_adRacerContactEffectGeometry
    .incbin "xg1-us-image.bin", 0xC6348, 0x4
    .word D_80111708
    .incbin "xg1-us-image.bin", 0xC6350, 0x18

dlabel D_80111768
    .incbin "xg1-us-image.bin", 0xC6368, 0x120

dlabel D_80111888
    .incbin "xg1-us-image.bin", 0xC6488, 0x200

dlabel D_80111A88
    .incbin "xg1-us-image.bin", 0xC6688, 0x280

dlabel D_80111D08
    .incbin "xg1-us-image.bin", 0xC6908, 0x20

.align 2

dlabel D_80111D28
    .incbin "xg1-us-image.bin", 0xC6928, 0x3F1
    /* 4949494949494949494949494949494949494949494949494949494949494949494949494949494944494444454545454544444444494944484848484848484848484848484848484848484848484848484848484848484848484848484848484848484841414141414848484848484B484848485048485050505050484848505050505050505050505048485050505050505050505050484848484848484848484848484850504B48484848504848485050504B4B504B504B4B4B4B4B4B505050504B4B504B4B4B4B4B4B4B504B4B4B504B504B4B4B4B48484848484850484848484848484848484B59595959595959595959595959595959595959595959595959595959595959595959595555594B484848484850485048484848484848484B59595959595959595959595959595959595959595959595959595959595959595959595555554B485048484850505048484848484848484B59595968515151515151515151515151515151515151515151515151515151515959595955554B484848504848485048484848484848484B59595951515151515151515151515151515151515151515151515151515151515151595955554B484848484848484841414148484141414B59595959596868686868686868686868686868685151515151515151516868686859595955554B41484148414848483F493F41413F3F3F4859595959595959595959595959595959595959595959595959595959595959595959595959594B414141414141414145454949494949494943434343494949434349494943434949494349434343434343434343434949494343434343423F3F3F3F49493F4949455E4D4D4D4D4D4D4D45454545454545454545454545454545454545454545454545454545454545454545454545454545454D5A5A5A5E455E636D6D63636363635B5A5A5A5A5A5A5A5A5A5A5A5A5A5A5A5A5A5A5A5A5A5A5E5A5A5A5A5A5E5A5A5A5A5A5A5A5A5A5A5B636D7575644D5E6D75747474747474747575757575757575757575757575757571717171716D6D6D6D6D716D6D6D6D717171717175757574747878786D5F577071747878787A7A7A7A7A7A7A7A7A7A7A7A7A7A7A7A7A7A7A7A7A7A7A7A7A7A7A7A7A7A7A7A7A7A7A7A7A7A7A7A7A7A7A7A7A78746D626270706D7474747474747474747474747474747474747474747474747474747474747474747474747474747474747474747474746D707062626262626262626262626262626262626262626262626262626262626262626262626262626262626262626262626262626262625F5F5F5C5F5F5F5F5F5F5F5F5F5F5F5F5F5F5F5F5F5F5F5F5F5F5F5F5F5F5F5F5F5F5F5F5F5F5F5F5F5F5F5F5F5F5F5F5F5F5F5F5F5F5F5F5F5F5C5C00000000 */
.align 2
.align 2
    .incbin "xg1-us-image.bin", 0xC6D1C, 0x1
    /* 00000000 */
.align 2
.align 2
    .incbin "xg1-us-image.bin", 0xC6D20, 0x1
    /* 00000000 */
.align 2
.align 2
    .incbin "xg1-us-image.bin", 0xC6D24, 0x1
    /* 00000000 */
.align 2
.align 2
    .incbin "xg1-us-image.bin", 0xC6D28, 0x1
    /* 00000000 */
.align 2
.align 2
    .incbin "xg1-us-image.bin", 0xC6D2C, 0x1
    /* 00000000 */
.align 2
.align 2
    .incbin "xg1-us-image.bin", 0xC6D30, 0x1
    /* 00000000 */
.align 2
.align 2
    .incbin "xg1-us-image.bin", 0xC6D34, 0x1
    /* 00000000 */
.align 2
.align 2
    .incbin "xg1-us-image.bin", 0xC6D38, 0x1
    /* 00000000 */
.align 2
.align 2
    .incbin "xg1-us-image.bin", 0xC6D3C, 0x1
    /* 00000000 */
.align 2
.align 2
    .incbin "xg1-us-image.bin", 0xC6D40, 0x1
    /* 00000000 */
.align 2
.align 2
    .incbin "xg1-us-image.bin", 0xC6D44, 0x1
    /* 00000000 */
.align 2
.align 2
    .incbin "xg1-us-image.bin", 0xC6D48, 0x1
    /* 00000000 */
.align 2
.align 2
    .incbin "xg1-us-image.bin", 0xC6D4C, 0x1
    /* 00000000 */
.align 2
.align 2
    .incbin "xg1-us-image.bin", 0xC6D50, 0x1
    /* 00000000 */
.align 2
.align 2
    .incbin "xg1-us-image.bin", 0xC6D54, 0x1
    /* 00000000 */
.align 2
.align 2
    .incbin "xg1-us-image.bin", 0xC6D58, 0x1
    /* 00000000 */
.align 2
.align 2
    .incbin "xg1-us-image.bin", 0xC6D5C, 0x1
    /* 00000000 */
.align 2
.align 2
    .incbin "xg1-us-image.bin", 0xC6D60, 0x1
    /* 00000000 */
.align 2
.align 2
    .incbin "xg1-us-image.bin", 0xC6D64, 0x1
    /* 00000000 */
.align 2
.align 2
    .incbin "xg1-us-image.bin", 0xC6D68, 0x1
    /* 00000000 */
.align 2
.align 2
    .incbin "xg1-us-image.bin", 0xC6D6C, 0x1
    /* 00000000 */
.align 2
.align 2
    .incbin "xg1-us-image.bin", 0xC6D70, 0x1
    /* 00000000 */
.align 2
.align 2
    .incbin "xg1-us-image.bin", 0xC6D74, 0x1
    /* 00000000 */
.align 2
.align 2
    .incbin "xg1-us-image.bin", 0xC6D78, 0x1
    /* 00000000 */
.align 2
.align 2
    .incbin "xg1-us-image.bin", 0xC6D7C, 0x1
    /* 00000000 */
.align 2
.align 2
    .incbin "xg1-us-image.bin", 0xC6D80, 0x1
    /* 00000000 */
.align 2
.align 2
    .incbin "xg1-us-image.bin", 0xC6D84, 0x1
    /* 00000000 */
.align 2

dlabel D_80112188
    .incbin "xg1-us-image.bin", 0xC6D88, 0x400

dlabel D_80112588
    .incbin "xg1-us-image.bin", 0xC7188, 0x280

dlabel D_80112808
    .incbin "xg1-us-image.bin", 0xC7408, 0x20

dlabel D_80112828
    .incbin "xg1-us-image.bin", 0xC7428, 0x1E0

dlabel D_80112A08
    .incbin "xg1-us-image.bin", 0xC7608, 0x170

dlabel D_80112B78
    .incbin "xg1-us-image.bin", 0xC7778, 0x400

dlabel D_80112F78
    .incbin "xg1-us-image.bin", 0xC7B78, 0x400

dlabel D_80113378
    .incbin "xg1-us-image.bin", 0xC7F78, 0x200

dlabel g_adWeaponRadialBody
    .incbin "xg1-us-image.bin", 0xC8178, 0x4
    .word D_80111768
    .incbin "xg1-us-image.bin", 0xC8180, 0x14
    .word D_80111D08
    .incbin "xg1-us-image.bin", 0xC8198, 0x2C
    .word D_80111A88
    .incbin "xg1-us-image.bin", 0xC81C8, 0x3C
    .word D_80111888
    .incbin "xg1-us-image.bin", 0xC8208, 0x2C
    .word D_80111D28
    .incbin "xg1-us-image.bin", 0xC8238, 0x64
    .word D_80112188
    .incbin "xg1-us-image.bin", 0xC82A0, 0x3C
    .word D_80112808
    .incbin "xg1-us-image.bin", 0xC82E0, 0x2C
    .word D_80112588
    .incbin "xg1-us-image.bin", 0xC8310, 0x58

dlabel g_adWeaponRadialBase
    .incbin "xg1-us-image.bin", 0xC8368, 0x4
    .word D_80112828
    .incbin "xg1-us-image.bin", 0xC8370, 0x14
    .word D_80111888
    .incbin "xg1-us-image.bin", 0xC8388, 0x2C
    .word D_80112B78
    .incbin "xg1-us-image.bin", 0xC83B8, 0x64
    .word D_80111D08
    .incbin "xg1-us-image.bin", 0xC8420, 0x2C
    .word D_80111A88
    .incbin "xg1-us-image.bin", 0xC8450, 0x64
    .word D_80111888
    .incbin "xg1-us-image.bin", 0xC84B8, 0x2C
    .word D_80111D28
    .incbin "xg1-us-image.bin", 0xC84E8, 0x74
    .word D_80112A08
    .incbin "xg1-us-image.bin", 0xC8560, 0x14
    .word D_80112F78
    .incbin "xg1-us-image.bin", 0xC8578, 0x4C
    .word D_80112188
    .incbin "xg1-us-image.bin", 0xC85C8, 0x38

dlabel g_adWeaponRadialArm
    .incbin "xg1-us-image.bin", 0xC8600, 0x4
    .word D_80113378
    .incbin "xg1-us-image.bin", 0xC8608, 0x14
    .word D_80111888
    .incbin "xg1-us-image.bin", 0xC8620, 0x2C
    .word D_80112B78
    .incbin "xg1-us-image.bin", 0xC8650, 0x3C
    .word D_80111D08
    .incbin "xg1-us-image.bin", 0xC8690, 0x2C
    .word D_80111A88
    .incbin "xg1-us-image.bin", 0xC86C0, 0x6C
    .word D_80112808
    .incbin "xg1-us-image.bin", 0xC8730, 0x2C
    .word D_80112588
    .incbin "xg1-us-image.bin", 0xC8760, 0x80

dlabel D_80113BE0
    .incbin "xg1-us-image.bin", 0xC87E0, 0x1E0

dlabel D_80113DC0
    .incbin "xg1-us-image.bin", 0xC89C0, 0x180

dlabel D_80113F40
    .incbin "xg1-us-image.bin", 0xC8B40, 0x400

dlabel D_80114340
    .incbin "xg1-us-image.bin", 0xC8F40, 0x200

dlabel D_80114540
    .incbin "xg1-us-image.bin", 0xC9140, 0x200

dlabel D_80114740
    .incbin "xg1-us-image.bin", 0xC9340, 0x200

dlabel D_80114940
    .incbin "xg1-us-image.bin", 0xC9540, 0x200

dlabel g_adWeaponArticulatedBody
    .incbin "xg1-us-image.bin", 0xC9740, 0x4
    .word D_80113BE0
    .incbin "xg1-us-image.bin", 0xC9748, 0x14
    .word D_80111888
    .incbin "xg1-us-image.bin", 0xC9760, 0x2C
    .word D_80113F40
    .incbin "xg1-us-image.bin", 0xC9790, 0x54
    .word D_80112B78
    .incbin "xg1-us-image.bin", 0xC97E8, 0x44
    .word D_80111D08
    .incbin "xg1-us-image.bin", 0xC9830, 0x2C
    .word D_80111A88
    .incbin "xg1-us-image.bin", 0xC9860, 0x4C
    .word D_80113DC0
    .incbin "xg1-us-image.bin", 0xC98B0, 0xC
    .word D_80111888
    .incbin "xg1-us-image.bin", 0xC98C0, 0x2C
    .word D_80111D28
    .incbin "xg1-us-image.bin", 0xC98F0, 0x44
    .word D_80112808
    .incbin "xg1-us-image.bin", 0xC9938, 0x2C
    .word D_80112588
    .incbin "xg1-us-image.bin", 0xC9968, 0x50

dlabel g_adWeaponNegativeBase
    .incbin "xg1-us-image.bin", 0xC99B8, 0x4
    .word D_80114340
    .incbin "xg1-us-image.bin", 0xC99C0, 0x14
    .word D_80111888
    .incbin "xg1-us-image.bin", 0xC99D8, 0x2C
    .word D_80113F40
    .incbin "xg1-us-image.bin", 0xC9A08, 0x44
    .word D_80111D08
    .incbin "xg1-us-image.bin", 0xC9A50, 0x2C
    .word D_80111A88
    .incbin "xg1-us-image.bin", 0xC9A80, 0x5C
    .word D_80112808
    .incbin "xg1-us-image.bin", 0xC9AE0, 0x2C
    .word D_80112588
    .incbin "xg1-us-image.bin", 0xC9B10, 0x40

dlabel g_adWeaponNegativeTip
    .incbin "xg1-us-image.bin", 0xC9B50, 0x4
    .word D_80114540
    .incbin "xg1-us-image.bin", 0xC9B58, 0x14
    .word D_80111888
    .incbin "xg1-us-image.bin", 0xC9B70, 0x2C
    .word D_80112B78
    .incbin "xg1-us-image.bin", 0xC9BA0, 0x44
    .word D_80112808
    .incbin "xg1-us-image.bin", 0xC9BE8, 0x2C
    .word D_80112588
    .incbin "xg1-us-image.bin", 0xC9C18, 0xB0

dlabel g_adWeaponPositiveBase
    .incbin "xg1-us-image.bin", 0xC9CC8, 0x4
    .word D_80114740
    .incbin "xg1-us-image.bin", 0xC9CD0, 0x14
    .word D_80111888
    .incbin "xg1-us-image.bin", 0xC9CE8, 0x2C
    .word D_80113F40
    .incbin "xg1-us-image.bin", 0xC9D18, 0x44
    .word D_80112808
    .incbin "xg1-us-image.bin", 0xC9D60, 0x2C
    .word D_80112588
    .incbin "xg1-us-image.bin", 0xC9D90, 0x68

dlabel g_adWeaponPositiveTip
    .incbin "xg1-us-image.bin", 0xC9DF8, 0x4
    .word D_80114940
    .incbin "xg1-us-image.bin", 0xC9E00, 0x14
    .word D_80111888
    .incbin "xg1-us-image.bin", 0xC9E18, 0x2C
    .word D_80112B78
    .incbin "xg1-us-image.bin", 0xC9E48, 0x44
    .word D_80112808
    .incbin "xg1-us-image.bin", 0xC9E90, 0x2C
    .word D_80112588
    .incbin "xg1-us-image.bin", 0xC9EC0, 0xB0

dlabel D_80115370
    .incbin "xg1-us-image.bin", 0xC9F70, 0x1A0

dlabel D_80115510
    .incbin "xg1-us-image.bin", 0xCA110, 0x1A0

dlabel g_adExpandingRacerFlashGeometry
    .incbin "xg1-us-image.bin", 0xCA2B0, 0x4
    .word D_80115370
    .incbin "xg1-us-image.bin", 0xCA2B8, 0xD0

dlabel g_adWeaponReflectiveAttachment
    .incbin "xg1-us-image.bin", 0xCA388, 0x4
    .word D_80115510
    .incbin "xg1-us-image.bin", 0xCA390, 0xD8

dlabel D_80115868
    .incbin "xg1-us-image.bin", 0xCA468, 0x200

dlabel D_80115A68
    .incbin "xg1-us-image.bin", 0xCA668, 0x200

dlabel D_80115C68
    .incbin "xg1-us-image.bin", 0xCA868, 0xB0

dlabel D_80115D18
    .incbin "xg1-us-image.bin", 0xCA918, 0x80

dlabel D_80115D98
    .incbin "xg1-us-image.bin", 0xCA998, 0x200

dlabel D_80115F98
    .incbin "xg1-us-image.bin", 0xCAB98, 0x20

dlabel g_adWeaponTwinBody
    .incbin "xg1-us-image.bin", 0xCABB8, 0x4
    .word D_80115868
    .incbin "xg1-us-image.bin", 0xCABC0, 0x14
    .word D_80111888
    .incbin "xg1-us-image.bin", 0xCABD8, 0x2C
    .word D_80112B78
    .incbin "xg1-us-image.bin", 0xCAC08, 0x54
    .word D_80111D08
    .incbin "xg1-us-image.bin", 0xCAC60, 0x2C
    .word D_80111A88
    .incbin "xg1-us-image.bin", 0xCAC90, 0x114
    .word D_80111888
    .incbin "xg1-us-image.bin", 0xCADA8, 0x2C
    .word D_80111D28
    .incbin "xg1-us-image.bin", 0xCADD8, 0xD4
    .word D_80112F78
    .incbin "xg1-us-image.bin", 0xCAEB0, 0x74
    .word D_80112188
    .incbin "xg1-us-image.bin", 0xCAF28, 0x94
    .word D_80115A68
    .incbin "xg1-us-image.bin", 0xCAFC0, 0x3C
    .word D_80112808
    .incbin "xg1-us-image.bin", 0xCB000, 0x2C
    .word D_80112588
    .incbin "xg1-us-image.bin", 0xCB030, 0x84
    .word D_80115C68
    .incbin "xg1-us-image.bin", 0xCB0B8, 0x48

dlabel g_adWeaponTwinBeam
    .incbin "xg1-us-image.bin", 0xCB100, 0x4
    .word D_80115D18
    .incbin "xg1-us-image.bin", 0xCB108, 0x20

dlabel D_80116528
    .incbin "xg1-us-image.bin", 0xCB128, 0x120

dlabel D_80116648
    .incbin "xg1-us-image.bin", 0xCB248, 0x120

dlabel D_80116768
    .incbin "xg1-us-image.bin", 0xCB368, 0x120

dlabel D_80116888
    .incbin "xg1-us-image.bin", 0xCB488, 0x120

dlabel D_801169A8
    .incbin "xg1-us-image.bin", 0xCB5A8, 0x120

dlabel D_80116AC8
    .incbin "xg1-us-image.bin", 0xCB6C8, 0x100

dlabel D_80116BC8
    .incbin "xg1-us-image.bin", 0xCB7C8, 0x100

dlabel D_80116CC8
    .incbin "xg1-us-image.bin", 0xCB8C8, 0x100

dlabel D_80116DC8
    .incbin "xg1-us-image.bin", 0xCB9C8, 0x100

dlabel D_80116EC8
    .incbin "xg1-us-image.bin", 0xCBAC8, 0x100

dlabel D_80116FC8
    .incbin "xg1-us-image.bin", 0xCBBC8, 0x100

dlabel g_adWeaponBurstFirstModel
    .incbin "xg1-us-image.bin", 0xCBCC8, 0x4
    .word D_80116528
    .incbin "xg1-us-image.bin", 0xCBCD0, 0xC
    .word D_80116AC8
    .incbin "xg1-us-image.bin", 0xCBCE0, 0x34
    .word D_80116DC8
    .incbin "xg1-us-image.bin", 0xCBD18, 0x74
    .word D_80116BC8
    .incbin "xg1-us-image.bin", 0xCBD90, 0x34
    .word D_80116EC8
    .incbin "xg1-us-image.bin", 0xCBDC8, 0xA8

dlabel g_adWeaponBurstSecondModel
    .incbin "xg1-us-image.bin", 0xCBE70, 0x4
    .word D_80116648
    .incbin "xg1-us-image.bin", 0xCBE78, 0xC
    .word D_80116AC8
    .incbin "xg1-us-image.bin", 0xCBE88, 0x34
    .word D_80116DC8
    .incbin "xg1-us-image.bin", 0xCBEC0, 0x44
    .word D_80116BC8
    .incbin "xg1-us-image.bin", 0xCBF08, 0x34
    .word D_80116EC8
    .incbin "xg1-us-image.bin", 0xCBF40, 0x94
    .word D_80116CC8
    .incbin "xg1-us-image.bin", 0xCBFD8, 0x34
    .word D_80116FC8
    .incbin "xg1-us-image.bin", 0xCC010, 0x78

dlabel g_adWeaponBurstThirdModel
    .incbin "xg1-us-image.bin", 0xCC088, 0x4
    .word D_80116768
    .incbin "xg1-us-image.bin", 0xCC090, 0xC
    .word D_80116AC8
    .incbin "xg1-us-image.bin", 0xCC0A0, 0x34
    .word D_80116DC8
    .incbin "xg1-us-image.bin", 0xCC0D8, 0x44
    .word D_80116BC8
    .incbin "xg1-us-image.bin", 0xCC120, 0x34
    .word D_80116EC8
    .incbin "xg1-us-image.bin", 0xCC158, 0xAC
    .word D_80116CC8
    .incbin "xg1-us-image.bin", 0xCC208, 0x34
    .word D_80116FC8
    .incbin "xg1-us-image.bin", 0xCC240, 0x60

dlabel g_adWeaponBurstFourthModel
    .incbin "xg1-us-image.bin", 0xCC2A0, 0x4
    .word D_80116888
    .incbin "xg1-us-image.bin", 0xCC2A8, 0xC
    .word D_80116BC8
    .incbin "xg1-us-image.bin", 0xCC2B8, 0x34
    .word D_80116EC8
    .incbin "xg1-us-image.bin", 0xCC2F0, 0xE8

dlabel g_adWeaponBurstFifthModel
    .incbin "xg1-us-image.bin", 0xCC3D8, 0x4
    .word D_801169A8
    .incbin "xg1-us-image.bin", 0xCC3E0, 0xC
    .word D_80116AC8
    .incbin "xg1-us-image.bin", 0xCC3F0, 0x34
    .word D_80116DC8
    .incbin "xg1-us-image.bin", 0xCC428, 0x44
    .word D_80116BC8
    .incbin "xg1-us-image.bin", 0xCC470, 0x34
    .word D_80116EC8
    .incbin "xg1-us-image.bin", 0xCC4A8, 0xAC
    .word D_80116CC8
    .incbin "xg1-us-image.bin", 0xCC558, 0x34
    .word D_80116FC8
    .incbin "xg1-us-image.bin", 0xCC590, 0x60

dlabel D_801179F0
    .incbin "xg1-us-image.bin", 0xCC5F0, 0x1F0

dlabel D_80117BE0
    .incbin "xg1-us-image.bin", 0xCC7E0, 0x200

dlabel D_80117DE0
    .incbin "xg1-us-image.bin", 0xCC9E0, 0x20

dlabel D_80117E00
    .incbin "xg1-us-image.bin", 0xCCA00, 0x400

dlabel D_80118200
    .incbin "xg1-us-image.bin", 0xCCE00, 0x400

dlabel D_80118600
    .incbin "xg1-us-image.bin", 0xCD200, 0x1E0

dlabel D_801187E0
    .incbin "xg1-us-image.bin", 0xCD3E0, 0x460

dlabel D_80118C40
    .incbin "xg1-us-image.bin", 0xCD840, 0x460

dlabel D_801190A0
    .incbin "xg1-us-image.bin", 0xCDCA0, 0x1E0

dlabel D_80119280
    .incbin "xg1-us-image.bin", 0xCDE80, 0x1B0

dlabel D_80119430
    .incbin "xg1-us-image.bin", 0xCE030, 0x400

dlabel D_80119830
    .incbin "xg1-us-image.bin", 0xCE430, 0x200

dlabel D_80119A30
    .incbin "xg1-us-image.bin", 0xCE630, 0xC0

dlabel D_80119AF0
    .incbin "xg1-us-image.bin", 0xCE6F0, 0x500

dlabel D_80119FF0
    .incbin "xg1-us-image.bin", 0xCEBF0, 0x100

dlabel g_adWeaponLauncherSlot
    .incbin "xg1-us-image.bin", 0xCECF0, 0x4
    .word D_801179F0
    .incbin "xg1-us-image.bin", 0xCECF8, 0x14
    .word D_80111888
    .incbin "xg1-us-image.bin", 0xCED10, 0x2C
    .word D_80112B78
    .incbin "xg1-us-image.bin", 0xCED40, 0x6C
    .word D_80117DE0
    .incbin "xg1-us-image.bin", 0xCEDB0, 0x2C
    .word D_80117BE0
    .incbin "xg1-us-image.bin", 0xCEDE0, 0xDC
    .word D_80111888
    .incbin "xg1-us-image.bin", 0xCEEC0, 0x2C
    .word D_80117E00
    .incbin "xg1-us-image.bin", 0xCEEF0, 0xAC
    .word D_80118200
    .incbin "xg1-us-image.bin", 0xCEFA0, 0x198

dlabel g_adWeaponLauncherLeftCover
    .incbin "xg1-us-image.bin", 0xCF138, 0x4
    .word D_80118600
    .incbin "xg1-us-image.bin", 0xCF140, 0x14
    .word D_80115F98
    .incbin "xg1-us-image.bin", 0xCF158, 0x2C
    .word D_80115D98
    .incbin "xg1-us-image.bin", 0xCF188, 0x94
    .word D_80111888
    .incbin "xg1-us-image.bin", 0xCF220, 0x2C
    .word D_801187E0
    .incbin "xg1-us-image.bin", 0xCF250, 0xC4
    .word D_80118C40
    .incbin "xg1-us-image.bin", 0xCF318, 0xB0

dlabel g_adWeaponLauncherRightCover
    .incbin "xg1-us-image.bin", 0xCF3C8, 0x4
    .word D_801190A0
    .incbin "xg1-us-image.bin", 0xCF3D0, 0x14
    .word D_80115F98
    .incbin "xg1-us-image.bin", 0xCF3E8, 0x2C
    .word D_80115D98
    .incbin "xg1-us-image.bin", 0xCF418, 0x9C
    .word D_80111888
    .incbin "xg1-us-image.bin", 0xCF4B8, 0x2C
    .word D_801187E0
    .incbin "xg1-us-image.bin", 0xCF4E8, 0xCC
    .word D_80118C40
    .incbin "xg1-us-image.bin", 0xCF5B8, 0xB0

dlabel g_adWeaponLauncherHousing
    .incbin "xg1-us-image.bin", 0xCF668, 0x4
    .word D_80119280
    .incbin "xg1-us-image.bin", 0xCF670, 0x14
    .word D_80111888
    .incbin "xg1-us-image.bin", 0xCF688, 0x2C
    .word D_80112B78
    .incbin "xg1-us-image.bin", 0xCF6B8, 0x44
    .word D_80112F78
    .incbin "xg1-us-image.bin", 0xCF700, 0x54
    .word D_80119430
    .incbin "xg1-us-image.bin", 0xCF758, 0x150

dlabel g_adWeaponLauncherBase
    .incbin "xg1-us-image.bin", 0xCF8A8, 0x4
    .word D_80119830
    .incbin "xg1-us-image.bin", 0xCF8B0, 0x14
    .word D_80111D08
    .incbin "xg1-us-image.bin", 0xCF8C8, 0x2C
    .word D_80111A88
    .incbin "xg1-us-image.bin", 0xCF8F8, 0x84
    .word D_80112808
    .incbin "xg1-us-image.bin", 0xCF980, 0x2C
    .word D_80112588
    .incbin "xg1-us-image.bin", 0xCF9B0, 0x74
    .word D_80119A30
    .incbin "xg1-us-image.bin", 0xCFA28, 0x14
    .word D_80111888
    .incbin "xg1-us-image.bin", 0xCFA40, 0x2C
    .word D_80119430
    .incbin "xg1-us-image.bin", 0xCFA70, 0x68

dlabel g_adWeaponLauncherCoverDetail
    .incbin "xg1-us-image.bin", 0xCFAD8, 0x4
    .word D_80119AF0
    .incbin "xg1-us-image.bin", 0xCFAE0, 0xD8

dlabel g_adWeaponLauncherCoverEffect
    .incbin "xg1-us-image.bin", 0xCFBB8, 0x4
    .word D_80119FF0
    .incbin "xg1-us-image.bin", 0xCFBC0, 0xD8

dlabel D_8011B098
    .incbin "xg1-us-image.bin", 0xCFC98, 0x190

dlabel D_8011B228
    .incbin "xg1-us-image.bin", 0xCFE28, 0x400

dlabel D_8011B628
    .incbin "xg1-us-image.bin", 0xD0228, 0x1E0

dlabel D_8011B808
    .incbin "xg1-us-image.bin", 0xD0408, 0x1A0

dlabel D_8011B9A8
    .incbin "xg1-us-image.bin", 0xD05A8, 0x200

dlabel D_8011BBA8
    .incbin "xg1-us-image.bin", 0xD07A8, 0x200

dlabel D_8011BDA8
    .incbin "xg1-us-image.bin", 0xD09A8, 0x100

dlabel D_8011BEA8
    .incbin "xg1-us-image.bin", 0xD0AA8, 0x400

dlabel D_8011C2A8
    .incbin "xg1-us-image.bin", 0xD0EA8, 0x400

dlabel D_8011C6A8
    .incbin "xg1-us-image.bin", 0xD12A8, 0x100

dlabel g_adWeaponHingedBody
    .incbin "xg1-us-image.bin", 0xD13A8, 0x4
    .word D_8011B098
    .incbin "xg1-us-image.bin", 0xD13B0, 0x14
    .word D_80111D08
    .incbin "xg1-us-image.bin", 0xD13C8, 0x2C
    .word D_80111A88
    .incbin "xg1-us-image.bin", 0xD13F8, 0x11C
    .word D_80111888
    .incbin "xg1-us-image.bin", 0xD1518, 0x2C
    .word D_8011B228
    .incbin "xg1-us-image.bin", 0xD1548, 0xE0

dlabel g_adWeaponHingedYawMount
    .incbin "xg1-us-image.bin", 0xD1628, 0x4
    .word D_8011B628
    .incbin "xg1-us-image.bin", 0xD1630, 0x14
    .word D_80111888
    .incbin "xg1-us-image.bin", 0xD1648, 0x2C
    .word D_80112B78
    .incbin "xg1-us-image.bin", 0xD1678, 0x4C
    .word D_80112188
    .incbin "xg1-us-image.bin", 0xD16C8, 0x34
    .word D_801187E0
    .incbin "xg1-us-image.bin", 0xD1700, 0x54
    .word D_8011B808
    .incbin "xg1-us-image.bin", 0xD1758, 0x44
    .word D_80118C40
    .incbin "xg1-us-image.bin", 0xD17A0, 0x60

dlabel g_adWeaponHingedBase
    .incbin "xg1-us-image.bin", 0xD1800, 0x4
    .word D_8011B9A8
    .incbin "xg1-us-image.bin", 0xD1808, 0x14
    .word D_80111888
    .incbin "xg1-us-image.bin", 0xD1820, 0x2C
    .word D_80113F40
    .incbin "xg1-us-image.bin", 0xD1850, 0x44
    .word D_80111D08
    .incbin "xg1-us-image.bin", 0xD1898, 0x2C
    .word D_80111A88
    .incbin "xg1-us-image.bin", 0xD18C8, 0x4C
    .word D_80111888
    .incbin "xg1-us-image.bin", 0xD1918, 0x2C
    .word D_80111D28
    .incbin "xg1-us-image.bin", 0xD1948, 0x44
    .word D_80112808
    .incbin "xg1-us-image.bin", 0xD1990, 0x2C
    .word D_80112588
    .incbin "xg1-us-image.bin", 0xD19C0, 0x40

dlabel g_adWeaponHingedTip
    .incbin "xg1-us-image.bin", 0xD1A00, 0x4
    .word D_8011BBA8
    .incbin "xg1-us-image.bin", 0xD1A08, 0x14
    .word D_80111888
    .incbin "xg1-us-image.bin", 0xD1A20, 0x2C
    .word D_80112B78
    .incbin "xg1-us-image.bin", 0xD1A50, 0x3C
    .word D_80111D08
    .incbin "xg1-us-image.bin", 0xD1A90, 0x2C
    .word D_80111A88
    .incbin "xg1-us-image.bin", 0xD1AC0, 0x44
    .word D_80111888
    .incbin "xg1-us-image.bin", 0xD1B08, 0x2C
    .word D_80111D28
    .incbin "xg1-us-image.bin", 0xD1B38, 0x8C
    .word D_80112808
    .incbin "xg1-us-image.bin", 0xD1BC8, 0x2C
    .word D_80112588
    .incbin "xg1-us-image.bin", 0xD1BF8, 0x3C
    .word D_80111888
    .incbin "xg1-us-image.bin", 0xD1C38, 0x2C
    .word D_80118C40
    .incbin "xg1-us-image.bin", 0xD1C68, 0x50

dlabel g_adWeaponHingedAttachment
    .incbin "xg1-us-image.bin", 0xD1CB8, 0x4
    .word D_8011BDA8
    .incbin "xg1-us-image.bin", 0xD1CC0, 0x14
    .word D_80115F98
    .incbin "xg1-us-image.bin", 0xD1CD8, 0x2C
    .word D_80115D98
    .incbin "xg1-us-image.bin", 0xD1D08, 0x3C
    .word D_80111888
    .incbin "xg1-us-image.bin", 0xD1D48, 0x2C
    .word D_8011B228
    .incbin "xg1-us-image.bin", 0xD1D78, 0x64
    .word D_8011BEA8
    .incbin "xg1-us-image.bin", 0xD1DE0, 0xA4
    .word D_8011C2A8
    .incbin "xg1-us-image.bin", 0xD1E88, 0x48

dlabel g_adWeaponHingedAttachmentDetail
    .incbin "xg1-us-image.bin", 0xD1ED0, 0x4
    .word D_8011C6A8
    .incbin "xg1-us-image.bin", 0xD1ED8, 0x14
    .word D_80115F98
    .incbin "xg1-us-image.bin", 0xD1EF0, 0x2C
    .word D_80115D98
    .incbin "xg1-us-image.bin", 0xD1F20, 0x3C
    .word D_80111888
    .incbin "xg1-us-image.bin", 0xD1F60, 0x2C
    .word D_8011B228
    .incbin "xg1-us-image.bin", 0xD1F90, 0x5C
    .word D_8011BEA8
    .incbin "xg1-us-image.bin", 0xD1FF0, 0xA4
    .word D_8011C2A8
    .incbin "xg1-us-image.bin", 0xD2098, 0x48

dlabel D_8011D4E0
    .incbin "xg1-us-image.bin", 0xD20E0, 0x200

dlabel D_8011D6E0
    .incbin "xg1-us-image.bin", 0xD22E0, 0x180

dlabel D_8011D860
    .incbin "xg1-us-image.bin", 0xD2460, 0x1F0

dlabel D_8011DA50
    .incbin "xg1-us-image.bin", 0xD2650, 0x1F0

dlabel g_adWeaponRotatingBody
    .incbin "xg1-us-image.bin", 0xD2840, 0x4
    .word D_8011D4E0
    .incbin "xg1-us-image.bin", 0xD2848, 0x14
    .word D_80111888
    .incbin "xg1-us-image.bin", 0xD2860, 0x2C
    .word D_80112B78
    .incbin "xg1-us-image.bin", 0xD2890, 0x44
    .word D_80111D08
    .incbin "xg1-us-image.bin", 0xD28D8, 0x2C
    .word D_80111A88
    .incbin "xg1-us-image.bin", 0xD2908, 0x54
    .word D_80111888
    .incbin "xg1-us-image.bin", 0xD2960, 0x2C
    .word D_801187E0
    .incbin "xg1-us-image.bin", 0xD2990, 0x44
    .word D_8011D6E0
    .incbin "xg1-us-image.bin", 0xD29D8, 0x14
    .word D_80118C40
    .incbin "xg1-us-image.bin", 0xD29F0, 0xA0

dlabel g_adWeaponRotatingSurface
    .incbin "xg1-us-image.bin", 0xD2A90, 0x4
    .word D_8011D860
    .incbin "xg1-us-image.bin", 0xD2A98, 0xB0

dlabel g_adWeaponRotatingDetail
    .incbin "xg1-us-image.bin", 0xD2B48, 0x4
    .word D_8011DA50
    .incbin "xg1-us-image.bin", 0xD2B50, 0xB0

dlabel D_8011E000
    .incbin "xg1-us-image.bin", 0xD2C00, 0x1E0

dlabel D_8011E1E0
    .incbin "xg1-us-image.bin", 0xD2DE0, 0x1F0

dlabel D_8011E3D0
    .incbin "xg1-us-image.bin", 0xD2FD0, 0x200

dlabel g_adWeaponMovingGlowBody
    .incbin "xg1-us-image.bin", 0xD31D0, 0x4
    .word D_8011E000
    .incbin "xg1-us-image.bin", 0xD31D8, 0x14
    .word D_80111888
    .incbin "xg1-us-image.bin", 0xD31F0, 0x2C
    .word D_80112B78
    .incbin "xg1-us-image.bin", 0xD3220, 0x64
    .word D_80111D08
    .incbin "xg1-us-image.bin", 0xD3288, 0x2C
    .word D_80111A88
    .incbin "xg1-us-image.bin", 0xD32B8, 0x3C
    .word D_8011E1E0
    .incbin "xg1-us-image.bin", 0xD32F8, 0xC
    .word D_80111888
    .incbin "xg1-us-image.bin", 0xD3308, 0x2C
    .word D_80112188
    .incbin "xg1-us-image.bin", 0xD3338, 0x44
    .word D_80112808
    .incbin "xg1-us-image.bin", 0xD3380, 0x2C
    .word D_80112588
    .incbin "xg1-us-image.bin", 0xD33B0, 0x3C
    .word D_80111888
    .incbin "xg1-us-image.bin", 0xD33F0, 0x2C
    .word D_801187E0
    .incbin "xg1-us-image.bin", 0xD3420, 0xBC
    .word D_8011E3D0
    .incbin "xg1-us-image.bin", 0xD34E0, 0x24
    .word D_80118C40
    .incbin "xg1-us-image.bin", 0xD3508, 0x60

dlabel D_8011E968
    .incbin "xg1-us-image.bin", 0xD3568, 0x1F0

dlabel D_8011EB58
    .incbin "xg1-us-image.bin", 0xD3758, 0x1E0

dlabel D_8011ED38
    .incbin "xg1-us-image.bin", 0xD3938, 0x70

dlabel D_8011EDA8
    .incbin "xg1-us-image.bin", 0xD39A8, 0x1F0

dlabel D_8011EF98
    .incbin "xg1-us-image.bin", 0xD3B98, 0x1E0

dlabel D_8011F178
    .incbin "xg1-us-image.bin", 0xD3D78, 0x70

dlabel g_adWeaponCounterRotatingFirstBody
    .incbin "xg1-us-image.bin", 0xD3DE8, 0x4
    .word D_8011E968
    .incbin "xg1-us-image.bin", 0xD3DF0, 0x14
    .word D_80111888
    .incbin "xg1-us-image.bin", 0xD3E08, 0x2C
    .word D_80112B78
    .incbin "xg1-us-image.bin", 0xD3E38, 0x64
    .word D_8011EB58
    .incbin "xg1-us-image.bin", 0xD3EA0, 0x4
    .word D_80111D08
    .incbin "xg1-us-image.bin", 0xD3EA8, 0x2C
    .word D_80111A88
    .incbin "xg1-us-image.bin", 0xD3ED8, 0x3C
    .word D_80111888
    .incbin "xg1-us-image.bin", 0xD3F18, 0x2C
    .word D_80111D28
    .incbin "xg1-us-image.bin", 0xD3F48, 0x44
    .word D_80112188
    .incbin "xg1-us-image.bin", 0xD3F90, 0x3C
    .word D_801187E0
    .incbin "xg1-us-image.bin", 0xD3FD0, 0xDC
    .word D_8011ED38
    .incbin "xg1-us-image.bin", 0xD40B0, 0x18

dlabel g_adWeaponCounterRotatingSecondBody
    .incbin "xg1-us-image.bin", 0xD40C8, 0x4
    .word D_8011EDA8
    .incbin "xg1-us-image.bin", 0xD40D0, 0x14
    .word D_80111888
    .incbin "xg1-us-image.bin", 0xD40E8, 0x2C
    .word D_80112B78
    .incbin "xg1-us-image.bin", 0xD4118, 0x64
    .word D_8011EF98
    .incbin "xg1-us-image.bin", 0xD4180, 0x4
    .word D_80111D08
    .incbin "xg1-us-image.bin", 0xD4188, 0x2C
    .word D_80111A88
    .incbin "xg1-us-image.bin", 0xD41B8, 0x3C
    .word D_80111888
    .incbin "xg1-us-image.bin", 0xD41F8, 0x2C
    .word D_80111D28
    .incbin "xg1-us-image.bin", 0xD4228, 0x44
    .word D_80112188
    .incbin "xg1-us-image.bin", 0xD4270, 0x3C
    .word D_801187E0
    .incbin "xg1-us-image.bin", 0xD42B0, 0xB4
    .word D_8011F178
    .incbin "xg1-us-image.bin", 0xD4368, 0x18

dlabel D_8011F780
    .incbin "xg1-us-image.bin", 0xD4380, 0x200

dlabel D_8011F980
    .incbin "xg1-us-image.bin", 0xD4580, 0x1F0

dlabel D_8011FB70
    .incbin "xg1-us-image.bin", 0xD4770, 0xF0

dlabel D_8011FC60
    .incbin "xg1-us-image.bin", 0xD4860, 0x1B0

dlabel g_adWeaponSpinningBody
    .incbin "xg1-us-image.bin", 0xD4A10, 0x4
    .word D_8011F780
    .incbin "xg1-us-image.bin", 0xD4A18, 0x14
    .word D_80111D08
    .incbin "xg1-us-image.bin", 0xD4A30, 0x2C
    .word D_80111A88
    .incbin "xg1-us-image.bin", 0xD4A60, 0x6C
    .word D_80115F98
    .incbin "xg1-us-image.bin", 0xD4AD0, 0x2C
    .word D_80115D98
    .incbin "xg1-us-image.bin", 0xD4B00, 0x3C
    .word D_8011F980
    .incbin "xg1-us-image.bin", 0xD4B40, 0xC
    .word D_80111888
    .incbin "xg1-us-image.bin", 0xD4B50, 0x2C
    .word D_801187E0
    .incbin "xg1-us-image.bin", 0xD4B80, 0x64
    .word D_8011FB70
    .incbin "xg1-us-image.bin", 0xD4BE8, 0x20

dlabel g_adWeaponSpinningRotor
    .incbin "xg1-us-image.bin", 0xD4C08, 0x4
    .word D_8011FC60
    .incbin "xg1-us-image.bin", 0xD4C10, 0x14
    .word D_80111888
    .incbin "xg1-us-image.bin", 0xD4C28, 0x2C
    .word D_80118C40
    .incbin "xg1-us-image.bin", 0xD4C58, 0x10C
    .word D_8011BEA8
    .incbin "xg1-us-image.bin", 0xD4D68, 0x150

dlabel D_801202B8
    .incbin "xg1-us-image.bin", 0xD4EB8, 0x1F0

dlabel D_801204A8
    .incbin "xg1-us-image.bin", 0xD50A8, 0x1F0

dlabel D_80120698
    .incbin "xg1-us-image.bin", 0xD5298, 0x80

dlabel D_80120718
    .incbin "xg1-us-image.bin", 0xD5318, 0x160

dlabel D_80120878
    .incbin "xg1-us-image.bin", 0xD5478, 0x200

dlabel D_80120A78
    .incbin "xg1-us-image.bin", 0xD5678, 0x200

dlabel g_adWeaponRotatingBeamBody
    .incbin "xg1-us-image.bin", 0xD5878, 0x4
    .word D_801202B8
    .incbin "xg1-us-image.bin", 0xD5880, 0xC
    .word D_80111888
    .incbin "xg1-us-image.bin", 0xD5890, 0x2C
    .word D_80112B78
    .incbin "xg1-us-image.bin", 0xD58C0, 0x64
    .word D_80111D08
    .incbin "xg1-us-image.bin", 0xD5928, 0x2C
    .word D_80111A88
    .incbin "xg1-us-image.bin", 0xD5958, 0x4C
    .word D_80111888
    .incbin "xg1-us-image.bin", 0xD59A8, 0x2C
    .word D_80111D28
    .incbin "xg1-us-image.bin", 0xD59D8, 0x3C
    .word D_801204A8
    .incbin "xg1-us-image.bin", 0xD5A18, 0x1C
    .word D_801187E0
    .incbin "xg1-us-image.bin", 0xD5A38, 0x7C
    .word D_80118C40
    .incbin "xg1-us-image.bin", 0xD5AB8, 0x34
    .word D_80120698
    .incbin "xg1-us-image.bin", 0xD5AF0, 0x18

dlabel g_adWeaponRotatingBeamCenter
    .incbin "xg1-us-image.bin", 0xD5B08, 0x4
    .word D_80120718
    .incbin "xg1-us-image.bin", 0xD5B10, 0xC
    .word D_80111D08
    .incbin "xg1-us-image.bin", 0xD5B20, 0x2C
    .word D_80111A88
    .incbin "xg1-us-image.bin", 0xD5B50, 0xD4
    .word D_80111888
    .incbin "xg1-us-image.bin", 0xD5C28, 0x2C
    .word D_80117E00
    .incbin "xg1-us-image.bin", 0xD5C58, 0x7C
    .word D_8011BEA8
    .incbin "xg1-us-image.bin", 0xD5CD8, 0xF0

dlabel g_adWeaponRotatingBeamBase
    .incbin "xg1-us-image.bin", 0xD5DC8, 0x4
    .word D_80120878
    .incbin "xg1-us-image.bin", 0xD5DD0, 0xC
    .word D_80111888
    .incbin "xg1-us-image.bin", 0xD5DE0, 0x2C
    .word D_80113F40
    .incbin "xg1-us-image.bin", 0xD5E10, 0x44
    .word D_80111D08
    .incbin "xg1-us-image.bin", 0xD5E58, 0x2C
    .word D_80111A88
    .incbin "xg1-us-image.bin", 0xD5E88, 0x54
    .word D_80112808
    .incbin "xg1-us-image.bin", 0xD5EE0, 0x2C
    .word D_80112588
    .incbin "xg1-us-image.bin", 0xD5F10, 0x48

dlabel g_adWeaponRotatingBeamTip
    .incbin "xg1-us-image.bin", 0xD5F58, 0x4
    .word D_80120A78
    .incbin "xg1-us-image.bin", 0xD5F60, 0xC
    .word D_80111888
    .incbin "xg1-us-image.bin", 0xD5F70, 0x2C
    .word D_80112B78
    .incbin "xg1-us-image.bin", 0xD5FA0, 0x3C
    .word D_80111D08
    .incbin "xg1-us-image.bin", 0xD5FE0, 0x2C
    .word D_80111A88
    .incbin "xg1-us-image.bin", 0xD6010, 0x64
    .word D_80111888
    .incbin "xg1-us-image.bin", 0xD6078, 0x2C
    .word D_80111D28
    .incbin "xg1-us-image.bin", 0xD60A8, 0x3C
    .word D_80112808
    .incbin "xg1-us-image.bin", 0xD60E8, 0x2C
    .word D_80112588
    .incbin "xg1-us-image.bin", 0xD6118, 0x70

dlabel D_80121588
    .incbin "xg1-us-image.bin", 0xD6188, 0x200

dlabel D_80121788
    .incbin "xg1-us-image.bin", 0xD6388, 0x200

dlabel D_80121988
    .incbin "xg1-us-image.bin", 0xD6588, 0x100

dlabel D_80121A88
    .incbin "xg1-us-image.bin", 0xD6688, 0x200

dlabel D_80121C88
    .incbin "xg1-us-image.bin", 0xD6888, 0x100

dlabel g_adWeaponFadingBody
    .incbin "xg1-us-image.bin", 0xD6988, 0x4
    .word D_80121588
    .incbin "xg1-us-image.bin", 0xD6990, 0x14
    .word D_80111888
    .incbin "xg1-us-image.bin", 0xD69A8, 0x2C
    .word D_80112B78
    .incbin "xg1-us-image.bin", 0xD69D8, 0x3C
    .word D_80111D28
    .incbin "xg1-us-image.bin", 0xD6A18, 0x44
    .word D_80112F78
    .incbin "xg1-us-image.bin", 0xD6A60, 0x64
    .word D_80112188
    .incbin "xg1-us-image.bin", 0xD6AC8, 0x44
    .word D_80118C40
    .incbin "xg1-us-image.bin", 0xD6B10, 0x60

dlabel g_adWeaponFadingRotor
    .incbin "xg1-us-image.bin", 0xD6B70, 0x4
    .word D_80121788
    .incbin "xg1-us-image.bin", 0xD6B78, 0x14
    .word D_80111D08
    .incbin "xg1-us-image.bin", 0xD6B90, 0x2C
    .word D_80111A88
    .incbin "xg1-us-image.bin", 0xD6BC0, 0x54
    .word D_80111888
    .incbin "xg1-us-image.bin", 0xD6C18, 0x2C
    .word D_80111D28
    .incbin "xg1-us-image.bin", 0xD6C48, 0x64
    .word D_80112188
    .incbin "xg1-us-image.bin", 0xD6CB0, 0x44
    .word D_801187E0
    .incbin "xg1-us-image.bin", 0xD6CF8, 0x94
    .word D_80121988
    .incbin "xg1-us-image.bin", 0xD6D90, 0xC
    .word D_80118C40
    .incbin "xg1-us-image.bin", 0xD6DA0, 0x48

dlabel g_adWeaponFadingRotorDetail
    .incbin "xg1-us-image.bin", 0xD6DE8, 0x4
    .word D_80121A88
    .incbin "xg1-us-image.bin", 0xD6DF0, 0x14
    .word D_80111D08
    .incbin "xg1-us-image.bin", 0xD6E08, 0x2C
    .word D_80111A88
    .incbin "xg1-us-image.bin", 0xD6E38, 0x74
    .word D_80111888
    .incbin "xg1-us-image.bin", 0xD6EB0, 0x2C
    .word D_80111D28
    .incbin "xg1-us-image.bin", 0xD6EE0, 0x64
    .word D_80112188
    .incbin "xg1-us-image.bin", 0xD6F48, 0x44
    .word D_801187E0
    .incbin "xg1-us-image.bin", 0xD6F90, 0x8C
    .word D_80121C88
    .incbin "xg1-us-image.bin", 0xD7020, 0x1C
    .word D_80118C40
    .incbin "xg1-us-image.bin", 0xD7040, 0x38

dlabel D_80122478
    .incbin "xg1-us-image.bin", 0xD7078, 0x1F0

dlabel D_80122668
    .incbin "xg1-us-image.bin", 0xD7268, 0x400

dlabel D_80122A68
    .incbin "xg1-us-image.bin", 0xD7668, 0x400

dlabel D_80122E68
    .incbin "xg1-us-image.bin", 0xD7A68, 0x400

dlabel D_80123268
    .incbin "xg1-us-image.bin", 0xD7E68, 0x1B0

dlabel D_80123418
    .incbin "xg1-us-image.bin", 0xD8018, 0x180

dlabel D_80123598
    .incbin "xg1-us-image.bin", 0xD8198, 0x120

dlabel D_801236B8
    .incbin "xg1-us-image.bin", 0xD82B8, 0x180

dlabel D_80123838
    .incbin "xg1-us-image.bin", 0xD8438, 0x120

dlabel g_adWeaponAimedBody
    .incbin "xg1-us-image.bin", 0xD8558, 0x4
    .word D_80122478
    .incbin "xg1-us-image.bin", 0xD8560, 0x14
    .word D_80111D08
    .incbin "xg1-us-image.bin", 0xD8578, 0x2C
    .word D_80111A88
    .incbin "xg1-us-image.bin", 0xD85A8, 0x9C
    .word D_80111888
    .incbin "xg1-us-image.bin", 0xD8648, 0x2C
    .word D_8011B228
    .incbin "xg1-us-image.bin", 0xD8678, 0x84
    .word D_801187E0
    .incbin "xg1-us-image.bin", 0xD8700, 0xC4
    .word D_80122668
    .incbin "xg1-us-image.bin", 0xD87C8, 0xAC
    .word D_80122A68
    .incbin "xg1-us-image.bin", 0xD8878, 0x54
    .word D_80122E68
    .incbin "xg1-us-image.bin", 0xD88D0, 0x48

dlabel g_adWeaponAimedFixedBody
    .incbin "xg1-us-image.bin", 0xD8918, 0x4
    .word D_80123268
    .incbin "xg1-us-image.bin", 0xD8920, 0x14
    .word D_80111D08
    .incbin "xg1-us-image.bin", 0xD8938, 0x2C
    .word D_80111A88
    .incbin "xg1-us-image.bin", 0xD8968, 0x15C
    .word D_80111888
    .incbin "xg1-us-image.bin", 0xD8AC8, 0x2C
    .word D_80112188
    .incbin "xg1-us-image.bin", 0xD8AF8, 0x94
    .word D_80118C40
    .incbin "xg1-us-image.bin", 0xD8B90, 0x6C
    .word D_80122E68
    .incbin "xg1-us-image.bin", 0xD8C00, 0x78

dlabel g_adWeaponAimedPositiveBase
    .incbin "xg1-us-image.bin", 0xD8C78, 0x4
    .word D_80123418
    .incbin "xg1-us-image.bin", 0xD8C80, 0x14
    .word D_80111888
    .incbin "xg1-us-image.bin", 0xD8C98, 0x2C
    .word D_80112B78
    .incbin "xg1-us-image.bin", 0xD8CC8, 0x3C
    .word D_80111D08
    .incbin "xg1-us-image.bin", 0xD8D08, 0x2C
    .word D_80111A88
    .incbin "xg1-us-image.bin", 0xD8D38, 0x44
    .word D_80111888
    .incbin "xg1-us-image.bin", 0xD8D80, 0x2C
    .word D_80111D28
    .incbin "xg1-us-image.bin", 0xD8DB0, 0x3C
    .word D_801187E0
    .incbin "xg1-us-image.bin", 0xD8DF0, 0x34
    .word D_80122E68
    .incbin "xg1-us-image.bin", 0xD8E28, 0x40

dlabel g_adWeaponAimedPositiveTip
    .incbin "xg1-us-image.bin", 0xD8E68, 0x4
    .word D_80123598
    .incbin "xg1-us-image.bin", 0xD8E70, 0x14
    .word D_80111888
    .incbin "xg1-us-image.bin", 0xD8E88, 0x2C
    .word D_80112B78
    .incbin "xg1-us-image.bin", 0xD8EB8, 0x3C
    .word D_80111D08
    .incbin "xg1-us-image.bin", 0xD8EF8, 0x2C
    .word D_80111A88
    .incbin "xg1-us-image.bin", 0xD8F28, 0x3C
    .word D_80111888
    .incbin "xg1-us-image.bin", 0xD8F68, 0x2C
    .word D_80111D28
    .incbin "xg1-us-image.bin", 0xD8F98, 0x3C
    .word D_801187E0
    .incbin "xg1-us-image.bin", 0xD8FD8, 0x34
    .word D_80122E68
    .incbin "xg1-us-image.bin", 0xD9010, 0x40

dlabel g_adWeaponAimedNegativeBase
    .incbin "xg1-us-image.bin", 0xD9050, 0x4
    .word D_801236B8
    .incbin "xg1-us-image.bin", 0xD9058, 0x14
    .word D_80111888
    .incbin "xg1-us-image.bin", 0xD9070, 0x2C
    .word D_80112B78
    .incbin "xg1-us-image.bin", 0xD90A0, 0x3C
    .word D_80111D08
    .incbin "xg1-us-image.bin", 0xD90E0, 0x2C
    .word D_80111A88
    .incbin "xg1-us-image.bin", 0xD9110, 0x44
    .word D_80111888
    .incbin "xg1-us-image.bin", 0xD9158, 0x2C
    .word D_80111D28
    .incbin "xg1-us-image.bin", 0xD9188, 0x3C
    .word D_801187E0
    .incbin "xg1-us-image.bin", 0xD91C8, 0x34
    .word D_80122E68
    .incbin "xg1-us-image.bin", 0xD9200, 0x40

dlabel g_adWeaponAimedNegativeTip
    .incbin "xg1-us-image.bin", 0xD9240, 0x4
    .word D_80123838
    .incbin "xg1-us-image.bin", 0xD9248, 0x14
    .word D_80111888
    .incbin "xg1-us-image.bin", 0xD9260, 0x2C
    .word D_80112B78
    .incbin "xg1-us-image.bin", 0xD9290, 0x3C
    .word D_80111D08
    .incbin "xg1-us-image.bin", 0xD92D0, 0x2C
    .word D_80111A88
    .incbin "xg1-us-image.bin", 0xD9300, 0x3C
    .word D_80111888
    .incbin "xg1-us-image.bin", 0xD9340, 0x2C
    .word D_80111D28
    .incbin "xg1-us-image.bin", 0xD9370, 0x3C
    .word D_801187E0
    .incbin "xg1-us-image.bin", 0xD93B0, 0x34
    .word D_80122E68
    .incbin "xg1-us-image.bin", 0xD93E8, 0x40

dlabel D_80124828
    .incbin "xg1-us-image.bin", 0xD9428, 0x180

dlabel D_801249A8
    .incbin "xg1-us-image.bin", 0xD95A8, 0x200

dlabel D_80124BA8
    .incbin "xg1-us-image.bin", 0xD97A8, 0x400

dlabel D_80124FA8
    .incbin "xg1-us-image.bin", 0xD9BA8, 0x400

dlabel D_801253A8
    .incbin "xg1-us-image.bin", 0xD9FA8, 0x280

dlabel D_80125628
    .incbin "xg1-us-image.bin", 0xDA228, 0x20

dlabel D_80125648
    .incbin "xg1-us-image.bin", 0xDA248, 0x400

dlabel D_80125A48
    .incbin "xg1-us-image.bin", 0xDA648, 0x400

dlabel D_80125E48
    .incbin "xg1-us-image.bin", 0xDAA48, 0x180

dlabel D_80125FC8
    .incbin "xg1-us-image.bin", 0xDABC8, 0x200

dlabel D_801261C8
    .incbin "xg1-us-image.bin", 0xDADC8, 0x400

dlabel D_801265C8
    .incbin "xg1-us-image.bin", 0xDB1C8, 0x400

dlabel D_801269C8
    .incbin "xg1-us-image.bin", 0xDB5C8, 0x280

dlabel D_80126C48
    .incbin "xg1-us-image.bin", 0xDB848, 0x20

dlabel D_80126C68
    .incbin "xg1-us-image.bin", 0xDB868, 0x400

dlabel D_80127068
    .incbin "xg1-us-image.bin", 0xDBC68, 0x400

dlabel D_80127468
    .incbin "xg1-us-image.bin", 0xDC068, 0x180

dlabel D_801275E8
    .incbin "xg1-us-image.bin", 0xDC1E8, 0x200

dlabel D_801277E8
    .incbin "xg1-us-image.bin", 0xDC3E8, 0x400

dlabel D_80127BE8
    .incbin "xg1-us-image.bin", 0xDC7E8, 0x400

dlabel D_80127FE8
    .incbin "xg1-us-image.bin", 0xDCBE8, 0x280

dlabel D_80128268
    .incbin "xg1-us-image.bin", 0xDCE68, 0x20

dlabel D_80128288
    .incbin "xg1-us-image.bin", 0xDCE88, 0x400

dlabel D_80128688
    .incbin "xg1-us-image.bin", 0xDD288, 0x400

dlabel D_80128A88
    .incbin "xg1-us-image.bin", 0xDD688, 0x200

dlabel D_80128C88
    .incbin "xg1-us-image.bin", 0xDD888, 0x70

dlabel D_80128CF8
    .incbin "xg1-us-image.bin", 0xDD8F8, 0x200

dlabel D_80128EF8
    .incbin "xg1-us-image.bin", 0xDDAF8, 0x400

dlabel D_801292F8
    .incbin "xg1-us-image.bin", 0xDDEF8, 0x460

dlabel D_80129758
    .incbin "xg1-us-image.bin", 0xDE358, 0x200

dlabel D_80129958
    .incbin "xg1-us-image.bin", 0xDE558, 0x70

dlabel D_801299C8
    .incbin "xg1-us-image.bin", 0xDE5C8, 0x200

dlabel D_80129BC8
    .incbin "xg1-us-image.bin", 0xDE7C8, 0x400

dlabel D_80129FC8
    .incbin "xg1-us-image.bin", 0xDEBC8, 0x460

dlabel g_adWeaponScaledArticulatedBody
    .incbin "xg1-us-image.bin", 0xDF028, 0x4
    .word D_80124828
    .incbin "xg1-us-image.bin", 0xDF030, 0x14
    .word D_801249A8
    .incbin "xg1-us-image.bin", 0xDF048, 0x2C
    .word D_80124BA8
    .incbin "xg1-us-image.bin", 0xDF078, 0x3C
    .word D_80124FA8
    .incbin "xg1-us-image.bin", 0xDF0B8, 0x34
    .word D_80125628
    .incbin "xg1-us-image.bin", 0xDF0F0, 0x2C
    .word D_801253A8
    .incbin "xg1-us-image.bin", 0xDF120, 0x3C
    .word D_801249A8
    .incbin "xg1-us-image.bin", 0xDF160, 0x2C
    .word D_80125648
    .incbin "xg1-us-image.bin", 0xDF190, 0x3C
    .word D_80125A48
    .incbin "xg1-us-image.bin", 0xDF1D0, 0x98

dlabel g_adWeaponScaledArticulatedPositiveBase
    .incbin "xg1-us-image.bin", 0xDF268, 0x4
    .word D_80125E48
    .incbin "xg1-us-image.bin", 0xDF270, 0x14
    .word D_80125FC8
    .incbin "xg1-us-image.bin", 0xDF288, 0x2C
    .word D_801261C8
    .incbin "xg1-us-image.bin", 0xDF2B8, 0x3C
    .word D_801265C8
    .incbin "xg1-us-image.bin", 0xDF2F8, 0x34
    .word D_80126C48
    .incbin "xg1-us-image.bin", 0xDF330, 0x2C
    .word D_801269C8
    .incbin "xg1-us-image.bin", 0xDF360, 0x3C
    .word D_80125FC8
    .incbin "xg1-us-image.bin", 0xDF3A0, 0x2C
    .word D_80126C68
    .incbin "xg1-us-image.bin", 0xDF3D0, 0x4C
    .word D_80127068
    .incbin "xg1-us-image.bin", 0xDF420, 0x98

dlabel g_adWeaponScaledArticulatedNegativeBase
    .incbin "xg1-us-image.bin", 0xDF4B8, 0x4
    .word D_80127468
    .incbin "xg1-us-image.bin", 0xDF4C0, 0x14
    .word D_801275E8
    .incbin "xg1-us-image.bin", 0xDF4D8, 0x2C
    .word D_801277E8
    .incbin "xg1-us-image.bin", 0xDF508, 0x3C
    .word D_80127BE8
    .incbin "xg1-us-image.bin", 0xDF548, 0x34
    .word D_80128268
    .incbin "xg1-us-image.bin", 0xDF580, 0x2C
    .word D_80127FE8
    .incbin "xg1-us-image.bin", 0xDF5B0, 0x3C
    .word D_801275E8
    .incbin "xg1-us-image.bin", 0xDF5F0, 0x2C
    .word D_80128288
    .incbin "xg1-us-image.bin", 0xDF620, 0x54
    .word D_80128688
    .incbin "xg1-us-image.bin", 0xDF678, 0x98

dlabel g_adWeaponScaledArticulatedPositiveTip
    .incbin "xg1-us-image.bin", 0xDF710, 0x4
    .word D_80128A88
    .incbin "xg1-us-image.bin", 0xDF718, 0x14
    .word D_80128CF8
    .incbin "xg1-us-image.bin", 0xDF730, 0x2C
    .word D_80128EF8
    .incbin "xg1-us-image.bin", 0xDF760, 0x3C
    .word D_801292F8
    .incbin "xg1-us-image.bin", 0xDF7A0, 0xBC
    .word D_80128C88
    .incbin "xg1-us-image.bin", 0xDF860, 0x18

dlabel g_adWeaponScaledArticulatedNegativeTip
    .incbin "xg1-us-image.bin", 0xDF878, 0x4
    .word D_80129758
    .incbin "xg1-us-image.bin", 0xDF880, 0x14
    .word D_801299C8
    .incbin "xg1-us-image.bin", 0xDF898, 0x2C
    .word D_80129BC8
    .incbin "xg1-us-image.bin", 0xDF8C8, 0x3C
    .word D_80129FC8
    .incbin "xg1-us-image.bin", 0xDF908, 0xBC
    .word D_80129958
    .incbin "xg1-us-image.bin", 0xDF9C8, 0x18

dlabel D_8012ADE0
    .incbin "xg1-us-image.bin", 0xDF9E0, 0x200

dlabel g_abWeaponFlareTexture
    .incbin "xg1-us-image.bin", 0xDFBE0, 0x800

dlabel D_8012B7E0
    .incbin "xg1-us-image.bin", 0xE03E0, 0x200

dlabel g_abWeaponLauncherCoverTexture
    .incbin "xg1-us-image.bin", 0xE05E0, 0x200

dlabel g_abWeaponImpactAlphaFrames
    .incbin "xg1-us-image.bin", 0xE07E0, 0xA00

dlabel g_abWeaponImpactColorFrames
    .incbin "xg1-us-image.bin", 0xE11E0, 0x2800

dlabel g_abWeaponSpinningColorFrames
    .incbin "xg1-us-image.bin", 0xE39E0, 0x17C
    .word D_80000000
    .incbin "xg1-us-image.bin", 0xE3B60, 0x2680

dlabel D_801315E0
    .incbin "xg1-us-image.bin", 0xE61E0, 0x200

dlabel D_801317E0
    .incbin "xg1-us-image.bin", 0xE63E0, 0x200

dlabel D_801319E0
    .incbin "xg1-us-image.bin", 0xE65E0, 0x200

dlabel D_80131BE0
    .incbin "xg1-us-image.bin", 0xE67E0, 0x150

dlabel D_80131D30
    .incbin "xg1-us-image.bin", 0xE6930, 0x100

dlabel D_80131E30
    .incbin "xg1-us-image.bin", 0xE6A30, 0x200

dlabel D_80132030
    .incbin "xg1-us-image.bin", 0xE6C30, 0x100

dlabel D_80132130
    .incbin "xg1-us-image.bin", 0xE6D30, 0x80

dlabel D_801321B0
    .incbin "xg1-us-image.bin", 0xE6DB0, 0x20

dlabel D_801321D0
    .incbin "xg1-us-image.bin", 0xE6DD0, 0x100

dlabel D_801322D0
    .incbin "xg1-us-image.bin", 0xE6ED0, 0xC0

dlabel D_80132390
    .incbin "xg1-us-image.bin", 0xE6F90, 0x20

dlabel D_801323B0
    .incbin "xg1-us-image.bin", 0xE6FB0, 0x80

dlabel D_80132430
    .incbin "xg1-us-image.bin", 0xE7030, 0x20

dlabel D_80132450
    .incbin "xg1-us-image.bin", 0xE7050, 0x100

dlabel D_80132550
    .incbin "xg1-us-image.bin", 0xE7150, 0x80

dlabel D_801325D0
    .incbin "xg1-us-image.bin", 0xE71D0, 0x20

dlabel D_801325F0
    .incbin "xg1-us-image.bin", 0xE71F0, 0x1E0

dlabel D_801327D0
    .incbin "xg1-us-image.bin", 0xE73D0, 0x200

dlabel D_801329D0
    .incbin "xg1-us-image.bin", 0xE75D0, 0x200

dlabel D_80132BD0
    .incbin "xg1-us-image.bin", 0xE77D0, 0x1E0

dlabel D_80132DB0
    .incbin "xg1-us-image.bin", 0xE79B0, 0xA0

dlabel D_80132E50
    .incbin "xg1-us-image.bin", 0xE7A50, 0x80

dlabel D_80132ED0
    .incbin "xg1-us-image.bin", 0xE7AD0, 0x20

dlabel D_80132EF0
    .incbin "xg1-us-image.bin", 0xE7AF0, 0x80

dlabel D_80132F70
    .incbin "xg1-us-image.bin", 0xE7B70, 0x20

dlabel D_80132F90
    .incbin "xg1-us-image.bin", 0xE7B90, 0x100

dlabel D_80133090
    .incbin "xg1-us-image.bin", 0xE7C90, 0x80

dlabel D_80133110
    .incbin "xg1-us-image.bin", 0xE7D10, 0x20

dlabel D_80133130
    .incbin "xg1-us-image.bin", 0xE7D30, 0x80

dlabel D_801331B0
    .incbin "xg1-us-image.bin", 0xE7DB0, 0x20

dlabel D_801331D0
    .incbin "xg1-us-image.bin", 0xE7DD0, 0x200

dlabel D_801333D0
    .incbin "xg1-us-image.bin", 0xE7FD0, 0x200

dlabel D_801335D0
    .incbin "xg1-us-image.bin", 0xE81D0, 0x1E0

dlabel D_801337B0
    .incbin "xg1-us-image.bin", 0xE83B0, 0x1A0

dlabel D_80133950
    .incbin "xg1-us-image.bin", 0xE8550, 0x80

dlabel D_801339D0
    .incbin "xg1-us-image.bin", 0xE85D0, 0x20

dlabel D_801339F0
    .incbin "xg1-us-image.bin", 0xE85F0, 0x80

dlabel D_80133A70
    .incbin "xg1-us-image.bin", 0xE8670, 0x20

dlabel D_80133A90
    .incbin "xg1-us-image.bin", 0xE8690, 0x100

dlabel D_80133B90
    .incbin "xg1-us-image.bin", 0xE8790, 0x100

dlabel D_80133C90
    .incbin "xg1-us-image.bin", 0xE8890, 0x200

dlabel D_80133E90
    .incbin "xg1-us-image.bin", 0xE8A90, 0x200

dlabel D_80134090
    .incbin "xg1-us-image.bin", 0xE8C90, 0x90

dlabel D_80134120
    .incbin "xg1-us-image.bin", 0xE8D20, 0x100

dlabel D_80134220
    .incbin "xg1-us-image.bin", 0xE8E20, 0x80

dlabel D_801342A0
    .incbin "xg1-us-image.bin", 0xE8EA0, 0x20

dlabel D_801342C0
    .incbin "xg1-us-image.bin", 0xE8EC0, 0x100

dlabel g_adTrackImpactProjectileModel
    .incbin "xg1-us-image.bin", 0xE8FC0, 0x4
    .word D_801315E0
    .incbin "xg1-us-image.bin", 0xE8FC8, 0x14
    .word D_80131E30
    .incbin "xg1-us-image.bin", 0xE8FE0, 0x2C
    .word D_80131D30
    .incbin "xg1-us-image.bin", 0xE9010, 0x74
    .word D_80132030
    .incbin "xg1-us-image.bin", 0xE9088, 0xAC
    .word D_801321B0
    .incbin "xg1-us-image.bin", 0xE9138, 0x2C
    .word D_80132130
    .incbin "xg1-us-image.bin", 0xE9168, 0x4C
    .word D_801317E0
    .incbin "xg1-us-image.bin", 0xE91B8, 0x14
    .word D_80131E30
    .incbin "xg1-us-image.bin", 0xE91D0, 0x2C
    .word D_801321D0
    .incbin "xg1-us-image.bin", 0xE9200, 0xBC
    .word D_80132390
    .incbin "xg1-us-image.bin", 0xE92C0, 0x2C
    .word D_801322D0
    .incbin "xg1-us-image.bin", 0xE92F0, 0xF4
    .word D_801319E0
    .incbin "xg1-us-image.bin", 0xE93E8, 0x4
    .word D_80132430
    .incbin "xg1-us-image.bin", 0xE93F0, 0x2C
    .word D_801323B0
    .incbin "xg1-us-image.bin", 0xE9420, 0x54
    .word D_80131E30
    .incbin "xg1-us-image.bin", 0xE9478, 0x2C
    .word D_80132450
    .incbin "xg1-us-image.bin", 0xE94A8, 0x94
    .word D_80131BE0
    .incbin "xg1-us-image.bin", 0xE9540, 0x14
    .word D_801325D0
    .incbin "xg1-us-image.bin", 0xE9558, 0x2C
    .word D_80132550
    .incbin "xg1-us-image.bin", 0xE9588, 0x60

dlabel g_adHomingProjectileModel
    .incbin "xg1-us-image.bin", 0xE95E8, 0x4
    .word D_801325F0
    .incbin "xg1-us-image.bin", 0xE95F0, 0x14
    .word D_80132ED0
    .incbin "xg1-us-image.bin", 0xE9608, 0x2C
    .word D_80132E50
    .incbin "xg1-us-image.bin", 0xE9638, 0x44
    .word D_80132F70
    .incbin "xg1-us-image.bin", 0xE9680, 0x2C
    .word D_80132EF0
    .incbin "xg1-us-image.bin", 0xE96B0, 0x5C
    .word D_801327D0
    .incbin "xg1-us-image.bin", 0xE9710, 0x14
    .word D_80131E30
    .incbin "xg1-us-image.bin", 0xE9728, 0x2C
    .word D_80131D30
    .incbin "xg1-us-image.bin", 0xE9758, 0x6C
    .word D_80132F90
    .incbin "xg1-us-image.bin", 0xE97C8, 0x9C
    .word D_80132390
    .incbin "xg1-us-image.bin", 0xE9868, 0x2C
    .word D_801322D0
    .incbin "xg1-us-image.bin", 0xE9898, 0x9C
    .word D_801329D0
    .incbin "xg1-us-image.bin", 0xE9938, 0x3C
    .word D_80133110
    .incbin "xg1-us-image.bin", 0xE9978, 0x2C
    .word D_80133090
    .incbin "xg1-us-image.bin", 0xE99A8, 0xDC
    .word D_80132BD0
    .incbin "xg1-us-image.bin", 0xE9A88, 0x4C
    .word D_801331B0
    .incbin "xg1-us-image.bin", 0xE9AD8, 0x2C
    .word D_80133130
    .incbin "xg1-us-image.bin", 0xE9B08, 0x64
    .word D_80132DB0
    .incbin "xg1-us-image.bin", 0xE9B70, 0x38

dlabel g_adFormationProjectileModel
    .incbin "xg1-us-image.bin", 0xE9BA8, 0x4
    .word D_801331D0
    .incbin "xg1-us-image.bin", 0xE9BB0, 0x14
    .word D_80131E30
    .incbin "xg1-us-image.bin", 0xE9BC8, 0x2C
    .word D_801321D0
    .incbin "xg1-us-image.bin", 0xE9BF8, 0xBC
    .word D_801339D0
    .incbin "xg1-us-image.bin", 0xE9CB8, 0x2C
    .word D_80133950
    .incbin "xg1-us-image.bin", 0xE9CE8, 0x104
    .word D_801333D0
    .incbin "xg1-us-image.bin", 0xE9DF0, 0x2C
    .word D_80133A70
    .incbin "xg1-us-image.bin", 0xE9E20, 0x2C
    .word D_801339F0
    .incbin "xg1-us-image.bin", 0xE9E50, 0xDC
    .word D_801335D0
    .incbin "xg1-us-image.bin", 0xE9F30, 0xC
    .word D_80131E30
    .incbin "xg1-us-image.bin", 0xE9F40, 0x2C
    .word D_80133A90
    .incbin "xg1-us-image.bin", 0xE9F70, 0x8C
    .word D_801337B0
    .incbin "xg1-us-image.bin", 0xEA000, 0x1C
    .word D_80133B90
    .incbin "xg1-us-image.bin", 0xEA020, 0x64
    .word D_80132390
    .incbin "xg1-us-image.bin", 0xEA088, 0x2C
    .word D_801322D0
    .incbin "xg1-us-image.bin", 0xEA0B8, 0xF8

dlabel g_adStraightProjectileModel
    .incbin "xg1-us-image.bin", 0xEA1B0, 0x4
    .word D_80133C90
    .incbin "xg1-us-image.bin", 0xEA1B8, 0x14
    .word D_80131E30
    .incbin "xg1-us-image.bin", 0xEA1D0, 0x2C
    .word D_80132F90
    .incbin "xg1-us-image.bin", 0xEA200, 0xAC
    .word D_80132390
    .incbin "xg1-us-image.bin", 0xEA2B0, 0x2C
    .word D_801322D0
    .incbin "xg1-us-image.bin", 0xEA2E0, 0x44
    .word D_80131E30
    .incbin "xg1-us-image.bin", 0xEA328, 0x2C
    .word D_80134120
    .incbin "xg1-us-image.bin", 0xEA358, 0x94
    .word D_80133E90
    .incbin "xg1-us-image.bin", 0xEA3F0, 0x5C
    .word D_801342A0
    .incbin "xg1-us-image.bin", 0xEA450, 0x2C
    .word D_80134220
    .incbin "xg1-us-image.bin", 0xEA480, 0x9C
    .word D_80131E30
    .incbin "xg1-us-image.bin", 0xEA520, 0x2C
    .word D_801342C0
    .incbin "xg1-us-image.bin", 0xEA550, 0x6C
    .word D_80134090
    .incbin "xg1-us-image.bin", 0xEA5C0, 0x28

dlabel g_abProjectileHaloTexture
    .incbin "xg1-us-image.bin", 0xEA5E8, 0x200

dlabel D_80135BE8
    .incbin "xg1-us-image.bin", 0xEA7E8, 0x300

dlabel D_80135EE8
    .incbin "xg1-us-image.bin", 0xEAAE8, 0x300

dlabel D_801361E8
    .incbin "xg1-us-image.bin", 0xEADE8, 0x8F4
    .word 0
    .incbin "xg1-us-image.bin", 0xEB6E0, 0x308

dlabel D_80136DE8
    .incbin "xg1-us-image.bin", 0xEB9E8, 0xC00

dlabel D_801379E8
    .incbin "xg1-us-image.bin", 0xEC5E8, 0xC00

dlabel D_801385E8
    .incbin "xg1-us-image.bin", 0xED1E8, 0xC00

dlabel D_801391E8
    .incbin "xg1-us-image.bin", 0xEDDE8, 0x200

dlabel D_801393E8
    .incbin "xg1-us-image.bin", 0xEDFE8, 0x200

dlabel D_801395E8
    .incbin "xg1-us-image.bin", 0xEE1E8, 0x140

dlabel g_adRacerBeamMesh
    .incbin "xg1-us-image.bin", 0xEE328, 0x4
    .word D_801391E8
    .incbin "xg1-us-image.bin", 0xEE330, 0x7C
    .word D_801393E8
    .incbin "xg1-us-image.bin", 0xEE3B0, 0x74
    .word D_801395E8
    .incbin "xg1-us-image.bin", 0xEE428, 0x38

dlabel D_80139860
    .incbin "xg1-us-image.bin", 0xEE460, 0x200

dlabel D_80139A60
    .incbin "xg1-us-image.bin", 0xEE660, 0x200

dlabel D_80139C60
    .incbin "xg1-us-image.bin", 0xEE860, 0x20

dlabel D_80139C80
    .incbin "xg1-us-image.bin", 0xEE880, 0x200

dlabel D_80139E80
    .incbin "xg1-us-image.bin", 0xEEA80, 0x20

dlabel D_80139EA0
    .incbin "xg1-us-image.bin", 0xEEAA0, 0x200

dlabel D_8013A0A0
    .incbin "xg1-us-image.bin", 0xEECA0, 0x20

dlabel D_8013A0C0
    .incbin "xg1-us-image.bin", 0xEECC0, 0x200

dlabel D_8013A2C0
    .incbin "xg1-us-image.bin", 0xEEEC0, 0x20

dlabel D_8013A2E0
    .incbin "xg1-us-image.bin", 0xEEEE0, 0x200

dlabel D_8013A4E0
    .incbin "xg1-us-image.bin", 0xEF0E0, 0x20

dlabel D_8013A500
    .incbin "xg1-us-image.bin", 0xEF100, 0x200

dlabel D_8013A700
    .incbin "xg1-us-image.bin", 0xEF300, 0x20

dlabel D_8013A720
    .incbin "xg1-us-image.bin", 0xEF320, 0x200

dlabel D_8013A920
    .incbin "xg1-us-image.bin", 0xEF520, 0xA0

dlabel D_8013A9C0
    .incbin "xg1-us-image.bin", 0xEF5C0, 0x200

dlabel D_8013ABC0
    .incbin "xg1-us-image.bin", 0xEF7C0, 0x400

dlabel D_8013AFC0
    .incbin "xg1-us-image.bin", 0xEFBC0, 0x400

dlabel D_8013B3C0
    .incbin "xg1-us-image.bin", 0xEFFC0, 0xA0

dlabel D_8013B460
    .incbin "xg1-us-image.bin", 0xF0060, 0x400

dlabel D_8013B860
    .incbin "xg1-us-image.bin", 0xF0460, 0x80

dlabel D_8013B8E0
    .incbin "xg1-us-image.bin", 0xF04E0, 0x4
    .word D_8013A920
    .incbin "xg1-us-image.bin", 0xF04E8, 0x14
    .word D_8013A9C0
    .incbin "xg1-us-image.bin", 0xF0500, 0x2C
    .word D_8013ABC0
    .incbin "xg1-us-image.bin", 0xF0530, 0x44
    .word D_8013AFC0
    .incbin "xg1-us-image.bin", 0xF0578, 0x70

dlabel D_8013B9E8
    .incbin "xg1-us-image.bin", 0xF05E8, 0x4
    .word D_8013B3C0
    .incbin "xg1-us-image.bin", 0xF05F0, 0x14
    .word D_8013A9C0
    .incbin "xg1-us-image.bin", 0xF0608, 0x2C
    .word D_8013B460
    .incbin "xg1-us-image.bin", 0xF0638, 0x3C
    .word D_8013ABC0
    .incbin "xg1-us-image.bin", 0xF0678, 0x4C
    .word D_8013AFC0
    .incbin "xg1-us-image.bin", 0xF06C8, 0x38

dlabel D_8013BB00
    .incbin "xg1-us-image.bin", 0xF0700, 0x4
    .word D_8013B860
    .incbin "xg1-us-image.bin", 0xF0708, 0x14
    .word D_8013A9C0
    .incbin "xg1-us-image.bin", 0xF0720, 0x2C
    .word D_8013ABC0
    .incbin "xg1-us-image.bin", 0xF0750, 0x4C
    .word D_8013AFC0
    .incbin "xg1-us-image.bin", 0xF07A0, 0x48

dlabel D_8013BBE8
    .incbin "xg1-us-image.bin", 0xF07E8, 0x1A0

dlabel D_8013BD88
    .incbin "xg1-us-image.bin", 0xF0988, 0x200

dlabel D_8013BF88
    .incbin "xg1-us-image.bin", 0xF0B88, 0x150

dlabel D_8013C0D8
    .incbin "xg1-us-image.bin", 0xF0CD8, 0x200

dlabel D_8013C2D8
    .incbin "xg1-us-image.bin", 0xF0ED8, 0x110

dlabel D_8013C3E8
    .incbin "xg1-us-image.bin", 0xF0FE8, 0x1E0

dlabel D_8013C5C8
    .incbin "xg1-us-image.bin", 0xF11C8, 0x30

dlabel D_8013C5F8
    .incbin "xg1-us-image.bin", 0xF11F8, 0x150

dlabel D_8013C748
    .incbin "xg1-us-image.bin", 0xF1348, 0x200

dlabel D_8013C948
    .incbin "xg1-us-image.bin", 0xF1548, 0xB20

dlabel D_8013D468
    .incbin "xg1-us-image.bin", 0xF2068, 0x200

dlabel D_8013D668
    .incbin "xg1-us-image.bin", 0xF2268, 0x200

dlabel D_8013D868
    .incbin "xg1-us-image.bin", 0xF2468, 0x230

dlabel g_adAreaExplosionDetail
    .incbin "xg1-us-image.bin", 0xF2698, 0x4
    .word D_8013BBE8
    .incbin "xg1-us-image.bin", 0xF26A0, 0xD0

dlabel g_adAreaExplosionShell
    .incbin "xg1-us-image.bin", 0xF2770, 0x4
    .word D_8013BD88
    .incbin "xg1-us-image.bin", 0xF2778, 0xDC
    .word D_8013BF88
    .incbin "xg1-us-image.bin", 0xF2858, 0x88

dlabel g_adAreaExplosionTripleShellFirst
    .incbin "xg1-us-image.bin", 0xF28E0, 0x4
    .word D_8013C0D8
    .incbin "xg1-us-image.bin", 0xF28E8, 0x9C
    .word D_8013C2D8
    .incbin "xg1-us-image.bin", 0xF2988, 0x58

dlabel g_adAreaExplosionTripleShellSecond
    .incbin "xg1-us-image.bin", 0xF29E0, 0x4
    .word D_8013C3E8
    .incbin "xg1-us-image.bin", 0xF29E8, 0x54
    .word D_8013C5C8
    .incbin "xg1-us-image.bin", 0xF2A40, 0x10

dlabel g_adAreaExplosionTripleShellThird
    .incbin "xg1-us-image.bin", 0xF2A50, 0x4
    .word D_8013C5F8
    .incbin "xg1-us-image.bin", 0xF2A58, 0x38

dlabel g_adShockwaveRingShell
    .incbin "xg1-us-image.bin", 0xF2A90, 0x4
    .word D_8013C748
    .incbin "xg1-us-image.bin", 0xF2A98, 0xBC
    .word D_8013C948
    .incbin "xg1-us-image.bin", 0xF2B58, 0xA0

dlabel g_adSpinningAreaBlastShell
    .incbin "xg1-us-image.bin", 0xF2BF8, 0x4
    .word D_8013D468
    .incbin "xg1-us-image.bin", 0xF2C00, 0x64
    .word D_8013D668
    .incbin "xg1-us-image.bin", 0xF2C68, 0x5C
    .word D_8013D868
    .incbin "xg1-us-image.bin", 0xF2CC8, 0x10

dlabel g_abAreaExplosionTexture
    .incbin "xg1-us-image.bin", 0xF2CD8, 0x200

dlabel D_8013E2D8
    .incbin "xg1-us-image.bin", 0xF2ED8, 0x200

dlabel D_8013E4D8
    .incbin "xg1-us-image.bin", 0xF30D8, 0x800

dlabel D_8013ECD8
    .incbin "xg1-us-image.bin", 0xF38D8, 0x800

dlabel D_8013F4D8
    .incbin "xg1-us-image.bin", 0xF40D8, 0x200

dlabel g_aabCameraBillboardTextures
    .incbin "xg1-us-image.bin", 0xF42D8, 0x600

dlabel g_abCameraBillboardDetailTexture
    .incbin "xg1-us-image.bin", 0xF48D8, 0x200

dlabel D_8013FED8
    .incbin "xg1-us-image.bin", 0xF4AD8, 0x800

dlabel D_801406D8
    .incbin "xg1-us-image.bin", 0xF52D8, 0x200

dlabel D_801408D8
    .incbin "xg1-us-image.bin", 0xF54D8, 0xC00

dlabel D_801414D8
    .incbin "xg1-us-image.bin", 0xF60D8, 0x200

dlabel D_801416D8
    .incbin "xg1-us-image.bin", 0xF62D8, 0x200

dlabel D_801418D8
    .incbin "xg1-us-image.bin", 0xF64D8, 0x150

dlabel D_80141A28
    .incbin "xg1-us-image.bin", 0xF6628, 0x200

dlabel D_80141C28
    .incbin "xg1-us-image.bin", 0xF6828, 0x200

dlabel D_80141E28
    .incbin "xg1-us-image.bin", 0xF6A28, 0x100

dlabel D_80141F28
    .incbin "xg1-us-image.bin", 0xF6B28, 0x200

dlabel D_80142128
    .incbin "xg1-us-image.bin", 0xF6D28, 0x200

dlabel D_80142328
    .incbin "xg1-us-image.bin", 0xF6F28, 0x1F0

dlabel D_80142518
    .incbin "xg1-us-image.bin", 0xF7118, 0x200

dlabel D_80142718
    .incbin "xg1-us-image.bin", 0xF7318, 0x200

dlabel D_80142918
    .incbin "xg1-us-image.bin", 0xF7518, 0x60

dlabel D_80142978
    .incbin "xg1-us-image.bin", 0xF7578, 0x1F0

dlabel D_80142B68
    .incbin "xg1-us-image.bin", 0xF7768, 0x200

dlabel D_80142D68
    .incbin "xg1-us-image.bin", 0xF7968, 0x90

dlabel D_80142DF8
    .incbin "xg1-us-image.bin", 0xF79F8, 0x200

dlabel D_80142FF8
    .incbin "xg1-us-image.bin", 0xF7BF8, 0x90

dlabel D_80143088
    .incbin "xg1-us-image.bin", 0xF7C88, 0x200

dlabel D_80143288
    .incbin "xg1-us-image.bin", 0xF7E88, 0x200

dlabel D_80143488
    .incbin "xg1-us-image.bin", 0xF8088, 0x50

dlabel D_801434D8
    .incbin "xg1-us-image.bin", 0xF80D8, 0x100

dlabel D_801435D8
    .incbin "xg1-us-image.bin", 0xF81D8, 0x200

dlabel D_801437D8
    .incbin "xg1-us-image.bin", 0xF83D8, 0x130

dlabel D_80143908
    .incbin "xg1-us-image.bin", 0xF8508, 0x1F0

dlabel D_80143AF8
    .incbin "xg1-us-image.bin", 0xF86F8, 0xC0

dlabel D_80143BB8
    .incbin "xg1-us-image.bin", 0xF87B8, 0x1F0

dlabel D_80143DA8
    .incbin "xg1-us-image.bin", 0xF89A8, 0x1F0

dlabel D_80143F98
    .incbin "xg1-us-image.bin", 0xF8B98, 0x180

dlabel D_80144118
    .incbin "xg1-us-image.bin", 0xF8D18, 0x200

dlabel D_80144318
    .incbin "xg1-us-image.bin", 0xF8F18, 0x180

dlabel D_80144498
    .incbin "xg1-us-image.bin", 0xF9098, 0x200

dlabel D_80144698
    .incbin "xg1-us-image.bin", 0xF9298, 0x1F0

dlabel D_80144888
    .incbin "xg1-us-image.bin", 0xF9488, 0x200

dlabel D_80144A88
    .incbin "xg1-us-image.bin", 0xF9688, 0xD0

dlabel D_80144B58
    .incbin "xg1-us-image.bin", 0xF9758, 0x200

dlabel D_80144D58
    .incbin "xg1-us-image.bin", 0xF9958, 0x180

dlabel D_80144ED8
    .incbin "xg1-us-image.bin", 0xF9AD8, 0xA0

dlabel D_80144F78
    .incbin "xg1-us-image.bin", 0xF9B78, 0x4
    .word D_801416D8
    .incbin "xg1-us-image.bin", 0xF9B80, 0xB4
    .word D_801418D8
    .incbin "xg1-us-image.bin", 0xF9C38, 0x58

dlabel D_80145090
    .incbin "xg1-us-image.bin", 0xF9C90, 0x4
    .word D_80141A28
    .incbin "xg1-us-image.bin", 0xF9C98, 0xC8

dlabel D_80145160
    .incbin "xg1-us-image.bin", 0xF9D60, 0x4
    .word D_80141C28
    .incbin "xg1-us-image.bin", 0xF9D68, 0xF4
    .word D_80141E28
    .incbin "xg1-us-image.bin", 0xF9E60, 0x40

dlabel D_801452A0
    .incbin "xg1-us-image.bin", 0xF9EA0, 0x4
    .word D_80141F28
    .incbin "xg1-us-image.bin", 0xF9EA8, 0xD0

dlabel D_80145378
    .incbin "xg1-us-image.bin", 0xF9F78, 0x4
    .word D_80142128
    .incbin "xg1-us-image.bin", 0xF9F80, 0x4C
    .word D_80142328
    .incbin "xg1-us-image.bin", 0xF9FD0, 0x3C
    .word D_80142518
    .incbin "xg1-us-image.bin", 0xFA010, 0x3C
    .word D_80142718
    .incbin "xg1-us-image.bin", 0xFA050, 0x7C
    .word D_80142918
    .incbin "xg1-us-image.bin", 0xFA0D0, 0x20

dlabel D_801454F0
    .incbin "xg1-us-image.bin", 0xFA0F0, 0x4
    .word D_80142978
    .incbin "xg1-us-image.bin", 0xFA0F8, 0xC0

dlabel D_801455B8
    .incbin "xg1-us-image.bin", 0xFA1B8, 0x4
    .word D_80142B68
    .incbin "xg1-us-image.bin", 0xFA1C0, 0xC4
    .word D_80142D68
    .incbin "xg1-us-image.bin", 0xFA288, 0x28

dlabel D_801456B0
    .incbin "xg1-us-image.bin", 0xFA2B0, 0x4
    .word D_80142DF8
    .incbin "xg1-us-image.bin", 0xFA2B8, 0xC4
    .word D_80142FF8
    .incbin "xg1-us-image.bin", 0xFA380, 0x28

dlabel D_801457A8
    .incbin "xg1-us-image.bin", 0xFA3A8, 0x4
    .word D_80143088
    .incbin "xg1-us-image.bin", 0xFA3B0, 0xAC
    .word D_80143288
    .incbin "xg1-us-image.bin", 0xFA460, 0xAC
    .word D_80143488
    .incbin "xg1-us-image.bin", 0xFA510, 0x18

dlabel D_80145928
    .incbin "xg1-us-image.bin", 0xFA528, 0x4
    .word D_801434D8
    .incbin "xg1-us-image.bin", 0xFA530, 0x70

dlabel D_801459A0
    .incbin "xg1-us-image.bin", 0xFA5A0, 0x4
    .word D_801435D8
    .incbin "xg1-us-image.bin", 0xFA5A8, 0xC4
    .word D_801437D8
    .incbin "xg1-us-image.bin", 0xFA670, 0x68

dlabel D_80145AD8
    .incbin "xg1-us-image.bin", 0xFA6D8, 0x4
    .word D_80143908
    .incbin "xg1-us-image.bin", 0xFA6E0, 0xC0

dlabel D_80145BA0
    .incbin "xg1-us-image.bin", 0xFA7A0, 0x4
    .word D_80143AF8
    .incbin "xg1-us-image.bin", 0xFA7A8, 0x58

dlabel D_80145C00
    .incbin "xg1-us-image.bin", 0xFA800, 0x4
    .word D_80143BB8
    .incbin "xg1-us-image.bin", 0xFA808, 0xC8

dlabel D_80145CD0
    .incbin "xg1-us-image.bin", 0xFA8D0, 0x4
    .word D_80143DA8
    .incbin "xg1-us-image.bin", 0xFA8D8, 0x8C
    .word D_80143F98
    .incbin "xg1-us-image.bin", 0xFA968, 0x30

dlabel D_80145D98
    .incbin "xg1-us-image.bin", 0xFA998, 0x4
    .word D_80144118
    .incbin "xg1-us-image.bin", 0xFA9A0, 0x9C
    .word D_80144318
    .incbin "xg1-us-image.bin", 0xFAA40, 0x50

dlabel D_80145E90
    .incbin "xg1-us-image.bin", 0xFAA90, 0x4
    .word D_80144498
    .incbin "xg1-us-image.bin", 0xFAA98, 0x4C
    .word D_80144698
    .incbin "xg1-us-image.bin", 0xFAAE8, 0x3C
    .word D_80144888
    .incbin "xg1-us-image.bin", 0xFAB28, 0x6C
    .word D_80144A88
    .incbin "xg1-us-image.bin", 0xFAB98, 0x38

dlabel D_80145FD0
    .incbin "xg1-us-image.bin", 0xFABD0, 0x4
    .word D_80144B58
    .incbin "xg1-us-image.bin", 0xFABD8, 0xBC
    .word D_80144D58
    .incbin "xg1-us-image.bin", 0xFAC98, 0x88

dlabel D_80146120
    .incbin "xg1-us-image.bin", 0xFAD20, 0x4
    .word D_80144ED8
    .incbin "xg1-us-image.bin", 0xFAD28, 0x38

dlabel D_80146160
    .incbin "xg1-us-image.bin", 0xFAD60, 0x200

dlabel D_80146360
    .incbin "xg1-us-image.bin", 0xFAF60, 0x200

dlabel D_80146560
    .incbin "xg1-us-image.bin", 0xFB160, 0x200

dlabel D_80146760
    .incbin "xg1-us-image.bin", 0xFB360, 0x200

dlabel D_80146960
    .incbin "xg1-us-image.bin", 0xFB560, 0x200

dlabel D_80146B60
    .incbin "xg1-us-image.bin", 0xFB760, 0x200

dlabel D_80146D60
    .incbin "xg1-us-image.bin", 0xFB960, 0x200

dlabel D_80146F60
    .incbin "xg1-us-image.bin", 0xFBB60, 0x200

dlabel D_80147160
    .incbin "xg1-us-image.bin", 0xFBD60, 0x200

dlabel D_80147360
    .incbin "xg1-us-image.bin", 0xFBF60, 0x200

dlabel D_80147560
    .incbin "xg1-us-image.bin", 0xFC160, 0x200

dlabel D_80147760
    .incbin "xg1-us-image.bin", 0xFC360, 0x200

dlabel D_80147960
    .incbin "xg1-us-image.bin", 0xFC560, 0x200

dlabel D_80147B60
    .incbin "xg1-us-image.bin", 0xFC760, 0x200

dlabel D_80147D60
    .incbin "xg1-us-image.bin", 0xFC960, 0x200

dlabel D_80147F60
    .incbin "xg1-us-image.bin", 0xFCB60, 0x200

dlabel D_80148160
    .incbin "xg1-us-image.bin", 0xFCD60, 0x200

dlabel D_80148360
    .incbin "xg1-us-image.bin", 0xFCF60, 0x180

dlabel g_adRacerImpactFieldMesh
    .incbin "xg1-us-image.bin", 0xFD0E0, 0x4
    .word D_80147F60
    .incbin "xg1-us-image.bin", 0xFD0E8, 0xD4
    .word D_80148160
    .incbin "xg1-us-image.bin", 0xFD1C0, 0x9C
    .word D_80148360
    .incbin "xg1-us-image.bin", 0xFD260, 0x90

dlabel g_aabRacerImpactHealthColors
    .incbin "xg1-us-image.bin", 0xFD2F0, 0x198

dlabel D_80148888
    .incbin "xg1-us-image.bin", 0xFD488, 0x100

dlabel g_abRacerImpactFlashTexture
    .incbin "xg1-us-image.bin", 0xFD588, 0x200

dlabel D_80148B88
    .incbin "xg1-us-image.bin", 0xFD788, 0x200

dlabel D_80148D88
    .incbin "xg1-us-image.bin", 0xFD988, 0x400

dlabel D_80149188
    .incbin "xg1-us-image.bin", 0xFDD88, 0x400

dlabel D_80149588
    .incbin "xg1-us-image.bin", 0xFE188, 0x200

dlabel D_80149788
    .incbin "xg1-us-image.bin", 0xFE388, 0x400

dlabel D_80149B88
    .incbin "xg1-us-image.bin", 0xFE788, 0x400

dlabel D_80149F88
    .incbin "xg1-us-image.bin", 0xFEB88, 0x200

dlabel D_8014A188
    .incbin "xg1-us-image.bin", 0xFED88, 0x200

dlabel D_8014A388
    .incbin "xg1-us-image.bin", 0xFEF88, 0x200

dlabel D_8014A588
    .incbin "xg1-us-image.bin", 0xFF188, 0x200

dlabel D_8014A788
    .incbin "xg1-us-image.bin", 0xFF388, 0x200

dlabel D_8014A988
    .incbin "xg1-us-image.bin", 0xFF588, 0x200

dlabel D_8014AB88
    .incbin "xg1-us-image.bin", 0xFF788, 0x1E0

dlabel D_8014AD68
    .incbin "xg1-us-image.bin", 0xFF968, 0x200

dlabel D_8014AF68
    .incbin "xg1-us-image.bin", 0xFFB68, 0x1F0

dlabel D_8014B158
    .incbin "xg1-us-image.bin", 0xFFD58, 0x200

dlabel D_8014B358
    .incbin "xg1-us-image.bin", 0xFFF58, 0x200

dlabel D_8014B558
    .incbin "xg1-us-image.bin", 0x100158, 0x1E0

dlabel D_8014B738
    .incbin "xg1-us-image.bin", 0x100338, 0x1E0

dlabel D_8014B918
    .incbin "xg1-us-image.bin", 0x100518, 0x1F0

dlabel D_8014BB08
    .incbin "xg1-us-image.bin", 0x100708, 0x1B0

dlabel g_adScrollingDecorationFirstLayer
    .incbin "xg1-us-image.bin", 0x1008B8, 0x4
    .word D_80149F88
    .incbin "xg1-us-image.bin", 0x1008C0, 0x9C
    .word D_8014A188
    .incbin "xg1-us-image.bin", 0x100960, 0x94
    .word D_8014A388
    .incbin "xg1-us-image.bin", 0x1009F8, 0x74
    .word D_8014A588
    .incbin "xg1-us-image.bin", 0x100A70, 0x94
    .word D_8014A788
    .incbin "xg1-us-image.bin", 0x100B08, 0x94
    .word D_8014A988
    .incbin "xg1-us-image.bin", 0x100BA0, 0x78

dlabel g_adScrollingDecorationSecondLayer
    .incbin "xg1-us-image.bin", 0x100C18, 0x4
    .word D_8014AB88
    .incbin "xg1-us-image.bin", 0x100C20, 0x34
    .word D_8014AD68
    .incbin "xg1-us-image.bin", 0x100C58, 0x3C
    .word D_8014AF68
    .incbin "xg1-us-image.bin", 0x100C98, 0x34
    .word D_8014B158
    .incbin "xg1-us-image.bin", 0x100CD0, 0x34
    .word D_8014B358
    .incbin "xg1-us-image.bin", 0x100D08, 0x34
    .word D_8014B558
    .incbin "xg1-us-image.bin", 0x100D40, 0x2C
    .word D_8014B738
    .incbin "xg1-us-image.bin", 0x100D70, 0x2C
    .word D_8014B918
    .incbin "xg1-us-image.bin", 0x100DA0, 0x34
    .word D_8014BB08
    .incbin "xg1-us-image.bin", 0x100DD8, 0x38

dlabel D_8014C210
    .incbin "xg1-us-image.bin", 0x100E10, 0x200

dlabel D_8014C410
    .incbin "xg1-us-image.bin", 0x101010, 0x200

dlabel D_8014C610
    .incbin "xg1-us-image.bin", 0x101210, 0x200

dlabel D_8014C810
    .incbin "xg1-us-image.bin", 0x101410, 0x200

dlabel D_8014CA10
    .incbin "xg1-us-image.bin", 0x101610, 0x200

dlabel D_8014CC10
    .incbin "xg1-us-image.bin", 0x101810, 0xC0

dlabel g_adGuidedProjectileMesh
    .incbin "xg1-us-image.bin", 0x1018D0, 0x4
    .word D_8014CA10
    .incbin "xg1-us-image.bin", 0x1018D8, 0xC4
    .word D_8014CC10
    .incbin "xg1-us-image.bin", 0x1019A0, 0x30

dlabel D_8014CDD0
    .incbin "xg1-us-image.bin", 0x1019D0, 0x200

dlabel D_8014CFD0
    .incbin "xg1-us-image.bin", 0x101BD0, 0x200

dlabel D_8014D1D0
    .incbin "xg1-us-image.bin", 0x101DD0, 0x200

dlabel D_8014D3D0
    .incbin "xg1-us-image.bin", 0x101FD0, 0x200

dlabel D_8014D5D0
    .incbin "xg1-us-image.bin", 0x1021D0, 0x100

dlabel g_adSpeedSiphonMesh
    .incbin "xg1-us-image.bin", 0x1022D0, 0x4
    .word D_8014D1D0
    .incbin "xg1-us-image.bin", 0x1022D8, 0xB4
    .word D_8014D3D0
    .incbin "xg1-us-image.bin", 0x102390, 0xAC
    .word D_8014D5D0
    .incbin "xg1-us-image.bin", 0x102440, 0x40

dlabel D_8014D880
    .incbin "xg1-us-image.bin", 0x102480, 0x200

dlabel D_8014DA80
    .incbin "xg1-us-image.bin", 0x102680, 0x200

dlabel D_8014DC80
    .incbin "xg1-us-image.bin", 0x102880, 0x150

dlabel D_8014DDD0
    .incbin "xg1-us-image.bin", 0x1029D0, 0x80

dlabel D_8014DE50
    .incbin "xg1-us-image.bin", 0x102A50, 0x20

dlabel D_8014DE70
    .incbin "xg1-us-image.bin", 0x102A70, 0x80

dlabel D_8014DEF0
    .incbin "xg1-us-image.bin", 0x102AF0, 0x20

dlabel D_8014DF10
    .incbin "xg1-us-image.bin", 0x102B10, 0x200

dlabel D_8014E110
    .incbin "xg1-us-image.bin", 0x102D10, 0x200

dlabel D_8014E310
    .incbin "xg1-us-image.bin", 0x102F10, 0x100

dlabel D_8014E410
    .incbin "xg1-us-image.bin", 0x103010, 0x100

dlabel D_8014E510
    .incbin "xg1-us-image.bin", 0x103110, 0x80

dlabel D_8014E590
    .incbin "xg1-us-image.bin", 0x103190, 0x20

dlabel D_8014E5B0
    .incbin "xg1-us-image.bin", 0x1031B0, 0x80

dlabel D_8014E630
    .incbin "xg1-us-image.bin", 0x103230, 0x20

dlabel D_8014E650
    .incbin "xg1-us-image.bin", 0x103250, 0x100

dlabel D_8014E750
    .incbin "xg1-us-image.bin", 0x103350, 0x200

dlabel g_adWeaponDefaultAttachment
    .incbin "xg1-us-image.bin", 0x103550, 0x4
    .word D_8014DC80
    .incbin "xg1-us-image.bin", 0x103558, 0x14
    .word D_8014DE50
    .incbin "xg1-us-image.bin", 0x103570, 0x2C
    .word D_8014DDD0
    .incbin "xg1-us-image.bin", 0x1035A0, 0x4C
    .word D_8014DEF0
    .incbin "xg1-us-image.bin", 0x1035F0, 0x2C
    .word D_8014DE70
    .incbin "xg1-us-image.bin", 0x103620, 0x54
    .word D_8014DF10
    .incbin "xg1-us-image.bin", 0x103678, 0x2C
    .word D_8014E110
    .incbin "xg1-us-image.bin", 0x1036A8, 0xAC
    .word D_8014E310
    .incbin "xg1-us-image.bin", 0x103758, 0xD8

dlabel g_adWeaponDefaultAttachmentDetail
    .incbin "xg1-us-image.bin", 0x103830, 0x4
    .word D_8014E410
    .incbin "xg1-us-image.bin", 0x103838, 0x14
    .word D_8014E590
    .incbin "xg1-us-image.bin", 0x103850, 0x2C
    .word D_8014E510
    .incbin "xg1-us-image.bin", 0x103880, 0x44
    .word D_8014E630
    .incbin "xg1-us-image.bin", 0x1038C8, 0x2C
    .word D_8014E5B0
    .incbin "xg1-us-image.bin", 0x1038F8, 0x54
    .word D_8014E750
    .incbin "xg1-us-image.bin", 0x103950, 0x2C
    .word D_8014E650
    .incbin "xg1-us-image.bin", 0x103980, 0xB0

dlabel D_8014EE30
    .incbin "xg1-us-image.bin", 0x103A30, 0x200

dlabel D_8014F030
    .incbin "xg1-us-image.bin", 0x103C30, 0x100

dlabel D_8014F130
    .incbin "xg1-us-image.bin", 0x103D30, 0x4
    .word D_8014EE30
    .incbin "xg1-us-image.bin", 0x103D38, 0xB4
    .word D_8014F030
    .incbin "xg1-us-image.bin", 0x103DF0, 0x50

dlabel g_abBeamEmitterFieldTexture
    .incbin "xg1-us-image.bin", 0x103E40, 0x200

dlabel g_sLensFlareGhostAtlas
    .incbin "xg1-us-image.bin", 0x104040, 0x598

dlabel g_abLensFlareHaloTextures
    .incbin "xg1-us-image.bin", 0x1045D8, 0x1820

dlabel D_801511F8
    .incbin "xg1-us-image.bin", 0x105DF8, 0x820

dlabel g_sAnimatedParticleTexture
    .incbin "xg1-us-image.bin", 0x106618, 0x980

dlabel g_sDirectionalParticleTexture
    .incbin "xg1-us-image.bin", 0x106F98, 0x980

dlabel D_80152D18
    .incbin "xg1-us-image.bin", 0x107918, 0xE0

dlabel D_80152DF8
    .incbin "xg1-us-image.bin", 0x1079F8, 0x200

dlabel D_80152FF8
    .incbin "xg1-us-image.bin", 0x107BF8, 0x20

dlabel D_80153018
    .incbin "xg1-us-image.bin", 0x107C18, 0x200

dlabel D_80153218
    .incbin "xg1-us-image.bin", 0x107E18, 0x20

dlabel D_80153238
    .incbin "xg1-us-image.bin", 0x107E38, 0x200

dlabel D_80153438
    .incbin "xg1-us-image.bin", 0x108038, 0x20

dlabel D_80153458
    .incbin "xg1-us-image.bin", 0x108058, 0x200

dlabel D_80153658
    .incbin "xg1-us-image.bin", 0x108258, 0x20

dlabel g_adViewportRotatingModel
    .incbin "xg1-us-image.bin", 0x108278, 0x4
    .word D_80152D18
    .incbin "xg1-us-image.bin", 0x108280, 0x14
    .word D_80152FF8
    .incbin "xg1-us-image.bin", 0x108298, 0x2C
    .word D_80152DF8
    .incbin "xg1-us-image.bin", 0x1082C8, 0x3C
    .word D_80153218
    .incbin "xg1-us-image.bin", 0x108308, 0x2C
    .word D_80153018
    .incbin "xg1-us-image.bin", 0x108338, 0xDC
    .word D_80153438
    .incbin "xg1-us-image.bin", 0x108418, 0x2C
    .word D_80153238
    .incbin "xg1-us-image.bin", 0x108448, 0x8C
    .word D_80153658
    .incbin "xg1-us-image.bin", 0x1084D8, 0x2C
    .word D_80153458
    .incbin "xg1-us-image.bin", 0x108508, 0xB0
