.include "macro.inc"

.section .data, "wa"
.balign 16
.space 0x8

dlabel g_adSecondaryRuntimeImage
    .incbin "xg1-us-image.bin", 0x50498, 0x4

dlabel D_8009B89C
    .incbin "xg1-us-image.bin", 0x5049C, 0x4

.align 3

dlabel D_8009B8A0
    .incbin "xg1-us-image.bin", 0x504A0, 0x8

dlabel D_8009B8A8
    .incbin "xg1-us-image.bin", 0x504A8, 0x4

dlabel D_8009B8AC
    .incbin "xg1-us-image.bin", 0x504AC, 0x4

dlabel jtbl_8009B8B0
    .word 0
    .word 0
    .word 0
    .word 0
    .word 0
    .word 0

dlabel D_8009B8C8
    .incbin "xg1-us-image.bin", 0x504C8, 0x8

.align 3

dlabel D_8009B8D0
    .incbin "xg1-us-image.bin", 0x504D0, 0x8

.align 3

dlabel D_8009B8D8
    .incbin "xg1-us-image.bin", 0x504D8, 0x8

dlabel D_8009B8E0
    .incbin "xg1-us-image.bin", 0x504E0, 0x8

.align 3

dlabel D_8009B8E8
    .incbin "xg1-us-image.bin", 0x504E8, 0x8

.align 3

dlabel D_8009B8F0
    .incbin "xg1-us-image.bin", 0x504F0, 0x8

.align 3

dlabel D_8009B8F8
    .incbin "xg1-us-image.bin", 0x504F8, 0x8

.align 3

dlabel D_8009B900
    .incbin "xg1-us-image.bin", 0x50500, 0x8

.align 3

dlabel D_8009B908
    .incbin "xg1-us-image.bin", 0x50508, 0x8

.align 3

dlabel D_8009B910
    .incbin "xg1-us-image.bin", 0x50510, 0x8

.align 3

dlabel D_8009B918
    .incbin "xg1-us-image.bin", 0x50518, 0x8

.align 3

dlabel D_8009B920
    .incbin "xg1-us-image.bin", 0x50520, 0x8

dlabel D_8009B928
    .incbin "xg1-us-image.bin", 0x50528, 0x4

dlabel D_8009B92C
    .incbin "xg1-us-image.bin", 0x5052C, 0x4

dlabel D_8009B930
    .incbin "xg1-us-image.bin", 0x50530, 0x4

dlabel D_8009B934
    .incbin "xg1-us-image.bin", 0x50534, 0x4

dlabel jtbl_8009B938
    .word 0
    .word 0
    .word 0
    .word 0
    .word 0
    .word 0
    .word 0
    .word 0
    .word 0
    .word 0
    .word 0
    .word 0
    .word 0
    .word 0
    .word 0
    .word 0
    .word 0
    .word 0
    .word 0
    .word 0
    .word 0
    .word 0

.align 3

dlabel D_8009B990
    .incbin "xg1-us-image.bin", 0x50590, 0x8

dlabel D_8009B998
    .incbin "xg1-us-image.bin", 0x50598, 0x8

.align 3

dlabel D_8009B9A0
    .incbin "xg1-us-image.bin", 0x505A0, 0x8

.align 3

dlabel D_8009B9A8
    .incbin "xg1-us-image.bin", 0x505A8, 0x8

.align 3

dlabel D_8009B9B0
    .incbin "xg1-us-image.bin", 0x505B0, 0x8

.align 3

dlabel D_8009B9B8
    .incbin "xg1-us-image.bin", 0x505B8, 0x8

dlabel D_8009B9C0
    .incbin "xg1-us-image.bin", 0x505C0, 0x8

.align 3

dlabel D_8009B9C8
    .incbin "xg1-us-image.bin", 0x505C8, 0x8

.align 3

dlabel D_8009B9D0
    .incbin "xg1-us-image.bin", 0x505D0, 0x8

.align 3

dlabel D_8009B9D8
    .incbin "xg1-us-image.bin", 0x505D8, 0x8

dlabel D_8009B9E0
    .incbin "xg1-us-image.bin", 0x505E0, 0x4

dlabel D_8009B9E4
    .incbin "xg1-us-image.bin", 0x505E4, 0x4

dlabel D_8009B9E8
    .incbin "xg1-us-image.bin", 0x505E8, 0x4

dlabel D_8009B9EC
    .incbin "xg1-us-image.bin", 0x505EC, 0x4

dlabel D_8009B9F0
    .incbin "xg1-us-image.bin", 0x505F0, 0x4

dlabel D_8009B9F4
    .incbin "xg1-us-image.bin", 0x505F4, 0x4

dlabel jtbl_8009B9F8
    .word 0
    .word 0
    .word 0
    .word 0
    .word 0
    .word 0
    .word 0
    .word 0
    .word 0
    .word 0
    .word 0

dlabel D_8009BA24
    .incbin "xg1-us-image.bin", 0x50624, 0x4

dlabel D_8009BA28
    .incbin "xg1-us-image.bin", 0x50628, 0x4

dlabel D_8009BA2C
    .incbin "xg1-us-image.bin", 0x5062C, 0x4

dlabel D_8009BA30
    .incbin "xg1-us-image.bin", 0x50630, 0x8

.align 3

dlabel D_8009BA38
    .incbin "xg1-us-image.bin", 0x50638, 0x8

dlabel D_8009BA40
    .incbin "xg1-us-image.bin", 0x50640, 0x4

dlabel D_8009BA44
    .incbin "xg1-us-image.bin", 0x50644, 0x4

dlabel D_8009BA48
    .incbin "xg1-us-image.bin", 0x50648, 0x8

.align 3

dlabel D_8009BA50
    .incbin "xg1-us-image.bin", 0x50650, 0x8

dlabel D_8009BA58
    .incbin "xg1-us-image.bin", 0x50658, 0x4

dlabel D_8009BA5C
    .incbin "xg1-us-image.bin", 0x5065C, 0x4

dlabel D_8009BA60
    .incbin "xg1-us-image.bin", 0x50660, 0x4

dlabel D_8009BA64
    .incbin "xg1-us-image.bin", 0x50664, 0x4

dlabel D_8009BA68
    .incbin "xg1-us-image.bin", 0x50668, 0x4

dlabel D_8009BA6C
    .incbin "xg1-us-image.bin", 0x5066C, 0x4

dlabel D_8009BA70
    .incbin "xg1-us-image.bin", 0x50670, 0x4

dlabel D_8009BA74
    .incbin "xg1-us-image.bin", 0x50674, 0x4

dlabel D_8009BA78
    .incbin "xg1-us-image.bin", 0x50678, 0x4

dlabel D_8009BA7C
    .incbin "xg1-us-image.bin", 0x5067C, 0x4

dlabel D_8009BA80
    .incbin "xg1-us-image.bin", 0x50680, 0x4

dlabel D_8009BA84
    .incbin "xg1-us-image.bin", 0x50684, 0x4

.align 3

dlabel D_8009BA88
    .incbin "xg1-us-image.bin", 0x50688, 0x8

.align 3

dlabel D_8009BA90
    .incbin "xg1-us-image.bin", 0x50690, 0x8

.align 3

dlabel D_8009BA98
    .incbin "xg1-us-image.bin", 0x50698, 0x8

.align 3

dlabel D_8009BAA0
    .incbin "xg1-us-image.bin", 0x506A0, 0x8

.align 3

dlabel D_8009BAA8
    .incbin "xg1-us-image.bin", 0x506A8, 0x8

dlabel D_8009BAB0
    .incbin "xg1-us-image.bin", 0x506B0, 0x4

dlabel D_8009BAB4
    .incbin "xg1-us-image.bin", 0x506B4, 0x4

dlabel D_8009BAB8
    .incbin "xg1-us-image.bin", 0x506B8, 0x4

dlabel D_8009BABC
    .incbin "xg1-us-image.bin", 0x506BC, 0x4

.align 3

dlabel D_8009BAC0
    .incbin "xg1-us-image.bin", 0x506C0, 0x8

dlabel D_8009BAC8
    .incbin "xg1-us-image.bin", 0x506C8, 0x4

dlabel D_8009BACC
    .incbin "xg1-us-image.bin", 0x506CC, 0x4

dlabel D_8009BAD0
    .incbin "xg1-us-image.bin", 0x506D0, 0x8

.align 3

dlabel D_8009BAD8
    .incbin "xg1-us-image.bin", 0x506D8, 0x8

.align 3

dlabel D_8009BAE0
    .incbin "xg1-us-image.bin", 0x506E0, 0x8

.align 3

dlabel D_8009BAE8
    .incbin "xg1-us-image.bin", 0x506E8, 0x8

.align 3

dlabel D_8009BAF0
    .incbin "xg1-us-image.bin", 0x506F0, 0x8

.align 3

dlabel D_8009BAF8
    .incbin "xg1-us-image.bin", 0x506F8, 0x8

dlabel D_8009BB00
    .incbin "xg1-us-image.bin", 0x50700, 0x8

.align 3

dlabel D_8009BB08
    .incbin "xg1-us-image.bin", 0x50708, 0x8

dlabel D_8009BB10
    .incbin "xg1-us-image.bin", 0x50710, 0x4

dlabel D_8009BB14
    .incbin "xg1-us-image.bin", 0x50714, 0x4

.align 3

dlabel D_8009BB18
    .incbin "xg1-us-image.bin", 0x50718, 0x8

.align 3

dlabel D_8009BB20
    .incbin "xg1-us-image.bin", 0x50720, 0x8

.align 3

dlabel D_8009BB28
    .incbin "xg1-us-image.bin", 0x50728, 0x8

.align 3

dlabel D_8009BB30
    .incbin "xg1-us-image.bin", 0x50730, 0x8

dlabel D_8009BB38
    .incbin "xg1-us-image.bin", 0x50738, 0x4

dlabel D_8009BB3C
    .incbin "xg1-us-image.bin", 0x5073C, 0x4

dlabel D_8009BB40
    .incbin "xg1-us-image.bin", 0x50740, 0x4

dlabel D_8009BB44
    .incbin "xg1-us-image.bin", 0x50744, 0x4

dlabel D_8009BB48
    .incbin "xg1-us-image.bin", 0x50748, 0x4

dlabel D_8009BB4C
    .incbin "xg1-us-image.bin", 0x5074C, 0x4

dlabel D_8009BB50
    .incbin "xg1-us-image.bin", 0x50750, 0x4

dlabel D_8009BB54
    .incbin "xg1-us-image.bin", 0x50754, 0x4

.align 3

dlabel D_8009BB58
    .incbin "xg1-us-image.bin", 0x50758, 0x8

dlabel D_8009BB60
    .incbin "xg1-us-image.bin", 0x50760, 0x4

dlabel g_flTrackPathUpVectorScale
    .incbin "xg1-us-image.bin", 0x50764, 0x4

dlabel g_flTrackPathSideAverageScale
    .incbin "xg1-us-image.bin", 0x50768, 0x4

dlabel g_flTrackPathSideWidthScale
    .incbin "xg1-us-image.bin", 0x5076C, 0x4

dlabel g_flTrackPathTerminalProgress
    .incbin "xg1-us-image.bin", 0x50770, 0x4

dlabel D_8009BB74
    .incbin "xg1-us-image.bin", 0x50774, 0x4

dlabel D_8009BB78
    .incbin "xg1-us-image.bin", 0x50778, 0x4

dlabel D_8009BB7C
    .incbin "xg1-us-image.bin", 0x5077C, 0x4

dlabel D_8009BB80
    .incbin "xg1-us-image.bin", 0x50780, 0x4

dlabel D_8009BB84
    .incbin "xg1-us-image.bin", 0x50784, 0x4

dlabel D_8009BB88
    .incbin "xg1-us-image.bin", 0x50788, 0x4

dlabel D_8009BB8C
    .incbin "xg1-us-image.bin", 0x5078C, 0x4

dlabel D_8009BB90
    .incbin "xg1-us-image.bin", 0x50790, 0x4

dlabel D_8009BB94
    .incbin "xg1-us-image.bin", 0x50794, 0x4

dlabel D_8009BB98
    .incbin "xg1-us-image.bin", 0x50798, 0x4

dlabel g_flInputSpeedTarget
    .incbin "xg1-us-image.bin", 0x5079C, 0x4

dlabel g_flInputSpeedRiseLimit
    .incbin "xg1-us-image.bin", 0x507A0, 0x8

.align 3

dlabel g_dInputSpeedRiseFactor
    .incbin "xg1-us-image.bin", 0x507A8, 0x8

dlabel g_flInputSpeedFallLimit
    .incbin "xg1-us-image.bin", 0x507B0, 0x8

.align 3

dlabel g_dInputSpeedFallFactor
    .incbin "xg1-us-image.bin", 0x507B8, 0x8

dlabel g_flInitialVelocitySpeedLimit
    .incbin "xg1-us-image.bin", 0x507C0, 0x4

dlabel g_flInitialVelocityScale
    .incbin "xg1-us-image.bin", 0x507C4, 0x4

.align 3

dlabel g_dFinishDirectionTurnFactor
    .incbin "xg1-us-image.bin", 0x507C8, 0x8

dlabel g_flFinishDriftTarget
    .incbin "xg1-us-image.bin", 0x507D0, 0x8

.align 3

dlabel g_dFinishDriftResponse
    .incbin "xg1-us-image.bin", 0x507D8, 0x8

dlabel g_flLapWeaponEnergyReset
    .incbin "xg1-us-image.bin", 0x507E0, 0x4

dlabel g_flSteeringDisruptionScale
    .incbin "xg1-us-image.bin", 0x507E4, 0x4

dlabel g_flSteeringDisruptionBase
    .incbin "xg1-us-image.bin", 0x507E8, 0x4

dlabel g_flSteeringMinimum
    .incbin "xg1-us-image.bin", 0x507EC, 0x4

dlabel g_flSteeringMaximum
    .incbin "xg1-us-image.bin", 0x507F0, 0x4

dlabel g_flSteeringNormalizationScale
    .incbin "xg1-us-image.bin", 0x507F4, 0x4

.align 3

dlabel g_dSteeringCurveWeight
    .incbin "xg1-us-image.bin", 0x507F8, 0x8

dlabel g_flRacerProximityBase
    .incbin "xg1-us-image.bin", 0x50800, 0x8

.align 3

dlabel g_dRacerCollisionExtentScale
    .incbin "xg1-us-image.bin", 0x50808, 0x8

.align 3

dlabel g_dCollisionWeightComplement
    .incbin "xg1-us-image.bin", 0x50810, 0x8

dlabel g_flCollisionWeightComplement
    .incbin "xg1-us-image.bin", 0x50818, 0x4

dlabel g_flCollisionSoundLimitTest
    .incbin "xg1-us-image.bin", 0x5081C, 0x4

dlabel g_flCollisionSoundLimitValue
    .incbin "xg1-us-image.bin", 0x50820, 0x4

dlabel g_flCollisionSoundClampTest
    .incbin "xg1-us-image.bin", 0x50824, 0x4

dlabel g_flCollisionSoundClampValue
    .incbin "xg1-us-image.bin", 0x50828, 0x4

dlabel g_flRacerProximityScale
    .incbin "xg1-us-image.bin", 0x5082C, 0x4

.align 3

dlabel g_dRacerGapResponseScale
    .incbin "xg1-us-image.bin", 0x50830, 0x8

dlabel g_flFasterNeighborSpeedMargin
    .incbin "xg1-us-image.bin", 0x50838, 0x4

dlabel g_flSlowerNeighborSpeedMargin
    .incbin "xg1-us-image.bin", 0x5083C, 0x4

.align 3

dlabel g_dChassisAlignmentMinimum
    .incbin "xg1-us-image.bin", 0x50840, 0x8

.align 3

dlabel g_dChassisAlignmentLowerCorrection
    .incbin "xg1-us-image.bin", 0x50848, 0x8

.align 3

dlabel g_dChassisAlignmentMaximum
    .incbin "xg1-us-image.bin", 0x50850, 0x8

.align 3

dlabel g_dRearMovementHeldResponse
    .incbin "xg1-us-image.bin", 0x50858, 0x8

.align 3

dlabel g_dRearMovementAlternateResponse
    .incbin "xg1-us-image.bin", 0x50860, 0x8

.align 3

dlabel g_dRearMovementDefaultResponse
    .incbin "xg1-us-image.bin", 0x50868, 0x8

dlabel g_flRearProbeCorrectionLimitScale
    .incbin "xg1-us-image.bin", 0x50870, 0x4

dlabel g_flTrackCrossingVelocityScale
    .incbin "xg1-us-image.bin", 0x50874, 0x4

.align 3

dlabel g_dDirectionResponseMaximumTest
    .incbin "xg1-us-image.bin", 0x50878, 0x8

dlabel g_flDirectionResponseMaximum
    .incbin "xg1-us-image.bin", 0x50880, 0x8

.align 3

dlabel g_dDirectionResponseMinimumTest
    .incbin "xg1-us-image.bin", 0x50888, 0x8

dlabel g_flDirectionResponseMinimum
    .incbin "xg1-us-image.bin", 0x50890, 0x8

.align 3

dlabel g_dBoostActivationStrengthLimit
    .incbin "xg1-us-image.bin", 0x50898, 0x8

.align 3

dlabel g_dBoostActivationStrengthIncrease
    .incbin "xg1-us-image.bin", 0x508A0, 0x8

.align 3

dlabel g_dBoostDecayPerFrame
    .incbin "xg1-us-image.bin", 0x508A8, 0x8

dlabel g_flContactRumbleThreshold
    .incbin "xg1-us-image.bin", 0x508B0, 0x4

dlabel g_flDefaultContactRumbleThreshold
    .incbin "xg1-us-image.bin", 0x508B4, 0x4

dlabel g_flContactRumbleScale
    .incbin "xg1-us-image.bin", 0x508B8, 0x4

dlabel g_flContactRumbleMaximum
    .incbin "xg1-us-image.bin", 0x508BC, 0x4

dlabel g_flContactRumbleMinimum
    .incbin "xg1-us-image.bin", 0x508C0, 0x4

dlabel g_flContactSoundImpactMaximum
    .incbin "xg1-us-image.bin", 0x508C4, 0x4

dlabel g_flAlternateContactSoundThreshold
    .incbin "xg1-us-image.bin", 0x508C8, 0x8

.align 3

dlabel g_dAlternateContactSoundScale
    .incbin "xg1-us-image.bin", 0x508D0, 0x8

.align 3

dlabel g_dAlternateContactSoundMaximum
    .incbin "xg1-us-image.bin", 0x508D8, 0x8

dlabel g_flDefaultContactSoundThreshold
    .incbin "xg1-us-image.bin", 0x508E0, 0x8

.align 3

dlabel g_dDefaultContactSoundScale
    .incbin "xg1-us-image.bin", 0x508E8, 0x8

.align 3

dlabel g_dDefaultContactSoundMaximum
    .incbin "xg1-us-image.bin", 0x508F0, 0x8

dlabel g_flSteeringSpeedReference
    .incbin "xg1-us-image.bin", 0x508F8, 0x4

dlabel g_flSteeringLowSpeedScale
    .incbin "xg1-us-image.bin", 0x508FC, 0x4

dlabel g_flSteeringBaseScale
    .incbin "xg1-us-image.bin", 0x50900, 0x8

.align 3

dlabel g_dSteeringAngleScale
    .incbin "xg1-us-image.bin", 0x50908, 0x8

.align 3

dlabel g_dTrackDirectionProjectionMinimum
    .incbin "xg1-us-image.bin", 0x50910, 0x8

dlabel g_flTrackDirectionNudge
    .incbin "xg1-us-image.bin", 0x50918, 0x4

dlabel g_flNegativeTrackSideNudge
    .incbin "xg1-us-image.bin", 0x5091C, 0x4

dlabel g_flPositiveTrackSideNudge
    .incbin "xg1-us-image.bin", 0x50920, 0x4

dlabel g_flLowSpeedBrakeThreshold
    .incbin "xg1-us-image.bin", 0x50924, 0x4

.align 3

dlabel g_dLowSpeedBrakeImpulse
    .incbin "xg1-us-image.bin", 0x50928, 0x8

dlabel g_flBrakeSpeedReference
    .incbin "xg1-us-image.bin", 0x50930, 0x4

dlabel g_flHighSpeedBrakeDragScale
    .incbin "xg1-us-image.bin", 0x50934, 0x4

dlabel g_flLowSpeedBrakeDragBase
    .incbin "xg1-us-image.bin", 0x50938, 0x4

dlabel g_flHeldSlidePositiveThreshold
    .incbin "xg1-us-image.bin", 0x5093C, 0x4

dlabel g_flHeldSlideNegativeThreshold
    .incbin "xg1-us-image.bin", 0x50940, 0x8

.align 3

dlabel g_dSlidePositiveThreshold
    .incbin "xg1-us-image.bin", 0x50948, 0x8

.align 3

dlabel g_dSlideNegativeThreshold
    .incbin "xg1-us-image.bin", 0x50950, 0x8

.align 3

dlabel g_dHeldLateralFrictionScale
    .incbin "xg1-us-image.bin", 0x50958, 0x8

.align 3

dlabel g_dAccelerationOptionScale
    .incbin "xg1-us-image.bin", 0x50960, 0x8

dlabel g_flAccelerationSpeedGapThreshold
    .incbin "xg1-us-image.bin", 0x50968, 0x4

dlabel g_flNearTargetBoostUnit
    .incbin "xg1-us-image.bin", 0x5096C, 0x4

.align 3

dlabel g_dNearTargetAccelerationScale
    .incbin "xg1-us-image.bin", 0x50970, 0x8

dlabel g_flFarTargetBoostUnit
    .incbin "xg1-us-image.bin", 0x50978, 0x8

.align 3

dlabel g_dFarTargetAccelerationScale
    .incbin "xg1-us-image.bin", 0x50980, 0x8

.align 3

dlabel g_dFarTargetAccelerationReduction
    .incbin "xg1-us-image.bin", 0x50988, 0x8

.align 3

dlabel g_dBankResponse
    .incbin "xg1-us-image.bin", 0x50990, 0x8

.align 3

dlabel g_dRearContactParallelPerturbation
    .incbin "xg1-us-image.bin", 0x50998, 0x8

dlabel g_flAirborneSpeedTarget
    .incbin "xg1-us-image.bin", 0x509A0, 0x8

.align 3

dlabel g_dAirborneSpeedRiseFactor
    .incbin "xg1-us-image.bin", 0x509A8, 0x8

.align 3

dlabel g_dAirborneSpeedDecay
    .incbin "xg1-us-image.bin", 0x509B0, 0x8

dlabel g_flGroundSpeedSnapPositive
    .incbin "xg1-us-image.bin", 0x509B8, 0x4

dlabel g_flGroundSpeedSnapNegative
    .incbin "xg1-us-image.bin", 0x509BC, 0x4

dlabel g_flGroundSpeedSlowResponseThreshold
    .incbin "xg1-us-image.bin", 0x509C0, 0x8

.align 3

dlabel g_dGroundSpeedSlowResponse
    .incbin "xg1-us-image.bin", 0x509C8, 0x8

.align 3

dlabel g_dGroundSpeedFastResponse
    .incbin "xg1-us-image.bin", 0x509D0, 0x8

dlabel g_flTravelPhasePeriod
    .incbin "xg1-us-image.bin", 0x509D8, 0x4

dlabel g_flPitchInputMinimum
    .incbin "xg1-us-image.bin", 0x509DC, 0x4

dlabel g_flPitchInputMaximum
    .incbin "xg1-us-image.bin", 0x509E0, 0x4

dlabel g_flPitchInputScale
    .incbin "xg1-us-image.bin", 0x509E4, 0x4

dlabel g_flChassisPositionInterpolation
    .incbin "xg1-us-image.bin", 0x509E8, 0x8

.align 3

dlabel g_dFrontPitchGravityScale
    .incbin "xg1-us-image.bin", 0x509F0, 0x8

.align 3

dlabel g_dRearPitchGravityScale
    .incbin "xg1-us-image.bin", 0x509F8, 0x8

.align 3

dlabel g_dGravityUnit
    .incbin "xg1-us-image.bin", 0x50A00, 0x8

dlabel g_flSteeringDisruptionDecay
    .incbin "xg1-us-image.bin", 0x50A08, 0x8

.align 3

dlabel g_dSecondaryPointMinimumTest
    .incbin "xg1-us-image.bin", 0x50A10, 0x8

dlabel g_flRearSecondaryPointMinimum
    .incbin "xg1-us-image.bin", 0x50A18, 0x4

dlabel g_flSecondaryPointMaximum
    .incbin "xg1-us-image.bin", 0x50A1C, 0x4

dlabel g_flFrontSecondaryPointMinimum
    .incbin "xg1-us-image.bin", 0x50A20, 0x4

dlabel g_flRecoveryTrackDistance
    .incbin "xg1-us-image.bin", 0x50A24, 0x4

.align 3

dlabel g_dParticleDirectionPerturbation
    .incbin "xg1-us-image.bin", 0x50A28, 0x8

.align 3

dlabel g_dParticleRearOffset
    .incbin "xg1-us-image.bin", 0x50A30, 0x8

.align 3

dlabel g_dParticleUpVelocity
    .incbin "xg1-us-image.bin", 0x50A38, 0x8

dlabel g_flParticleGravityScale
    .incbin "xg1-us-image.bin", 0x50A40, 0x4

dlabel g_flChaseFormationInitialTargetGap
    .incbin "xg1-us-image.bin", 0x50A44, 0x4

.align 3

dlabel D_8009BE48
    .incbin "xg1-us-image.bin", 0x50A48, 0x8

.align 3

dlabel D_8009BE50
    .incbin "xg1-us-image.bin", 0x50A50, 0x8

.align 3

dlabel D_8009BE58
    .incbin "xg1-us-image.bin", 0x50A58, 0x8

.align 3

dlabel D_8009BE60
    .incbin "xg1-us-image.bin", 0x50A60, 0x8

.align 3

dlabel D_8009BE68
    .incbin "xg1-us-image.bin", 0x50A68, 0x8

.align 3

dlabel D_8009BE70
    .incbin "xg1-us-image.bin", 0x50A70, 0x8

.align 3

dlabel D_8009BE78
    .incbin "xg1-us-image.bin", 0x50A78, 0x8

.align 3

dlabel D_8009BE80
    .incbin "xg1-us-image.bin", 0x50A80, 0x8

dlabel D_8009BE88
    .incbin "xg1-us-image.bin", 0x50A88, 0x4

dlabel D_8009BE8C
    .incbin "xg1-us-image.bin", 0x50A8C, 0x4

dlabel D_8009BE90
    .incbin "xg1-us-image.bin", 0x50A90, 0x4

dlabel D_8009BE94
    .incbin "xg1-us-image.bin", 0x50A94, 0x4

dlabel D_8009BE98
    .incbin "xg1-us-image.bin", 0x50A98, 0x4

dlabel D_8009BE9C
    .incbin "xg1-us-image.bin", 0x50A9C, 0x4

dlabel D_8009BEA0
    .incbin "xg1-us-image.bin", 0x50AA0, 0x4

dlabel D_8009BEA4
    .incbin "xg1-us-image.bin", 0x50AA4, 0x4

dlabel D_8009BEA8
    .incbin "xg1-us-image.bin", 0x50AA8, 0x4

dlabel D_8009BEAC
    .incbin "xg1-us-image.bin", 0x50AAC, 0x4

dlabel D_8009BEB0
    .incbin "xg1-us-image.bin", 0x50AB0, 0x4

dlabel D_8009BEB4
    .incbin "xg1-us-image.bin", 0x50AB4, 0x4

dlabel D_8009BEB8
    .incbin "xg1-us-image.bin", 0x50AB8, 0x4

dlabel D_8009BEBC
    .incbin "xg1-us-image.bin", 0x50ABC, 0x4

dlabel D_8009BEC0
    .incbin "xg1-us-image.bin", 0x50AC0, 0x8

.align 3

dlabel D_8009BEC8
    .incbin "xg1-us-image.bin", 0x50AC8, 0x8

.align 3

dlabel D_8009BED0
    .incbin "xg1-us-image.bin", 0x50AD0, 0x8

dlabel D_8009BED8
    .incbin "xg1-us-image.bin", 0x50AD8, 0x8

.align 3

dlabel D_8009BEE0
    .incbin "xg1-us-image.bin", 0x50AE0, 0x8

dlabel D_8009BEE8
    .incbin "xg1-us-image.bin", 0x50AE8, 0x8

.align 3

dlabel D_8009BEF0
    .incbin "xg1-us-image.bin", 0x50AF0, 0x8

dlabel D_8009BEF8
    .incbin "xg1-us-image.bin", 0x50AF8, 0x4

dlabel D_8009BEFC
    .incbin "xg1-us-image.bin", 0x50AFC, 0x4

.align 3

dlabel D_8009BF00
    .incbin "xg1-us-image.bin", 0x50B00, 0x8

.align 3

dlabel D_8009BF08
    .incbin "xg1-us-image.bin", 0x50B08, 0x8

.align 3

dlabel D_8009BF10
    .incbin "xg1-us-image.bin", 0x50B10, 0x8

dlabel D_8009BF18
    .incbin "xg1-us-image.bin", 0x50B18, 0x8

.align 3

dlabel D_8009BF20
    .incbin "xg1-us-image.bin", 0x50B20, 0x8

.align 3

dlabel D_8009BF28
    .incbin "xg1-us-image.bin", 0x50B28, 0x8

.align 3

dlabel D_8009BF30
    .incbin "xg1-us-image.bin", 0x50B30, 0x8

.align 3

dlabel D_8009BF38
    .incbin "xg1-us-image.bin", 0x50B38, 0x8

dlabel D_8009BF40
    .incbin "xg1-us-image.bin", 0x50B40, 0x4

dlabel D_8009BF44
    .incbin "xg1-us-image.bin", 0x50B44, 0x4

dlabel D_8009BF48
    .incbin "xg1-us-image.bin", 0x50B48, 0x4

dlabel g_flAiLookAheadSpeedScale
    .incbin "xg1-us-image.bin", 0x50B4C, 0x4

dlabel g_flAiLookAheadInitialDistance
    .incbin "xg1-us-image.bin", 0x50B50, 0x8

.align 3

dlabel D_8009BF58
    .incbin "xg1-us-image.bin", 0x50B58, 0x8

dlabel D_8009BF60
    .incbin "xg1-us-image.bin", 0x50B60, 0x8

.align 3

dlabel D_8009BF68
    .incbin "xg1-us-image.bin", 0x50B68, 0x8

dlabel D_8009BF70
    .incbin "xg1-us-image.bin", 0x50B70, 0x4

dlabel D_8009BF74
    .incbin "xg1-us-image.bin", 0x50B74, 0x4

dlabel D_8009BF78
    .incbin "xg1-us-image.bin", 0x50B78, 0x4

dlabel D_8009BF7C
    .incbin "xg1-us-image.bin", 0x50B7C, 0x4

dlabel D_8009BF80
    .incbin "xg1-us-image.bin", 0x50B80, 0x4

dlabel D_8009BF84
    .incbin "xg1-us-image.bin", 0x50B84, 0x4

.align 3

dlabel D_8009BF88
    .incbin "xg1-us-image.bin", 0x50B88, 0x8

dlabel D_8009BF90
    .incbin "xg1-us-image.bin", 0x50B90, 0x4

dlabel D_8009BF94
    .incbin "xg1-us-image.bin", 0x50B94, 0x4

.align 3

dlabel D_8009BF98
    .incbin "xg1-us-image.bin", 0x50B98, 0x8

dlabel D_8009BFA0
    .incbin "xg1-us-image.bin", 0x50BA0, 0x4

dlabel D_8009BFA4
    .incbin "xg1-us-image.bin", 0x50BA4, 0x4

dlabel jtbl_8009BFA8
    .word 0
    .word 0
    .word 0
    .word 0
    .word 0
    .word 0
    .word 0
    .word 0
    .word 0
    .word 0
    .word 0
    .word 0
    .word 0
    .word 0
    .word 0
    .word 0
    .word 0
    .word 0
    .word 0
    .word 0
    .word 0
    .word 0
    .word 0
    .word 0
    .word 0
    .word 0
    .word 0
    .word 0
    .word 0
    .word 0
    .word 0
    .word 0
    .word 0
    .word 0
    .word 0
    .word 0
    .word 0
    .word 0
    .word 0
    .word 0
    .word 0
    .word 0
    .word 0
    .word 0
    .word 0
    .word 0
    .word 0
    .word 0
    .word 0
    .word 0
    .word 0
    .word 0
    .word 0
    .word 0
    .word 0
    .word 0
    .word 0
    .word 0
    .word 0
    .word 0
    .word 0
    .word 0

dlabel D_8009C0A0
    .incbin "xg1-us-image.bin", 0x50CA0, 0x8

.align 3

dlabel D_8009C0A8
    .incbin "xg1-us-image.bin", 0x50CA8, 0x8

.align 3

dlabel D_8009C0B0
    .incbin "xg1-us-image.bin", 0x50CB0, 0x8

dlabel D_8009C0B8
    .incbin "xg1-us-image.bin", 0x50CB8, 0x4

dlabel D_8009C0BC
    .incbin "xg1-us-image.bin", 0x50CBC, 0x4

dlabel D_8009C0C0
    .incbin "xg1-us-image.bin", 0x50CC0, 0x4

dlabel D_8009C0C4
    .incbin "xg1-us-image.bin", 0x50CC4, 0x4

.align 3

dlabel D_8009C0C8
    .incbin "xg1-us-image.bin", 0x50CC8, 0x8

dlabel D_8009C0D0
    .incbin "xg1-us-image.bin", 0x50CD0, 0x4

dlabel D_8009C0D4
    .incbin "xg1-us-image.bin", 0x50CD4, 0x4

.align 3

dlabel D_8009C0D8
    .incbin "xg1-us-image.bin", 0x50CD8, 0x8

dlabel D_8009C0E0
    .incbin "xg1-us-image.bin", 0x50CE0, 0x8

.align 3

dlabel D_8009C0E8
    .incbin "xg1-us-image.bin", 0x50CE8, 0x8

.align 3

dlabel D_8009C0F0
    .incbin "xg1-us-image.bin", 0x50CF0, 0x8

dlabel D_8009C0F8
    .incbin "xg1-us-image.bin", 0x50CF8, 0x8

.align 3

dlabel D_8009C100
    .incbin "xg1-us-image.bin", 0x50D00, 0x8

.align 3

dlabel D_8009C108
    .incbin "xg1-us-image.bin", 0x50D08, 0x8

dlabel D_8009C110
    .incbin "xg1-us-image.bin", 0x50D10, 0x8

.align 3

dlabel D_8009C118
    .incbin "xg1-us-image.bin", 0x50D18, 0x8

.align 3

dlabel D_8009C120
    .incbin "xg1-us-image.bin", 0x50D20, 0x8

dlabel D_8009C128
    .incbin "xg1-us-image.bin", 0x50D28, 0x8

.align 3

dlabel D_8009C130
    .incbin "xg1-us-image.bin", 0x50D30, 0x8

.align 3

dlabel D_8009C138
    .incbin "xg1-us-image.bin", 0x50D38, 0x8

dlabel D_8009C140
    .incbin "xg1-us-image.bin", 0x50D40, 0x4

dlabel D_8009C144
    .incbin "xg1-us-image.bin", 0x50D44, 0x4

dlabel D_8009C148
    .incbin "xg1-us-image.bin", 0x50D48, 0x8

.align 3

dlabel D_8009C150
    .incbin "xg1-us-image.bin", 0x50D50, 0x8

dlabel D_8009C158
    .incbin "xg1-us-image.bin", 0x50D58, 0x4

dlabel D_8009C15C
    .incbin "xg1-us-image.bin", 0x50D5C, 0x4

dlabel D_8009C160
    .incbin "xg1-us-image.bin", 0x50D60, 0x8

.align 3

dlabel D_8009C168
    .incbin "xg1-us-image.bin", 0x50D68, 0x8

.align 3

dlabel D_8009C170
    .incbin "xg1-us-image.bin", 0x50D70, 0x8

.align 3

dlabel D_8009C178
    .incbin "xg1-us-image.bin", 0x50D78, 0x8

dlabel D_8009C180
    .incbin "xg1-us-image.bin", 0x50D80, 0x4

dlabel D_8009C184
    .incbin "xg1-us-image.bin", 0x50D84, 0x4

dlabel D_8009C188
    .incbin "xg1-us-image.bin", 0x50D88, 0x4

dlabel D_8009C18C
    .incbin "xg1-us-image.bin", 0x50D8C, 0x4

dlabel D_8009C190
    .incbin "xg1-us-image.bin", 0x50D90, 0x8

.align 3

dlabel D_8009C198
    .incbin "xg1-us-image.bin", 0x50D98, 0x8

.align 3

dlabel D_8009C1A0
    .incbin "xg1-us-image.bin", 0x50DA0, 0x8

dlabel D_8009C1A8
    .incbin "xg1-us-image.bin", 0x50DA8, 0x4

dlabel D_8009C1AC
    .incbin "xg1-us-image.bin", 0x50DAC, 0x4

dlabel D_8009C1B0
    .incbin "xg1-us-image.bin", 0x50DB0, 0x4

dlabel D_8009C1B4
    .incbin "xg1-us-image.bin", 0x50DB4, 0x4

dlabel D_8009C1B8
    .incbin "xg1-us-image.bin", 0x50DB8, 0x8

.align 3

dlabel D_8009C1C0
    .incbin "xg1-us-image.bin", 0x50DC0, 0x8

dlabel D_8009C1C8
    .incbin "xg1-us-image.bin", 0x50DC8, 0x4

dlabel D_8009C1CC
    .incbin "xg1-us-image.bin", 0x50DCC, 0x4

dlabel D_8009C1D0
    .incbin "xg1-us-image.bin", 0x50DD0, 0x4

dlabel D_8009C1D4
    .incbin "xg1-us-image.bin", 0x50DD4, 0x4

dlabel D_8009C1D8
    .incbin "xg1-us-image.bin", 0x50DD8, 0x4

dlabel D_8009C1DC
    .incbin "xg1-us-image.bin", 0x50DDC, 0x4

dlabel D_8009C1E0
    .incbin "xg1-us-image.bin", 0x50DE0, 0x8

dlabel D_8009C1E8
    .incbin "xg1-us-image.bin", 0x50DE8, 0x8

.align 3

dlabel D_8009C1F0
    .incbin "xg1-us-image.bin", 0x50DF0, 0x8

dlabel D_8009C1F8
    .incbin "xg1-us-image.bin", 0x50DF8, 0x4

dlabel D_8009C1FC
    .incbin "xg1-us-image.bin", 0x50DFC, 0x4

dlabel g_flSceneEmitterDefaultScale
    .incbin "xg1-us-image.bin", 0x50E00, 0x8

.align 3

dlabel g_dSceneEmitterAxialScalePerDirectionUnit
    .incbin "xg1-us-image.bin", 0x50E08, 0x8

.align 3

dlabel g_dSceneEmitterDriftParameterScale
    .incbin "xg1-us-image.bin", 0x50E10, 0x8

dlabel D_8009C218
    .incbin "xg1-us-image.bin", 0x50E18, 0x4

dlabel D_8009C21C
    .incbin "xg1-us-image.bin", 0x50E1C, 0x4

dlabel g_flRandomDriftInitialPositionY
    .incbin "xg1-us-image.bin", 0x50E20, 0x4

dlabel g_flRandomDriftInitialPositionZ
    .incbin "xg1-us-image.bin", 0x50E24, 0x4

dlabel g_flRandomDriftInitialTargetX
    .incbin "xg1-us-image.bin", 0x50E28, 0x4

dlabel g_flSceneParticleDriftStepX
    .incbin "xg1-us-image.bin", 0x50E2C, 0x4

dlabel g_flSceneParticleDriftStepY
    .incbin "xg1-us-image.bin", 0x50E30, 0x4

dlabel g_flSceneParticleDriftStepZ
    .incbin "xg1-us-image.bin", 0x50E34, 0x4

dlabel D_8009C238
    .incbin "xg1-us-image.bin", 0x50E38, 0x4

dlabel D_8009C23C
    .incbin "xg1-us-image.bin", 0x50E3C, 0x4

dlabel D_8009C240
    .incbin "xg1-us-image.bin", 0x50E40, 0x4

dlabel D_8009C244
    .incbin "xg1-us-image.bin", 0x50E44, 0x4

.align 3

dlabel g_dImpactDirectionBias
    .incbin "xg1-us-image.bin", 0x50E48, 0x8

.align 3

dlabel g_dRacerScoreDropHealthThreshold
    .incbin "xg1-us-image.bin", 0x50E50, 0x8

.align 3

dlabel g_dImpactDamageReducedScale
    .incbin "xg1-us-image.bin", 0x50E58, 0x8

dlabel g_flRacerImpactSoundInitialPitch
    .incbin "xg1-us-image.bin", 0x50E60, 0x8

.align 3

dlabel g_dRacerImpactSoundFreePitchStep
    .incbin "xg1-us-image.bin", 0x50E68, 0x8

dlabel jtbl_8009C270
    .word 0
    .word 0
    .word 0
    .word 0
    .word 0
    .word 0
    .word 0
    .word 0

dlabel D_8009C290
    .incbin "xg1-us-image.bin", 0x50E90, 0x4

dlabel D_8009C294
    .incbin "xg1-us-image.bin", 0x50E94, 0x4

dlabel D_8009C298
    .incbin "xg1-us-image.bin", 0x50E98, 0x4

dlabel D_8009C29C
    .incbin "xg1-us-image.bin", 0x50E9C, 0x4

dlabel D_8009C2A0
    .incbin "xg1-us-image.bin", 0x50EA0, 0x4

dlabel D_8009C2A4
    .incbin "xg1-us-image.bin", 0x50EA4, 0x4

.align 3

dlabel D_8009C2A8
    .incbin "xg1-us-image.bin", 0x50EA8, 0x8

dlabel D_8009C2B0
    .incbin "xg1-us-image.bin", 0x50EB0, 0x4

dlabel D_8009C2B4
    .incbin "xg1-us-image.bin", 0x50EB4, 0x4

.align 3

dlabel D_8009C2B8
    .incbin "xg1-us-image.bin", 0x50EB8, 0x8

.align 3

dlabel D_8009C2C0
    .incbin "xg1-us-image.bin", 0x50EC0, 0x8

dlabel jtbl_8009C2C8
    .word 0
    .word 0
    .word 0
    .word 0
    .word 0
    .word 0

.align 3

dlabel D_8009C2E0
    .incbin "xg1-us-image.bin", 0x50EE0, 0x8

.align 3

dlabel D_8009C2E8
    .incbin "xg1-us-image.bin", 0x50EE8, 0x8

dlabel D_8009C2F0
    .incbin "xg1-us-image.bin", 0x50EF0, 0x8

.align 3

dlabel D_8009C2F8
    .incbin "xg1-us-image.bin", 0x50EF8, 0x8

dlabel D_8009C300
    .incbin "xg1-us-image.bin", 0x50F00, 0x4

dlabel D_8009C304
    .incbin "xg1-us-image.bin", 0x50F04, 0x4

.align 3

dlabel D_8009C308
    .incbin "xg1-us-image.bin", 0x50F08, 0x8

.align 3

dlabel D_8009C310
    .incbin "xg1-us-image.bin", 0x50F10, 0x8

.align 3

dlabel D_8009C318
    .incbin "xg1-us-image.bin", 0x50F18, 0x8

dlabel D_8009C320
    .incbin "xg1-us-image.bin", 0x50F20, 0x8

.align 3

dlabel D_8009C328
    .incbin "xg1-us-image.bin", 0x50F28, 0x8

.align 3

dlabel D_8009C330
    .incbin "xg1-us-image.bin", 0x50F30, 0x8

.align 3

dlabel D_8009C338
    .incbin "xg1-us-image.bin", 0x50F38, 0x8

.align 3

dlabel D_8009C340
    .incbin "xg1-us-image.bin", 0x50F40, 0x8

.align 3

dlabel D_8009C348
    .incbin "xg1-us-image.bin", 0x50F48, 0x8

.align 3

dlabel D_8009C350
    .incbin "xg1-us-image.bin", 0x50F50, 0x8

dlabel D_8009C358
    .incbin "xg1-us-image.bin", 0x50F58, 0x8

.align 3

dlabel D_8009C360
    .incbin "xg1-us-image.bin", 0x50F60, 0x8

.align 3

dlabel D_8009C368
    .incbin "xg1-us-image.bin", 0x50F68, 0x8

dlabel D_8009C370
    .incbin "xg1-us-image.bin", 0x50F70, 0x4

dlabel D_8009C374
    .incbin "xg1-us-image.bin", 0x50F74, 0x4

dlabel D_8009C378
    .incbin "xg1-us-image.bin", 0x50F78, 0x4

dlabel g_flSustainedWeaponSoundInitialPitch
    .incbin "xg1-us-image.bin", 0x50F7C, 0x4

.align 3

dlabel g_dSustainedWeaponSoundFadePitchStep
    .incbin "xg1-us-image.bin", 0x50F80, 0x8

.align 3

dlabel g_dSustainedWeaponSoundActivePitchFloor
    .incbin "xg1-us-image.bin", 0x50F88, 0x8

.align 3

dlabel g_dSustainedWeaponSoundActivePitchStep
    .incbin "xg1-us-image.bin", 0x50F90, 0x8

dlabel g_flWeaponSoundBasePitch
    .incbin "xg1-us-image.bin", 0x50F98, 0x8

.align 3

dlabel g_dWeaponSoundPitchRandomScale
    .incbin "xg1-us-image.bin", 0x50FA0, 0x8

.align 3

dlabel g_dWeaponSoundPitchRandomOffset
    .incbin "xg1-us-image.bin", 0x50FA8, 0x8

dlabel D_8009C3B0
    .incbin "xg1-us-image.bin", 0x50FB0, 0x34

dlabel D_8009C3E4
    .incbin "xg1-us-image.bin", 0x50FE4, 0x4

.align 3

dlabel D_8009C3E8
    .incbin "xg1-us-image.bin", 0x50FE8, 0x8

.align 3

dlabel D_8009C3F0
    .incbin "xg1-us-image.bin", 0x50FF0, 0x8

dlabel D_8009C3F8
    .incbin "xg1-us-image.bin", 0x50FF8, 0x8

.align 3

dlabel D_8009C400
    .incbin "xg1-us-image.bin", 0x51000, 0x8

.align 3

dlabel D_8009C408
    .incbin "xg1-us-image.bin", 0x51008, 0x8

dlabel D_8009C410
    .incbin "xg1-us-image.bin", 0x51010, 0x8

.align 3

dlabel D_8009C418
    .incbin "xg1-us-image.bin", 0x51018, 0x8

.align 3

dlabel D_8009C420
    .incbin "xg1-us-image.bin", 0x51020, 0x8

dlabel jtbl_8009C428
    .word 0
    .word 0
    .word 0
    .word 0
    .word 0
    .word 0
    .word 0
    .word 0
    .word 0
    .word 0
    .word 0
    .word 0
    .word 0
    .word 0
    .word 0
    .word 0
    .word 0
    .word 0
    .word 0
    .word 0
    .word 0
    .word 0
    .word 0
    .word 0
    .word 0
    .word 0
    .word 0
    .word 0
    .word 0
    .word 0
    .word 0
    .word 0
    .word 0
    .word 0
    .word 0
    .word 0
    .word 0
    .word 0
    .word 0
    .word 0
    .word 0
    .word 0
    .word 0
    .word 0
    .word 0
    .word 0
    .word 0
    .word 0
    .word 0
    .word 0
    .word 0
    .word 0
    .word 0
    .word 0
    .word 0
    .word 0
    .word 0
    .word 0
    .word 0
    .word 0
    .word 0
    .word 0

dlabel g_flAreaExplosionInitialRadius
    .incbin "xg1-us-image.bin", 0x51120, 0x8

dlabel jtbl_8009C528
    .word 0
    .word 0
    .word 0
    .word 0
    .word 0
    .word 0
    .word 0
    .word 0
    .word 0
    .word 0
    .word 0
    .word 0
    .word 0
    .word 0
    .word 0
    .word 0
    .word 0
    .word 0
    .word 0
    .word 0
    .word 0
    .word 0
    .word 0
    .word 0
    .word 0
    .word 0
    .word 0
    .word 0
    .word 0
    .word 0
    .word 0
    .word 0
    .word 0
    .word 0
    .word 0
    .word 0
    .word 0
    .word 0
    .word 0
    .word 0
    .word 0
    .word 0
    .word 0
    .word 0
    .word 0
    .word 0
    .word 0
    .word 0
    .word 0
    .word 0
    .word 0
    .word 0
    .word 0
    .word 0
    .word 0
    .word 0
    .word 0
    .word 0
    .word 0
    .word 0
    .word 0

dlabel g_flAreaExplosionBeamRadius
    .incbin "xg1-us-image.bin", 0x5121C, 0x4

dlabel g_flAreaExplosionTrackImpactRadius
    .incbin "xg1-us-image.bin", 0x51220, 0x4

dlabel g_flAreaExplosionStraightRadius
    .incbin "xg1-us-image.bin", 0x51224, 0x4

dlabel g_flAreaExplosionSequentialRadius
    .incbin "xg1-us-image.bin", 0x51228, 0x8

dlabel jtbl_8009C630
    .word 0
    .word 0
    .word 0
    .word 0
    .word 0
    .word 0
    .word 0
    .word 0
    .word 0
    .word 0
    .word 0
    .word 0
    .word 0
    .word 0
    .word 0
    .word 0
    .word 0
    .word 0
    .word 0
    .word 0
    .word 0
    .word 0
    .word 0
    .word 0
    .word 0
    .word 0
    .word 0
    .word 0
    .word 0
    .word 0
    .word 0
    .word 0
    .word 0
    .word 0
    .word 0
    .word 0
    .word 0
    .word 0
    .word 0
    .word 0
    .word 0
    .word 0
    .word 0
    .word 0
    .word 0
    .word 0
    .word 0
    .word 0
    .word 0
    .word 0
    .word 0
    .word 0
    .word 0
    .word 0
    .word 0
    .word 0
    .word 0
    .word 0
    .word 0
    .word 0
    .word 0

dlabel g_flAreaExplosionBeamMinimumDamage
    .incbin "xg1-us-image.bin", 0x51324, 0x4

dlabel g_flAreaExplosionBeamMaximumDamage
    .incbin "xg1-us-image.bin", 0x51328, 0x4

dlabel g_flAreaExplosionHomingMaximumDamage
    .incbin "xg1-us-image.bin", 0x5132C, 0x4

dlabel g_flAreaExplosionTrackImpactMaximumDamage
    .incbin "xg1-us-image.bin", 0x51330, 0x4

dlabel g_flAreaExplosionFormationMinimumDamage
    .incbin "xg1-us-image.bin", 0x51334, 0x4

dlabel g_flAreaExplosionFormationMaximumDamage
    .incbin "xg1-us-image.bin", 0x51338, 0x4

dlabel g_flAreaExplosionStraightMaximumDamage
    .incbin "xg1-us-image.bin", 0x5133C, 0x4

dlabel g_flAreaExplosionSequentialMaximumDamage
    .incbin "xg1-us-image.bin", 0x51340, 0x8

.align 3

dlabel g_dAreaExplosionRadiusToDebrisScale
    .incbin "xg1-us-image.bin", 0x51348, 0x8

dlabel g_flAreaExplosionDebrisSpeedScale
    .incbin "xg1-us-image.bin", 0x51350, 0x4

dlabel D_8009C754
    .incbin "xg1-us-image.bin", 0x51354, 0x4

dlabel D_8009C758
    .incbin "xg1-us-image.bin", 0x51358, 0x4

dlabel D_8009C75C
    .incbin "xg1-us-image.bin", 0x5135C, 0x4

dlabel D_8009C760
    .incbin "xg1-us-image.bin", 0x51360, 0x4

dlabel D_8009C764
    .incbin "xg1-us-image.bin", 0x51364, 0x4

dlabel D_8009C768
    .incbin "xg1-us-image.bin", 0x51368, 0x8

.align 3

dlabel D_8009C770
    .incbin "xg1-us-image.bin", 0x51370, 0x8

dlabel D_8009C778
    .incbin "xg1-us-image.bin", 0x51378, 0x8

.align 3

dlabel D_8009C780
    .incbin "xg1-us-image.bin", 0x51380, 0x8

.align 3

dlabel D_8009C788
    .incbin "xg1-us-image.bin", 0x51388, 0x8

.align 3

dlabel D_8009C790
    .incbin "xg1-us-image.bin", 0x51390, 0x8

.align 3

dlabel D_8009C798
    .incbin "xg1-us-image.bin", 0x51398, 0x8

.align 3

dlabel D_8009C7A0
    .incbin "xg1-us-image.bin", 0x513A0, 0x8

.align 3

dlabel D_8009C7A8
    .incbin "xg1-us-image.bin", 0x513A8, 0x8

dlabel D_8009C7B0
    .incbin "xg1-us-image.bin", 0x513B0, 0x4

dlabel D_8009C7B4
    .incbin "xg1-us-image.bin", 0x513B4, 0x4

dlabel D_8009C7B8
    .incbin "xg1-us-image.bin", 0x513B8, 0x4

dlabel D_8009C7BC
    .incbin "xg1-us-image.bin", 0x513BC, 0x4

dlabel g_flShockwaveInitialPulseScale
    .incbin "xg1-us-image.bin", 0x513C0, 0x4

dlabel g_flShockwaveInitialMaximumPulseScale
    .incbin "xg1-us-image.bin", 0x513C4, 0x4

dlabel g_flShockwaveFinalMaximumPulseScale
    .incbin "xg1-us-image.bin", 0x513C8, 0x4

dlabel g_flShockwaveMinimumDamage
    .incbin "xg1-us-image.bin", 0x513CC, 0x4

dlabel g_flShockwaveMaximumDamage
    .incbin "xg1-us-image.bin", 0x513D0, 0x4

dlabel D_8009C7D4
    .incbin "xg1-us-image.bin", 0x513D4, 0x4

dlabel D_8009C7D8
    .incbin "xg1-us-image.bin", 0x513D8, 0x4

dlabel D_8009C7DC
    .incbin "xg1-us-image.bin", 0x513DC, 0x4

dlabel D_8009C7E0
    .incbin "xg1-us-image.bin", 0x513E0, 0x4

dlabel D_8009C7E4
    .incbin "xg1-us-image.bin", 0x513E4, 0x4

dlabel D_8009C7E8
    .incbin "xg1-us-image.bin", 0x513E8, 0x4

dlabel D_8009C7EC
    .incbin "xg1-us-image.bin", 0x513EC, 0x4

dlabel D_8009C7F0
    .incbin "xg1-us-image.bin", 0x513F0, 0x4

dlabel D_8009C7F4
    .incbin "xg1-us-image.bin", 0x513F4, 0x4

dlabel D_8009C7F8
    .incbin "xg1-us-image.bin", 0x513F8, 0x4

dlabel D_8009C7FC
    .incbin "xg1-us-image.bin", 0x513FC, 0x4

.align 3

dlabel D_8009C800
    .incbin "xg1-us-image.bin", 0x51400, 0x8

.align 3

dlabel D_8009C808
    .incbin "xg1-us-image.bin", 0x51408, 0x8

.align 3

dlabel D_8009C810
    .incbin "xg1-us-image.bin", 0x51410, 0x8

.align 3

dlabel D_8009C818
    .incbin "xg1-us-image.bin", 0x51418, 0x8

.align 3

dlabel D_8009C820
    .incbin "xg1-us-image.bin", 0x51420, 0x8

.align 3

dlabel D_8009C828
    .incbin "xg1-us-image.bin", 0x51428, 0x8

.align 3

dlabel D_8009C830
    .incbin "xg1-us-image.bin", 0x51430, 0x8

.align 3

dlabel D_8009C838
    .incbin "xg1-us-image.bin", 0x51438, 0x8

.align 3

dlabel D_8009C840
    .incbin "xg1-us-image.bin", 0x51440, 0x8

dlabel D_8009C848
    .incbin "xg1-us-image.bin", 0x51448, 0x4

dlabel D_8009C84C
    .incbin "xg1-us-image.bin", 0x5144C, 0x4

dlabel D_8009C850
    .incbin "xg1-us-image.bin", 0x51450, 0x4

dlabel g_flSpinningBlastMaximumRadius
    .incbin "xg1-us-image.bin", 0x51454, 0x4

dlabel g_flSpinningBlastMinimumDamage
    .incbin "xg1-us-image.bin", 0x51458, 0x4

dlabel g_flSpinningBlastMaximumDamage
    .incbin "xg1-us-image.bin", 0x5145C, 0x4

dlabel g_flSpinningBlastInitialRadius
    .incbin "xg1-us-image.bin", 0x51460, 0x4

dlabel g_flSpinningBlastWeightStep
    .incbin "xg1-us-image.bin", 0x51464, 0x4

dlabel g_flSpinningBlastWeightLimit
    .incbin "xg1-us-image.bin", 0x51468, 0x4

dlabel g_flSpinningBlastFinalWeight
    .incbin "xg1-us-image.bin", 0x5146C, 0x4

dlabel g_flSpinningBlastProgressMaximum
    .incbin "xg1-us-image.bin", 0x51470, 0x4

dlabel g_flSpinningBlastFadeWeight
    .incbin "xg1-us-image.bin", 0x51474, 0x4

dlabel g_flSpinningBlastOpacityBase
    .incbin "xg1-us-image.bin", 0x51478, 0x8

.align 3

dlabel g_dSpinningBlastRadiusScale
    .incbin "xg1-us-image.bin", 0x51480, 0x8

.align 3

dlabel g_dSpinningBlastFullFalloff
    .incbin "xg1-us-image.bin", 0x51488, 0x8

.align 3

dlabel g_dSpinningBlastImpulseRange
    .incbin "xg1-us-image.bin", 0x51490, 0x8

.align 3

dlabel g_dSpinningBlastImpulseBase
    .incbin "xg1-us-image.bin", 0x51498, 0x8

.align 3

dlabel g_dSpinningBlastMassOffset
    .incbin "xg1-us-image.bin", 0x514A0, 0x8

.align 3

dlabel g_dSpinningBlastMassScale
    .incbin "xg1-us-image.bin", 0x514A8, 0x8

.align 3

dlabel g_dSpinningBlastHealthDamping
    .incbin "xg1-us-image.bin", 0x514B0, 0x8

dlabel D_8009C8B8
    .incbin "xg1-us-image.bin", 0x514B8, 0x4

dlabel D_8009C8BC
    .incbin "xg1-us-image.bin", 0x514BC, 0x4

dlabel D_8009C8C0
    .incbin "xg1-us-image.bin", 0x514C0, 0x8

.align 2

dlabel g_szFreeHeapByteCounterFormat
    .incbin "xg1-us-image.bin", 0x514C8, 0x7
    /* 6D72637A2F640000 */
.align 2

.align 3

dlabel g_dPickupQueueCountdownWeightScale
    .incbin "xg1-us-image.bin", 0x514D0, 0x8

dlabel jtbl_8009C8D8
    .word 0
    .word 0
    .word 0
    .word 0
    .word 0
    .word 0

.align 3

dlabel g_dWeaponHudYRotationFrequency
    .incbin "xg1-us-image.bin", 0x514F0, 0x8

.align 3

dlabel g_dWeaponHudZRotationFrequency
    .incbin "xg1-us-image.bin", 0x514F8, 0x8

.align 3

dlabel g_dWeaponHudRotationAmplitude
    .incbin "xg1-us-image.bin", 0x51500, 0x8

dlabel D_8009C908
    .incbin "xg1-us-image.bin", 0x51508, 0x4

dlabel D_8009C90C
    .incbin "xg1-us-image.bin", 0x5150C, 0x4

.align 3

dlabel D_8009C910
    .incbin "xg1-us-image.bin", 0x51510, 0x8

.align 3

dlabel D_8009C918
    .incbin "xg1-us-image.bin", 0x51518, 0x8

dlabel g_flSpeedometerDisplayScale
    .incbin "xg1-us-image.bin", 0x51520, 0x8

.align 3

dlabel g_dSpeedometerGaugeScale
    .incbin "xg1-us-image.bin", 0x51528, 0x8

.align 3

dlabel D_8009C930
    .incbin "xg1-us-image.bin", 0x51530, 0x8

.align 3

dlabel D_8009C938
    .incbin "xg1-us-image.bin", 0x51538, 0x8

.align 3

dlabel D_8009C940
    .incbin "xg1-us-image.bin", 0x51540, 0x8

.align 3

dlabel D_8009C948
    .incbin "xg1-us-image.bin", 0x51548, 0x8

.align 3

dlabel D_8009C950
    .incbin "xg1-us-image.bin", 0x51550, 0x8

dlabel D_8009C958
    .incbin "xg1-us-image.bin", 0x51558, 0x4

dlabel D_8009C95C
    .incbin "xg1-us-image.bin", 0x5155C, 0x4

dlabel D_8009C960
    .incbin "xg1-us-image.bin", 0x51560, 0x4

dlabel D_8009C964
    .incbin "xg1-us-image.bin", 0x51564, 0x4

dlabel D_8009C968
    .incbin "xg1-us-image.bin", 0x51568, 0x4

dlabel D_8009C96C
    .incbin "xg1-us-image.bin", 0x5156C, 0x4

dlabel D_8009C970
    .incbin "xg1-us-image.bin", 0x51570, 0x4

dlabel D_8009C974
    .incbin "xg1-us-image.bin", 0x51574, 0x4

dlabel D_8009C978
    .incbin "xg1-us-image.bin", 0x51578, 0x4

dlabel D_8009C97C
    .incbin "xg1-us-image.bin", 0x5157C, 0x4

dlabel D_8009C980
    .incbin "xg1-us-image.bin", 0x51580, 0x4

dlabel D_8009C984
    .incbin "xg1-us-image.bin", 0x51584, 0x4

dlabel D_8009C988
    .incbin "xg1-us-image.bin", 0x51588, 0x4

dlabel D_8009C98C
    .incbin "xg1-us-image.bin", 0x5158C, 0x4

dlabel D_8009C990
    .incbin "xg1-us-image.bin", 0x51590, 0x4

.align 2

dlabel g_szRaceDemoTextFormat
    .incbin "xg1-us-image.bin", 0x51594, 0x8
    /* 2F6D7A7063726100 */
.align 2

.align 2

dlabel g_szRaceDemoLabel
    .incbin "xg1-us-image.bin", 0x5159C, 0x5
    /* 44454D4F00000000 */
.align 2

.align 2

dlabel g_szHudRecordTextFormat
    .incbin "xg1-us-image.bin", 0x515A4, 0x8
    /* 2F6D7A636C727300 */
.align 2

.align 2

dlabel g_szPauseFourRowFormat
    .incbin "xg1-us-image.bin", 0x515AC, 0x14
    /* 2F6D7A636C7273636C7273636C7273636C727300 */
.align 2

.align 2

dlabel g_szPauseThreeRowFormat
    .incbin "xg1-us-image.bin", 0x515C0, 0x10
    /* 2F6D7A636C7273636C7273636C727300 */
.align 2

dlabel D_8009C9D0
    .incbin "xg1-us-image.bin", 0x515D0, 0x4

dlabel D_8009C9D4
    .incbin "xg1-us-image.bin", 0x515D4, 0x4

dlabel D_8009C9D8
    .incbin "xg1-us-image.bin", 0x515D8, 0x4

dlabel D_8009C9DC
    .incbin "xg1-us-image.bin", 0x515DC, 0x4

dlabel D_8009C9E0
    .incbin "xg1-us-image.bin", 0x515E0, 0x8

.align 3

dlabel D_8009C9E8
    .incbin "xg1-us-image.bin", 0x515E8, 0x8

dlabel D_8009C9F0
    .incbin "xg1-us-image.bin", 0x515F0, 0x8

.align 3

dlabel D_8009C9F8
    .incbin "xg1-us-image.bin", 0x515F8, 0x8

dlabel D_8009CA00
    .incbin "xg1-us-image.bin", 0x51600, 0x8

.align 3

dlabel D_8009CA08
    .incbin "xg1-us-image.bin", 0x51608, 0x8

.align 3

dlabel D_8009CA10
    .incbin "xg1-us-image.bin", 0x51610, 0x8

.align 3

dlabel D_8009CA18
    .incbin "xg1-us-image.bin", 0x51618, 0x8

.align 3

dlabel D_8009CA20
    .incbin "xg1-us-image.bin", 0x51620, 0x8

dlabel D_8009CA28
    .incbin "xg1-us-image.bin", 0x51628, 0x4

dlabel D_8009CA2C
    .incbin "xg1-us-image.bin", 0x5162C, 0x4

.align 3

dlabel D_8009CA30
    .incbin "xg1-us-image.bin", 0x51630, 0x8

dlabel D_8009CA38
    .incbin "xg1-us-image.bin", 0x51638, 0x4

dlabel D_8009CA3C
    .incbin "xg1-us-image.bin", 0x5163C, 0x4

dlabel D_8009CA40
    .incbin "xg1-us-image.bin", 0x51640, 0x4

dlabel D_8009CA44
    .incbin "xg1-us-image.bin", 0x51644, 0x4

.align 3

dlabel D_8009CA48
    .incbin "xg1-us-image.bin", 0x51648, 0x8

dlabel D_8009CA50
    .incbin "xg1-us-image.bin", 0x51650, 0x4

dlabel D_8009CA54
    .incbin "xg1-us-image.bin", 0x51654, 0x4

dlabel D_8009CA58
    .incbin "xg1-us-image.bin", 0x51658, 0x4

dlabel D_8009CA5C
    .incbin "xg1-us-image.bin", 0x5165C, 0x4

dlabel D_8009CA60
    .incbin "xg1-us-image.bin", 0x51660, 0x4

dlabel D_8009CA64
    .incbin "xg1-us-image.bin", 0x51664, 0x4

.align 3

dlabel D_8009CA68
    .incbin "xg1-us-image.bin", 0x51668, 0x8

dlabel D_8009CA70
    .incbin "xg1-us-image.bin", 0x51670, 0x4

dlabel D_8009CA74
    .incbin "xg1-us-image.bin", 0x51674, 0x4

dlabel D_8009CA78
    .incbin "xg1-us-image.bin", 0x51678, 0x4

dlabel D_8009CA7C
    .incbin "xg1-us-image.bin", 0x5167C, 0x4

dlabel D_8009CA80
    .incbin "xg1-us-image.bin", 0x51680, 0x4

dlabel D_8009CA84
    .incbin "xg1-us-image.bin", 0x51684, 0x4

.align 3

dlabel D_8009CA88
    .incbin "xg1-us-image.bin", 0x51688, 0x8

.align 3

dlabel D_8009CA90
    .incbin "xg1-us-image.bin", 0x51690, 0x8

dlabel D_8009CA98
    .incbin "xg1-us-image.bin", 0x51698, 0x4

dlabel D_8009CA9C
    .incbin "xg1-us-image.bin", 0x5169C, 0x4

.align 3

dlabel D_8009CAA0
    .incbin "xg1-us-image.bin", 0x516A0, 0x8

.align 2

dlabel g_szLapTimePopupFormat
    .incbin "xg1-us-image.bin", 0x516A8, 0x8
    /* 2F6D7A636C726100 */
.align 2

.align 3

dlabel g_dLapTimePopupFadeScale
    .incbin "xg1-us-image.bin", 0x516B0, 0x8

.align 2

dlabel g_szHudGameOverTextFormat
    .incbin "xg1-us-image.bin", 0x516B8, 0x7
    /* 2F6D7A6372730000 */
.align 2

.align 3

dlabel D_8009CAC0
    .incbin "xg1-us-image.bin", 0x516C0, 0x8

.align 3

dlabel D_8009CAC8
    .incbin "xg1-us-image.bin", 0x516C8, 0x8

dlabel D_8009CAD0
    .incbin "xg1-us-image.bin", 0x516D0, 0x8

.align 3

dlabel D_8009CAD8
    .incbin "xg1-us-image.bin", 0x516D8, 0x8

dlabel D_8009CAE0
    .incbin "xg1-us-image.bin", 0x516E0, 0x4

dlabel D_8009CAE4
    .incbin "xg1-us-image.bin", 0x516E4, 0x4

dlabel D_8009CAE8
    .incbin "xg1-us-image.bin", 0x516E8, 0x4

dlabel D_8009CAEC
    .incbin "xg1-us-image.bin", 0x516EC, 0x4

.align 3

dlabel D_8009CAF0
    .incbin "xg1-us-image.bin", 0x516F0, 0x8

.align 3

dlabel D_8009CAF8
    .incbin "xg1-us-image.bin", 0x516F8, 0x8

.align 3

dlabel D_8009CB00
    .incbin "xg1-us-image.bin", 0x51700, 0x8

dlabel D_8009CB08
    .incbin "xg1-us-image.bin", 0x51708, 0x8

.align 3

dlabel D_8009CB10
    .incbin "xg1-us-image.bin", 0x51710, 0x8

dlabel D_8009CB18
    .incbin "xg1-us-image.bin", 0x51718, 0x4

dlabel D_8009CB1C
    .incbin "xg1-us-image.bin", 0x5171C, 0x4

dlabel D_8009CB20
    .incbin "xg1-us-image.bin", 0x51720, 0x8

.align 3

dlabel D_8009CB28
    .incbin "xg1-us-image.bin", 0x51728, 0x8

.align 3

dlabel D_8009CB30
    .incbin "xg1-us-image.bin", 0x51730, 0x8

.align 3

dlabel D_8009CB38
    .incbin "xg1-us-image.bin", 0x51738, 0x8

dlabel D_8009CB40
    .incbin "xg1-us-image.bin", 0x51740, 0x8

.align 3

dlabel D_8009CB48
    .incbin "xg1-us-image.bin", 0x51748, 0x8

dlabel D_8009CB50
    .incbin "xg1-us-image.bin", 0x51750, 0x4

dlabel D_8009CB54
    .incbin "xg1-us-image.bin", 0x51754, 0x4

dlabel D_8009CB58
    .incbin "xg1-us-image.bin", 0x51758, 0x8

.align 3

dlabel D_8009CB60
    .incbin "xg1-us-image.bin", 0x51760, 0x8

.align 2

dlabel g_szHudScoreFormat
    .incbin "xg1-us-image.bin", 0x51768, 0x6
    /* 253033640A000000 */
.align 2

.align 2

dlabel g_szHudAsciiTextFormat
    .incbin "xg1-us-image.bin", 0x51770, 0x7
    /* 2F6D7A6372610000 */
.align 2

.align 2

dlabel g_szHudIntegerFormat
    .incbin "xg1-us-image.bin", 0x51778, 0x3
    /* 25640000 */
.align 2

dlabel g_flTextHudSpeedScale
    .incbin "xg1-us-image.bin", 0x5177C, 0x4

.align 2

dlabel g_szHudHealthLabel
    .incbin "xg1-us-image.bin", 0x51780, 0x3
    /* 73200000 */
.align 2
.align 2
    .incbin "xg1-us-image.bin", 0x51784, 0x1
    /* 00000000 */
.align 2

.align 3

dlabel g_dHudHealthPaletteScale
    .incbin "xg1-us-image.bin", 0x51788, 0x8

.align 2

dlabel g_szHudEnergyTextFormat
    .incbin "xg1-us-image.bin", 0x51790, 0x8
    /* 2F6D7A6372616100 */
.align 2

.align 2

dlabel g_szHudEnergyLabel
    .incbin "xg1-us-image.bin", 0x51798, 0x3
    /* 77200000 */
.align 2
.align 2
    .incbin "xg1-us-image.bin", 0x5179C, 0x1
    /* 00000000 */
.align 2

.align 3

dlabel g_dWeaponEnergyPaletteScale
    .incbin "xg1-us-image.bin", 0x517A0, 0x8

.align 2

dlabel g_szHudLapTextFormat
    .incbin "xg1-us-image.bin", 0x517A8, 0x8
    /* 2F6D7A6372646100 */
.align 2

.align 2

dlabel g_szHudLapTotalLabel
    .incbin "xg1-us-image.bin", 0x517B0, 0x3
    /* 2F330000 */
.align 2

.align 2

dlabel g_szHudBoostTextFormat
    .incbin "xg1-us-image.bin", 0x517B4, 0x8
    /* 2F6D7A6372616400 */
.align 2

.align 2

dlabel g_szHudBoostLabel
    .incbin "xg1-us-image.bin", 0x517BC, 0x3
    /* 6E200000 */
.align 2

.align 2

dlabel D_8009CBC0
    .incbin "xg1-us-image.bin", 0x517C0, 0x4
    /* 31737400 */
.align 2
.align 2
    .incbin "xg1-us-image.bin", 0x517C4, 0x4
    /* 326E6400 */
.align 2
.align 2
    .incbin "xg1-us-image.bin", 0x517C8, 0x4
    /* 33726400 */
.align 2
.align 2
    .incbin "xg1-us-image.bin", 0x517CC, 0x4
    /* 34746800 */
.align 2

.align 3

dlabel D_8009CBD0
    .incbin "xg1-us-image.bin", 0x517D0, 0x8

.align 3

dlabel D_8009CBD8
    .incbin "xg1-us-image.bin", 0x517D8, 0x8

dlabel D_8009CBE0
    .incbin "xg1-us-image.bin", 0x517E0, 0x8

.align 3

dlabel D_8009CBE8
    .incbin "xg1-us-image.bin", 0x517E8, 0x8

dlabel D_8009CBF0
    .incbin "xg1-us-image.bin", 0x517F0, 0x8

.align 3

dlabel D_8009CBF8
    .incbin "xg1-us-image.bin", 0x517F8, 0x8

.align 3

dlabel D_8009CC00
    .incbin "xg1-us-image.bin", 0x51800, 0x8

dlabel g_flRacerBeamInitialLength
    .incbin "xg1-us-image.bin", 0x51808, 0x8

.align 3

dlabel D_8009CC10
    .incbin "xg1-us-image.bin", 0x51810, 0x8

.align 3

dlabel D_8009CC18
    .incbin "xg1-us-image.bin", 0x51818, 0x8

dlabel D_8009CC20
    .incbin "xg1-us-image.bin", 0x51820, 0x8

.align 3

dlabel D_8009CC28
    .incbin "xg1-us-image.bin", 0x51828, 0x8

dlabel D_8009CC30
    .incbin "xg1-us-image.bin", 0x51830, 0x4

dlabel D_8009CC34
    .incbin "xg1-us-image.bin", 0x51834, 0x4

.align 3

dlabel D_8009CC38
    .incbin "xg1-us-image.bin", 0x51838, 0x8

dlabel D_8009CC40
    .incbin "xg1-us-image.bin", 0x51840, 0x8

.align 3

dlabel D_8009CC48
    .incbin "xg1-us-image.bin", 0x51848, 0x8

dlabel D_8009CC50
    .incbin "xg1-us-image.bin", 0x51850, 0x4

dlabel D_8009CC54
    .incbin "xg1-us-image.bin", 0x51854, 0x24

dlabel D_8009CC78
    .incbin "xg1-us-image.bin", 0x51878, 0xC

dlabel D_8009CC84
    .incbin "xg1-us-image.bin", 0x51884, 0x4

dlabel D_8009CC88
    .incbin "xg1-us-image.bin", 0x51888, 0x10

dlabel jtbl_8009CC98
    .word 0
    .word 0
    .word 0
    .word 0
    .word 0
    .word 0

.align 3

dlabel D_8009CCB0
    .incbin "xg1-us-image.bin", 0x518B0, 0x8

.align 3

dlabel D_8009CCB8
    .incbin "xg1-us-image.bin", 0x518B8, 0x8

dlabel D_8009CCC0
    .incbin "xg1-us-image.bin", 0x518C0, 0x4

dlabel D_8009CCC4
    .incbin "xg1-us-image.bin", 0x518C4, 0x4

.align 3

dlabel D_8009CCC8
    .incbin "xg1-us-image.bin", 0x518C8, 0x8

.align 3

dlabel D_8009CCD0
    .incbin "xg1-us-image.bin", 0x518D0, 0x8

.align 3

dlabel D_8009CCD8
    .incbin "xg1-us-image.bin", 0x518D8, 0x8

dlabel D_8009CCE0
    .incbin "xg1-us-image.bin", 0x518E0, 0x8

.align 3

dlabel D_8009CCE8
    .incbin "xg1-us-image.bin", 0x518E8, 0x8

dlabel D_8009CCF0
    .incbin "xg1-us-image.bin", 0x518F0, 0x10

.align 3

dlabel D_8009CD00
    .incbin "xg1-us-image.bin", 0x51900, 0x8

dlabel D_8009CD08
    .incbin "xg1-us-image.bin", 0x51908, 0x14

dlabel D_8009CD1C
    .incbin "xg1-us-image.bin", 0x5191C, 0x4

dlabel jtbl_8009CD20
    .word 0
    .word 0
    .word 0
    .word 0
    .word 0
    .incbin "xg1-us-image.bin", 0x51934, 0x4

.align 3

dlabel D_8009CD38
    .incbin "xg1-us-image.bin", 0x51938, 0x8

dlabel D_8009CD40
    .incbin "xg1-us-image.bin", 0x51940, 0x14

dlabel D_8009CD54
    .incbin "xg1-us-image.bin", 0x51954, 0x4

.align 3

dlabel D_8009CD58
    .incbin "xg1-us-image.bin", 0x51958, 0x8

.align 3

dlabel D_8009CD60
    .incbin "xg1-us-image.bin", 0x51960, 0x8

.align 3

dlabel D_8009CD68
    .incbin "xg1-us-image.bin", 0x51968, 0x8

dlabel g_flProjectileInitialTrailRadius
    .incbin "xg1-us-image.bin", 0x51970, 0x8

.align 3

dlabel g_dProjectileTrailRestartFraction
    .incbin "xg1-us-image.bin", 0x51978, 0x8

dlabel g_flProjectileInitialRadiusStep
    .incbin "xg1-us-image.bin", 0x51980, 0x8

dlabel jtbl_8009CD88
    .word 0
    .word 0
    .word 0
    .word 0
    .word 0
    .word 0
    .word 0
    .word 0
    .word 0
    .word 0
    .word 0
    .word 0
    .word 0
    .word 0
    .word 0
    .word 0
    .word 0

dlabel g_flStraightProjectileTrailRadius
    .incbin "xg1-us-image.bin", 0x519CC, 0x4

.align 3

dlabel g_dStraightProjectileRestartFraction
    .incbin "xg1-us-image.bin", 0x519D0, 0x8

dlabel g_flStraightProjectileRadiusStep
    .incbin "xg1-us-image.bin", 0x519D8, 0x8

.align 3

dlabel g_dProjectileInitialSpeed
    .incbin "xg1-us-image.bin", 0x519E0, 0x8

.align 3

dlabel D_8009CDE8
    .incbin "xg1-us-image.bin", 0x519E8, 0x8

.align 3

dlabel D_8009CDF0
    .incbin "xg1-us-image.bin", 0x519F0, 0x8

.align 3

dlabel D_8009CDF8
    .incbin "xg1-us-image.bin", 0x519F8, 0x8

.align 3

dlabel D_8009CE00
    .incbin "xg1-us-image.bin", 0x51A00, 0x8

dlabel D_8009CE08
    .incbin "xg1-us-image.bin", 0x51A08, 0x8

.align 3

dlabel D_8009CE10
    .incbin "xg1-us-image.bin", 0x51A10, 0x8

.align 3

dlabel D_8009CE18
    .incbin "xg1-us-image.bin", 0x51A18, 0x8

dlabel D_8009CE20
    .incbin "xg1-us-image.bin", 0x51A20, 0x4

dlabel D_8009CE24
    .incbin "xg1-us-image.bin", 0x51A24, 0x4

.align 3

dlabel D_8009CE28
    .incbin "xg1-us-image.bin", 0x51A28, 0x8

dlabel D_8009CE30
    .incbin "xg1-us-image.bin", 0x51A30, 0x8

.align 3

dlabel D_8009CE38
    .incbin "xg1-us-image.bin", 0x51A38, 0x8

dlabel D_8009CE40
    .incbin "xg1-us-image.bin", 0x51A40, 0x8

.align 3

dlabel D_8009CE48
    .incbin "xg1-us-image.bin", 0x51A48, 0x8

dlabel D_8009CE50
    .incbin "xg1-us-image.bin", 0x51A50, 0x4

dlabel D_8009CE54
    .incbin "xg1-us-image.bin", 0x51A54, 0x4

dlabel D_8009CE58
    .incbin "xg1-us-image.bin", 0x51A58, 0x4

dlabel D_8009CE5C
    .incbin "xg1-us-image.bin", 0x51A5C, 0x10

dlabel D_8009CE6C
    .incbin "xg1-us-image.bin", 0x51A6C, 0x14

dlabel D_8009CE80
    .incbin "xg1-us-image.bin", 0x51A80, 0x18

dlabel jtbl_8009CE98
    .word 0
    .word 0
    .word 0
    .word 0
    .word 0
    .word 0
    .word 0
    .word 0
    .word 0
    .word 0
    .word 0
    .word 0
    .word 0

dlabel g_flWeaponDeployUpOffset
    .incbin "xg1-us-image.bin", 0x51ACC, 0x4

dlabel g_flWeaponDeployForwardOffset
    .incbin "xg1-us-image.bin", 0x51AD0, 0x4

dlabel g_flWeaponDeployInitialUpWeight
    .incbin "xg1-us-image.bin", 0x51AD4, 0x4

dlabel jtbl_8009CED8
    .word 0
    .word 0
    .word 0
    .word 0
    .word 0
    .word 0
    .word 0
    .word 0
    .word 0
    .word 0
    .word 0
    .word 0
    .word 0
    .word 0
    .word 0
    .word 0
    .word 0
    .word 0
    .word 0
    .word 0
    .word 0
    .word 0
    .word 0
    .word 0
    .word 0
    .word 0
    .word 0
    .word 0
    .word 0
    .word 0
    .word 0
    .word 0
    .word 0
    .word 0

dlabel g_flLauncherInitialYaw
    .incbin "xg1-us-image.bin", 0x51B60, 0x4

dlabel g_flLauncherInitialTip
    .incbin "xg1-us-image.bin", 0x51B64, 0x4

dlabel g_flLauncherInitialHeight
    .incbin "xg1-us-image.bin", 0x51B68, 0x4

dlabel g_flLauncherInitialRetractionOffset
    .incbin "xg1-us-image.bin", 0x51B6C, 0x4

dlabel g_flArticulatedInitialYaw
    .incbin "xg1-us-image.bin", 0x51B70, 0x4

dlabel g_flArticulatedInitialTip
    .incbin "xg1-us-image.bin", 0x51B74, 0x4

dlabel g_flSingleHingeInitialYaw
    .incbin "xg1-us-image.bin", 0x51B78, 0x4

dlabel g_flOpposingInitialYaw
    .incbin "xg1-us-image.bin", 0x51B7C, 0x4

dlabel g_flOpposingInitialTip
    .incbin "xg1-us-image.bin", 0x51B80, 0x4

dlabel g_flFixedHingeInitialAngle
    .incbin "xg1-us-image.bin", 0x51B84, 0x4

dlabel g_flRisingMountInitialHeight
    .incbin "xg1-us-image.bin", 0x51B88, 0x4

dlabel g_flRisingMountInitialTip
    .incbin "xg1-us-image.bin", 0x51B8C, 0x4

dlabel g_flAimedInitialTip
    .incbin "xg1-us-image.bin", 0x51B90, 0x4

dlabel g_flAimedInitialSecondaryTip
    .incbin "xg1-us-image.bin", 0x51B94, 0x4

dlabel g_flAimedInitialHeight
    .incbin "xg1-us-image.bin", 0x51B98, 0x4

dlabel g_flCoupledHingeInitialTip
    .incbin "xg1-us-image.bin", 0x51B9C, 0x4

dlabel g_flRetractingInitialYaw
    .incbin "xg1-us-image.bin", 0x51BA0, 0x4

dlabel g_flRetractingInitialHeight
    .incbin "xg1-us-image.bin", 0x51BA4, 0x4

.align 3

dlabel g_dWeaponDeployUpWeightStep
    .incbin "xg1-us-image.bin", 0x51BA8, 0x8

.align 3

dlabel g_dWeaponDeployUpWeightMaximumTest
    .incbin "xg1-us-image.bin", 0x51BB0, 0x8

dlabel g_flWeaponDeployUpWeightMaximum
    .incbin "xg1-us-image.bin", 0x51BB8, 0x8

dlabel jtbl_8009CFC0
    .word 0
    .word 0
    .word 0
    .word 0
    .word 0
    .word 0
    .word 0
    .word 0
    .word 0
    .word 0
    .word 0
    .word 0
    .word 0
    .word 0
    .word 0
    .word 0
    .word 0
    .word 0
    .word 0
    .word 0
    .word 0
    .word 0
    .word 0
    .word 0
    .word 0
    .word 0
    .word 0
    .word 0
    .word 0
    .word 0
    .word 0
    .word 0
    .word 0
    .word 0

dlabel jtbl_8009D048
    .word 0
    .word 0
    .word 0
    .word 0
    .word 0
    .word 0
    .word 0
    .word 0
    .word 0
    .word 0
    .word 0
    .word 0
    .word 0
    .word 0
    .word 0
    .word 0
    .word 0
    .word 0
    .word 0
    .word 0
    .word 0
    .word 0
    .word 0
    .word 0
    .word 0
    .word 0
    .word 0
    .word 0
    .word 0
    .word 0
    .word 0
    .word 0
    .word 0
    .incbin "xg1-us-image.bin", 0x51CCC, 0x4

.align 3

dlabel g_dAimedDeployYawStep
    .incbin "xg1-us-image.bin", 0x51CD0, 0x8

.align 3

dlabel g_dRotatingDeployYawStep
    .incbin "xg1-us-image.bin", 0x51CD8, 0x8

.align 3

dlabel g_dRotatingDeployTipStep
    .incbin "xg1-us-image.bin", 0x51CE0, 0x8

.align 3

dlabel g_dRotatingDeploySecondaryStep
    .incbin "xg1-us-image.bin", 0x51CE8, 0x8

.align 3

dlabel g_dOpposingDeployTipStep
    .incbin "xg1-us-image.bin", 0x51CF0, 0x8

.align 3

dlabel g_dOpposingDeployTipLimit
    .incbin "xg1-us-image.bin", 0x51CF8, 0x8

.align 3

dlabel g_dRetractingDeploySecondaryStep
    .incbin "xg1-us-image.bin", 0x51D00, 0x8

dlabel g_flRisingDeployAngleStart
    .incbin "xg1-us-image.bin", 0x51D08, 0x4

dlabel g_flRisingDeployYawTarget
    .incbin "xg1-us-image.bin", 0x51D0C, 0x4

dlabel g_flRisingDeployTipTarget
    .incbin "xg1-us-image.bin", 0x51D10, 0x8

.align 3

dlabel g_dWeaponRetractUpWeightStep
    .incbin "xg1-us-image.bin", 0x51D18, 0x8

.align 3

dlabel g_dWeaponRetractUpWeightMinimumTest
    .incbin "xg1-us-image.bin", 0x51D20, 0x8

dlabel g_flWeaponRetractUpWeightMinimum
    .incbin "xg1-us-image.bin", 0x51D28, 0x8

dlabel jtbl_8009D130
    .word 0
    .word 0
    .word 0
    .word 0
    .word 0
    .incbin "xg1-us-image.bin", 0x51D44, 0x4

.align 3

dlabel g_dSerialHingeRetractionStep
    .incbin "xg1-us-image.bin", 0x51D48, 0x8

.align 3

dlabel g_dSerialHingeRetractionLimit
    .incbin "xg1-us-image.bin", 0x51D50, 0x8

.align 3

dlabel g_dSerialTipRetractionStep
    .incbin "xg1-us-image.bin", 0x51D58, 0x8

dlabel g_flSerialHingeRetractionLimit
    .incbin "xg1-us-image.bin", 0x51D60, 0x8

.align 3

dlabel g_dRisingRetractionYawStep
    .incbin "xg1-us-image.bin", 0x51D68, 0x8

dlabel g_flRisingRetractionWeight
    .incbin "xg1-us-image.bin", 0x51D70, 0x4

dlabel g_flRisingRetractionTipTarget
    .incbin "xg1-us-image.bin", 0x51D74, 0x4

dlabel g_flRisingRetractionHeightTarget
    .incbin "xg1-us-image.bin", 0x51D78, 0x4

dlabel g_flOpposingRetractionWeight
    .incbin "xg1-us-image.bin", 0x51D7C, 0x4

dlabel g_flOpposingRetractionYawTarget
    .incbin "xg1-us-image.bin", 0x51D80, 0x4

dlabel g_flOpposingRetractionHeightTarget
    .incbin "xg1-us-image.bin", 0x51D84, 0x4

.align 3

dlabel g_dOpposingRetractionYawLimitTest
    .incbin "xg1-us-image.bin", 0x51D88, 0x8

dlabel g_flOpposingRetractionYawLimit
    .incbin "xg1-us-image.bin", 0x51D90, 0x4

dlabel g_flSingleHingeRetractionYawTarget
    .incbin "xg1-us-image.bin", 0x51D94, 0x4

.align 3

dlabel g_dSingleHingeRetractionYawLimitTest
    .incbin "xg1-us-image.bin", 0x51D98, 0x8

dlabel g_flSingleHingeRetractionYawLimit
    .incbin "xg1-us-image.bin", 0x51DA0, 0x8

.align 3

dlabel g_dSingleHingeRetractionTipStep
    .incbin "xg1-us-image.bin", 0x51DA8, 0x8

.align 3

dlabel g_dSingleHingeRetractionTipReset
    .incbin "xg1-us-image.bin", 0x51DB0, 0x8

.align 3

dlabel g_dSingleHingeRetractionSecondaryLimit
    .incbin "xg1-us-image.bin", 0x51DB8, 0x8

dlabel g_flAimedRetractionWeight
    .incbin "xg1-us-image.bin", 0x51DC0, 0x4

dlabel g_flAimedRetractionTipTarget
    .incbin "xg1-us-image.bin", 0x51DC4, 0x4

.align 3

dlabel g_dAimedRetractionTipLimitTest
    .incbin "xg1-us-image.bin", 0x51DC8, 0x8

dlabel g_flAimedRetractionTipLimit
    .incbin "xg1-us-image.bin", 0x51DD0, 0x4

dlabel g_flAimedRetractionSecondaryTarget
    .incbin "xg1-us-image.bin", 0x51DD4, 0x4

.align 3

dlabel g_dAimedRetractionSecondaryLimitTest
    .incbin "xg1-us-image.bin", 0x51DD8, 0x8

dlabel g_flAimedRetractionFinalTip
    .incbin "xg1-us-image.bin", 0x51DE0, 0x4

dlabel g_flAimedRetractionFinalSecondary
    .incbin "xg1-us-image.bin", 0x51DE4, 0x4

.align 3

dlabel g_dWeaponReadyUpWeightStep
    .incbin "xg1-us-image.bin", 0x51DE8, 0x8

.align 3

dlabel g_dWeaponReadyUpWeightMinimumTest
    .incbin "xg1-us-image.bin", 0x51DF0, 0x8

dlabel g_flWeaponReadyUpWeightMinimum
    .incbin "xg1-us-image.bin", 0x51DF8, 0x8

dlabel jtbl_8009D200
    .word 0
    .word 0
    .word 0
    .word 0
    .word 0
    .word 0
    .word 0
    .word 0
    .word 0
    .incbin "xg1-us-image.bin", 0x51E24, 0x4

dlabel jtbl_8009D228
    .word 0
    .word 0
    .word 0
    .word 0
    .word 0
    .word 0
    .word 0
    .word 0
    .word 0
    .word 0
    .word 0
    .word 0
    .word 0
    .word 0
    .word 0
    .word 0
    .word 0
    .word 0
    .word 0
    .word 0
    .word 0
    .word 0
    .word 0
    .word 0
    .word 0
    .word 0
    .word 0
    .word 0
    .word 0
    .word 0
    .word 0
    .word 0
    .word 0

dlabel g_flWeaponOscillationSpeedLimit
    .incbin "xg1-us-image.bin", 0x51EAC, 0x4

.align 3

dlabel g_dWeaponOscillationSpeedScale
    .incbin "xg1-us-image.bin", 0x51EB0, 0x8

.align 3

dlabel g_dWeaponOscillationSineScale
    .incbin "xg1-us-image.bin", 0x51EB8, 0x8

dlabel jtbl_8009D2C0
    .word 0
    .word 0
    .word 0
    .word 0
    .word 0
    .word 0
    .word 0
    .word 0
    .word 0
    .word 0
    .word 0
    .word 0
    .word 0
    .word 0
    .word 0
    .word 0
    .word 0
    .word 0
    .word 0
    .word 0
    .word 0
    .word 0
    .word 0
    .word 0
    .word 0
    .word 0
    .word 0
    .word 0
    .word 0
    .word 0
    .word 0
    .word 0
    .word 0
    .word 0

.align 3

dlabel g_dSpinningMountDeployYawStep
    .incbin "xg1-us-image.bin", 0x51F48, 0x8

dlabel g_flSpinningMountYawPeriod
    .incbin "xg1-us-image.bin", 0x51F50, 0x8

.align 3

dlabel g_dRisingReadyHeightStep
    .incbin "xg1-us-image.bin", 0x51F58, 0x8

.align 3

dlabel g_dRisingReadyHeightLimitTest
    .incbin "xg1-us-image.bin", 0x51F60, 0x8

dlabel g_flRisingReadyHeightReset
    .incbin "xg1-us-image.bin", 0x51F68, 0x8

.align 3

dlabel g_dRotatingReadyYawStep
    .incbin "xg1-us-image.bin", 0x51F70, 0x8

.align 3

dlabel g_dRotatingReadyTipStep
    .incbin "xg1-us-image.bin", 0x51F78, 0x8

.align 3

dlabel g_dRotatingReadySecondaryStep
    .incbin "xg1-us-image.bin", 0x51F80, 0x8

.align 3

dlabel g_dOpposingReadyTipStep
    .incbin "xg1-us-image.bin", 0x51F88, 0x8

.align 3

dlabel g_dOpposingReadyTipLimit
    .incbin "xg1-us-image.bin", 0x51F90, 0x8

.align 3

dlabel g_dSimpleMountYawStep
    .incbin "xg1-us-image.bin", 0x51F98, 0x8

.align 3

dlabel g_dRetractingReadySecondaryStep
    .incbin "xg1-us-image.bin", 0x51FA0, 0x8

dlabel g_flFirstSweepImpactDamage
    .incbin "xg1-us-image.bin", 0x51FA8, 0x8

.align 3

dlabel g_dFirstSweepEnergyVelocityScale
    .incbin "xg1-us-image.bin", 0x51FB0, 0x8

.align 3

dlabel g_dFirstSweepImpactLengthInset
    .incbin "xg1-us-image.bin", 0x51FB8, 0x8

.align 3

dlabel g_dFirstSweepImpactLengthScale
    .incbin "xg1-us-image.bin", 0x51FC0, 0x8

.align 3

dlabel g_dFirstSweepImpactWorldScale
    .incbin "xg1-us-image.bin", 0x51FC8, 0x8

dlabel g_flSecondSweepImpactDamage
    .incbin "xg1-us-image.bin", 0x51FD0, 0x8

.align 3

dlabel g_dSecondSweepEnergyVelocityScale
    .incbin "xg1-us-image.bin", 0x51FD8, 0x8

.align 3

dlabel g_dSecondSweepImpactLengthInset
    .incbin "xg1-us-image.bin", 0x51FE0, 0x8

.align 3

dlabel g_dSecondSweepImpactLengthScale
    .incbin "xg1-us-image.bin", 0x51FE8, 0x8

.align 3

dlabel g_dSecondSweepImpactWorldScale
    .incbin "xg1-us-image.bin", 0x51FF0, 0x8

dlabel g_flSweepLengthGrowthLimit
    .incbin "xg1-us-image.bin", 0x51FF8, 0x8

.align 3

dlabel g_dFirstSweepLengthStep
    .incbin "xg1-us-image.bin", 0x52000, 0x8

.align 3

dlabel g_dSecondSweepLengthStep
    .incbin "xg1-us-image.bin", 0x52008, 0x8

.align 3

dlabel g_dFirstSweepOriginOffset
    .incbin "xg1-us-image.bin", 0x52010, 0x8

.align 3

dlabel g_dFirstSweepWorldLengthScale
    .incbin "xg1-us-image.bin", 0x52018, 0x8

.align 3

dlabel g_dFirstSweepRacerHitRangeScale
    .incbin "xg1-us-image.bin", 0x52020, 0x8

.align 3

dlabel g_dFirstSweepRacerHitRadius
    .incbin "xg1-us-image.bin", 0x52028, 0x8

dlabel g_flFirstSweepTrackImpactFlash
    .incbin "xg1-us-image.bin", 0x52030, 0x8

.align 3

dlabel g_dFirstSweepTrackLengthScale
    .incbin "xg1-us-image.bin", 0x52038, 0x8

.align 3

dlabel g_dSecondSweepOriginOffset
    .incbin "xg1-us-image.bin", 0x52040, 0x8

.align 3

dlabel g_dSecondSweepWorldLengthScale
    .incbin "xg1-us-image.bin", 0x52048, 0x8

.align 3

dlabel g_dSecondSweepRacerHitRangeScale
    .incbin "xg1-us-image.bin", 0x52050, 0x8

.align 3

dlabel g_dSecondSweepRacerHitRadius
    .incbin "xg1-us-image.bin", 0x52058, 0x8

dlabel g_flSecondSweepTrackImpactFlash
    .incbin "xg1-us-image.bin", 0x52060, 0x8

.align 3

dlabel g_dSecondSweepTrackLengthScale
    .incbin "xg1-us-image.bin", 0x52068, 0x8

.align 3

dlabel g_dSweepingBeamYawStep
    .incbin "xg1-us-image.bin", 0x52070, 0x8

dlabel g_flSweepingBeamYawPeriod
    .incbin "xg1-us-image.bin", 0x52078, 0x8

.align 3

dlabel g_dLauncherRetractionStep
    .incbin "xg1-us-image.bin", 0x52080, 0x8

.align 3

dlabel g_dLauncherHingeAndCoverStep
    .incbin "xg1-us-image.bin", 0x52088, 0x8

dlabel jtbl_8009D490
    .word 0
    .word 0
    .word 0
    .word 0
    .word 0
    .word 0

dlabel g_flOddLauncherEmissionFrames
    .incbin "xg1-us-image.bin", 0x520A8, 0x4

dlabel g_flOddLauncherProjectileOffsetX
    .incbin "xg1-us-image.bin", 0x520AC, 0x4

dlabel g_flOddLauncherProjectileOffsetY
    .incbin "xg1-us-image.bin", 0x520B0, 0x4

dlabel g_flOddLauncherProjectileOffsetZ
    .incbin "xg1-us-image.bin", 0x520B4, 0x4

dlabel g_flEvenLauncherEmissionFrames
    .incbin "xg1-us-image.bin", 0x520B8, 0x4

dlabel g_flEvenLauncherProjectileOffsetX
    .incbin "xg1-us-image.bin", 0x520BC, 0x4

dlabel g_flEvenLauncherProjectileOffsetY
    .incbin "xg1-us-image.bin", 0x520C0, 0x4

dlabel g_flEvenLauncherProjectileOffsetZ
    .incbin "xg1-us-image.bin", 0x520C4, 0x4

.align 3

dlabel g_dOddLauncherCoverOpenStep
    .incbin "xg1-us-image.bin", 0x520C8, 0x8

.align 3

dlabel g_dOddLauncherCoverOpenLimitTest
    .incbin "xg1-us-image.bin", 0x520D0, 0x8

dlabel g_flOddLauncherCoverOpenLimit
    .incbin "xg1-us-image.bin", 0x520D8, 0x8

.align 3

dlabel g_dEvenLauncherCoverOpenStep
    .incbin "xg1-us-image.bin", 0x520E0, 0x8

.align 3

dlabel g_dEvenLauncherCoverOpenLimitTest
    .incbin "xg1-us-image.bin", 0x520E8, 0x8

dlabel g_flEvenLauncherCoverOpenLimit
    .incbin "xg1-us-image.bin", 0x520F0, 0x4

dlabel g_flOddLauncherRetractionReset
    .incbin "xg1-us-image.bin", 0x520F4, 0x4

dlabel g_flEvenLauncherRetractionReset
    .incbin "xg1-us-image.bin", 0x520F8, 0x8

.align 3

dlabel g_dOpposingActiveTipStep
    .incbin "xg1-us-image.bin", 0x52100, 0x8

.align 3

dlabel g_dOpposingActiveTipLimit
    .incbin "xg1-us-image.bin", 0x52108, 0x8

dlabel g_flOpposingDeploySecondaryStep
    .incbin "xg1-us-image.bin", 0x52110, 0x4

dlabel g_flOpposingDeploySecondaryLimit
    .incbin "xg1-us-image.bin", 0x52114, 0x4

.align 3

dlabel g_dSpinningActiveYawStep
    .incbin "xg1-us-image.bin", 0x52118, 0x8

.align 3

dlabel g_dCloakFadeOutTipStep
    .incbin "xg1-us-image.bin", 0x52120, 0x8

dlabel g_flCloakFadeOutTipReset
    .incbin "xg1-us-image.bin", 0x52128, 0x8

.align 3

dlabel g_dCloakFadeInTipStep
    .incbin "xg1-us-image.bin", 0x52130, 0x8

.align 3

dlabel g_dCloakActiveSecondaryStep
    .incbin "xg1-us-image.bin", 0x52138, 0x8

dlabel g_flSpeedSiphonDirectionInterpolationWeight
    .incbin "xg1-us-image.bin", 0x52140, 0x8

dlabel jtbl_8009D548
    .word 0
    .word 0
    .word 0
    .word 0
    .word 0
    .word 0
    .word 0
    .word 0
    .word 0
    .word 0
    .word 0
    .word 0
    .word 0
    .word 0
    .word 0
    .word 0
    .word 0
    .word 0
    .word 0
    .word 0
    .word 0
    .word 0
    .word 0
    .word 0
    .word 0
    .word 0
    .word 0
    .word 0
    .word 0
    .word 0
    .word 0
    .word 0
    .word 0
    .word 0

.align 3

dlabel g_dLargeMountReleaseYawStep
    .incbin "xg1-us-image.bin", 0x521D0, 0x8

.align 3

dlabel g_dLargeMountReleaseTipLimit
    .incbin "xg1-us-image.bin", 0x521D8, 0x8

.align 3

dlabel g_dLargeMountReleaseTipStep
    .incbin "xg1-us-image.bin", 0x521E0, 0x8

.align 3

dlabel g_dLargeMountReleaseHeightLimit
    .incbin "xg1-us-image.bin", 0x521E8, 0x8

dlabel g_flLargeMountReleaseFinalTip
    .incbin "xg1-us-image.bin", 0x521F0, 0x8

.align 3

dlabel g_dLargeMountReleaseHeightStep
    .incbin "xg1-us-image.bin", 0x521F8, 0x8

dlabel g_flLargeMountReleaseFinalHeight
    .incbin "xg1-us-image.bin", 0x52200, 0x8

.align 3

dlabel g_dFixedMountReleaseAngleLimit
    .incbin "xg1-us-image.bin", 0x52208, 0x8

.align 3

dlabel g_dFixedMountReleaseAngleStep
    .incbin "xg1-us-image.bin", 0x52210, 0x8

dlabel g_flFixedMountReleaseFinalAngle
    .incbin "xg1-us-image.bin", 0x52218, 0x8

.align 3

dlabel g_dRisingMountReleaseYawStep
    .incbin "xg1-us-image.bin", 0x52220, 0x8

dlabel g_flRisingMountReleaseWeight
    .incbin "xg1-us-image.bin", 0x52228, 0x4

dlabel g_flRisingMountReleaseTipTarget
    .incbin "xg1-us-image.bin", 0x5222C, 0x4

dlabel g_flRisingMountReleaseHeightTarget
    .incbin "xg1-us-image.bin", 0x52230, 0x8

.align 3

dlabel g_dRisingMountReleaseTipLimitTest
    .incbin "xg1-us-image.bin", 0x52238, 0x8

dlabel g_flRisingMountReleaseFinalTip
    .incbin "xg1-us-image.bin", 0x52240, 0x4

dlabel g_flRisingMountReleaseFinalHeight
    .incbin "xg1-us-image.bin", 0x52244, 0x4

dlabel g_flLauncherReleaseWeight
    .incbin "xg1-us-image.bin", 0x52248, 0x4

dlabel g_flLauncherReleaseYawTarget
    .incbin "xg1-us-image.bin", 0x5224C, 0x4

dlabel g_flLauncherReleaseHeightTarget
    .incbin "xg1-us-image.bin", 0x52250, 0x8

.align 3

dlabel g_dLauncherReleaseYawLimitTest
    .incbin "xg1-us-image.bin", 0x52258, 0x8

dlabel g_flLauncherReleaseFinalYaw
    .incbin "xg1-us-image.bin", 0x52260, 0x4

dlabel g_flLauncherReleaseFinalHeight
    .incbin "xg1-us-image.bin", 0x52264, 0x4

dlabel g_flRisingReadyReleaseTipTarget
    .incbin "xg1-us-image.bin", 0x52268, 0x4

dlabel g_flRisingReadyReleaseHeightStart
    .incbin "xg1-us-image.bin", 0x5226C, 0x4

dlabel g_flRisingReadyReleaseHeightEnd
    .incbin "xg1-us-image.bin", 0x52270, 0x8

.align 3

dlabel g_dRotatingReleaseYawStep
    .incbin "xg1-us-image.bin", 0x52278, 0x8

.align 3

dlabel g_dRotatingReleaseTipStep
    .incbin "xg1-us-image.bin", 0x52280, 0x8

.align 3

dlabel g_dRotatingReleaseSecondaryStep
    .incbin "xg1-us-image.bin", 0x52288, 0x8

.align 3

dlabel g_dOpposingReleaseTipStep
    .incbin "xg1-us-image.bin", 0x52290, 0x8

.align 3

dlabel g_dOpposingReleaseTipLimit
    .incbin "xg1-us-image.bin", 0x52298, 0x8

dlabel g_flOpposingReleaseSecondaryStep
    .incbin "xg1-us-image.bin", 0x522A0, 0x4

dlabel g_flOpposingReleaseSecondaryLimit
    .incbin "xg1-us-image.bin", 0x522A4, 0x4

dlabel g_flRotatingBeamReleaseYawEnd
    .incbin "xg1-us-image.bin", 0x522A8, 0x4

dlabel g_flRotatingBeamReleaseYawStart
    .incbin "xg1-us-image.bin", 0x522AC, 0x4

.align 3

dlabel g_dRotatingBeamReleaseSecondaryStep
    .incbin "xg1-us-image.bin", 0x522B0, 0x8

dlabel g_flRotatingBeamReleaseTipEnd
    .incbin "xg1-us-image.bin", 0x522B8, 0x4

dlabel g_flRotatingBeamReleaseHeightStart
    .incbin "xg1-us-image.bin", 0x522BC, 0x4

dlabel g_flRotatingBeamReleaseHeightEnd
    .incbin "xg1-us-image.bin", 0x522C0, 0x8

.align 3

dlabel g_dRotatingBeamElapsedStep
    .incbin "xg1-us-image.bin", 0x522C8, 0x8

.align 3

dlabel g_dAimedReleaseTipLimitTest
    .incbin "xg1-us-image.bin", 0x522D0, 0x8

dlabel g_flAimedReleaseFinalTip
    .incbin "xg1-us-image.bin", 0x522D8, 0x8

.align 3

dlabel g_dAimedReleaseSecondaryLimitTest
    .incbin "xg1-us-image.bin", 0x522E0, 0x8

dlabel g_flAimedReleaseFinalSecondary
    .incbin "xg1-us-image.bin", 0x522E8, 0x4

dlabel g_flAimedReleaseDirectionWeight
    .incbin "xg1-us-image.bin", 0x522EC, 0x4

dlabel g_flWeaponDetachmentInitialSpeed
    .incbin "xg1-us-image.bin", 0x522F0, 0x8

dlabel jtbl_8009D6F8
    .word 0
    .word 0
    .word 0
    .word 0
    .word 0
    .word 0
    .word 0
    .word 0
    .word 0
    .word 0
    .word 0
    .word 0
    .word 0
    .word 0
    .word 0
    .word 0
    .word 0
    .word 0
    .word 0
    .word 0
    .word 0
    .word 0
    .word 0
    .word 0
    .word 0
    .word 0
    .word 0
    .word 0
    .word 0
    .word 0
    .word 0
    .word 0
    .word 0
    .incbin "xg1-us-image.bin", 0x5237C, 0x4

.align 3

dlabel g_dRotatingDetachedYawStep
    .incbin "xg1-us-image.bin", 0x52380, 0x8

.align 3

dlabel g_dRotatingDetachedTipStep
    .incbin "xg1-us-image.bin", 0x52388, 0x8

.align 3

dlabel g_dRotatingDetachedSecondaryStep
    .incbin "xg1-us-image.bin", 0x52390, 0x8

.align 3

dlabel g_dOpposingDetachedTipStep
    .incbin "xg1-us-image.bin", 0x52398, 0x8

.align 3

dlabel g_dOpposingDetachedTipLimit
    .incbin "xg1-us-image.bin", 0x523A0, 0x8

dlabel g_flOpposingDetachedSecondaryStep
    .incbin "xg1-us-image.bin", 0x523A8, 0x4

dlabel g_flOpposingDetachedSecondaryLimit
    .incbin "xg1-us-image.bin", 0x523AC, 0x4

.align 3

dlabel g_dSpinningDetachedYawStep
    .incbin "xg1-us-image.bin", 0x523B0, 0x8

.align 3

dlabel g_dRotatingBeamDetachedSecondaryStep
    .incbin "xg1-us-image.bin", 0x523B8, 0x8

dlabel g_flAnimatedDetachedAngleStart
    .incbin "xg1-us-image.bin", 0x523C0, 0x4

dlabel g_flAnimatedDetachedYawEnd
    .incbin "xg1-us-image.bin", 0x523C4, 0x4

dlabel g_flAnimatedDetachedTipEnd
    .incbin "xg1-us-image.bin", 0x523C8, 0x4

dlabel g_flAimedDetachedDirectionWeight
    .incbin "xg1-us-image.bin", 0x523CC, 0x4

.align 3

dlabel g_dWeaponDetachedUpWeightStep
    .incbin "xg1-us-image.bin", 0x523D0, 0x8

dlabel g_flWeaponDetachedGravityScale
    .incbin "xg1-us-image.bin", 0x523D8, 0x8

.align 3

dlabel g_dWeaponUpDirectionBlend
    .incbin "xg1-us-image.bin", 0x523E0, 0x8

dlabel g_flWeaponUpInterpolationWeight
    .incbin "xg1-us-image.bin", 0x523E8, 0x4

dlabel g_flWeaponOffsetInterpolationWeight
    .incbin "xg1-us-image.bin", 0x523EC, 0x4

dlabel jtbl_8009D7F0
    .word 0
    .word 0
    .word 0
    .word 0
    .word 0
    .word 0
    .word 0
    .word 0
    .word 0
    .word 0
    .word 0
    .word 0
    .word 0
    .word 0
    .word 0
    .word 0
    .word 0
    .word 0
    .word 0
    .word 0
    .word 0
    .word 0
    .word 0
    .word 0
    .word 0
    .word 0
    .word 0
    .word 0
    .word 0
    .word 0
    .word 0
    .word 0
    .word 0
    .word 0

dlabel g_flLargeMountAddedUp
    .incbin "xg1-us-image.bin", 0x52478, 0x4

dlabel g_flLargeMountAddedForward
    .incbin "xg1-us-image.bin", 0x5247C, 0x4

dlabel g_flCompactMountAddedUp
    .incbin "xg1-us-image.bin", 0x52480, 0x4

dlabel g_flCompactMountAddedForward
    .incbin "xg1-us-image.bin", 0x52484, 0x4

dlabel g_flStandardMountAddedUp
    .incbin "xg1-us-image.bin", 0x52488, 0x4

dlabel g_flOpposingMountAddedUp
    .incbin "xg1-us-image.bin", 0x5248C, 0x4

.align 3

dlabel g_dRisingMountAddedUp
    .incbin "xg1-us-image.bin", 0x52490, 0x8

.align 3

dlabel g_dLauncherAddedUp
    .incbin "xg1-us-image.bin", 0x52498, 0x8

dlabel g_flLauncherAddedForward
    .incbin "xg1-us-image.bin", 0x524A0, 0x4

dlabel g_flAnimatedMountAddedUp
    .incbin "xg1-us-image.bin", 0x524A4, 0x4

dlabel g_flAnimatedMountAddedForward
    .incbin "xg1-us-image.bin", 0x524A8, 0x4

dlabel g_adArticulatedWeaponMountSides
    .incbin "xg1-us-image.bin", 0x524AC, 0x14

dlabel D_8009D8C0
    .incbin "xg1-us-image.bin", 0x524C0, 0x3C

dlabel D_8009D8FC
    .word g_adWeaponBurstFirstModel
    .word g_adWeaponBurstSecondModel
    .word g_adWeaponBurstThirdModel
    .word g_adWeaponBurstFourthModel
    .word g_adWeaponBurstFifthModel

dlabel D_8009D910
    .incbin "xg1-us-image.bin", 0x52510, 0x10

dlabel jtbl_8009D920
    .word 0
    .word 0
    .word 0
    .word 0
    .word 0
    .word 0
    .word 0
    .word 0
    .word 0
    .word 0
    .word 0
    .word 0
    .word 0
    .word 0
    .word 0
    .word 0
    .word 0
    .word 0
    .word 0
    .word 0
    .word 0
    .word 0
    .word 0
    .word 0
    .word 0
    .word 0
    .word 0
    .word 0
    .word 0
    .word 0
    .word 0
    .word 0
    .word 0
    .word 0

dlabel g_flWeaponNegativeBasePivotX
    .incbin "xg1-us-image.bin", 0x525A8, 0x4

dlabel g_flWeaponBasePivotY
    .incbin "xg1-us-image.bin", 0x525AC, 0x4

dlabel g_flWeaponBasePivotZ
    .incbin "xg1-us-image.bin", 0x525B0, 0x4

dlabel g_flWeaponTipPivotY
    .incbin "xg1-us-image.bin", 0x525B4, 0x4

dlabel g_flWeaponTipPivotZ
    .incbin "xg1-us-image.bin", 0x525B8, 0x4

dlabel g_flWeaponPositiveBasePivotX
    .incbin "xg1-us-image.bin", 0x525BC, 0x4

.align 3

dlabel g_dWeaponHingeCacheAngle
    .incbin "xg1-us-image.bin", 0x525C0, 0x8

.align 3

dlabel g_dWeaponGlowScaleStep
    .incbin "xg1-us-image.bin", 0x525C8, 0x8

.align 3

dlabel g_dWeaponGlowBaseScale
    .incbin "xg1-us-image.bin", 0x525D0, 0x8

dlabel g_flWeaponRadialScale
    .incbin "xg1-us-image.bin", 0x525D8, 0x8

.align 3

dlabel g_dWeaponRadialPivotY
    .incbin "xg1-us-image.bin", 0x525E0, 0x8

dlabel g_flWeaponRadialPivotZ
    .incbin "xg1-us-image.bin", 0x525E8, 0x4

dlabel g_flWeaponReflectionGlowY
    .incbin "xg1-us-image.bin", 0x525EC, 0x4

dlabel D_8009D9F0
    .incbin "xg1-us-image.bin", 0x525F0, 0x4

dlabel g_flWeaponRadialGlowY
    .incbin "xg1-us-image.bin", 0x525F4, 0x4

dlabel g_flWeaponRadialGlowZ
    .incbin "xg1-us-image.bin", 0x525F8, 0x8

.align 3

dlabel g_dWeaponRadialGlowScaleStep
    .incbin "xg1-us-image.bin", 0x52600, 0x8

.align 3

dlabel g_dWeaponRadialGlowBaseScale
    .incbin "xg1-us-image.bin", 0x52608, 0x8

dlabel g_flWeaponFlareUpOffset
    .incbin "xg1-us-image.bin", 0x52610, 0x4

dlabel g_flWeaponFlareViewOffset
    .incbin "xg1-us-image.bin", 0x52614, 0x4

dlabel g_flWeaponFlareScale
    .incbin "xg1-us-image.bin", 0x52618, 0x8

.align 3

dlabel g_dWeaponTwinLateralResponse
    .incbin "xg1-us-image.bin", 0x52620, 0x8

dlabel g_flWeaponTwinScale
    .incbin "xg1-us-image.bin", 0x52628, 0x8

.align 3

dlabel g_dWeaponTwinPivotX
    .incbin "xg1-us-image.bin", 0x52630, 0x8

.align 3

dlabel g_dWeaponTwinNegativeGlowX
    .incbin "xg1-us-image.bin", 0x52638, 0x8

.align 3

dlabel g_dWeaponTwinPositiveGlowX
    .incbin "xg1-us-image.bin", 0x52640, 0x8

.align 3

dlabel g_dWeaponTwinHalfTurn
    .incbin "xg1-us-image.bin", 0x52648, 0x8

.align 3

dlabel g_dWeaponTwinQuarterTurn
    .incbin "xg1-us-image.bin", 0x52650, 0x8

.align 3

dlabel g_dWeaponTwinGlowAngleScale
    .incbin "xg1-us-image.bin", 0x52658, 0x8

.align 3

dlabel g_dWeaponTwinGlowBaseScale
    .incbin "xg1-us-image.bin", 0x52660, 0x8

.align 3

dlabel g_dWeaponTwinGlowAddedScale
    .incbin "xg1-us-image.bin", 0x52668, 0x8

.align 3

dlabel g_dWeaponTwinGlowHalfScale
    .incbin "xg1-us-image.bin", 0x52670, 0x8

dlabel g_flWeaponBurstRadialScale
    .incbin "xg1-us-image.bin", 0x52678, 0x8

.align 3

dlabel g_dWeaponImpactFlashActive
    .incbin "xg1-us-image.bin", 0x52680, 0x8

.align 3

dlabel g_dWeaponLauncherRowAngleStep
    .incbin "xg1-us-image.bin", 0x52688, 0x8

dlabel g_flWeaponLauncherLeftCoverPivotZ
    .incbin "xg1-us-image.bin", 0x52690, 0x4

dlabel g_flWeaponLauncherRightCoverPivotZ
    .incbin "xg1-us-image.bin", 0x52694, 0x4

dlabel g_flWeaponLauncherOddSlotPivotZ
    .incbin "xg1-us-image.bin", 0x52698, 0x4

dlabel g_flWeaponLauncherEvenSlotPivotZ
    .incbin "xg1-us-image.bin", 0x5269C, 0x4

dlabel g_flWeaponLauncherGlowAimOffset
    .incbin "xg1-us-image.bin", 0x526A0, 0x4

dlabel g_flWeaponLauncherGlowGravityOffset
    .incbin "xg1-us-image.bin", 0x526A4, 0x4

dlabel g_flWeaponLauncherGlowScale
    .incbin "xg1-us-image.bin", 0x526A8, 0x4

dlabel g_flWeaponLauncherLeftCoverAlphaScale
    .incbin "xg1-us-image.bin", 0x526AC, 0x4

dlabel D_8009DAB0
    .incbin "xg1-us-image.bin", 0x526B0, 0x8

.align 3

dlabel g_dWeaponLauncherLeftCoverHeightScale
    .incbin "xg1-us-image.bin", 0x526B8, 0x8

dlabel g_flWeaponLauncherLeftCoverWidthScale
    .incbin "xg1-us-image.bin", 0x526C0, 0x8

.align 3

dlabel g_dWeaponLauncherLeftCoverEffectY
    .incbin "xg1-us-image.bin", 0x526C8, 0x8

dlabel g_flWeaponLauncherLeftCoverEffectZ
    .incbin "xg1-us-image.bin", 0x526D0, 0x4

dlabel g_flWeaponLauncherRightCoverAlphaScale
    .incbin "xg1-us-image.bin", 0x526D4, 0x4

dlabel D_8009DAD8
    .incbin "xg1-us-image.bin", 0x526D8, 0x8

.align 3

dlabel g_dWeaponLauncherRightCoverHeightScale
    .incbin "xg1-us-image.bin", 0x526E0, 0x8

dlabel g_flWeaponLauncherRightCoverWidthScale
    .incbin "xg1-us-image.bin", 0x526E8, 0x8

.align 3

dlabel g_dWeaponLauncherRightCoverEffectY
    .incbin "xg1-us-image.bin", 0x526F0, 0x8

dlabel g_flWeaponLauncherRightCoverEffectZ
    .incbin "xg1-us-image.bin", 0x526F8, 0x4

dlabel D_8009DAFC
    .incbin "xg1-us-image.bin", 0x526FC, 0x4

dlabel g_flWeaponRotatingGlowScale
    .incbin "xg1-us-image.bin", 0x52700, 0x4

dlabel g_flWeaponRotatingGlowZ
    .incbin "xg1-us-image.bin", 0x52704, 0x4

dlabel g_flWeaponRotatingNegativeGlowX
    .incbin "xg1-us-image.bin", 0x52708, 0x4

dlabel g_flWeaponRotatingPairGlowY
    .incbin "xg1-us-image.bin", 0x5270C, 0x4

dlabel g_flWeaponRotatingPositiveGlowX
    .incbin "xg1-us-image.bin", 0x52710, 0x4

dlabel g_flWeaponRotatingLowIndicatorY
    .incbin "xg1-us-image.bin", 0x52714, 0x4

dlabel g_flWeaponRotatingHighIndicatorY
    .incbin "xg1-us-image.bin", 0x52718, 0x4

dlabel g_flWeaponRotatingNegativeIndicatorX
    .incbin "xg1-us-image.bin", 0x5271C, 0x4

dlabel g_flWeaponRotatingPositiveIndicatorX
    .incbin "xg1-us-image.bin", 0x52720, 0x4

dlabel g_flWeaponHingedRootScale
    .incbin "xg1-us-image.bin", 0x52724, 0x4

dlabel g_flWeaponHingedBasePivotZ
    .incbin "xg1-us-image.bin", 0x52728, 0x4

dlabel g_flWeaponHingedAttachmentScale
    .incbin "xg1-us-image.bin", 0x5272C, 0x4

dlabel g_flWeaponHingedAttachmentPivotZ
    .incbin "xg1-us-image.bin", 0x52730, 0x4

dlabel g_flWeaponHingedGlowScale
    .incbin "xg1-us-image.bin", 0x52734, 0x4

dlabel g_flWeaponMovingGlowScale
    .incbin "xg1-us-image.bin", 0x52738, 0x4

dlabel g_flWeaponCounterRotatingGlowScale
    .incbin "xg1-us-image.bin", 0x5273C, 0x4

dlabel g_flWeaponSpinningPivotZ
    .incbin "xg1-us-image.bin", 0x52740, 0x4

dlabel g_flWeaponFadingGlowScale
    .incbin "xg1-us-image.bin", 0x52744, 0x4

dlabel g_flWeaponFadingGlowX
    .incbin "xg1-us-image.bin", 0x52748, 0x4

dlabel g_flWeaponFadingGlowY
    .incbin "xg1-us-image.bin", 0x5274C, 0x4

dlabel g_flWeaponFadingGlowZ
    .incbin "xg1-us-image.bin", 0x52750, 0x4

dlabel g_flWeaponRotatingBeamBaseY
    .incbin "xg1-us-image.bin", 0x52754, 0x4

dlabel g_flWeaponRotatingBeamBaseZ
    .incbin "xg1-us-image.bin", 0x52758, 0x4

dlabel g_flWeaponRotatingBeamTipZ
    .incbin "xg1-us-image.bin", 0x5275C, 0x4

dlabel g_flWeaponRotatingBeamGlowScale
    .incbin "xg1-us-image.bin", 0x52760, 0x8

.align 3

dlabel g_dWeaponRotatingBeamCenterGlowY
    .incbin "xg1-us-image.bin", 0x52768, 0x8

dlabel g_flWeaponAimedPositivePivotX
    .incbin "xg1-us-image.bin", 0x52770, 0x4

dlabel g_flWeaponAimedPositivePivotY
    .incbin "xg1-us-image.bin", 0x52774, 0x4

dlabel g_flWeaponAimedPositivePivotZ
    .incbin "xg1-us-image.bin", 0x52778, 0x4

dlabel g_flWeaponAimedTipPivotY
    .incbin "xg1-us-image.bin", 0x5277C, 0x4

dlabel g_flWeaponAimedTipPivotZ
    .incbin "xg1-us-image.bin", 0x52780, 0x4

dlabel g_flWeaponAimedNegativePivotX
    .incbin "xg1-us-image.bin", 0x52784, 0x4

dlabel g_flWeaponAimedNegativePivotY
    .incbin "xg1-us-image.bin", 0x52788, 0x4

dlabel g_flWeaponAimedNegativePivotZ
    .incbin "xg1-us-image.bin", 0x5278C, 0x4

dlabel g_flWeaponAimedGlowScale
    .incbin "xg1-us-image.bin", 0x52790, 0x4

dlabel g_flWeaponScaledArticulatedScale
    .incbin "xg1-us-image.bin", 0x52794, 0x4

dlabel g_flWeaponScaledArticulatedPositivePivotX
    .incbin "xg1-us-image.bin", 0x52798, 0x4

dlabel g_flWeaponScaledArticulatedPositivePivotY
    .incbin "xg1-us-image.bin", 0x5279C, 0x4

dlabel g_flWeaponScaledArticulatedPositivePivotZ
    .incbin "xg1-us-image.bin", 0x527A0, 0x4

dlabel g_flWeaponScaledArticulatedPositiveTipZ
    .incbin "xg1-us-image.bin", 0x527A4, 0x4

dlabel g_flWeaponScaledArticulatedNegativePivotX
    .incbin "xg1-us-image.bin", 0x527A8, 0x4

dlabel g_flWeaponScaledArticulatedNegativePivotY
    .incbin "xg1-us-image.bin", 0x527AC, 0x4

dlabel g_flWeaponScaledArticulatedNegativeTipZ
    .incbin "xg1-us-image.bin", 0x527B0, 0x4

dlabel g_flWeaponDeploymentUpOffset
    .incbin "xg1-us-image.bin", 0x527B4, 0x4

dlabel g_flWeaponDeploymentForwardOffset
    .incbin "xg1-us-image.bin", 0x527B8, 0x8

.align 3

dlabel g_dWeaponDeploymentArcAmplitude
    .incbin "xg1-us-image.bin", 0x527C0, 0x8

.align 3

dlabel g_dWeaponDeploymentWeightScale
    .incbin "xg1-us-image.bin", 0x527C8, 0x8

.align 3

dlabel g_dWeaponDeploymentForwardDistance
    .incbin "xg1-us-image.bin", 0x527D0, 0x8

dlabel g_flArticulatedMountNegativeBaseX
    .incbin "xg1-us-image.bin", 0x527D8, 0x4

dlabel g_flArticulatedMountBaseY
    .incbin "xg1-us-image.bin", 0x527DC, 0x4

dlabel g_flArticulatedMountBaseZ
    .incbin "xg1-us-image.bin", 0x527E0, 0x4

dlabel g_flArticulatedMountTipY
    .incbin "xg1-us-image.bin", 0x527E4, 0x4

dlabel g_flArticulatedMountTipZ
    .incbin "xg1-us-image.bin", 0x527E8, 0x4

dlabel g_flArticulatedMountPositiveBaseX
    .incbin "xg1-us-image.bin", 0x527EC, 0x4

dlabel g_flHalfScaleWeaponMountScale
    .incbin "xg1-us-image.bin", 0x527F0, 0x4

dlabel g_flHalfScaleWeaponMountLocalHeight
    .incbin "xg1-us-image.bin", 0x527F4, 0x4

dlabel g_flCompoundMountFirstScale
    .incbin "xg1-us-image.bin", 0x527F8, 0x4

dlabel g_flCompoundMountSecondScale
    .incbin "xg1-us-image.bin", 0x527FC, 0x4

dlabel g_adCompoundMountLocalPoint
    .incbin "xg1-us-image.bin", 0x52800, 0x4

dlabel D_8009DC04
    .incbin "xg1-us-image.bin", 0x52804, 0x4

dlabel D_8009DC08
    .incbin "xg1-us-image.bin", 0x52808, 0x8

.align 3

dlabel g_dVerticallySeparatedWeaponMountSpacing
    .incbin "xg1-us-image.bin", 0x52810, 0x8

.align 3

dlabel g_dBallisticInheritedSpeedLimit
    .incbin "xg1-us-image.bin", 0x52818, 0x8

dlabel g_flBallisticInheritedSpeedLimit
    .incbin "xg1-us-image.bin", 0x52820, 0x4

dlabel g_flBallisticDirectionSample
    .incbin "xg1-us-image.bin", 0x52824, 0x4

.align 3

dlabel D_8009DC28
    .incbin "xg1-us-image.bin", 0x52828, 0x8

dlabel g_flBallisticInitialTrailRadius
    .incbin "xg1-us-image.bin", 0x52830, 0x8

.align 3

dlabel g_dBallisticTrailRestartFraction
    .incbin "xg1-us-image.bin", 0x52838, 0x8

dlabel g_flBallisticInitialRadiusStep
    .incbin "xg1-us-image.bin", 0x52840, 0x8

.align 3

dlabel D_8009DC48
    .incbin "xg1-us-image.bin", 0x52848, 0x8

.align 3

dlabel D_8009DC50
    .incbin "xg1-us-image.bin", 0x52850, 0x8

.align 3

dlabel D_8009DC58
    .incbin "xg1-us-image.bin", 0x52858, 0x8

dlabel D_8009DC60
    .incbin "xg1-us-image.bin", 0x52860, 0x4

dlabel D_8009DC64
    .incbin "xg1-us-image.bin", 0x52864, 0x8

dlabel D_8009DC6C
    .incbin "xg1-us-image.bin", 0x5286C, 0x4

dlabel D_8009DC70
    .incbin "xg1-us-image.bin", 0x52870, 0x4

dlabel D_8009DC74
    .incbin "xg1-us-image.bin", 0x52874, 0x4

dlabel D_8009DC78
    .incbin "xg1-us-image.bin", 0x52878, 0x4

dlabel D_8009DC7C
    .incbin "xg1-us-image.bin", 0x5287C, 0x4

.align 3

dlabel D_8009DC80
    .incbin "xg1-us-image.bin", 0x52880, 0x8

.align 3

dlabel D_8009DC88
    .incbin "xg1-us-image.bin", 0x52888, 0x8

dlabel D_8009DC90
    .incbin "xg1-us-image.bin", 0x52890, 0x8

.align 3

dlabel D_8009DC98
    .incbin "xg1-us-image.bin", 0x52898, 0x8

.align 3

dlabel D_8009DCA0
    .incbin "xg1-us-image.bin", 0x528A0, 0x8

.align 3

dlabel D_8009DCA8
    .incbin "xg1-us-image.bin", 0x528A8, 0x8

.align 3

dlabel D_8009DCB0
    .incbin "xg1-us-image.bin", 0x528B0, 0x8

.align 3

dlabel D_8009DCB8
    .incbin "xg1-us-image.bin", 0x528B8, 0x8

.align 3

dlabel D_8009DCC0
    .incbin "xg1-us-image.bin", 0x528C0, 0x8

.align 3

dlabel D_8009DCC8
    .incbin "xg1-us-image.bin", 0x528C8, 0x8

.align 3

dlabel D_8009DCD0
    .incbin "xg1-us-image.bin", 0x528D0, 0x8

.align 3

dlabel D_8009DCD8
    .incbin "xg1-us-image.bin", 0x528D8, 0x8

.align 3

dlabel D_8009DCE0
    .incbin "xg1-us-image.bin", 0x528E0, 0x8

.align 3

dlabel D_8009DCE8
    .incbin "xg1-us-image.bin", 0x528E8, 0x8

dlabel D_8009DCF0
    .incbin "xg1-us-image.bin", 0x528F0, 0x10

.align 3

dlabel D_8009DD00
    .incbin "xg1-us-image.bin", 0x52900, 0x8

dlabel D_8009DD08
    .incbin "xg1-us-image.bin", 0x52908, 0x8

dlabel D_8009DD10
    .incbin "xg1-us-image.bin", 0x52910, 0x4

dlabel D_8009DD14
    .incbin "xg1-us-image.bin", 0x52914, 0x4

dlabel D_8009DD18
    .incbin "xg1-us-image.bin", 0x52918, 0x8

.align 3

dlabel D_8009DD20
    .incbin "xg1-us-image.bin", 0x52920, 0x8

dlabel D_8009DD28
    .incbin "xg1-us-image.bin", 0x52928, 0x4

dlabel D_8009DD2C
    .incbin "xg1-us-image.bin", 0x5292C, 0x4

.align 3

dlabel D_8009DD30
    .incbin "xg1-us-image.bin", 0x52930, 0x8

.align 3

dlabel D_8009DD38
    .incbin "xg1-us-image.bin", 0x52938, 0x8

dlabel D_8009DD40
    .incbin "xg1-us-image.bin", 0x52940, 0x4

dlabel D_8009DD44
    .incbin "xg1-us-image.bin", 0x52944, 0x4

dlabel D_8009DD48
    .incbin "xg1-us-image.bin", 0x52948, 0x8

dlabel D_8009DD50
    .incbin "xg1-us-image.bin", 0x52950, 0x28

dlabel D_8009DD78
    .incbin "xg1-us-image.bin", 0x52978, 0x28

dlabel D_8009DDA0
    .incbin "xg1-us-image.bin", 0x529A0, 0x28

dlabel D_8009DDC8
    .incbin "xg1-us-image.bin", 0x529C8, 0x8

.align 3

dlabel g_dTrackPortalWidthScale
    .incbin "xg1-us-image.bin", 0x529D0, 0x8

.align 3

dlabel g_dTrackPortalDestinationWidthScale
    .incbin "xg1-us-image.bin", 0x529D8, 0x8

dlabel g_flTrackPortalInitialOpeningWeight
    .incbin "xg1-us-image.bin", 0x529E0, 0x8

.align 3

dlabel D_8009DDE8
    .incbin "xg1-us-image.bin", 0x529E8, 0x8

.align 3

dlabel D_8009DDF0
    .incbin "xg1-us-image.bin", 0x529F0, 0x8

dlabel D_8009DDF8
    .incbin "xg1-us-image.bin", 0x529F8, 0x4

dlabel D_8009DDFC
    .incbin "xg1-us-image.bin", 0x529FC, 0x4

dlabel D_8009DE00
    .incbin "xg1-us-image.bin", 0x52A00, 0x8

dlabel jtbl_8009DE08
    .word 0
    .word 0
    .word 0
    .word 0
    .word 0
    .word 0

dlabel jtbl_8009DE20
    .word 0
    .word 0
    .word 0
    .word 0
    .word 0
    .word 0
    .word 0
    .word 0

dlabel D_8009DE40
    .incbin "xg1-us-image.bin", 0x52A40, 0x4

dlabel D_8009DE44
    .incbin "xg1-us-image.bin", 0x52A44, 0x4

dlabel D_8009DE48
    .incbin "xg1-us-image.bin", 0x52A48, 0x8

.align 3

dlabel D_8009DE50
    .incbin "xg1-us-image.bin", 0x52A50, 0x8

dlabel D_8009DE58
    .incbin "xg1-us-image.bin", 0x52A58, 0x8

dlabel jtbl_8009DE60
    .word 0
    .word 0
    .word 0
    .word 0
    .word 0
    .word 0
    .word 0

dlabel D_8009DE7C
    .incbin "xg1-us-image.bin", 0x52A7C, 0x4

dlabel D_8009DE80
    .incbin "xg1-us-image.bin", 0x52A80, 0x4

dlabel D_8009DE84
    .incbin "xg1-us-image.bin", 0x52A84, 0x4

dlabel D_8009DE88
    .incbin "xg1-us-image.bin", 0x52A88, 0x4

dlabel D_8009DE8C
    .incbin "xg1-us-image.bin", 0x52A8C, 0x4

dlabel D_8009DE90
    .incbin "xg1-us-image.bin", 0x52A90, 0x4

dlabel D_8009DE94
    .incbin "xg1-us-image.bin", 0x52A94, 0x4

dlabel D_8009DE98
    .incbin "xg1-us-image.bin", 0x52A98, 0x4

dlabel D_8009DE9C
    .incbin "xg1-us-image.bin", 0x52A9C, 0x4

.align 3

dlabel D_8009DEA0
    .incbin "xg1-us-image.bin", 0x52AA0, 0x8

dlabel D_8009DEA8
    .incbin "xg1-us-image.bin", 0x52AA8, 0x8

.align 3

dlabel D_8009DEB0
    .incbin "xg1-us-image.bin", 0x52AB0, 0x8

.align 3

dlabel D_8009DEB8
    .incbin "xg1-us-image.bin", 0x52AB8, 0x8

dlabel D_8009DEC0
    .incbin "xg1-us-image.bin", 0x52AC0, 0x8

dlabel jtbl_8009DEC8
    .word 0
    .word 0
    .word 0
    .word 0
    .word 0
    .word 0

.align 3

dlabel D_8009DEE0
    .incbin "xg1-us-image.bin", 0x52AE0, 0x8

dlabel D_8009DEE8
    .incbin "xg1-us-image.bin", 0x52AE8, 0x4

dlabel g_flPortalWavePositiveImpulse
    .incbin "xg1-us-image.bin", 0x52AEC, 0x4

dlabel g_flPortalWaveNegativeImpulse
    .incbin "xg1-us-image.bin", 0x52AF0, 0x4

dlabel g_flPortalWaveNeighborImpulseScale
    .incbin "xg1-us-image.bin", 0x52AF4, 0x4

.align 3

dlabel g_dPortalWaveRestoringScale
    .incbin "xg1-us-image.bin", 0x52AF8, 0x8

.align 3

dlabel g_dPortalWaveDiagonalWeight
    .incbin "xg1-us-image.bin", 0x52B00, 0x8

.align 3

dlabel g_dPortalWaveAxialWeight
    .incbin "xg1-us-image.bin", 0x52B08, 0x8

.align 3

dlabel g_dPortalWaveFilterDamping
    .incbin "xg1-us-image.bin", 0x52B10, 0x8

dlabel D_8009DF18
    .incbin "xg1-us-image.bin", 0x52B18, 0x4

dlabel D_8009DF1C
    .incbin "xg1-us-image.bin", 0x52B1C, 0x4

dlabel D_8009DF20
    .incbin "xg1-us-image.bin", 0x52B20, 0x4

dlabel D_8009DF24
    .incbin "xg1-us-image.bin", 0x52B24, 0x4

dlabel g_flScenePlaylistProjectionX
    .incbin "xg1-us-image.bin", 0x52B28, 0x4

dlabel g_flScenePlaylistProjectionY
    .incbin "xg1-us-image.bin", 0x52B2C, 0x4

dlabel g_flScenePlaylistInitialPitch
    .incbin "xg1-us-image.bin", 0x52B30, 0x4

dlabel D_8009DF34
    .incbin "xg1-us-image.bin", 0x52B34, 0x4

dlabel jtbl_8009DF38
    .word 0
    .word 0
    .word 0
    .word 0
    .word 0
    .word 0
    .word 0
    .word 0
    .word 0

.align 2

dlabel g_szPlaylistTrademarkFormat
    .incbin "xg1-us-image.bin", 0x52B5C, 0x6
    /* 7A636C7261000000 */
.align 2

.align 2

dlabel g_szPlaylistTrademarkText
    .incbin "xg1-us-image.bin", 0x52B64, 0x3
    /* 544D0000 */
.align 2

.align 2

dlabel g_szPlaylistTitleStyleFormat
    .incbin "xg1-us-image.bin", 0x52B68, 0x5
    /* 7A70636700000000 */
.align 2

.align 2

dlabel g_szPlaylistTitleGlyphFormat
    .incbin "xg1-us-image.bin", 0x52B70, 0x4
    /* 6C727300 */
.align 2

.align 2

dlabel D_8009DF74
    .incbin "xg1-us-image.bin", 0x52B74, 0x7
    /* 2F6D7A63676C0000 */
.align 2

.align 2

dlabel D_8009DF7C
    .incbin "xg1-us-image.bin", 0x52B7C, 0x3
    /* 72730000 */
.align 2

.align 2

dlabel D_8009DF80
    .incbin "xg1-us-image.bin", 0x52B80, 0x6
    /* 2F6D63676C000000 */
.align 2

.align 2

dlabel D_8009DF88
    .incbin "xg1-us-image.bin", 0x52B88, 0x4
    /* 7A727300 */
.align 2

dlabel D_8009DF8C
    .incbin "xg1-us-image.bin", 0x52B8C, 0x4

dlabel D_8009DF90
    .incbin "xg1-us-image.bin", 0x52B90, 0x4

dlabel D_8009DF94
    .incbin "xg1-us-image.bin", 0x52B94, 0x4

.align 3

dlabel D_8009DF98
    .incbin "xg1-us-image.bin", 0x52B98, 0x8

.align 3

dlabel D_8009DFA0
    .incbin "xg1-us-image.bin", 0x52BA0, 0x8

.align 3

dlabel D_8009DFA8
    .incbin "xg1-us-image.bin", 0x52BA8, 0x8

.align 3

dlabel D_8009DFB0
    .incbin "xg1-us-image.bin", 0x52BB0, 0x8

.align 3

dlabel D_8009DFB8
    .incbin "xg1-us-image.bin", 0x52BB8, 0x8

.align 3

dlabel D_8009DFC0
    .incbin "xg1-us-image.bin", 0x52BC0, 0x8

.align 3

dlabel D_8009DFC8
    .incbin "xg1-us-image.bin", 0x52BC8, 0x8

dlabel D_8009DFD0
    .incbin "xg1-us-image.bin", 0x52BD0, 0x8

.align 3

dlabel D_8009DFD8
    .incbin "xg1-us-image.bin", 0x52BD8, 0x8

.align 3

dlabel D_8009DFE0
    .incbin "xg1-us-image.bin", 0x52BE0, 0x8

.align 3

dlabel D_8009DFE8
    .incbin "xg1-us-image.bin", 0x52BE8, 0x8

.align 3

dlabel D_8009DFF0
    .incbin "xg1-us-image.bin", 0x52BF0, 0x8

.align 3

dlabel D_8009DFF8
    .incbin "xg1-us-image.bin", 0x52BF8, 0x8

.align 3

dlabel D_8009E000
    .incbin "xg1-us-image.bin", 0x52C00, 0x8

dlabel D_8009E008
    .incbin "xg1-us-image.bin", 0x52C08, 0x4

dlabel D_8009E00C
    .incbin "xg1-us-image.bin", 0x52C0C, 0x4

dlabel D_8009E010
    .incbin "xg1-us-image.bin", 0x52C10, 0x4

dlabel D_8009E014
    .incbin "xg1-us-image.bin", 0x52C14, 0x4

dlabel D_8009E018
    .incbin "xg1-us-image.bin", 0x52C18, 0x8

.align 3

dlabel D_8009E020
    .incbin "xg1-us-image.bin", 0x52C20, 0x8

.align 3

dlabel D_8009E028
    .incbin "xg1-us-image.bin", 0x52C28, 0x8

.align 3

dlabel D_8009E030
    .incbin "xg1-us-image.bin", 0x52C30, 0x8

.align 3

dlabel D_8009E038
    .incbin "xg1-us-image.bin", 0x52C38, 0x8

dlabel D_8009E040
    .incbin "xg1-us-image.bin", 0x52C40, 0x4

dlabel D_8009E044
    .incbin "xg1-us-image.bin", 0x52C44, 0x4

dlabel D_8009E048
    .incbin "xg1-us-image.bin", 0x52C48, 0x4

dlabel D_8009E04C
    .incbin "xg1-us-image.bin", 0x52C4C, 0x4

dlabel D_8009E050
    .incbin "xg1-us-image.bin", 0x52C50, 0x4

dlabel D_8009E054
    .incbin "xg1-us-image.bin", 0x52C54, 0x4

dlabel D_8009E058
    .incbin "xg1-us-image.bin", 0x52C58, 0x4

dlabel D_8009E05C
    .incbin "xg1-us-image.bin", 0x52C5C, 0x4
dlabel D_8009E060
    .incbin "xg1-us-image.bin", 0x52C60, 0x8
dlabel D_8009E068
    .incbin "xg1-us-image.bin", 0x52C68, 0x8
dlabel D_8009E070
    .incbin "xg1-us-image.bin", 0x52C70, 0x8
dlabel D_8009E078
    .incbin "xg1-us-image.bin", 0x52C78, 0x8
dlabel D_8009E080
    .incbin "xg1-us-image.bin", 0x52C80, 0x8
dlabel D_8009E088
    .incbin "xg1-us-image.bin", 0x52C88, 0x8
dlabel D_8009E090
    .incbin "xg1-us-image.bin", 0x52C90, 0x8
dlabel D_8009E098
    .incbin "xg1-us-image.bin", 0x52C98, 0x8
dlabel D_8009E0A0
    .incbin "xg1-us-image.bin", 0x52CA0, 0xC
dlabel D_8009E0AC
    .incbin "xg1-us-image.bin", 0x52CAC, 0x8
dlabel D_8009E0B4
    .incbin "xg1-us-image.bin", 0x52CB4, 0x8
dlabel D_8009E0BC
    .incbin "xg1-us-image.bin", 0x52CBC, 0x8
dlabel D_8009E0C4
    .incbin "xg1-us-image.bin", 0x52CC4, 0xC
dlabel D_8009E0D0
    .incbin "xg1-us-image.bin", 0x52CD0, 0x8
dlabel D_8009E0D8
    .incbin "xg1-us-image.bin", 0x52CD8, 0x8
dlabel D_8009E0E0
    .incbin "xg1-us-image.bin", 0x52CE0, 0x8

.align 3

dlabel D_8009E0E8
    .incbin "xg1-us-image.bin", 0x52CE8, 0x8

.align 3

dlabel D_8009E0F0
    .incbin "xg1-us-image.bin", 0x52CF0, 0x8

.align 3

dlabel D_8009E0F8
    .incbin "xg1-us-image.bin", 0x52CF8, 0x8

.align 3

dlabel D_8009E100
    .incbin "xg1-us-image.bin", 0x52D00, 0x8

.align 3

dlabel D_8009E108
    .incbin "xg1-us-image.bin", 0x52D08, 0x8

.align 3

dlabel D_8009E110
    .incbin "xg1-us-image.bin", 0x52D10, 0x8

.align 2

dlabel g_szTextEntryFullScreenPromptFormat
    .incbin "xg1-us-image.bin", 0x52D18, 0x8
    /* 2F6D727A636C7300 */
.align 2

.align 2

dlabel g_szTextEntryWindowPromptFormat
    .incbin "xg1-us-image.bin", 0x52D20, 0x8
    /* 2F727A6D636C7300 */
.align 2

.align 2

dlabel g_szTextEntryCharacterFormat
    .incbin "xg1-us-image.bin", 0x52D28, 0x8
    /* 2F727A6D636C6200 */
.align 2

dlabel jtbl_8009E130
    .word 0
    .word 0
    .word 0
    .word 0
    .word 0
    .word 0
    .word 0
    .word 0
    .word 0
    .word 0

.align 3

dlabel D_8009E158
    .incbin "xg1-us-image.bin", 0x52D58, 0x8

dlabel D_8009E160
    .incbin "xg1-us-image.bin", 0x52D60, 0x8

.align 3

dlabel D_8009E168
    .incbin "xg1-us-image.bin", 0x52D68, 0x8

dlabel D_8009E170
    .incbin "xg1-us-image.bin", 0x52D70, 0x4

.align 2

dlabel g_szTextEntryFieldFormat
    .incbin "xg1-us-image.bin", 0x52D74, 0x7
    /* 727A6D636C610000 */
.align 2
.align 2
    .incbin "xg1-us-image.bin", 0x52D7C, 0x1
    /* 00000000 */
.align 2

dlabel jtbl_8009E180
    .word 0
    .word 0
    .word 0
    .word 0
    .word 0
    .word 0
    .word 0
    .word 0

dlabel D_8009E1A0
    .incbin "xg1-us-image.bin", 0x52DA0, 0x8

dlabel D_8009E1A8
    .incbin "xg1-us-image.bin", 0x52DA8, 0x4

dlabel g_flRaceModeTopTextHiddenOffset
    .incbin "xg1-us-image.bin", 0x52DAC, 0x4

.align 3

dlabel g_dRaceModeTopTextScrollSpeedStep
    .incbin "xg1-us-image.bin", 0x52DB0, 0x8

.align 3

dlabel g_dRaceModeTopTextScrollBaseSpeed
    .incbin "xg1-us-image.bin", 0x52DB8, 0x8

dlabel g_flRaceModeBottomTextHiddenOffset
    .incbin "xg1-us-image.bin", 0x52DC0, 0x8

.align 3

dlabel g_dRaceModeBottomTextScrollSpeedStep
    .incbin "xg1-us-image.bin", 0x52DC8, 0x8

.align 3

dlabel g_dRaceModeBottomTextScrollBaseSpeed
    .incbin "xg1-us-image.bin", 0x52DD0, 0x8

dlabel g_flRaceModeInactiveTextScroll
    .incbin "xg1-us-image.bin", 0x52DD8, 0x4

.align 2

dlabel D_8009E1DC
    .incbin "xg1-us-image.bin", 0x52DDC, 0x2
    /* 7A000000 */
.align 2

.align 2

dlabel D_8009E1E0
    .incbin "xg1-us-image.bin", 0x52DE0, 0x5
    /* 636C727300000000 */
.align 2

.align 3

dlabel g_dRaceModeTitleFixedToFloatScale
    .incbin "xg1-us-image.bin", 0x52DE8, 0x8

.align 3

dlabel g_dModeDecorationVelocityStep
    .incbin "xg1-us-image.bin", 0x52DF0, 0x8

dlabel g_flModeDecorationVelocityGrid
    .incbin "xg1-us-image.bin", 0x52DF8, 0x8

.align 3

dlabel g_dModeDecorationVelocityGridInverse
    .incbin "xg1-us-image.bin", 0x52E00, 0x8

dlabel g_flModeDecorationStartDistance
    .incbin "xg1-us-image.bin", 0x52E08, 0x8

.align 3

dlabel g_dModeDecorationScaleStep
    .incbin "xg1-us-image.bin", 0x52E10, 0x8

.align 3

dlabel g_dModeDecorationMinimumScale
    .incbin "xg1-us-image.bin", 0x52E18, 0x8

.align 2

dlabel D_8009E220
    .incbin "xg1-us-image.bin", 0x52E20, 0xA
    /* 2F6D727A7068636C73000000 */
.align 2

dlabel D_8009E22C
    .incbin "xg1-us-image.bin", 0x52E2C, 0x4

.align 3

dlabel D_8009E230
    .incbin "xg1-us-image.bin", 0x52E30, 0x8

.align 3

dlabel D_8009E238
    .incbin "xg1-us-image.bin", 0x52E38, 0x8

dlabel D_8009E240
    .incbin "xg1-us-image.bin", 0x52E40, 0x8

.align 3

dlabel D_8009E248
    .incbin "xg1-us-image.bin", 0x52E48, 0x8

dlabel D_8009E250
    .incbin "xg1-us-image.bin", 0x52E50, 0x8

.align 3

dlabel D_8009E258
    .incbin "xg1-us-image.bin", 0x52E58, 0x8

.align 3

dlabel D_8009E260
    .incbin "xg1-us-image.bin", 0x52E60, 0x8

dlabel D_8009E268
    .incbin "xg1-us-image.bin", 0x52E68, 0x8

.align 2

dlabel g_szTrackPreviewTitleFormat
    .incbin "xg1-us-image.bin", 0x52E70, 0x5
    /* 2F7A636C00000000 */
.align 2

.align 2

dlabel g_szTrackPreviewScoreFormat
    .incbin "xg1-us-image.bin", 0x52E78, 0x4
    /* 6D726400 */
.align 2

.align 2

dlabel g_szTrackPreviewNameFormat
    .incbin "xg1-us-image.bin", 0x52E7C, 0x4
    /* 6D726100 */
.align 2

.align 2

dlabel g_szTrackPreviewTimeFormat
    .incbin "xg1-us-image.bin", 0x52E80, 0x9
    /* 25643A25692E256900000000 */
.align 2

.align 2

dlabel g_szTrackPreviewWideTimeFormat
    .incbin "xg1-us-image.bin", 0x52E8C, 0x4
    /* 6D727300 */
.align 2

.align 3

dlabel D_8009E290
    .incbin "xg1-us-image.bin", 0x52E90, 0x8

.align 3

dlabel D_8009E298
    .incbin "xg1-us-image.bin", 0x52E98, 0x8

.align 3

dlabel g_dTrackSelectionTitleFixedToPixels
    .incbin "xg1-us-image.bin", 0x52EA0, 0x8

.align 2

dlabel D_8009E2A8
    .incbin "xg1-us-image.bin", 0x52EA8, 0x8
    /* 2F6D727A636C7300 */
.align 2

.align 2

dlabel D_8009E2B0
    .incbin "xg1-us-image.bin", 0x52EB0, 0x5
    /* 2F6D7A6300000000 */
.align 2

.align 2

dlabel D_8009E2B8
    .incbin "xg1-us-image.bin", 0x52EB8, 0x4
    /* 726C7300 */
.align 2
.align 2
    .incbin "xg1-us-image.bin", 0x52EBC, 0x1
    /* 00000000 */
.align 2

.align 3

dlabel D_8009E2C0
    .incbin "xg1-us-image.bin", 0x52EC0, 0x8

.align 3

dlabel D_8009E2C8
    .incbin "xg1-us-image.bin", 0x52EC8, 0x8

dlabel D_8009E2D0
    .incbin "xg1-us-image.bin", 0x52ED0, 0x8

.align 3

dlabel D_8009E2D8
    .incbin "xg1-us-image.bin", 0x52ED8, 0x8

.align 3

dlabel D_8009E2E0
    .incbin "xg1-us-image.bin", 0x52EE0, 0x8

.align 3

dlabel D_8009E2E8
    .incbin "xg1-us-image.bin", 0x52EE8, 0x8

.align 3

dlabel D_8009E2F0
    .incbin "xg1-us-image.bin", 0x52EF0, 0x8

.align 3

dlabel D_8009E2F8
    .incbin "xg1-us-image.bin", 0x52EF8, 0x8

dlabel jtbl_8009E300
    .word 0
    .word 0
    .word 0
    .word 0
    .word 0

dlabel g_flVehicleSelectionPanelMidpointScale
    .incbin "xg1-us-image.bin", 0x52F14, 0x4

dlabel D_8009E318
    .incbin "xg1-us-image.bin", 0x52F18, 0x4

dlabel D_8009E31C
    .incbin "xg1-us-image.bin", 0x52F1C, 0x4

.align 3

dlabel D_8009E320
    .incbin "xg1-us-image.bin", 0x52F20, 0x8

dlabel D_8009E328
    .incbin "xg1-us-image.bin", 0x52F28, 0x4

dlabel D_8009E32C
    .incbin "xg1-us-image.bin", 0x52F2C, 0x4

dlabel D_8009E330
    .incbin "xg1-us-image.bin", 0x52F30, 0x4

dlabel D_8009E334
    .incbin "xg1-us-image.bin", 0x52F34, 0x4

dlabel D_8009E338
    .incbin "xg1-us-image.bin", 0x52F38, 0x8

dlabel jtbl_8009E340
    .word 0
    .word 0
    .word 0
    .word 0
    .word 0
    .word 0
    .word 0
    .word 0
    .word 0
    .word 0
    .word 0

dlabel D_8009E36C
    .incbin "xg1-us-image.bin", 0x52F6C, 0x4

dlabel D_8009E370
    .incbin "xg1-us-image.bin", 0x52F70, 0x8

dlabel jtbl_8009E378
    .word 0
    .word 0
    .word 0
    .word 0
    .word 0
    .word 0
    .word 0
    .word 0

dlabel D_8009E398
    .incbin "xg1-us-image.bin", 0x52F98, 0x4

dlabel D_8009E39C
    .incbin "xg1-us-image.bin", 0x52F9C, 0x4

dlabel D_8009E3A0
    .incbin "xg1-us-image.bin", 0x52FA0, 0x4

dlabel D_8009E3A4
    .incbin "xg1-us-image.bin", 0x52FA4, 0x4

dlabel D_8009E3A8
    .incbin "xg1-us-image.bin", 0x52FA8, 0x4

dlabel D_8009E3AC
    .incbin "xg1-us-image.bin", 0x52FAC, 0x4

dlabel D_8009E3B0
    .incbin "xg1-us-image.bin", 0x52FB0, 0x4

dlabel D_8009E3B4
    .incbin "xg1-us-image.bin", 0x52FB4, 0x4

dlabel D_8009E3B8
    .incbin "xg1-us-image.bin", 0x52FB8, 0x4

dlabel D_8009E3BC
    .incbin "xg1-us-image.bin", 0x52FBC, 0x4

dlabel D_8009E3C0
    .incbin "xg1-us-image.bin", 0x52FC0, 0x4

dlabel D_8009E3C4
    .incbin "xg1-us-image.bin", 0x52FC4, 0x4

dlabel D_8009E3C8
    .incbin "xg1-us-image.bin", 0x52FC8, 0x4

dlabel D_8009E3CC
    .incbin "xg1-us-image.bin", 0x52FCC, 0x4

dlabel D_8009E3D0
    .incbin "xg1-us-image.bin", 0x52FD0, 0x4

dlabel D_8009E3D4
    .incbin "xg1-us-image.bin", 0x52FD4, 0x4

.align 3

dlabel D_8009E3D8
    .incbin "xg1-us-image.bin", 0x52FD8, 0x8

.align 3

dlabel D_8009E3E0
    .incbin "xg1-us-image.bin", 0x52FE0, 0x8

dlabel D_8009E3E8
    .incbin "xg1-us-image.bin", 0x52FE8, 0x4

dlabel D_8009E3EC
    .incbin "xg1-us-image.bin", 0x52FEC, 0x4

dlabel D_8009E3F0
    .incbin "xg1-us-image.bin", 0x52FF0, 0x8

.align 3

dlabel D_8009E3F8
    .incbin "xg1-us-image.bin", 0x52FF8, 0x8

.align 3

dlabel D_8009E400
    .incbin "xg1-us-image.bin", 0x53000, 0x8

dlabel D_8009E408
    .incbin "xg1-us-image.bin", 0x53008, 0x4

dlabel D_8009E40C
    .incbin "xg1-us-image.bin", 0x5300C, 0x4

dlabel D_8009E410
    .incbin "xg1-us-image.bin", 0x53010, 0x4

dlabel D_8009E414
    .incbin "xg1-us-image.bin", 0x53014, 0x4

dlabel D_8009E418
    .incbin "xg1-us-image.bin", 0x53018, 0x4

dlabel D_8009E41C
    .incbin "xg1-us-image.bin", 0x5301C, 0x4

dlabel D_8009E420
    .incbin "xg1-us-image.bin", 0x53020, 0x8

.align 3

dlabel D_8009E428
    .incbin "xg1-us-image.bin", 0x53028, 0x8

.align 3

dlabel D_8009E430
    .incbin "xg1-us-image.bin", 0x53030, 0x8

dlabel D_8009E438
    .incbin "xg1-us-image.bin", 0x53038, 0x4

dlabel D_8009E43C
    .incbin "xg1-us-image.bin", 0x5303C, 0x4

.align 3

dlabel D_8009E440
    .incbin "xg1-us-image.bin", 0x53040, 0x8

dlabel D_8009E448
    .incbin "xg1-us-image.bin", 0x53048, 0x4

dlabel D_8009E44C
    .incbin "xg1-us-image.bin", 0x5304C, 0x4

.align 3

dlabel D_8009E450
    .incbin "xg1-us-image.bin", 0x53050, 0x8

dlabel D_8009E458
    .incbin "xg1-us-image.bin", 0x53058, 0x4

dlabel D_8009E45C
    .incbin "xg1-us-image.bin", 0x5305C, 0x4

.align 3

dlabel D_8009E460
    .incbin "xg1-us-image.bin", 0x53060, 0x8

dlabel D_8009E468
    .incbin "xg1-us-image.bin", 0x53068, 0x4

dlabel D_8009E46C
    .incbin "xg1-us-image.bin", 0x5306C, 0x4

.align 3

dlabel D_8009E470
    .incbin "xg1-us-image.bin", 0x53070, 0x8

dlabel D_8009E478
    .incbin "xg1-us-image.bin", 0x53078, 0x4

dlabel D_8009E47C
    .incbin "xg1-us-image.bin", 0x5307C, 0x4

dlabel D_8009E480
    .incbin "xg1-us-image.bin", 0x53080, 0x4

dlabel D_8009E484
    .incbin "xg1-us-image.bin", 0x53084, 0x4

dlabel D_8009E488
    .incbin "xg1-us-image.bin", 0x53088, 0x4

dlabel D_8009E48C
    .incbin "xg1-us-image.bin", 0x5308C, 0x4

dlabel D_8009E490
    .incbin "xg1-us-image.bin", 0x53090, 0x4

dlabel D_8009E494
    .incbin "xg1-us-image.bin", 0x53094, 0x4

dlabel D_8009E498
    .incbin "xg1-us-image.bin", 0x53098, 0x4

dlabel D_8009E49C
    .incbin "xg1-us-image.bin", 0x5309C, 0x4

dlabel D_8009E4A0
    .incbin "xg1-us-image.bin", 0x530A0, 0x8

.align 3

dlabel D_8009E4A8
    .incbin "xg1-us-image.bin", 0x530A8, 0x8

.align 3

dlabel D_8009E4B0
    .incbin "xg1-us-image.bin", 0x530B0, 0x8

.align 3

dlabel D_8009E4B8
    .incbin "xg1-us-image.bin", 0x530B8, 0x8

.align 3

dlabel D_8009E4C0
    .incbin "xg1-us-image.bin", 0x530C0, 0x8

.align 3

dlabel D_8009E4C8
    .incbin "xg1-us-image.bin", 0x530C8, 0x8

.align 3

dlabel D_8009E4D0
    .incbin "xg1-us-image.bin", 0x530D0, 0x8

.align 3

dlabel D_8009E4D8
    .incbin "xg1-us-image.bin", 0x530D8, 0x8

.align 3

dlabel D_8009E4E0
    .incbin "xg1-us-image.bin", 0x530E0, 0x8

.align 3

dlabel D_8009E4E8
    .incbin "xg1-us-image.bin", 0x530E8, 0x8

dlabel D_8009E4F0
    .incbin "xg1-us-image.bin", 0x530F0, 0x4

dlabel D_8009E4F4
    .incbin "xg1-us-image.bin", 0x530F4, 0x4

dlabel D_8009E4F8
    .incbin "xg1-us-image.bin", 0x530F8, 0x4

dlabel D_8009E4FC
    .incbin "xg1-us-image.bin", 0x530FC, 0x4

dlabel D_8009E500
    .incbin "xg1-us-image.bin", 0x53100, 0x4

dlabel D_8009E504
    .incbin "xg1-us-image.bin", 0x53104, 0x4

dlabel D_8009E508
    .incbin "xg1-us-image.bin", 0x53108, 0x4
dlabel D_8009E50C
    .incbin "xg1-us-image.bin", 0x5310C, 0x8
dlabel D_8009E514
    .incbin "xg1-us-image.bin", 0x53114, 0x8
dlabel D_8009E51C
    .incbin "xg1-us-image.bin", 0x5311C, 0xC
dlabel D_8009E528
    .incbin "xg1-us-image.bin", 0x53128, 0x8
dlabel D_8009E530
    .incbin "xg1-us-image.bin", 0x53130, 0x8
dlabel D_8009E538
    .incbin "xg1-us-image.bin", 0x53138, 0x8
dlabel D_8009E540
    .incbin "xg1-us-image.bin", 0x53140, 0x8
dlabel D_8009E548
    .incbin "xg1-us-image.bin", 0x53148, 0x8
dlabel D_8009E550
    .incbin "xg1-us-image.bin", 0x53150, 0x8
dlabel D_8009E558
    .incbin "xg1-us-image.bin", 0x53158, 0x8

.align 2

dlabel g_szSelectionStatisticsClassFormat
    .incbin "xg1-us-image.bin", 0x53160, 0x8
    /* 2F6D7A636C727300 */
.align 2

.align 2

dlabel g_szSelectionStatisticsNameFormat
    .incbin "xg1-us-image.bin", 0x53168, 0x5
    /* 6D7A726100000000 */
.align 2

.align 3

dlabel g_dSelectionStatisticsBottomScale
    .incbin "xg1-us-image.bin", 0x53170, 0x8

.align 3

dlabel g_dSelectionStatisticsRowOffset
    .incbin "xg1-us-image.bin", 0x53178, 0x8

.align 3

dlabel g_dSelectionStatisticsNameOffset
    .incbin "xg1-us-image.bin", 0x53180, 0x8

.align 2

dlabel D_8009E588
    .incbin "xg1-us-image.bin", 0x53188, 0x8
    /* 5249474854204300 */
.align 2

.align 2

dlabel D_8009E590
    .incbin "xg1-us-image.bin", 0x53190, 0x7
    /* 4C45465420430000 */
.align 2

.align 2

dlabel D_8009E598
    .incbin "xg1-us-image.bin", 0x53198, 0x7
    /* 444F574E20430000 */
.align 2

.align 2

dlabel D_8009E5A0
    .incbin "xg1-us-image.bin", 0x531A0, 0x5
    /* 5550204300000000 */
.align 2

.align 2

dlabel D_8009E5A8
    .incbin "xg1-us-image.bin", 0x531A8, 0x9
    /* 5220425554544F4E00000000 */
.align 2

.align 2

dlabel D_8009E5B4
    .incbin "xg1-us-image.bin", 0x531B4, 0x9
    /* 4C20425554544F4E00000000 */
.align 2

.align 2

dlabel D_8009E5C0
    .incbin "xg1-us-image.bin", 0x531C0, 0xB
    /* 524947485420445041440000 */
.align 2

.align 2

dlabel D_8009E5CC
    .incbin "xg1-us-image.bin", 0x531CC, 0xA
    /* 4C4546542044504144000000 */
.align 2

.align 2

dlabel D_8009E5D8
    .incbin "xg1-us-image.bin", 0x531D8, 0xA
    /* 444F574E2044504144000000 */
.align 2

.align 2

dlabel D_8009E5E4
    .incbin "xg1-us-image.bin", 0x531E4, 0x8
    /* 5550204450414400 */
.align 2

.align 2

dlabel D_8009E5EC
    .incbin "xg1-us-image.bin", 0x531EC, 0x6
    /* 5354415254000000 */
.align 2

.align 2

dlabel D_8009E5F4
    .incbin "xg1-us-image.bin", 0x531F4, 0x2
    /* 5A000000 */
.align 2

.align 2

dlabel D_8009E5F8
    .incbin "xg1-us-image.bin", 0x531F8, 0x2
    /* 42000000 */
.align 2

.align 2

dlabel D_8009E5FC
    .incbin "xg1-us-image.bin", 0x531FC, 0x2
    /* 41000000 */
.align 2

.align 2

dlabel D_8009E600
    .incbin "xg1-us-image.bin", 0x53200, 0x5
    /* 2F7A636C00000000 */
.align 2

.align 2

dlabel D_8009E608
    .incbin "xg1-us-image.bin", 0x53208, 0x5
    /* 6D72736100000000 */
.align 2

.align 2

dlabel D_8009E610
    .incbin "xg1-us-image.bin", 0x53210, 0x2
    /* 3A000000 */
.align 2

.align 2

dlabel D_8009E614
    .incbin "xg1-us-image.bin", 0x53214, 0x4
    /* 6D726100 */
.align 2

.align 2

dlabel D_8009E618
    .incbin "xg1-us-image.bin", 0x53218, 0x4
    /* 6D727300 */
.align 2
.align 2
    .incbin "xg1-us-image.bin", 0x5321C, 0x1
    /* 00000000 */
.align 2

dlabel jtbl_8009E620
    .word 0
    .word 0
    .word 0
    .word 0
    .word 0
    .word 0
    .word 0
    .word 0
    .word 0

.align 2

dlabel g_szSelectionPanelNameFormat
    .incbin "xg1-us-image.bin", 0x53244, 0x8
    /* 2F6D727A636C6100 */
.align 2

.align 2

dlabel g_szSelectionPanelReadyFormat
    .incbin "xg1-us-image.bin", 0x5324C, 0x8
    /* 2F6D727A636C7300 */
.align 2

dlabel D_8009E654
    .incbin "xg1-us-image.bin", 0x53254, 0x4

dlabel D_8009E658
    .incbin "xg1-us-image.bin", 0x53258, 0x4

dlabel D_8009E65C
    .incbin "xg1-us-image.bin", 0x5325C, 0x4

dlabel D_8009E660
    .incbin "xg1-us-image.bin", 0x53260, 0x4

dlabel D_8009E664
    .incbin "xg1-us-image.bin", 0x53264, 0x4

dlabel jtbl_8009E668
    .word 0
    .word 0
    .word 0
    .word 0
    .word 0
    .word 0
    .word 0
    .word 0
    .word 0
    .word 0
    .word 0

.align 2

dlabel g_szResultsFinishTimeFormat
    .incbin "xg1-us-image.bin", 0x53294, 0x9
    /* 25643A25692E256900000000 */
.align 2

.align 2

dlabel g_szResultsScoreFormat
    .incbin "xg1-us-image.bin", 0x532A0, 0x3
    /* 25640000 */
.align 2
.align 2
    .incbin "xg1-us-image.bin", 0x532A4, 0x1
    /* 00000000 */
.align 2

dlabel jtbl_8009E6A8
    .word 0
    .word 0
    .word 0
    .word 0
    .word 0
    .word 0
    .word 0
    .word 0
    .word 0

dlabel D_8009E6CC
    .incbin "xg1-us-image.bin", 0x532CC, 0x4

dlabel D_8009E6D0
    .incbin "xg1-us-image.bin", 0x532D0, 0x4

dlabel D_8009E6D4
    .incbin "xg1-us-image.bin", 0x532D4, 0x4

.align 3

dlabel D_8009E6D8
    .incbin "xg1-us-image.bin", 0x532D8, 0x8

.align 3

dlabel D_8009E6E0
    .incbin "xg1-us-image.bin", 0x532E0, 0x8

.align 3

dlabel D_8009E6E8
    .incbin "xg1-us-image.bin", 0x532E8, 0x8

.align 2

dlabel D_8009E6F0
    .incbin "xg1-us-image.bin", 0x532F0, 0x7
    /* 2F7A636C6D720000 */
.align 2

dlabel D_8009E6F8
    .incbin "xg1-us-image.bin", 0x532F8, 0x8

.align 3

dlabel D_8009E700
    .incbin "xg1-us-image.bin", 0x53300, 0x8

.align 3

dlabel D_8009E708
    .incbin "xg1-us-image.bin", 0x53308, 0x8

dlabel D_8009E710
    .incbin "xg1-us-image.bin", 0x53310, 0x8

.align 3

dlabel D_8009E718
    .incbin "xg1-us-image.bin", 0x53318, 0x8

.align 3

dlabel D_8009E720
    .incbin "xg1-us-image.bin", 0x53320, 0x8

dlabel D_8009E728
    .incbin "xg1-us-image.bin", 0x53328, 0x8

.align 3

dlabel D_8009E730
    .incbin "xg1-us-image.bin", 0x53330, 0x8

.align 3

dlabel D_8009E738
    .incbin "xg1-us-image.bin", 0x53338, 0x8

.align 3

dlabel D_8009E740
    .incbin "xg1-us-image.bin", 0x53340, 0x8

.align 2

dlabel g_szResultsColorFormat
    .incbin "xg1-us-image.bin", 0x53348, 0x2
    /* 43000000 */
.align 2

dlabel D_8009E74C
    .incbin "xg1-us-image.bin", 0x5334C, 0x4

dlabel D_8009E750
    .incbin "xg1-us-image.bin", 0x53350, 0x4

dlabel D_8009E754
    .incbin "xg1-us-image.bin", 0x53354, 0x4

dlabel D_8009E758
    .incbin "xg1-us-image.bin", 0x53358, 0x4

dlabel D_8009E75C
    .incbin "xg1-us-image.bin", 0x5335C, 0x4

dlabel D_8009E760
    .incbin "xg1-us-image.bin", 0x53360, 0x8

.align 3

dlabel D_8009E768
    .incbin "xg1-us-image.bin", 0x53368, 0x8

.align 3

dlabel D_8009E770
    .incbin "xg1-us-image.bin", 0x53370, 0x8

.align 3

dlabel D_8009E778
    .incbin "xg1-us-image.bin", 0x53378, 0x8

.align 3

dlabel D_8009E780
    .incbin "xg1-us-image.bin", 0x53380, 0x8

.align 3

dlabel D_8009E788
    .incbin "xg1-us-image.bin", 0x53388, 0x8

.align 3

dlabel D_8009E790
    .incbin "xg1-us-image.bin", 0x53390, 0x8

.align 3

dlabel D_8009E798
    .incbin "xg1-us-image.bin", 0x53398, 0x8

dlabel D_8009E7A0
    .incbin "xg1-us-image.bin", 0x533A0, 0x4

dlabel D_8009E7A4
    .incbin "xg1-us-image.bin", 0x533A4, 0x4

.align 2

dlabel g_szTournamentHistoryAsciiFormat
    .incbin "xg1-us-image.bin", 0x533A8, 0x2
    /* 61000000 */
.align 2

.align 2

dlabel g_szTournamentHistoryWideFormat
    .incbin "xg1-us-image.bin", 0x533AC, 0x2
    /* 73000000 */
.align 2

.align 2

dlabel D_8009E7B0
    .incbin "xg1-us-image.bin", 0x533B0, 0x3
    /* 64620000 */
.align 2

.align 2

dlabel D_8009E7B4
    .incbin "xg1-us-image.bin", 0x533B4, 0x3
    /* 43640000 */
.align 2

.align 2

dlabel D_8009E7B8
    .incbin "xg1-us-image.bin", 0x533B8, 0x6
    /* 6462696269000000 */
.align 2

.align 2

dlabel D_8009E7C0
    .incbin "xg1-us-image.bin", 0x533C0, 0x7
    /* 6264626962690000 */
.align 2

.align 2

dlabel D_8009E7C8
    .incbin "xg1-us-image.bin", 0x533C8, 0x5
    /* 6264626900000000 */
.align 2

.align 2

dlabel g_szTournamentHistoryMissingOpponent
    .incbin "xg1-us-image.bin", 0x533D0, 0x4
    /* 2D2D2D00 */
.align 2

.align 2

dlabel D_8009E7D4
    .incbin "xg1-us-image.bin", 0x533D4, 0x2
    /* 64000000 */
.align 2

.align 2

dlabel D_8009E7D8
    .incbin "xg1-us-image.bin", 0x533D8, 0x6
    /* 2F6D7A636C000000 */
.align 2

.align 2

dlabel D_8009E7E0
    .incbin "xg1-us-image.bin", 0x533E0, 0x3
    /* 72730000 */
.align 2

.align 2

dlabel D_8009E7E4
    .incbin "xg1-us-image.bin", 0x533E4, 0x4
    /* 72736100 */
.align 2

.align 2

dlabel D_8009E7E8
    .incbin "xg1-us-image.bin", 0x533E8, 0x3
    /* 20310000 */
.align 2

.align 2

dlabel D_8009E7EC
    .incbin "xg1-us-image.bin", 0x533EC, 0x3
    /* 20320000 */
.align 2

.align 2

dlabel D_8009E7F0
    .incbin "xg1-us-image.bin", 0x533F0, 0x3
    /* 20330000 */
.align 2

.align 2

dlabel D_8009E7F4
    .incbin "xg1-us-image.bin", 0x533F4, 0x6
    /* 6D72736164000000 */
.align 2

.align 2

dlabel D_8009E7FC
    .incbin "xg1-us-image.bin", 0x533FC, 0x3
    /* 3A200000 */
.align 2

.align 2

dlabel D_8009E800
    .incbin "xg1-us-image.bin", 0x53400, 0x6
    /* 2F727A6C73000000 */
.align 2

.align 2

dlabel D_8009E808
    .incbin "xg1-us-image.bin", 0x53408, 0xB
    /* 2F6D727A63676C7361610000 */
.align 2
.align 2
    .incbin "xg1-us-image.bin", 0x53414, 0x1
    /* 00000000 */
.align 2

.align 3

dlabel D_8009E818
    .incbin "xg1-us-image.bin", 0x53418, 0x8

dlabel D_8009E820
    .incbin "xg1-us-image.bin", 0x53420, 0x8

.align 3

dlabel D_8009E828
    .incbin "xg1-us-image.bin", 0x53428, 0x8

.align 3

dlabel D_8009E830
    .incbin "xg1-us-image.bin", 0x53430, 0x8

dlabel D_8009E838
    .incbin "xg1-us-image.bin", 0x53438, 0x8

.align 3

dlabel D_8009E840
    .incbin "xg1-us-image.bin", 0x53440, 0x8

.align 3

dlabel D_8009E848
    .incbin "xg1-us-image.bin", 0x53448, 0x8

.align 3

dlabel D_8009E850
    .incbin "xg1-us-image.bin", 0x53450, 0x8

dlabel D_8009E858
    .incbin "xg1-us-image.bin", 0x53458, 0x8

.align 3

dlabel D_8009E860
    .incbin "xg1-us-image.bin", 0x53460, 0x8

.align 3

dlabel D_8009E868
    .incbin "xg1-us-image.bin", 0x53468, 0x8

.align 3

dlabel D_8009E870
    .incbin "xg1-us-image.bin", 0x53470, 0x8

.align 3

dlabel D_8009E878
    .incbin "xg1-us-image.bin", 0x53478, 0x8

.align 3

dlabel D_8009E880
    .incbin "xg1-us-image.bin", 0x53480, 0x8

dlabel D_8009E888
    .incbin "xg1-us-image.bin", 0x53488, 0x8

.align 3

dlabel D_8009E890
    .incbin "xg1-us-image.bin", 0x53490, 0x8

.align 3

dlabel D_8009E898
    .incbin "xg1-us-image.bin", 0x53498, 0x8

.align 3

dlabel D_8009E8A0
    .incbin "xg1-us-image.bin", 0x534A0, 0x8

.align 3

dlabel D_8009E8A8
    .incbin "xg1-us-image.bin", 0x534A8, 0x8

dlabel D_8009E8B0
    .incbin "xg1-us-image.bin", 0x534B0, 0x8

.align 3

dlabel D_8009E8B8
    .incbin "xg1-us-image.bin", 0x534B8, 0x8

.align 2

dlabel g_szResultNotificationHeadingFormat
    .incbin "xg1-us-image.bin", 0x534C0, 0x8
    /* 2F6D7A636C727300 */
.align 2

.align 2

dlabel g_szResultNotificationMessageStyle
    .incbin "xg1-us-image.bin", 0x534C8, 0x5
    /* 2F6D7A6300000000 */
.align 2

.align 2

dlabel g_szResultNotificationCharacterFormat
    .incbin "xg1-us-image.bin", 0x534D0, 0x4
    /* 6C727300 */
.align 2

.align 2

dlabel g_szTournamentHistoryRoundFormat
    .incbin "xg1-us-image.bin", 0x534D4, 0x3
    /* 43730000 */
.align 2

dlabel g_szTournamentHistoryTitleFormat
    .incbin "xg1-us-image.bin", 0x534D8, 0x8

dlabel D_8009E8E0
    .incbin "xg1-us-image.bin", 0x534E0, 0x4

dlabel D_8009E8E4
    .incbin "xg1-us-image.bin", 0x534E4, 0x4

dlabel D_8009E8E8
    .incbin "xg1-us-image.bin", 0x534E8, 0x8

.align 3

dlabel D_8009E8F0
    .incbin "xg1-us-image.bin", 0x534F0, 0x8

.align 3

dlabel D_8009E8F8
    .incbin "xg1-us-image.bin", 0x534F8, 0x8

.align 3

dlabel D_8009E900
    .incbin "xg1-us-image.bin", 0x53500, 0x8

.align 3

dlabel D_8009E908
    .incbin "xg1-us-image.bin", 0x53508, 0x8

.align 3

dlabel D_8009E910
    .incbin "xg1-us-image.bin", 0x53510, 0x8

.align 3

dlabel D_8009E918
    .incbin "xg1-us-image.bin", 0x53518, 0x8

.align 3

dlabel D_8009E920
    .incbin "xg1-us-image.bin", 0x53520, 0x8

.align 3

dlabel D_8009E928
    .incbin "xg1-us-image.bin", 0x53528, 0x8

dlabel g_flFramebufferScatterMatrixScale
    .incbin "xg1-us-image.bin", 0x53530, 0x8

.align 3

dlabel D_8009E938
    .incbin "xg1-us-image.bin", 0x53538, 0x8

.align 3

dlabel D_8009E940
    .incbin "xg1-us-image.bin", 0x53540, 0x8

.align 3

dlabel D_8009E948
    .incbin "xg1-us-image.bin", 0x53548, 0x8

.align 3

dlabel D_8009E950
    .incbin "xg1-us-image.bin", 0x53550, 0x8

.align 3

dlabel D_8009E958
    .incbin "xg1-us-image.bin", 0x53558, 0x8

dlabel D_8009E960
    .incbin "xg1-us-image.bin", 0x53560, 0x8

.align 3

dlabel D_8009E968
    .incbin "xg1-us-image.bin", 0x53568, 0x8

.align 3

dlabel D_8009E970
    .incbin "xg1-us-image.bin", 0x53570, 0x8

dlabel D_8009E978
    .incbin "xg1-us-image.bin", 0x53578, 0x4

dlabel D_8009E97C
    .incbin "xg1-us-image.bin", 0x5357C, 0x4

dlabel D_8009E980
    .incbin "xg1-us-image.bin", 0x53580, 0x4

dlabel g_flProceduralMenuFirstTriangleScale
    .incbin "xg1-us-image.bin", 0x53584, 0x4

dlabel g_flProceduralMenuFinalTriangleScale
    .incbin "xg1-us-image.bin", 0x53588, 0x4

dlabel D_8009E98C
    .incbin "xg1-us-image.bin", 0x5358C, 0x4

dlabel D_8009E990
    .incbin "xg1-us-image.bin", 0x53590, 0x4

dlabel D_8009E994
    .incbin "xg1-us-image.bin", 0x53594, 0x4

dlabel D_8009E998
    .incbin "xg1-us-image.bin", 0x53598, 0x8

dlabel jtbl_8009E9A0
    .word 0
    .word 0
    .word 0
    .word 0
    .word 0
    .word 0

.align 2

dlabel g_szTournamentRosterHeadingStyle
    .incbin "xg1-us-image.bin", 0x535B8, 0x6
    /* 2F726D7A63000000 */
.align 2

.align 2

dlabel g_szTournamentRosterHeadingFormat
    .incbin "xg1-us-image.bin", 0x535C0, 0x3
    /* 6C730000 */
.align 2

.align 2

dlabel g_szTournamentRosterEntrantFormat
    .incbin "xg1-us-image.bin", 0x535C4, 0x7
    /* 2F6D7A7263610000 */
.align 2

.align 2

dlabel g_szBracketMatchTextFormat
    .incbin "xg1-us-image.bin", 0x535CC, 0xB
    /* 2F6D7A636C72610A43610000 */
.align 2

.align 2

dlabel g_szBracketMatchUndecidedEntrant
    .incbin "xg1-us-image.bin", 0x535D8, 0x2
    /* 3F000000 */
.align 2
.align 2
    .incbin "xg1-us-image.bin", 0x535DC, 0x1
    /* 00000000 */
.align 2

.align 3

dlabel g_dBracketMatchPulseRate
    .incbin "xg1-us-image.bin", 0x535E0, 0x8

.align 3

dlabel g_dBracketMatchPulseAmplitude
    .incbin "xg1-us-image.bin", 0x535E8, 0x8

.align 3

dlabel g_dBracketMatchPulseBias
    .incbin "xg1-us-image.bin", 0x535F0, 0x8

dlabel D_8009E9F8
    .incbin "xg1-us-image.bin", 0x535F8, 0x4

dlabel D_8009E9FC
    .incbin "xg1-us-image.bin", 0x535FC, 0x4

dlabel D_8009EA00
    .incbin "xg1-us-image.bin", 0x53600, 0x4

dlabel D_8009EA04
    .incbin "xg1-us-image.bin", 0x53604, 0x4

dlabel D_8009EA08
    .incbin "xg1-us-image.bin", 0x53608, 0x4

.align 2

dlabel g_szTournamentBracketHeadingFormat
    .incbin "xg1-us-image.bin", 0x5360C, 0x7
    /* 2F726D7A63730000 */
.align 2

dlabel g_flTournamentBracketCenterX
    .incbin "xg1-us-image.bin", 0x53614, 0x4

dlabel g_flTournamentBracketFarPlane
    .incbin "xg1-us-image.bin", 0x53618, 0x4

dlabel g_flTournamentBracketProjectionScale
    .incbin "xg1-us-image.bin", 0x5361C, 0x4

dlabel g_flTournamentBracketCenterY
    .incbin "xg1-us-image.bin", 0x53620, 0x4

dlabel g_flTournamentBracketEyeZ
    .incbin "xg1-us-image.bin", 0x53624, 0x4

dlabel g_flTournamentBracketUpY
    .incbin "xg1-us-image.bin", 0x53628, 0x8

.align 3

dlabel g_dTournamentBracketSwayRate
    .incbin "xg1-us-image.bin", 0x53630, 0x8

.align 3

dlabel g_dTournamentBracketSpinRate
    .incbin "xg1-us-image.bin", 0x53638, 0x8

.align 3

dlabel g_dTournamentBracketSwayAmplitude
    .incbin "xg1-us-image.bin", 0x53640, 0x8

dlabel g_flTournamentBracketModelScale
    .incbin "xg1-us-image.bin", 0x53648, 0x4

dlabel g_flTournamentBracketModelY
    .incbin "xg1-us-image.bin", 0x5364C, 0x4

dlabel g_flRadialFlashDistanceLimit
    .incbin "xg1-us-image.bin", 0x53650, 0x4

dlabel g_flRadialFlashFullIntensity
    .incbin "xg1-us-image.bin", 0x53654, 0x4

.align 3

dlabel D_8009EA68
    .incbin "xg1-us-image.bin", 0x53668, 0x4

dlabel D_8009EA6C
    .incbin "xg1-us-image.bin", 0x5366C, 0x4

dlabel g_flExpandingFlashInitialScale
    .incbin "xg1-us-image.bin", 0x53670, 0x4

dlabel g_flExpandingFlashFadeStep
    .incbin "xg1-us-image.bin", 0x53674, 0x4

dlabel g_flExpandingFlashFadeLimit
    .incbin "xg1-us-image.bin", 0x53678, 0x4

dlabel g_flExpandingFlashInitialRadius
    .incbin "xg1-us-image.bin", 0x5367C, 0x4

dlabel g_flExpandingFlashFinalRadius
    .incbin "xg1-us-image.bin", 0x53680, 0x8

.align 3

dlabel g_dExpandingFlashScreenRadiusScale
    .incbin "xg1-us-image.bin", 0x53688, 0x8

dlabel g_flCollisionTrailMaximumRadius
    .incbin "xg1-us-image.bin", 0x53690, 0x8

.align 3

dlabel g_dCollisionTrailRadiusRetraction
    .incbin "xg1-us-image.bin", 0x53698, 0x8

dlabel g_flCollisionTrailRadiusGrowth
    .incbin "xg1-us-image.bin", 0x536A0, 0x8

.align 3

dlabel D_8009EAA8
    .incbin "xg1-us-image.bin", 0x536A8, 0x8

dlabel D_8009EAB0
    .incbin "xg1-us-image.bin", 0x536B0, 0x8

.align 3

dlabel D_8009EAB8
    .incbin "xg1-us-image.bin", 0x536B8, 0x8

.align 3

dlabel D_8009EAC0
    .incbin "xg1-us-image.bin", 0x536C0, 0x8

dlabel D_8009EAC8
    .incbin "xg1-us-image.bin", 0x536C8, 0x4

dlabel D_8009EACC
    .incbin "xg1-us-image.bin", 0x536CC, 0x4

.align 3

dlabel D_8009EAD0
    .incbin "xg1-us-image.bin", 0x536D0, 0x8

.align 3

dlabel D_8009EAD8
    .incbin "xg1-us-image.bin", 0x536D8, 0x8

dlabel D_8009EAE0
    .incbin "xg1-us-image.bin", 0x536E0, 0x8

.align 3

dlabel D_8009EAE8
    .incbin "xg1-us-image.bin", 0x536E8, 0x8

dlabel D_8009EAF0
    .incbin "xg1-us-image.bin", 0x536F0, 0x4

dlabel D_8009EAF4
    .incbin "xg1-us-image.bin", 0x536F4, 0x4

dlabel D_8009EAF8
    .incbin "xg1-us-image.bin", 0x536F8, 0x8

.align 3

dlabel g_dAnimationInitialForwardY
    .incbin "xg1-us-image.bin", 0x53700, 0x8

.align 3

dlabel g_dAnimationInitialCurvePositionScale
    .incbin "xg1-us-image.bin", 0x53708, 0x8

.align 3

dlabel g_dAnimationInitialSamplePositionScale
    .incbin "xg1-us-image.bin", 0x53710, 0x8

.align 3

dlabel g_dAnimationInitialFrameFractionScale
    .incbin "xg1-us-image.bin", 0x53718, 0x8

.align 3

dlabel g_dAnimationInitialFixedPositionScale
    .incbin "xg1-us-image.bin", 0x53720, 0x8

.align 3

dlabel g_dAnimationInitialDirectionMinimumSquared
    .incbin "xg1-us-image.bin", 0x53728, 0x8

.align 3

dlabel D_8009EB30
    .incbin "xg1-us-image.bin", 0x53730, 0x8

.align 3

dlabel D_8009EB38
    .incbin "xg1-us-image.bin", 0x53738, 0x8

.align 3

dlabel D_8009EB40
    .incbin "xg1-us-image.bin", 0x53740, 0x8

.align 3

dlabel D_8009EB48
    .incbin "xg1-us-image.bin", 0x53748, 0x8

dlabel g_flSceneAnimationFrameFractionUnit
    .incbin "xg1-us-image.bin", 0x53750, 0x8

.align 3

dlabel D_8009EB58
    .incbin "xg1-us-image.bin", 0x53758, 0x8

.align 3

dlabel D_8009EB60
    .incbin "xg1-us-image.bin", 0x53760, 0x8

.align 3

dlabel D_8009EB68
    .incbin "xg1-us-image.bin", 0x53768, 0x8

.align 3

dlabel D_8009EB70
    .incbin "xg1-us-image.bin", 0x53770, 0x8

.align 3

dlabel D_8009EB78
    .incbin "xg1-us-image.bin", 0x53778, 0x8

.align 3

dlabel D_8009EB80
    .incbin "xg1-us-image.bin", 0x53780, 0x8

.align 3

dlabel D_8009EB88
    .incbin "xg1-us-image.bin", 0x53788, 0x8

.align 3

dlabel D_8009EB90
    .incbin "xg1-us-image.bin", 0x53790, 0x8

.align 3

dlabel D_8009EB98
    .incbin "xg1-us-image.bin", 0x53798, 0x8

.align 3

dlabel D_8009EBA0
    .incbin "xg1-us-image.bin", 0x537A0, 0x8

.align 3

dlabel D_8009EBA8
    .incbin "xg1-us-image.bin", 0x537A8, 0x8

.align 3

dlabel D_8009EBB0
    .incbin "xg1-us-image.bin", 0x537B0, 0x8

.align 3

dlabel D_8009EBB8
    .incbin "xg1-us-image.bin", 0x537B8, 0x8

.align 3

dlabel D_8009EBC0
    .incbin "xg1-us-image.bin", 0x537C0, 0x8

.align 3

dlabel D_8009EBC8
    .incbin "xg1-us-image.bin", 0x537C8, 0x8

.align 3

dlabel D_8009EBD0
    .incbin "xg1-us-image.bin", 0x537D0, 0x8

.align 3

dlabel D_8009EBD8
    .incbin "xg1-us-image.bin", 0x537D8, 0x8

.align 3

dlabel D_8009EBE0
    .incbin "xg1-us-image.bin", 0x537E0, 0x8

.align 3

dlabel D_8009EBE8
    .incbin "xg1-us-image.bin", 0x537E8, 0x8

dlabel D_8009EBF0
    .incbin "xg1-us-image.bin", 0x537F0, 0x4

dlabel D_8009EBF4
    .incbin "xg1-us-image.bin", 0x537F4, 0x4

dlabel D_8009EBF8
    .incbin "xg1-us-image.bin", 0x537F8, 0x4

dlabel D_8009EBFC
    .incbin "xg1-us-image.bin", 0x537FC, 0x4

dlabel D_8009EC00
    .incbin "xg1-us-image.bin", 0x53800, 0x4

dlabel D_8009EC04
    .incbin "xg1-us-image.bin", 0x53804, 0x4

dlabel D_8009EC08
    .incbin "xg1-us-image.bin", 0x53808, 0x4

dlabel D_8009EC0C
    .incbin "xg1-us-image.bin", 0x5380C, 0x4

.align 3

dlabel D_8009EC10
    .incbin "xg1-us-image.bin", 0x53810, 0x8

.align 3

dlabel g_dVectorNormalizationMinimumLength
    .incbin "xg1-us-image.bin", 0x53818, 0x8

.align 3

dlabel g_dVectorNormalizationUnit
    .incbin "xg1-us-image.bin", 0x53820, 0x8

.align 3

dlabel g_dVectorForwardFallbackZ
    .incbin "xg1-us-image.bin", 0x53828, 0x8

.align 3

dlabel D_8009EC30
    .incbin "xg1-us-image.bin", 0x53830, 0x8

.align 3

dlabel D_8009EC38
    .incbin "xg1-us-image.bin", 0x53838, 0x8

.align 3

dlabel D_8009EC40
    .incbin "xg1-us-image.bin", 0x53840, 0x8

.align 3

dlabel g_dBezierIncomingMinimumLength
    .incbin "xg1-us-image.bin", 0x53848, 0x8

.align 3

dlabel g_dBezierIncomingUnitLength
    .incbin "xg1-us-image.bin", 0x53850, 0x8

.align 3

dlabel g_dBezierIncomingFallbackZ
    .incbin "xg1-us-image.bin", 0x53858, 0x8

.align 3

dlabel g_dBezierOutgoingMinimumLength
    .incbin "xg1-us-image.bin", 0x53860, 0x8

.align 3

dlabel g_dBezierOutgoingUnitLength
    .incbin "xg1-us-image.bin", 0x53868, 0x8

.align 3

dlabel g_dBezierOutgoingFallbackZ
    .incbin "xg1-us-image.bin", 0x53870, 0x8

.align 3

dlabel g_dBezierTangentBlendUnit
    .incbin "xg1-us-image.bin", 0x53878, 0x8

.align 3

dlabel g_dBezierBlendedMinimumLength
    .incbin "xg1-us-image.bin", 0x53880, 0x8

.align 3

dlabel g_dBezierBlendUnit
    .incbin "xg1-us-image.bin", 0x53888, 0x8

.align 3

dlabel D_8009EC90
    .incbin "xg1-us-image.bin", 0x53890, 0x8

.align 2

dlabel g_szScenePresentationTextLineFormat
    .incbin "xg1-us-image.bin", 0x53898, 0x6
    /* 2F727A6361000000 */
.align 2

dlabel g_adAnimationBillboardInitialExtents
    .incbin "xg1-us-image.bin", 0x538A0, 0x8

dlabel g_adAnimationBillboardInitialPositions
    .incbin "xg1-us-image.bin", 0x538A8, 0xC

dlabel g_adAnimationEmitterPlacement
    .incbin "xg1-us-image.bin", 0x538B4, 0x24

.align 3

dlabel D_8009ECD8
    .incbin "xg1-us-image.bin", 0x538D8, 0x8

dlabel g_adAnimationDirectionalPlacement
    .incbin "xg1-us-image.bin", 0x538E0, 0x20

.align 3

dlabel D_8009ED00
    .incbin "xg1-us-image.bin", 0x53900, 0x8

dlabel g_adAnimationFlarePlacement
    .incbin "xg1-us-image.bin", 0x53908, 0x20

.align 3

dlabel D_8009ED28
    .incbin "xg1-us-image.bin", 0x53928, 0x8

dlabel D_8009ED30
    .incbin "xg1-us-image.bin", 0x53930, 0x8

.align 3

dlabel D_8009ED38
    .incbin "xg1-us-image.bin", 0x53938, 0x8

dlabel D_8009ED40
    .incbin "xg1-us-image.bin", 0x53940, 0x4

dlabel D_8009ED44
    .incbin "xg1-us-image.bin", 0x53944, 0x4

dlabel D_8009ED48
    .incbin "xg1-us-image.bin", 0x53948, 0x8

.align 3

dlabel D_8009ED50
    .incbin "xg1-us-image.bin", 0x53950, 0x8

.align 3

dlabel D_8009ED58
    .incbin "xg1-us-image.bin", 0x53958, 0x8

.align 3

dlabel D_8009ED60
    .incbin "xg1-us-image.bin", 0x53960, 0x8

.align 3

dlabel D_8009ED68
    .incbin "xg1-us-image.bin", 0x53968, 0x8

.align 3

dlabel D_8009ED70
    .incbin "xg1-us-image.bin", 0x53970, 0x8

.align 3

dlabel D_8009ED78
    .incbin "xg1-us-image.bin", 0x53978, 0x8

.align 3

dlabel D_8009ED80
    .incbin "xg1-us-image.bin", 0x53980, 0x8

.align 3

dlabel D_8009ED88
    .incbin "xg1-us-image.bin", 0x53988, 0x8

.align 3

dlabel D_8009ED90
    .incbin "xg1-us-image.bin", 0x53990, 0x8

.align 2

dlabel g_szCheatCodeLabelFormat
    .incbin "xg1-us-image.bin", 0x53998, 0x8
    /* 2F6D7A6367727300 */
.align 2

dlabel g_flCheatCodeLabelScale
    .incbin "xg1-us-image.bin", 0x539A0, 0x8

.align 3

dlabel D_8009EDA8
    .incbin "xg1-us-image.bin", 0x539A8, 0x8

dlabel D_8009EDB0
    .incbin "xg1-us-image.bin", 0x539B0, 0x8

.align 3

dlabel D_8009EDB8
    .incbin "xg1-us-image.bin", 0x539B8, 0x8

.align 3

dlabel D_8009EDC0
    .incbin "xg1-us-image.bin", 0x539C0, 0x8

.align 3

dlabel D_8009EDC8
    .incbin "xg1-us-image.bin", 0x539C8, 0x8

.align 3

dlabel D_8009EDD0
    .incbin "xg1-us-image.bin", 0x539D0, 0x8

.align 3

dlabel D_8009EDD8
    .incbin "xg1-us-image.bin", 0x539D8, 0x8

.align 3

dlabel D_8009EDE0
    .incbin "xg1-us-image.bin", 0x539E0, 0x8

.align 3

dlabel D_8009EDE8
    .incbin "xg1-us-image.bin", 0x539E8, 0x8

dlabel g_adScheduledAnimationEmitterTemplate
    .incbin "xg1-us-image.bin", 0x539F0, 0x20

.align 3

dlabel g_dScheduledAnimationEmitterVelocityScale
    .incbin "xg1-us-image.bin", 0x53A10, 0x8

.align 3

dlabel g_dScheduledAnimationEmitterForwardOffset
    .incbin "xg1-us-image.bin", 0x53A18, 0x8

dlabel D_8009EE20
    .incbin "xg1-us-image.bin", 0x53A20, 0x8

.align 3

dlabel g_dRotatingBeamSurfaceCastScale
    .incbin "xg1-us-image.bin", 0x53A28, 0x8

dlabel g_flRotatingBeamUnrestrictedExtent
    .incbin "xg1-us-image.bin", 0x53A30, 0x4

dlabel g_flRotatingBeamMinimumExtent
    .incbin "xg1-us-image.bin", 0x53A34, 0x4

.align 3

dlabel g_dRotatingBeamRadiusFraction
    .incbin "xg1-us-image.bin", 0x53A38, 0x8

dlabel g_flRotatingBeamInitialScale
    .incbin "xg1-us-image.bin", 0x53A40, 0x4

dlabel g_flRotatingBeamAngularSpeedStart
    .incbin "xg1-us-image.bin", 0x53A44, 0x4

dlabel g_flRotatingBeamAngularSpeedEnd
    .incbin "xg1-us-image.bin", 0x53A48, 0x4

dlabel g_flRotatingBeamEndpointScaleStart
    .incbin "xg1-us-image.bin", 0x53A4C, 0x4

dlabel g_flRotatingBeamEndpointScaleEnd
    .incbin "xg1-us-image.bin", 0x53A50, 0x8

.align 3

dlabel g_dRotatingBeamBaseScaleStep
    .incbin "xg1-us-image.bin", 0x53A58, 0x8

.align 3

dlabel g_dRotatingBeamMaximumBaseScale
    .incbin "xg1-us-image.bin", 0x53A60, 0x8

dlabel g_flRotatingBeamMaximumBaseScale
    .incbin "xg1-us-image.bin", 0x53A68, 0x4

dlabel g_flRotatingBeamCollisionHeight
    .incbin "xg1-us-image.bin", 0x53A6C, 0x4

.align 3

dlabel g_dRotatingBeamCollisionRadius
    .incbin "xg1-us-image.bin", 0x53A70, 0x8

dlabel D_8009EE78
    .incbin "xg1-us-image.bin", 0x53A78, 0x8

.align 3

dlabel D_8009EE80
    .incbin "xg1-us-image.bin", 0x53A80, 0x8

dlabel D_8009EE88
    .incbin "xg1-us-image.bin", 0x53A88, 0x4

dlabel D_8009EE8C
    .incbin "xg1-us-image.bin", 0x53A8C, 0x4

dlabel D_8009EE90
    .incbin "xg1-us-image.bin", 0x53A90, 0x8

.align 3

dlabel D_8009EE98
    .incbin "xg1-us-image.bin", 0x53A98, 0x8

.align 3

dlabel D_8009EEA0
    .incbin "xg1-us-image.bin", 0x53AA0, 0x8

dlabel jtbl_8009EEA8
    .word 0
    .word 0
    .word 0
    .word 0
    .word 0
    .incbin "xg1-us-image.bin", 0x53ABC, 0x4

.align 3

dlabel D_8009EEC0
    .incbin "xg1-us-image.bin", 0x53AC0, 0x8

.align 3

dlabel D_8009EEC8
    .incbin "xg1-us-image.bin", 0x53AC8, 0x8

.align 3

dlabel D_8009EED0
    .incbin "xg1-us-image.bin", 0x53AD0, 0x8

.align 3

dlabel D_8009EED8
    .incbin "xg1-us-image.bin", 0x53AD8, 0x8

.align 3

dlabel D_8009EEE0
    .incbin "xg1-us-image.bin", 0x53AE0, 0x8

.align 3

dlabel D_8009EEE8
    .incbin "xg1-us-image.bin", 0x53AE8, 0x8

.align 3

dlabel D_8009EEF0
    .incbin "xg1-us-image.bin", 0x53AF0, 0x8

.align 3

dlabel D_8009EEF8
    .incbin "xg1-us-image.bin", 0x53AF8, 0x8

.align 3

dlabel D_8009EF00
    .incbin "xg1-us-image.bin", 0x53B00, 0x8

.align 3

dlabel D_8009EF08
    .incbin "xg1-us-image.bin", 0x53B08, 0x8

.align 3

dlabel D_8009EF10
    .incbin "xg1-us-image.bin", 0x53B10, 0x8

.align 3

dlabel D_8009EF18
    .incbin "xg1-us-image.bin", 0x53B18, 0x8

.align 3

dlabel D_8009EF20
    .incbin "xg1-us-image.bin", 0x53B20, 0x8

.align 3

dlabel D_8009EF28
    .incbin "xg1-us-image.bin", 0x53B28, 0x8

.align 3

dlabel D_8009EF30
    .incbin "xg1-us-image.bin", 0x53B30, 0x8

.align 3

dlabel D_8009EF38
    .incbin "xg1-us-image.bin", 0x53B38, 0x8

.align 3

dlabel D_8009EF40
    .incbin "xg1-us-image.bin", 0x53B40, 0x8

dlabel D_8009EF48
    .incbin "xg1-us-image.bin", 0x53B48, 0x4

dlabel D_8009EF4C
    .incbin "xg1-us-image.bin", 0x53B4C, 0x4

dlabel D_8009EF50
    .incbin "xg1-us-image.bin", 0x53B50, 0x4

dlabel D_8009EF54
    .incbin "xg1-us-image.bin", 0x53B54, 0x4

dlabel D_8009EF58
    .incbin "xg1-us-image.bin", 0x53B58, 0x8

dlabel g_flSpeedSiphonInitialScale
    .incbin "xg1-us-image.bin", 0x53B60, 0x4

dlabel g_flSpeedSiphonMaximumRange
    .incbin "xg1-us-image.bin", 0x53B64, 0x4

.align 3

dlabel g_dSpeedSiphonMaximumGravityDot
    .incbin "xg1-us-image.bin", 0x53B68, 0x8

.align 3

dlabel g_dSpeedSiphonMinimumGravityDot
    .incbin "xg1-us-image.bin", 0x53B70, 0x8

dlabel g_flSpeedSiphonFadeWeight
    .incbin "xg1-us-image.bin", 0x53B78, 0x4

dlabel g_flSpeedSiphonFadeWidth
    .incbin "xg1-us-image.bin", 0x53B7C, 0x4

dlabel g_flSpeedSiphonSearchWeight
    .incbin "xg1-us-image.bin", 0x53B80, 0x4

dlabel g_flSpeedSiphonSearchLength
    .incbin "xg1-us-image.bin", 0x53B84, 0x4

dlabel g_flSpeedSiphonSearchWidth
    .incbin "xg1-us-image.bin", 0x53B88, 0x8

.align 3

dlabel g_dSpeedSiphonLengthScale
    .incbin "xg1-us-image.bin", 0x53B90, 0x8

dlabel g_flSpeedSiphonTrackingWidth
    .incbin "xg1-us-image.bin", 0x53B98, 0x8

.align 3

dlabel g_dSpeedSiphonVelocityFraction
    .incbin "xg1-us-image.bin", 0x53BA0, 0x8

dlabel g_flSpeedSiphonDirectionWeight
    .incbin "xg1-us-image.bin", 0x53BA8, 0x4

dlabel g_adSpeedSiphonMuzzleOffset
    .incbin "xg1-us-image.bin", 0x53BAC, 0x4

dlabel D_8009EFB0
    .incbin "xg1-us-image.bin", 0x53BB0, 0x4

dlabel D_8009EFB4
    .incbin "xg1-us-image.bin", 0x53BB4, 0x4

.align 3

dlabel g_dSpeedSiphonTextureWeightScale
    .incbin "xg1-us-image.bin", 0x53BB8, 0x8

dlabel g_flSpeedSiphonTextureStart
    .incbin "xg1-us-image.bin", 0x53BC0, 0x4

dlabel g_flSpeedSiphonTextureEnd
    .incbin "xg1-us-image.bin", 0x53BC4, 0x4

dlabel D_8009EFC8
    .incbin "xg1-us-image.bin", 0x53BC8, 0x4

dlabel D_8009EFCC
    .incbin "xg1-us-image.bin", 0x53BCC, 0x4

dlabel g_flGuidedProjectileInitialScale
    .incbin "xg1-us-image.bin", 0x53BD0, 0x8

.align 3

dlabel g_dGuidedProjectileLaunchForwardDistance
    .incbin "xg1-us-image.bin", 0x53BD8, 0x8

dlabel g_flGuidedProjectileLaunchPositionWeight
    .incbin "xg1-us-image.bin", 0x53BE0, 0x8

.align 3

dlabel g_dGuidedProjectileForwardDistance
    .incbin "xg1-us-image.bin", 0x53BE8, 0x8

dlabel g_flGuidedProjectilePositionWeight
    .incbin "xg1-us-image.bin", 0x53BF0, 0x8

.align 3

dlabel g_dGuidedProjectileWidthScale
    .incbin "xg1-us-image.bin", 0x53BF8, 0x8

dlabel g_flGuidedProjectileSteeringDisruption
    .incbin "xg1-us-image.bin", 0x53C00, 0x8

.align 3

dlabel g_dGuidedProjectileScaleDecay
    .incbin "xg1-us-image.bin", 0x53C08, 0x8

dlabel D_8009F010
    .incbin "xg1-us-image.bin", 0x53C10, 0x8

.align 3

dlabel D_8009F018
    .incbin "xg1-us-image.bin", 0x53C18, 0x8

.align 3

dlabel D_8009F020
    .incbin "xg1-us-image.bin", 0x53C20, 0x8

.align 3

dlabel D_8009F028
    .incbin "xg1-us-image.bin", 0x53C28, 0x8

.align 3

dlabel D_8009F030
    .incbin "xg1-us-image.bin", 0x53C30, 0x8

.align 3

dlabel D_8009F038
    .incbin "xg1-us-image.bin", 0x53C38, 0x8

dlabel D_8009F040
    .incbin "xg1-us-image.bin", 0x53C40, 0x8

.align 3

dlabel D_8009F048
    .incbin "xg1-us-image.bin", 0x53C48, 0x8

dlabel D_8009F050
    .incbin "xg1-us-image.bin", 0x53C50, 0x4

dlabel D_8009F054
    .incbin "xg1-us-image.bin", 0x53C54, 0x4

dlabel D_8009F058
    .incbin "xg1-us-image.bin", 0x53C58, 0x4

dlabel D_8009F05C
    .incbin "xg1-us-image.bin", 0x53C5C, 0x4

dlabel D_8009F060
    .incbin "xg1-us-image.bin", 0x53C60, 0x4

dlabel D_8009F064
    .incbin "xg1-us-image.bin", 0x53C64, 0x4

dlabel D_8009F068
    .incbin "xg1-us-image.bin", 0x53C68, 0x4

dlabel D_8009F06C
    .incbin "xg1-us-image.bin", 0x53C6C, 0x4

dlabel D_8009F070
    .incbin "xg1-us-image.bin", 0x53C70, 0x4

dlabel D_8009F074
    .incbin "xg1-us-image.bin", 0x53C74, 0x4

dlabel D_8009F078
    .incbin "xg1-us-image.bin", 0x53C78, 0x4

dlabel D_8009F07C
    .incbin "xg1-us-image.bin", 0x53C7C, 0x4

dlabel D_8009F080
    .incbin "xg1-us-image.bin", 0x53C80, 0x4

dlabel D_8009F084
    .incbin "xg1-us-image.bin", 0x53C84, 0x4

dlabel D_8009F088
    .incbin "xg1-us-image.bin", 0x53C88, 0x4

dlabel D_8009F08C
    .incbin "xg1-us-image.bin", 0x53C8C, 0x4

dlabel D_8009F090
    .incbin "xg1-us-image.bin", 0x53C90, 0x4

dlabel D_8009F094
    .incbin "xg1-us-image.bin", 0x53C94, 0x4

dlabel D_8009F098
    .incbin "xg1-us-image.bin", 0x53C98, 0x4

dlabel D_8009F09C
    .incbin "xg1-us-image.bin", 0x53C9C, 0x4

dlabel D_8009F0A0
    .incbin "xg1-us-image.bin", 0x53CA0, 0x4

dlabel D_8009F0A4
    .incbin "xg1-us-image.bin", 0x53CA4, 0x4

dlabel D_8009F0A8
    .incbin "xg1-us-image.bin", 0x53CA8, 0x4

dlabel D_8009F0AC
    .incbin "xg1-us-image.bin", 0x53CAC, 0x4

dlabel D_8009F0B0
    .incbin "xg1-us-image.bin", 0x53CB0, 0x4

dlabel D_8009F0B4
    .incbin "xg1-us-image.bin", 0x53CB4, 0x4

dlabel D_8009F0B8
    .incbin "xg1-us-image.bin", 0x53CB8, 0x4

dlabel D_8009F0BC
    .incbin "xg1-us-image.bin", 0x53CBC, 0x4

dlabel D_8009F0C0
    .incbin "xg1-us-image.bin", 0x53CC0, 0x4

dlabel D_8009F0C4
    .incbin "xg1-us-image.bin", 0x53CC4, 0x4

dlabel D_8009F0C8
    .incbin "xg1-us-image.bin", 0x53CC8, 0x4

dlabel D_8009F0CC
    .incbin "xg1-us-image.bin", 0x53CCC, 0x4

dlabel D_8009F0D0
    .incbin "xg1-us-image.bin", 0x53CD0, 0x4

dlabel D_8009F0D4
    .incbin "xg1-us-image.bin", 0x53CD4, 0x4

dlabel D_8009F0D8
    .incbin "xg1-us-image.bin", 0x53CD8, 0x4

dlabel D_8009F0DC
    .incbin "xg1-us-image.bin", 0x53CDC, 0x4

dlabel D_8009F0E0
    .incbin "xg1-us-image.bin", 0x53CE0, 0x4

dlabel D_8009F0E4
    .incbin "xg1-us-image.bin", 0x53CE4, 0x4

dlabel D_8009F0E8
    .incbin "xg1-us-image.bin", 0x53CE8, 0x4

dlabel D_8009F0EC
    .incbin "xg1-us-image.bin", 0x53CEC, 0x4

.align 3

dlabel D_8009F0F0
    .incbin "xg1-us-image.bin", 0x53CF0, 0x8

.align 3

dlabel g_dTrackFlashSquaredClipScale
    .incbin "xg1-us-image.bin", 0x53CF8, 0x8

dlabel D_8009F100
    .incbin "xg1-us-image.bin", 0x53D00, 0x4

dlabel g_flTrackFlashNoDistance
    .incbin "xg1-us-image.bin", 0x53D04, 0x4

dlabel g_flRacerTriangleParticleInitialVerticalAcceleration
    .incbin "xg1-us-image.bin", 0x53D08, 0x4

dlabel D_8009F10C
    .incbin "xg1-us-image.bin", 0x53D0C, 0xC

dlabel D_8009F118
    .incbin "xg1-us-image.bin", 0x53D18, 0xC

dlabel g_flRacerTriangleParticleDefaultScale
    .incbin "xg1-us-image.bin", 0x53D24, 0x4

dlabel g_flRacerTriangleParticleModeOneScale
    .incbin "xg1-us-image.bin", 0x53D28, 0x4

dlabel g_flRacerTriangleParticleModeTwoScale
    .incbin "xg1-us-image.bin", 0x53D2C, 0x4

dlabel g_flRacerTriangleParticleModeThreeFourScale
    .incbin "xg1-us-image.bin", 0x53D30, 0x8

dlabel D_8009F138
    .incbin "xg1-us-image.bin", 0x53D38, 0x8

.align 3

dlabel D_8009F140
    .incbin "xg1-us-image.bin", 0x53D40, 0x8

.align 3

dlabel D_8009F148
    .incbin "xg1-us-image.bin", 0x53D48, 0x8

.align 3

dlabel D_8009F150
    .incbin "xg1-us-image.bin", 0x53D50, 0x8

dlabel D_8009F158
    .incbin "xg1-us-image.bin", 0x53D58, 0x8

.align 3

dlabel D_8009F160
    .incbin "xg1-us-image.bin", 0x53D60, 0x8

dlabel D_8009F168
    .incbin "xg1-us-image.bin", 0x53D68, 0x8

.align 3

dlabel D_8009F170
    .incbin "xg1-us-image.bin", 0x53D70, 0x8

dlabel D_8009F178
    .incbin "xg1-us-image.bin", 0x53D78, 0x8

.align 3

dlabel D_8009F180
    .incbin "xg1-us-image.bin", 0x53D80, 0x8

.align 3

dlabel D_8009F188
    .incbin "xg1-us-image.bin", 0x53D88, 0x8

.align 3

dlabel D_8009F190
    .incbin "xg1-us-image.bin", 0x53D90, 0x8

dlabel g_flLitParticleTargetVelocityScale
    .incbin "xg1-us-image.bin", 0x53D98, 0x8

.align 3

dlabel g_dLitParticleLaunchVelocityScale
    .incbin "xg1-us-image.bin", 0x53DA0, 0x8

.align 3

dlabel g_dLitParticleRecordSizeScale
    .incbin "xg1-us-image.bin", 0x53DA8, 0x8

dlabel g_flLitParticleLightDirectionScale
    .incbin "xg1-us-image.bin", 0x53DB0, 0x4

dlabel D_8009F1B4
    .incbin "xg1-us-image.bin", 0x53DB4, 0x4

dlabel D_8009F1B8
    .incbin "xg1-us-image.bin", 0x53DB8, 0x4

dlabel D_8009F1BC
    .incbin "xg1-us-image.bin", 0x53DBC, 0x4

dlabel D_8009F1C0
    .incbin "xg1-us-image.bin", 0x53DC0, 0x4

dlabel D_8009F1C4
    .incbin "xg1-us-image.bin", 0x53DC4, 0x4

.align 3

dlabel D_8009F1C8
    .incbin "xg1-us-image.bin", 0x53DC8, 0x8

.align 3

dlabel D_8009F1D0
    .incbin "xg1-us-image.bin", 0x53DD0, 0x8

.align 3

dlabel D_8009F1D8
    .incbin "xg1-us-image.bin", 0x53DD8, 0x8

.align 3

dlabel D_8009F1E0
    .incbin "xg1-us-image.bin", 0x53DE0, 0x8

.align 3

dlabel D_8009F1E8
    .incbin "xg1-us-image.bin", 0x53DE8, 0x8

dlabel D_8009F1F0
    .incbin "xg1-us-image.bin", 0x53DF0, 0x4

dlabel g_flSwayPropSearchDistanceSquared
    .incbin "xg1-us-image.bin", 0x53DF4, 0x4

dlabel g_flSwayPropRepulsionDistanceSquared
    .incbin "xg1-us-image.bin", 0x53DF8, 0x8

.align 3

dlabel g_dSwayPropProximityRetention
    .incbin "xg1-us-image.bin", 0x53E00, 0x8

dlabel g_flSwayPropRepulsionRadius
    .incbin "xg1-us-image.bin", 0x53E08, 0x8

.align 3

dlabel g_dSwayPropRepulsionScale
    .incbin "xg1-us-image.bin", 0x53E10, 0x8

.align 3

dlabel g_dSwayPropDeflectionRetention
    .incbin "xg1-us-image.bin", 0x53E18, 0x8

.align 3

dlabel g_dSwayPropAxialPhaseRate
    .incbin "xg1-us-image.bin", 0x53E20, 0x8

dlabel g_flSwayPropAxialAmplitude
    .incbin "xg1-us-image.bin", 0x53E28, 0x4

dlabel g_flSwayPropBillboardOffset
    .incbin "xg1-us-image.bin", 0x53E2C, 0x4

.align 3

dlabel D_8009F230
    .incbin "xg1-us-image.bin", 0x53E30, 0x8

dlabel D_8009F238
    .incbin "xg1-us-image.bin", 0x53E38, 0x4

dlabel D_8009F23C
    .incbin "xg1-us-image.bin", 0x53E3C, 0x4

.align 3

dlabel D_8009F240
    .incbin "xg1-us-image.bin", 0x53E40, 0x8

dlabel D_8009F248
    .incbin "xg1-us-image.bin", 0x53E48, 0x8

.align 3

dlabel D_8009F250
    .incbin "xg1-us-image.bin", 0x53E50, 0x8

.align 3

dlabel D_8009F258
    .incbin "xg1-us-image.bin", 0x53E58, 0x8

.align 3

dlabel D_8009F260
    .incbin "xg1-us-image.bin", 0x53E60, 0x8

dlabel D_8009F268
    .incbin "xg1-us-image.bin", 0x53E68, 0x4

dlabel D_8009F26C
    .incbin "xg1-us-image.bin", 0x53E6C, 0x4

dlabel D_8009F270
    .incbin "xg1-us-image.bin", 0x53E70, 0x8

dlabel D_8009F278
    .incbin "xg1-us-image.bin", 0x53E78, 0x4

dlabel D_8009F27C
    .incbin "xg1-us-image.bin", 0x53E7C, 0x4

dlabel D_8009F280
    .incbin "xg1-us-image.bin", 0x53E80, 0x8

dlabel jtbl_8009F288
    .word 0
    .word 0
    .word 0
    .word 0
    .word 0
    .incbin "xg1-us-image.bin", 0x53E9C, 0x4

.align 3

dlabel D_8009F2A0
    .incbin "xg1-us-image.bin", 0x53EA0, 0x8

.align 3

dlabel D_8009F2A8
    .incbin "xg1-us-image.bin", 0x53EA8, 0x8

.align 3

dlabel D_8009F2B0
    .incbin "xg1-us-image.bin", 0x53EB0, 0x8

.align 3

dlabel D_8009F2B8
    .incbin "xg1-us-image.bin", 0x53EB8, 0x8

.align 3

dlabel D_8009F2C0
    .incbin "xg1-us-image.bin", 0x53EC0, 0x8

.align 3

dlabel D_8009F2C8
    .incbin "xg1-us-image.bin", 0x53EC8, 0x8

.align 3

dlabel D_8009F2D0
    .incbin "xg1-us-image.bin", 0x53ED0, 0x8

.align 3

dlabel g_dScorePickupProgressScale
    .incbin "xg1-us-image.bin", 0x53ED8, 0x8

dlabel g_flScorePickupCollectedScale
    .incbin "xg1-us-image.bin", 0x53EE0, 0x4

dlabel g_flScorePickupAvailableScale
    .incbin "xg1-us-image.bin", 0x53EE4, 0x4

dlabel D_8009F2E8
    .incbin "xg1-us-image.bin", 0x53EE8, 0x8

.align 3

dlabel D_8009F2F0
    .incbin "xg1-us-image.bin", 0x53EF0, 0x8

.align 3

dlabel D_8009F2F8
    .incbin "xg1-us-image.bin", 0x53EF8, 0x8

.align 3

dlabel D_8009F300
    .incbin "xg1-us-image.bin", 0x53F00, 0x8

dlabel D_8009F308
    .incbin "xg1-us-image.bin", 0x53F08, 0x4

dlabel D_8009F30C
    .incbin "xg1-us-image.bin", 0x53F0C, 0x4
