.include "macro.inc"

.section .data, "wa"
.balign 16
.space 0xC

dlabel D_8004B97C
    .incbin "xg1-us-image.bin", 0x57C, 0x4

dlabel jtbl_8004B980
    .word 0
    .word 0
    .word 0
    .word 0
    .word 0
    .incbin "xg1-us-image.bin", 0x594, 0x4

dlabel g_flInitialGravityY
    .incbin "xg1-us-image.bin", 0x598, 0x8

dlabel jtbl_8004B9A0
    .word 0
    .word 0
    .word 0
    .word 0
    .word 0
    .word 0
    .word 0

dlabel D_8004B9BC
    .incbin "xg1-us-image.bin", 0x5BC, 0x4

dlabel D_8004B9C0
    .incbin "xg1-us-image.bin", 0x5C0, 0x4

dlabel D_8004B9C4
    .incbin "xg1-us-image.bin", 0x5C4, 0x4

dlabel D_8004B9C8
    .incbin "xg1-us-image.bin", 0x5C8, 0x4

dlabel D_8004B9CC
    .incbin "xg1-us-image.bin", 0x5CC, 0x4

dlabel D_8004B9D0
    .incbin "xg1-us-image.bin", 0x5D0, 0x4

dlabel D_8004B9D4
    .incbin "xg1-us-image.bin", 0x5D4, 0x4

dlabel D_8004B9D8
    .incbin "xg1-us-image.bin", 0x5D8, 0x4

dlabel D_8004B9DC
    .incbin "xg1-us-image.bin", 0x5DC, 0x4

dlabel D_8004B9E0
    .incbin "xg1-us-image.bin", 0x5E0, 0x4

dlabel D_8004B9E4
    .incbin "xg1-us-image.bin", 0x5E4, 0x4

dlabel D_8004B9E8
    .incbin "xg1-us-image.bin", 0x5E8, 0x4

dlabel D_8004B9EC
    .incbin "xg1-us-image.bin", 0x5EC, 0x4

dlabel D_8004B9F0
    .incbin "xg1-us-image.bin", 0x5F0, 0x4

dlabel D_8004B9F4
    .incbin "xg1-us-image.bin", 0x5F4, 0x4

dlabel D_8004B9F8
    .incbin "xg1-us-image.bin", 0x5F8, 0x4

dlabel D_8004B9FC
    .incbin "xg1-us-image.bin", 0x5FC, 0x4

dlabel D_8004BA00
    .incbin "xg1-us-image.bin", 0x600, 0x4

dlabel D_8004BA04
    .incbin "xg1-us-image.bin", 0x604, 0x4

dlabel D_8004BA08
    .incbin "xg1-us-image.bin", 0x608, 0x4

dlabel D_8004BA0C
    .incbin "xg1-us-image.bin", 0x60C, 0x4

dlabel D_8004BA10
    .incbin "xg1-us-image.bin", 0x610, 0x4

dlabel D_8004BA14
    .incbin "xg1-us-image.bin", 0x614, 0x4

dlabel D_8004BA18
    .incbin "xg1-us-image.bin", 0x618, 0x4

dlabel D_8004BA1C
    .incbin "xg1-us-image.bin", 0x61C, 0x4

dlabel D_8004BA20
    .incbin "xg1-us-image.bin", 0x620, 0x4

dlabel D_8004BA24
    .incbin "xg1-us-image.bin", 0x624, 0x4

dlabel D_8004BA28
    .incbin "xg1-us-image.bin", 0x628, 0x4

dlabel D_8004BA2C
    .incbin "xg1-us-image.bin", 0x62C, 0x4

dlabel D_8004BA30
    .incbin "xg1-us-image.bin", 0x630, 0x4

dlabel D_8004BA34
    .incbin "xg1-us-image.bin", 0x634, 0x4

dlabel D_8004BA38
    .incbin "xg1-us-image.bin", 0x638, 0x4

dlabel D_8004BA3C
    .incbin "xg1-us-image.bin", 0x63C, 0x4

dlabel D_8004BA40
    .incbin "xg1-us-image.bin", 0x640, 0x4

dlabel D_8004BA44
    .incbin "xg1-us-image.bin", 0x644, 0x4

dlabel D_8004BA48
    .incbin "xg1-us-image.bin", 0x648, 0x4

dlabel g_flInitialTrackProbeForwardZ
    .incbin "xg1-us-image.bin", 0x64C, 0x4

dlabel g_flInitialTrackProbeLateralX
    .incbin "xg1-us-image.bin", 0x650, 0x4

dlabel g_flInitialRacerCameraEyeX
    .incbin "xg1-us-image.bin", 0x654, 0x4

dlabel g_flInitialRacerCameraEyeY
    .incbin "xg1-us-image.bin", 0x658, 0x4

dlabel g_flInitialRacerCameraEyeZ
    .incbin "xg1-us-image.bin", 0x65C, 0x4

dlabel g_flInitialRacerCameraTargetY
    .incbin "xg1-us-image.bin", 0x660, 0x4

dlabel g_flInitialRacerCameraTargetZ
    .incbin "xg1-us-image.bin", 0x664, 0x4

dlabel g_flInitialRacerCameraUpY
    .incbin "xg1-us-image.bin", 0x668, 0x4

dlabel g_flInitialRacerCameraFlashDistanceSquared
    .incbin "xg1-us-image.bin", 0x66C, 0x4

dlabel g_flInitialRacerCameraPathForwardZ
    .incbin "xg1-us-image.bin", 0x670, 0x4

dlabel g_flInitialRacerCameraPathLateralX
    .incbin "xg1-us-image.bin", 0x674, 0x4

dlabel D_8004BA78
    .incbin "xg1-us-image.bin", 0x678, 0x4

dlabel D_8004BA7C
    .incbin "xg1-us-image.bin", 0x67C, 0x4

dlabel D_8004BA80
    .incbin "xg1-us-image.bin", 0x680, 0x4

dlabel D_8004BA84
    .incbin "xg1-us-image.bin", 0x684, 0x4

dlabel D_8004BA88
    .incbin "xg1-us-image.bin", 0x688, 0x4

dlabel D_8004BA8C
    .incbin "xg1-us-image.bin", 0x68C, 0x4

dlabel D_8004BA90
    .incbin "xg1-us-image.bin", 0x690, 0x8

dlabel jtbl_8004BA98
    .word 0
    .word 0
    .word 0
    .word 0
    .word 0
    .word 0
    .word 0
    .word 0
    .word 0
    .word 0
    .word 0
    .word 0
    .word 0
    .word 0
    .word 0
    .incbin "xg1-us-image.bin", 0x6D4, 0x4

dlabel D_8004BAD8
    .incbin "xg1-us-image.bin", 0x6D8, 0x4

dlabel D_8004BADC
    .incbin "xg1-us-image.bin", 0x6DC, 0x4

dlabel D_8004BAE0
    .incbin "xg1-us-image.bin", 0x6E0, 0x4

dlabel g_adRaceMarkerExtents
    .incbin "xg1-us-image.bin", 0x6E4, 0xC

dlabel jtbl_8004BAF0
    .word 0
    .word 0
    .word 0
    .word 0
    .word 0

dlabel g_flInitialUnrecoveredRaceResetState
    .incbin "xg1-us-image.bin", 0x704, 0x4

.align 2

dlabel g_szRaceScreenshotName
    .incbin "xg1-us-image.bin", 0x708, 0xA
    /* 643A5C73637265656E000000 */
.align 2

dlabel g_flRaceAudioInitialFade
    .incbin "xg1-us-image.bin", 0x714, 0x4

dlabel jtbl_8004BB18
    .word 0
    .word 0
    .word 0
    .word 0
    .word 0
    .word 0
    .word 0
    .word 0

dlabel g_flRaceAudioMaximumFade
    .incbin "xg1-us-image.bin", 0x738, 0x8

dlabel D_8004BB40
    .incbin "xg1-us-image.bin", 0x740, 0x8

dlabel D_8004BB48
    .incbin "xg1-us-image.bin", 0x748, 0x8

dlabel jtbl_8004BB50
    .word 0
    .word 0
    .word 0
    .word 0
    .word 0
    .incbin "xg1-us-image.bin", 0x764, 0x4

dlabel D_8004BB68
    .incbin "xg1-us-image.bin", 0x768, 0x8

dlabel D_8004BB70
    .incbin "xg1-us-image.bin", 0x770, 0x8

dlabel D_8004BB78
    .incbin "xg1-us-image.bin", 0x778, 0x8

dlabel D_8004BB80
    .incbin "xg1-us-image.bin", 0x780, 0x8

dlabel D_8004BB88
    .incbin "xg1-us-image.bin", 0x788, 0x8

dlabel D_8004BB90
    .incbin "xg1-us-image.bin", 0x790, 0x8

dlabel jtbl_8004BB98
    .word 0
    .word 0
    .word 0
    .word 0
    .word 0
    .word 0
    .word 0
    .word 0
    .word 0
    .word 0
    .word 0
    .word 0
    .word 0
    .word 0
    .word 0
    .word 0
    .word 0
    .word 0
    .word 0
    .word 0
    .word 0
    .word 0
    .word 0
    .word 0
    .word 0
    .word 0
    .word 0
    .word 0

dlabel D_8004BC08
    .incbin "xg1-us-image.bin", 0x808, 0x4

dlabel D_8004BC0C
    .incbin "xg1-us-image.bin", 0x80C, 0x4

dlabel g_dVectorMinimumNormalizableLength
    .incbin "xg1-us-image.bin", 0x810, 0x8

dlabel g_flXRotationReciprocalHalfTurn
    .incbin "xg1-us-image.bin", 0x818, 0x8

dlabel g_dXRotationNegativePi
    .incbin "xg1-us-image.bin", 0x820, 0x8

dlabel g_flXRotationIdentity
    .incbin "xg1-us-image.bin", 0x828, 0x4

dlabel g_flYRotationReciprocalHalfTurn
    .incbin "xg1-us-image.bin", 0x82C, 0x4

dlabel g_dYRotationNegativePi
    .incbin "xg1-us-image.bin", 0x830, 0x8

dlabel g_flYRotationIdentity
    .incbin "xg1-us-image.bin", 0x838, 0x4

dlabel g_flZRotationReciprocalHalfTurn
    .incbin "xg1-us-image.bin", 0x83C, 0x4

dlabel g_dZRotationNegativePi
    .incbin "xg1-us-image.bin", 0x840, 0x8

dlabel g_flZRotationIdentity
    .incbin "xg1-us-image.bin", 0x848, 0x4

dlabel g_flEulerRotationReciprocalHalfTurn
    .incbin "xg1-us-image.bin", 0x84C, 0x4

dlabel g_dEulerRotationNegativePi
    .incbin "xg1-us-image.bin", 0x850, 0x8

dlabel g_flEulerRotationIdentity
    .incbin "xg1-us-image.bin", 0x858, 0x4

dlabel g_flTranslationMatrixIdentity
    .incbin "xg1-us-image.bin", 0x85C, 0x4

dlabel g_flScaleMatrixIdentity
    .incbin "xg1-us-image.bin", 0x860, 0x8

dlabel D_8004BC68
    .incbin "xg1-us-image.bin", 0x868, 0x8

dlabel D_8004BC70
    .incbin "xg1-us-image.bin", 0x870, 0x4

dlabel g_flMatrixFloatToFixedScale
    .incbin "xg1-us-image.bin", 0x874, 0x4

dlabel g_flDegenerateCrossProductX
    .incbin "xg1-us-image.bin", 0x878, 0x4

dlabel g_flFixedOrientationDirectionFallbackZ
    .incbin "xg1-us-image.bin", 0x87C, 0x4

dlabel g_flFixedOrientationUpFallbackY
    .incbin "xg1-us-image.bin", 0x880, 0x4

dlabel g_flFixedOrientationCrossFallbackX
    .incbin "xg1-us-image.bin", 0x884, 0x4

dlabel g_dFixedOrientationUpPerturbation
    .incbin "xg1-us-image.bin", 0x888, 0x8

dlabel g_flFixedOrientationPerturbedCrossFallbackX
    .incbin "xg1-us-image.bin", 0x890, 0x4

dlabel g_flFixedOrientationRecomputedUpFallbackX
    .incbin "xg1-us-image.bin", 0x894, 0x4

dlabel g_flFixedOrientationFixedScale
    .incbin "xg1-us-image.bin", 0x898, 0x4

dlabel g_flOrientationMatrixDirectionFallbackZ
    .incbin "xg1-us-image.bin", 0x89C, 0x4

dlabel g_flOrientationMatrixUpFallbackY
    .incbin "xg1-us-image.bin", 0x8A0, 0x4

dlabel g_flOrientationMatrixCrossFallbackX
    .incbin "xg1-us-image.bin", 0x8A4, 0x4

dlabel g_dOrientationMatrixUpPerturbation
    .incbin "xg1-us-image.bin", 0x8A8, 0x8

dlabel g_flOrientationMatrixPerturbedCrossFallbackX
    .incbin "xg1-us-image.bin", 0x8B0, 0x4

dlabel g_flOrientationMatrixRecomputedUpFallbackX
    .incbin "xg1-us-image.bin", 0x8B4, 0x4

dlabel g_flOrientationMatrixHomogeneousUnit
    .incbin "xg1-us-image.bin", 0x8B8, 0x4

dlabel g_flViewRotationRightFallbackX
    .incbin "xg1-us-image.bin", 0x8BC, 0x4

dlabel g_flViewRotationUpFallbackX
    .incbin "xg1-us-image.bin", 0x8C0, 0x4

dlabel g_flViewRotationHomogeneousUnit
    .incbin "xg1-us-image.bin", 0x8C4, 0x4

dlabel g_flPositionTargetFrameRightFallbackX
    .incbin "xg1-us-image.bin", 0x8C8, 0x4

dlabel g_flPositionTargetFrameUpFallbackX
    .incbin "xg1-us-image.bin", 0x8CC, 0x4

dlabel g_flPositionTargetFrameFixedScale
    .incbin "xg1-us-image.bin", 0x8D0, 0x8

dlabel g_dInterpolationWeightScale
    .incbin "xg1-us-image.bin", 0x8D8, 0x8

dlabel g_dInterpolationWeightReciprocal
    .incbin "xg1-us-image.bin", 0x8E0, 0x8

dlabel g_flAudioFrameDuration
    .incbin "xg1-us-image.bin", 0x8E8, 0x8

dlabel jtbl_8004BCF0
    .word 0
    .word 0
    .word 0
    .word 0
    .word 0
    .incbin "xg1-us-image.bin", 0x904, 0x4

dlabel g_dMusicVolumeAttenuation
    .incbin "xg1-us-image.bin", 0x908, 0x8

dlabel g_dMusicVolumeNormalization
    .incbin "xg1-us-image.bin", 0x910, 0x8

dlabel g_dMusicMaximumVolume
    .incbin "xg1-us-image.bin", 0x918, 0x8

dlabel D_8004BD20
    .incbin "xg1-us-image.bin", 0x920, 0x8

dlabel D_8004BD28
    .incbin "xg1-us-image.bin", 0x928, 0x8

dlabel D_8004BD30
    .incbin "xg1-us-image.bin", 0x930, 0x8

dlabel D_8004BD38
    .incbin "xg1-us-image.bin", 0x938, 0x8

dlabel D_8004BD40
    .incbin "xg1-us-image.bin", 0x940, 0x8

dlabel D_8004BD48
    .incbin "xg1-us-image.bin", 0x948, 0x8

dlabel D_8004BD50
    .incbin "xg1-us-image.bin", 0x950, 0x8

dlabel D_8004BD58
    .incbin "xg1-us-image.bin", 0x958, 0x8

dlabel D_8004BD60
    .incbin "xg1-us-image.bin", 0x960, 0x8

dlabel D_8004BD68
    .incbin "xg1-us-image.bin", 0x968, 0x4

dlabel g_flSpatialSoundSearchDistance
    .incbin "xg1-us-image.bin", 0x96C, 0x4

dlabel g_dSpatialSoundAttachedTolerance
    .incbin "xg1-us-image.bin", 0x970, 0x8

dlabel g_flSpatialSoundCutoffDistance
    .incbin "xg1-us-image.bin", 0x978, 0x4

dlabel g_flSpatialSoundDistanceScale
    .incbin "xg1-us-image.bin", 0x97C, 0x4

dlabel g_dSpatialSoundUnity
    .incbin "xg1-us-image.bin", 0x980, 0x8

dlabel g_dSpatialSoundDopplerScale
    .incbin "xg1-us-image.bin", 0x988, 0x8

dlabel g_dSpatialSoundDopplerMaximum
    .incbin "xg1-us-image.bin", 0x990, 0x8

dlabel g_dSpatialSoundDopplerMinimum
    .incbin "xg1-us-image.bin", 0x998, 0x8

dlabel g_flSpatialSoundDopplerMinimum
    .incbin "xg1-us-image.bin", 0x9A0, 0x8

dlabel g_dSpatialSoundPitchMaximum
    .incbin "xg1-us-image.bin", 0x9A8, 0x8

dlabel g_dSpatialSoundPitchMinimum
    .incbin "xg1-us-image.bin", 0x9B0, 0x8

dlabel g_flSpatialSoundPitchMinimum
    .incbin "xg1-us-image.bin", 0x9B8, 0x4

dlabel g_flSpatialSoundPanScale
    .incbin "xg1-us-image.bin", 0x9BC, 0x4

dlabel g_flSpatialSoundPanMaximum
    .incbin "xg1-us-image.bin", 0x9C0, 0x4

dlabel g_flSpatialSoundInitialPitch
    .incbin "xg1-us-image.bin", 0x9C4, 0x4

dlabel D_8004BDC8
    .incbin "xg1-us-image.bin", 0x9C8, 0x4

dlabel D_8004BDCC
    .incbin "xg1-us-image.bin", 0x9CC, 0x4

dlabel D_8004BDD0
    .incbin "xg1-us-image.bin", 0x9D0, 0x8

dlabel g_dDecayingPositionalSoundVolumeGain
    .incbin "xg1-us-image.bin", 0x9D8, 0x8

dlabel g_dDecayingPositionalSoundVolumeOffset
    .incbin "xg1-us-image.bin", 0x9E0, 0x8

dlabel g_flEngineSoundInitialPitch
    .incbin "xg1-us-image.bin", 0x9E8, 0x4

dlabel g_flEngineSoundVolumeScale
    .incbin "xg1-us-image.bin", 0x9EC, 0x4

dlabel g_flEngineSoundVolumeMaximum
    .incbin "xg1-us-image.bin", 0x9F0, 0x8

dlabel g_dEngineSoundPitchScale
    .incbin "xg1-us-image.bin", 0x9F8, 0x8

dlabel g_dEngineSoundPitchMaximum
    .incbin "xg1-us-image.bin", 0xA00, 0x8

dlabel g_dEngineSoundPitchOffset
    .incbin "xg1-us-image.bin", 0xA08, 0x8

dlabel g_flEngineSoundPitchMinimum
    .incbin "xg1-us-image.bin", 0xA10, 0x4

dlabel g_flWindSoundInitialPitch
    .incbin "xg1-us-image.bin", 0xA14, 0x4

dlabel g_dWindSoundNormalPitchScale
    .incbin "xg1-us-image.bin", 0xA18, 0x8

dlabel g_dWindSoundNormalPitchMaximum
    .incbin "xg1-us-image.bin", 0xA20, 0x8

dlabel g_flWindSoundNormalPitchMinimum
    .incbin "xg1-us-image.bin", 0xA28, 0x8

dlabel g_dWindSoundNormalPitchOffset
    .incbin "xg1-us-image.bin", 0xA30, 0x8

dlabel g_dWindSoundNormalVolumeScale
    .incbin "xg1-us-image.bin", 0xA38, 0x8

dlabel g_dWindSoundEarlyPitchScale
    .incbin "xg1-us-image.bin", 0xA40, 0x8

dlabel g_dWindSoundEarlyPitchMaximum
    .incbin "xg1-us-image.bin", 0xA48, 0x8

dlabel g_flWindSoundEarlyPitchMinimum
    .incbin "xg1-us-image.bin", 0xA50, 0x8

dlabel g_dWindSoundEarlyPitchOffset
    .incbin "xg1-us-image.bin", 0xA58, 0x8

dlabel g_dWindSoundEarlyVolumeScale
    .incbin "xg1-us-image.bin", 0xA60, 0x8

dlabel g_dWindSoundVolumeMaximum
    .incbin "xg1-us-image.bin", 0xA68, 0x8

dlabel g_flWindSoundPitchHistoryWeight
    .incbin "xg1-us-image.bin", 0xA70, 0x4

dlabel g_flWindSoundPitchResponseScale
    .incbin "xg1-us-image.bin", 0xA74, 0x4

dlabel g_flContinuousSoundRankingDistance
    .incbin "xg1-us-image.bin", 0xA78, 0x4

dlabel g_flContinuousSoundListenerDistance
    .incbin "xg1-us-image.bin", 0xA7C, 0x4

dlabel D_8004BE80
    .incbin "xg1-us-image.bin", 0xA80, 0x4

dlabel D_8004BE84
    .incbin "xg1-us-image.bin", 0xA84, 0x4

dlabel D_8004BE88
    .incbin "xg1-us-image.bin", 0xA88, 0x4

dlabel D_8004BE8C
    .incbin "xg1-us-image.bin", 0xA8C, 0x4

dlabel D_8004BE90
    .incbin "xg1-us-image.bin", 0xA90, 0x4

dlabel D_8004BE94
    .incbin "xg1-us-image.bin", 0xA94, 0x4

dlabel D_8004BE98
    .incbin "xg1-us-image.bin", 0xA98, 0x8

dlabel jtbl_8004BEA0
    .word 0
    .word 0
    .word 0
    .word 0
    .word 0
    .word 0
    .word 0
    .word 0
    .word 0
    .word 0
    .word 0
    .word 0
    .word 0
    .word 0
    .word 0
    .word 0
    .word 0
    .incbin "xg1-us-image.bin", 0xAE4, 0x4

dlabel jtbl_8004BEE8
    .word 0
    .word 0
    .word 0
    .word 0
    .word 0
    .word 0

dlabel D_8004BF00
    .incbin "xg1-us-image.bin", 0xB00, 0x8

dlabel g_flScaledEulerHomogeneousUnit
    .incbin "xg1-us-image.bin", 0xB08, 0x4

dlabel g_flFixedEulerHomogeneousUnit
    .incbin "xg1-us-image.bin", 0xB0C, 0x4
dlabel D_8004BF10
    .incbin "xg1-us-image.bin", 0xB10, 0x4
dlabel D_8004BF14
    .incbin "xg1-us-image.bin", 0xB14, 0x8
dlabel D_8004BF1C
    .incbin "xg1-us-image.bin", 0xB1C, 0x8
dlabel D_8004BF24
    .incbin "xg1-us-image.bin", 0xB24, 0x8
dlabel D_8004BF2C
    .incbin "xg1-us-image.bin", 0xB2C, 0x8
dlabel D_8004BF34
    .incbin "xg1-us-image.bin", 0xB34, 0x8
dlabel D_8004BF3C
    .incbin "xg1-us-image.bin", 0xB3C, 0x8
dlabel D_8004BF44
    .incbin "xg1-us-image.bin", 0xB44, 0x8
dlabel D_8004BF4C
    .incbin "xg1-us-image.bin", 0xB4C, 0x4
dlabel D_8004BF50
    .incbin "xg1-us-image.bin", 0xB50, 0x8
dlabel D_8004BF58
    .incbin "xg1-us-image.bin", 0xB58, 0x8
dlabel D_8004BF60
    .incbin "xg1-us-image.bin", 0xB60, 0x8
dlabel D_8004BF68
    .incbin "xg1-us-image.bin", 0xB68, 0x8
dlabel D_8004BF70
    .incbin "xg1-us-image.bin", 0xB70, 0x8
dlabel D_8004BF78
    .incbin "xg1-us-image.bin", 0xB78, 0x4
dlabel D_8004BF7C
    .incbin "xg1-us-image.bin", 0xB7C, 0x8
dlabel D_8004BF84
    .incbin "xg1-us-image.bin", 0xB84, 0xC

dlabel jtbl_8004BF90
    .word 0
    .word 0
    .word 0
    .word 0
    .word 0
    .word 0
    .word 0

dlabel D_8004BFAC
    .incbin "xg1-us-image.bin", 0xBAC, 0x4

dlabel D_8004BFB0
    .incbin "xg1-us-image.bin", 0xBB0, 0x4

dlabel D_8004BFB4
    .incbin "xg1-us-image.bin", 0xBB4, 0x4

dlabel D_8004BFB8
    .incbin "xg1-us-image.bin", 0xBB8, 0x4

dlabel D_8004BFBC
    .incbin "xg1-us-image.bin", 0xBBC, 0x4

dlabel D_8004BFC0
    .incbin "xg1-us-image.bin", 0xBC0, 0x8

dlabel D_8004BFC8
    .incbin "xg1-us-image.bin", 0xBC8, 0x8

dlabel D_8004BFD0
    .incbin "xg1-us-image.bin", 0xBD0, 0x4

dlabel D_8004BFD4
    .incbin "xg1-us-image.bin", 0xBD4, 0x4

dlabel D_8004BFD8
    .incbin "xg1-us-image.bin", 0xBD8, 0x4

dlabel D_8004BFDC
    .incbin "xg1-us-image.bin", 0xBDC, 0x4

dlabel D_8004BFE0
    .incbin "xg1-us-image.bin", 0xBE0, 0x4

dlabel D_8004BFE4
    .incbin "xg1-us-image.bin", 0xBE4, 0x4

dlabel D_8004BFE8
    .incbin "xg1-us-image.bin", 0xBE8, 0x4

dlabel D_8004BFEC
    .incbin "xg1-us-image.bin", 0xBEC, 0x4

dlabel D_8004BFF0
    .incbin "xg1-us-image.bin", 0xBF0, 0x8

dlabel D_8004BFF8
    .incbin "xg1-us-image.bin", 0xBF8, 0x8

dlabel D_8004C000
    .incbin "xg1-us-image.bin", 0xC00, 0x4

dlabel D_8004C004
    .incbin "xg1-us-image.bin", 0xC04, 0x4

dlabel D_8004C008
    .incbin "xg1-us-image.bin", 0xC08, 0x4

dlabel D_8004C00C
    .incbin "xg1-us-image.bin", 0xC0C, 0x4

dlabel g_flScatteredWipeMatrixScale
    .incbin "xg1-us-image.bin", 0xC10, 0x8

dlabel g_dLocalizedTextBannerPhaseStep
    .incbin "xg1-us-image.bin", 0xC18, 0x8

dlabel g_flLocalizedTextBannerClosePhase
    .incbin "xg1-us-image.bin", 0xC20, 0x4

.align 2

dlabel g_szLocalizedTextBannerFormat
    .incbin "xg1-us-image.bin", 0xC24, 0x8
    /* 2F6D727A636C7300 */
.align 2

dlabel g_flLocalizedTextBannerOpacitySlope
    .incbin "xg1-us-image.bin", 0xC2C, 0x4

dlabel g_flLocalizedTextBannerOpacityOffset
    .incbin "xg1-us-image.bin", 0xC30, 0x4

dlabel g_flLocalizedTextBannerPeakOpacity
    .incbin "xg1-us-image.bin", 0xC34, 0x4

dlabel g_dLocalizedTextBannerPhaseComplement
    .incbin "xg1-us-image.bin", 0xC38, 0x8

dlabel g_dLocalizedTextBannerDepthOrigin
    .incbin "xg1-us-image.bin", 0xC40, 0x8

dlabel g_dLocalizedTextBannerDepthScale
    .incbin "xg1-us-image.bin", 0xC48, 0x8

dlabel g_flLocalizedTextBannerScale
    .incbin "xg1-us-image.bin", 0xC50, 0x4

dlabel g_flLocalizedTextBannerCenterX
    .incbin "xg1-us-image.bin", 0xC54, 0x4

dlabel g_flLocalizedTextBannerCenterY
    .incbin "xg1-us-image.bin", 0xC58, 0x8

dlabel jtbl_8004C060
    .word 0
    .word 0
    .word 0
    .word 0
    .word 0
    .word 0

dlabel g_szFrontendStartupMessageFormat
    .incbin "xg1-us-image.bin", 0xC78, 0x10

dlabel D_8004C088
    .incbin "xg1-us-image.bin", 0xC88, 0x8

dlabel D_8004C090
    .incbin "xg1-us-image.bin", 0xC90, 0x8

dlabel jtbl_8004C098
    .word 0
    .word 0
    .word 0
    .word 0
    .word 0
    .word 0
    .word 0
    .word 0
    .word 0
    .word 0
    .word 0
    .word 0
    .word 0
    .word 0
    .word 0
    .word 0
    .word 0
    .word 0
    .word 0
    .word 0
    .word 0
    .word 0
    .word 0
    .word 0
    .word 0
    .word 0
    .word 0
    .word 0
    .word 0
    .word 0
    .word 0
    .word 0
    .word 0
    .word 0
    .word 0
    .word 0
    .word 0
    .word 0
    .word 0
    .word 0
    .word 0
    .word 0
    .word 0
    .word 0
    .word 0
    .word 0
    .word 0
    .word 0
    .word 0
    .word 0
    .word 0
    .word 0
    .word 0
    .word 0
    .word 0
    .word 0
    .word 0
    .word 0
    .word 0
    .word 0
    .word 0
    .word 0
    .word 0
    .word 0
    .word 0
    .word 0
    .word 0
    .word 0
    .word 0
    .word 0
    .word 0
    .word 0
    .word 0
    .word 0
    .word 0
    .word 0
    .word 0
    .word 0
    .word 0
    .word 0
    .word 0
    .word 0
    .word 0
    .word 0
    .word 0
    .word 0
    .word 0
    .word 0
    .word 0
    .word 0
    .word 0
    .word 0
    .word 0
    .word 0
    .word 0
    .word 0
    .word 0
    .word 0
    .word 0
    .word 0
    .word 0
    .word 0
    .word 0
    .word 0
    .word 0
    .word 0
    .word 0
    .word 0
    .word 0
    .word 0
    .word 0
    .word 0
    .word 0
    .incbin "xg1-us-image.bin", 0xE5C, 0x4
dlabel D_8004C260
    .incbin "xg1-us-image.bin", 0xE60, 0x8
dlabel D_8004C268
    .incbin "xg1-us-image.bin", 0xE68, 0x8
dlabel D_8004C270
    .incbin "xg1-us-image.bin", 0xE70, 0x8
dlabel D_8004C278
    .incbin "xg1-us-image.bin", 0xE78, 0x8
dlabel D_8004C280
    .incbin "xg1-us-image.bin", 0xE80, 0x8
dlabel D_8004C288
    .incbin "xg1-us-image.bin", 0xE88, 0x8
dlabel D_8004C290
    .incbin "xg1-us-image.bin", 0xE90, 0x8

dlabel D_8004C298
    .incbin "xg1-us-image.bin", 0xE98, 0x8

dlabel jtbl_8004C2A0
    .word 0
    .word 0
    .word 0
    .word 0
    .word 0
    .word 0
    .word 0
    .word 0
    .word 0
    .word 0
    .word 0
    .word 0
    .word 0
    .incbin "xg1-us-image.bin", 0xED4, 0x4

dlabel jtbl_8004C2D8
    .word 0
    .word 0
    .word 0
    .word 0
    .word 0
    .word 0
    .word 0
    .word 0
    .word 0
    .word 0

dlabel jtbl_8004C300
    .word 0
    .word 0
    .word 0
    .word 0
    .word 0
    .word 0
    .word 0
    .word 0
    .word 0
    .word 0

dlabel jtbl_8004C328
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

dlabel g_szGameOptionsHeadingFormat
    .incbin "xg1-us-image.bin", 0xF4C, 0x7
    /* 2F726D7A63730000 */
.align 2

dlabel D_8004C354
    .incbin "xg1-us-image.bin", 0xF54, 0x4

dlabel D_8004C358
    .incbin "xg1-us-image.bin", 0xF58, 0x4

dlabel D_8004C35C
    .incbin "xg1-us-image.bin", 0xF5C, 0x4

dlabel D_8004C360
    .incbin "xg1-us-image.bin", 0xF60, 0x4

dlabel D_8004C364
    .incbin "xg1-us-image.bin", 0xF64, 0x4

dlabel D_8004C368
    .incbin "xg1-us-image.bin", 0xF68, 0x4

dlabel D_8004C36C
    .incbin "xg1-us-image.bin", 0xF6C, 0x4

dlabel D_8004C370
    .incbin "xg1-us-image.bin", 0xF70, 0x20

dlabel g_szScreenshotFilenameFormat
    .incbin "xg1-us-image.bin", 0xF90, 0x10

.align 2

dlabel g_szProjectedLabelSetupFormat
    .incbin "xg1-us-image.bin", 0xFA0, 0x5
    /* 2F6D7A6300000000 */
.align 2

.align 2

dlabel g_szProjectedLabelPositionFormat
    .incbin "xg1-us-image.bin", 0xFA8, 0x4
    /* 6C726400 */
.align 2

.align 2

dlabel g_szProjectedLabelNameFormat
    .incbin "xg1-us-image.bin", 0xFAC, 0x4
    /* 6C726100 */
.align 2

dlabel D_8004C3B0
    .incbin "xg1-us-image.bin", 0xFB0, 0x8

dlabel D_8004C3B8
    .incbin "xg1-us-image.bin", 0xFB8, 0x4

dlabel D_8004C3BC
    .incbin "xg1-us-image.bin", 0xFBC, 0x4

dlabel D_8004C3C0
    .incbin "xg1-us-image.bin", 0xFC0, 0x8

dlabel D_8004C3C8
    .incbin "xg1-us-image.bin", 0xFC8, 0x8

dlabel D_8004C3D0
    .incbin "xg1-us-image.bin", 0xFD0, 0x8

dlabel D_8004C3D8
    .incbin "xg1-us-image.bin", 0xFD8, 0x4

dlabel D_8004C3DC
    .incbin "xg1-us-image.bin", 0xFDC, 0x4

dlabel g_dViewportSpeedFieldOfViewScale
    .incbin "xg1-us-image.bin", 0xFE0, 0x8

dlabel g_flViewportWideSpeedGain
    .incbin "xg1-us-image.bin", 0xFE8, 0x4

dlabel g_flViewportWideBaseFieldOfView
    .incbin "xg1-us-image.bin", 0xFEC, 0x4

dlabel g_flViewportFixedBaseFieldOfView
    .incbin "xg1-us-image.bin", 0xFF0, 0x4

dlabel g_flViewportReducedSpeedGain
    .incbin "xg1-us-image.bin", 0xFF4, 0x4

dlabel g_flViewportInvertedFieldOfViewBase
    .incbin "xg1-us-image.bin", 0xFF8, 0x4

dlabel g_flViewportMaximumFieldOfView
    .incbin "xg1-us-image.bin", 0xFFC, 0x4

dlabel g_flViewportMinimumFieldOfView
    .incbin "xg1-us-image.bin", 0x1000, 0x4

dlabel g_flViewportWorldScale
    .incbin "xg1-us-image.bin", 0x1004, 0x4

dlabel g_flViewportNearPlane
    .incbin "xg1-us-image.bin", 0x1008, 0x4

dlabel g_flViewportProjectionScale
    .incbin "xg1-us-image.bin", 0x100C, 0x4

dlabel D_8004C410
    .incbin "xg1-us-image.bin", 0x1010, 0x8

dlabel g_dViewportTextureTickScale
    .incbin "xg1-us-image.bin", 0x1018, 0x8

dlabel D_8004C420
    .incbin "xg1-us-image.bin", 0x1020, 0x8

dlabel D_8004C428
    .incbin "xg1-us-image.bin", 0x1028, 0x4

dlabel g_flViewportHalfFieldOfView
    .incbin "xg1-us-image.bin", 0x102C, 0x4

dlabel jtbl_8004C430
    .word 0
    .word 0
    .word 0
    .word 0
    .word 0
    .incbin "xg1-us-image.bin", 0x1044, 0x4

dlabel g_dViewportModelRotationScale
    .incbin "xg1-us-image.bin", 0x1048, 0x8

dlabel g_flViewportRotatingModelScale
    .incbin "xg1-us-image.bin", 0x1050, 0x4

dlabel g_flViewportDepthTextureScale
    .incbin "xg1-us-image.bin", 0x1054, 0x4

dlabel D_8004C458
    .incbin "xg1-us-image.bin", 0x1058, 0x4

dlabel g_flViewportFirstTextureSpeed
    .incbin "xg1-us-image.bin", 0x105C, 0x4

dlabel g_flViewportSlowTextureDivisor
    .incbin "xg1-us-image.bin", 0x1060, 0x4

dlabel g_flViewportSecondTextureSpeed
    .incbin "xg1-us-image.bin", 0x1064, 0x4

dlabel g_flViewportMediumTextureDivisor
    .incbin "xg1-us-image.bin", 0x1068, 0x4

dlabel g_flViewportThirdTextureSpeed
    .incbin "xg1-us-image.bin", 0x106C, 0x4

dlabel g_flViewportFastTextureDivisor
    .incbin "xg1-us-image.bin", 0x1070, 0x4

dlabel D_8004C474
    .incbin "xg1-us-image.bin", 0x1074, 0x4

dlabel g_flViewportCloakingLightDirectionScale
    .incbin "xg1-us-image.bin", 0x1078, 0x8

dlabel jtbl_8004C480
    .word 0
    .word 0
    .word 0
    .word 0
    .word 0
    .word 0
    .word 0

dlabel g_flHudWideSplitScale
    .incbin "xg1-us-image.bin", 0x109C, 0x4

dlabel g_flHudTallSplitScale
    .incbin "xg1-us-image.bin", 0x10A0, 0x8

dlabel D_8004C4A8
    .incbin "xg1-us-image.bin", 0x10A8, 0x4

dlabel g_szMenuCyclingChoiceTextFormat
    .incbin "xg1-us-image.bin", 0x10AC, 0xC

dlabel jtbl_8004C4B8
    .word 0
    .word 0
    .word 0
    .word 0
    .word 0
    .word 0
    .word 0
    .word 0
    .word 0
    .word 0
    .word 0
    .word 0
    .word 0
    .word 0
    .word 0
    .word 0
    .word 0
    .word 0
    .word 0
    .word 0
    .word 0
    .word 0
    .word 0
    .word 0
    .word 0
    .word 0
    .word 0
    .word 0
    .word 0
    .word 0
    .word 0
    .word 0
    .word 0
    .word 0
    .word 0
    .word 0
    .word 0
    .word 0
    .word 0
    .word 0
    .word 0
    .word 0
    .word 0
    .word 0
    .word 0
    .word 0
    .word 0
    .word 0
    .word 0
    .word 0
    .word 0
    .word 0
    .word 0
    .word 0
    .word 0
    .word 0
    .word 0
    .word 0
    .word 0
    .word 0
    .word 0
    .word 0
    .word 0
    .word 0
    .word 0
    .word 0

dlabel jtbl_8004C5C0
    .word 0
    .word 0
    .word 0
    .word 0
    .word 0
    .word 0
    .word 0
    .word 0
    .word 0
    .word 0
    .word 0
    .word 0
    .word 0
    .word 0
    .word 0
    .word 0
    .word 0
    .word 0
    .word 0
    .word 0
    .word 0
    .word 0
    .word 0
    .word 0
    .word 0
    .word 0
    .word 0
    .word 0
    .word 0
    .word 0
    .word 0
    .word 0
    .word 0
    .word 0
    .word 0
    .word 0
    .word 0
    .word 0
    .word 0
    .word 0
    .word 0
    .word 0
    .word 0
    .word 0
    .word 0
    .word 0
    .word 0
    .word 0
    .word 0
    .word 0
    .word 0
    .word 0
    .word 0
    .word 0
    .word 0
    .word 0
    .word 0
    .word 0
    .word 0
    .word 0
    .word 0
    .word 0
    .word 0
    .word 0
    .word 0
    .incbin "xg1-us-image.bin", 0x12C4, 0x4

dlabel jtbl_8004C6C8
    .word 0
    .word 0
    .word 0
    .word 0
    .word 0
    .word 0
    .word 0

.align 2

dlabel g_abPakVerificationExtension
    .incbin "xg1-us-image.bin", 0x12E4, 0x2
    /* 33000000 */
.align 2

dlabel jtbl_8004C6E8
    .word 0
    .word 0
    .word 0
    .word 0
    .word 0
    .word 0
    .word 0
    .word 0
    .word 0
    .word 0
    .word 0
    .word 0

dlabel jtbl_8004C718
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

dlabel g_szPakDialogMessageFormat
    .incbin "xg1-us-image.bin", 0x133C, 0x8
    /* 2F6D7A636C727300 */
.align 2

.align 2

dlabel g_szPakFilePanelTitleFormat
    .incbin "xg1-us-image.bin", 0x1344, 0x8
    /* 2F726D7A636C7300 */
.align 2

.align 2

dlabel g_szPakFileRowStyle
    .incbin "xg1-us-image.bin", 0x134C, 0x5
    /* 2F7A636C00000000 */
.align 2

.align 2

dlabel g_szPakFilePanelFreeFormat
    .incbin "xg1-us-image.bin", 0x1354, 0x6
    /* 6D72736164000000 */
.align 2

.align 2

dlabel g_szPakFilePanelSeparator
    .incbin "xg1-us-image.bin", 0x135C, 0x2
    /* 20000000 */
.align 2

.align 2

dlabel g_szPakFilePanelRequiredFormat
    .incbin "xg1-us-image.bin", 0x1360, 0x5
    /* 7273616400000000 */
.align 2

.align 2

dlabel g_szPakFileRowNumberFormat
    .incbin "xg1-us-image.bin", 0x1368, 0x6
    /* 6D7264626D000000 */
.align 2

.align 2

dlabel g_szPakFileRowNameFormat
    .incbin "xg1-us-image.bin", 0x1370, 0x3
    /* 72730000 */
.align 2

.align 2

dlabel g_szPakFileRowExtensionFormat
    .incbin "xg1-us-image.bin", 0x1374, 0x3
    /* 61620000 */
.align 2

.align 2

dlabel g_szPakFileRowExtensionSeparator
    .incbin "xg1-us-image.bin", 0x1378, 0x3
    /* 202E0000 */
.align 2

.align 2

dlabel g_szPakFileRowPagesFormat
    .incbin "xg1-us-image.bin", 0x137C, 0x5
    /* 6D72646D00000000 */
.align 2
.align 2
    .incbin "xg1-us-image.bin", 0x1384, 0x1
    /* 00000000 */
.align 2

dlabel jtbl_8004C788
    .word 0
    .word 0
    .word 0
    .word 0
    .word 0
    .word 0
    .word 0
    .word 0
    .word 0
    .incbin "xg1-us-image.bin", 0x13AC, 0x4

dlabel jtbl_8004C7B0
    .word 0
    .word 0
    .word 0
    .word 0
    .word 0
    .word 0
    .word 0
    .word 0
    .word 0
    .word 0

dlabel D_8004C7D8
    .incbin "xg1-us-image.bin", 0x13D8, 0x10

dlabel g_adCosfPolynomial
    .incbin "xg1-us-image.bin", 0x13E8, 0x28

dlabel g_dCosfReciprocalPi
    .incbin "xg1-us-image.bin", 0x1410, 0x8

dlabel g_dCosfPiHigh
    .incbin "xg1-us-image.bin", 0x1418, 0x8

dlabel g_dCosfPiLow
    .incbin "xg1-us-image.bin", 0x1420, 0x8

dlabel g_flCosfZero
    .incbin "xg1-us-image.bin", 0x1428, 0x10

dlabel __libm_qnan_f
    .incbin "xg1-us-image.bin", 0x1438, 0x10

dlabel D_8004C848
    .incbin "xg1-us-image.bin", 0x1448, 0x10

dlabel D_8004C858
    .incbin "xg1-us-image.bin", 0x1458, 0x10

dlabel g_flGuRotateDegreesToRadiansConstant
    .incbin "xg1-us-image.bin", 0x1468, 0x10

dlabel g_flGuRotateRPYRadiansPerDegreeConstant
    .incbin "xg1-us-image.bin", 0x1478, 0x10

dlabel g_adSinfPolynomial
    .incbin "xg1-us-image.bin", 0x1488, 0x28

dlabel g_dSinfReciprocalPi
    .incbin "xg1-us-image.bin", 0x14B0, 0x8

dlabel g_dSinfPiHigh
    .incbin "xg1-us-image.bin", 0x14B8, 0x8

dlabel g_dSinfPiLow
    .incbin "xg1-us-image.bin", 0x14C0, 0x8

dlabel g_fSinfZero
    .incbin "xg1-us-image.bin", 0x14C8, 0x10

dlabel D_8004C8D8
    .incbin "xg1-us-image.bin", 0x14D8, 0x10

dlabel __osIntOffTable
    .incbin "xg1-us-image.bin", 0x14E8, 0x20

dlabel jtbl_8004C908
    .word 0
    .word 0
    .word 0
    .word 0
    .word 0
    .word 0
    .word 0
    .word 0
    .word 0
    .incbin "xg1-us-image.bin", 0x152C, 0xC

dlabel __osRcpImTable
    .incbin "xg1-us-image.bin", 0x1538, 0x80

dlabel g_dCompressedSequenceMicrosecondsPerSecondToTicks
    .incbin "xg1-us-image.bin", 0x15B8, 0x8

dlabel g_dCompressedSequenceMicrosecondsPerSecondToSeconds
    .incbin "xg1-us-image.bin", 0x15C0, 0x8

dlabel jtbl_8004C9C8
    .word 0
    .word 0
    .word 0
    .word 0
    .word 0
    .word 0
    .word 0
    .word 0
    .word 0
    .word 0
    .word 0
    .word 0
    .word 0
    .word 0
    .word 0
    .word 0
    .word 0
    .word 0
    .word 0
    .word 0
    .word 0
    .word 0
    .word 0
    .word 0
    .word 0
    .word 0
    .word 0
    .word 0
    .word 0
    .word 0
    .word 0
    .word 0
    .word 0
    .word 0
    .word 0
    .word 0
    .word 0
    .word 0
    .word 0
    .word 0
    .word 0
    .word 0
    .word 0
    .word 0
    .word 0
    .word 0
    .word 0
    .word 0
    .word 0
    .word 0
    .word 0
    .word 0
    .word 0
    .word 0
    .word 0
    .word 0
    .word 0
    .word 0
    .word 0
    .word 0
    .word 0
    .word 0
    .word 0
    .word 0
    .word 0
    .word 0
    .word 0
    .word 0
    .word 0
    .word 0
    .word 0
    .word 0
    .word 0
    .word 0
    .word 0
    .word 0
    .word 0
    .word 0
    .word 0
    .word 0
    .word 0
    .word 0
    .word 0
    .word 0
    .word 0
    .word 0
    .word 0
    .word 0
    .word 0
    .word 0
    .word 0
    .word 0
    .word 0
    .word 0
    .word 0
    .word 0
    .word 0

dlabel jtbl_8004CB4C
    .word 0
    .word 0
    .word 0
    .word 0
    .word 0
    .word 0
    .word 0
    .word 0
    .word 0
    .word 0
    .word 0
    .word 0
    .word 0
    .word 0
    .word 0
    .word 0
    .word 0
    .word 0
    .word 0
    .word 0
    .word 0
    .word 0
    .word 0
    .word 0

dlabel jtbl_8004CBAC
    .word 0
    .word 0
    .word 0
    .word 0
    .word 0
    .word 0
    .word 0
    .word 0
    .word 0
    .word 0
    .word 0
    .word 0
    .word 0
    .word 0
    .word 0
    .word 0
    .word 0
    .word 0
    .word 0
    .word 0

dlabel D_8004CBFC
    .incbin "xg1-us-image.bin", 0x17FC, 0xC

dlabel jtbl_8004CC08
    .word 0
    .word 0
    .word 0
    .word 0
    .word 0
    .word 0
    .word 0
    .word 0
    .word 0
    .word 0
    .word 0
    .word 0
    .word 0
    .word 0
    .word 0
    .word 0
    .word 0
    .word 0
    .word 0
    .word 0
    .word 0
    .word 0
    .word 0
    .word 0
    .word 0
    .word 0
    .word 0
    .word 0
    .word 0
    .word 0
    .word 0
    .word 0
    .word 0
    .word 0
    .word 0
    .word 0
    .word 0
    .word 0
    .word 0
    .word 0
    .word 0
    .word 0
    .word 0
    .word 0
    .word 0
    .word 0
    .word 0
    .word 0
    .word 0
    .word 0
    .word 0
    .word 0
    .word 0
    .word 0
    .word 0
    .word 0
    .word 0
    .word 0
    .word 0
    .word 0
    .word 0
    .word 0
    .word 0
    .word 0
    .word 0
    .word 0
    .word 0
    .word 0
    .word 0
    .word 0
    .word 0
    .word 0
    .word 0
    .word 0
    .word 0
    .word 0
    .word 0
    .word 0
    .word 0
    .word 0
    .word 0
    .word 0
    .word 0
    .word 0
    .word 0
    .word 0
    .word 0
    .word 0
    .word 0
    .word 0
    .word 0
    .word 0
    .word 0
    .word 0
    .word 0
    .word 0
    .word 0

dlabel jtbl_8004CD8C
    .word 0
    .word 0
    .word 0
    .word 0
    .word 0
    .word 0
    .word 0
    .word 0
    .word 0
    .word 0
    .word 0
    .word 0
    .word 0
    .word 0
    .word 0
    .word 0
    .word 0
    .word 0
    .word 0
    .word 0
    .word 0

dlabel jtbl_8004CDE0
    .word 0
    .word 0
    .word 0
    .word 0
    .word 0
    .word 0
    .word 0
    .word 0
    .word 0
    .word 0
    .word 0
    .word 0
    .word 0
    .word 0
    .word 0
    .word 0
    .word 0
    .word 0
    .word 0
    .word 0
    .word 0
    .word 0
    .word 0
    .word 0

dlabel D_8004CE40
    .incbin "xg1-us-image.bin", 0x1A40, 0x8

dlabel g_dMidiMicrosecondsPerSecondToTicks
    .incbin "xg1-us-image.bin", 0x1A48, 0x8

dlabel g_dMidiMicrosecondsPerSecondToSeconds
    .incbin "xg1-us-image.bin", 0x1A50, 0x8

dlabel D_8004CE58
    .incbin "xg1-us-image.bin", 0x1A58, 0x8

dlabel jtbl_8004CE60
    .word 0
    .word 0
    .word 0
    .word 0
    .word 0
    .word 0
    .word 0
    .word 0
    .word 0
    .incbin "xg1-us-image.bin", 0x1A84, 0x4

dlabel D_8004CE88
    .incbin "xg1-us-image.bin", 0x1A88, 0x8

dlabel D_8004CE90
    .incbin "xg1-us-image.bin", 0x1A90, 0x8

dlabel g_dAudioMicrosecondsPerSecond
    .incbin "xg1-us-image.bin", 0x1A98, 0x8

dlabel D_8004CEA0
    .incbin "xg1-us-image.bin", 0x1AA0, 0x8

dlabel jtbl_8004CEA8
    .word 0
    .word 0
    .word 0
    .word 0
    .word 0
    .word 0

dlabel D_8004CEC0
    .incbin "xg1-us-image.bin", 0x1AC0, 0x8

dlabel D_8004CEC8
    .incbin "xg1-us-image.bin", 0x1AC8, 0x8

dlabel D_8004CED0
    .incbin "xg1-us-image.bin", 0x1AD0, 0x8

dlabel jtbl_8004CED8
    .word 0
    .word 0
    .word 0
    .word 0
    .word 0
    .word 0
    .word 0
    .word 0
    .word 0
    .word 0
    .word 0
    .word 0
    .word 0
    .word 0
    .word 0
    .word 0
    .word 0
    .incbin "xg1-us-image.bin", 0x1B1C, 0xC

dlabel jtbl_8004CF28
    .word 0
    .word 0
    .word 0
    .word 0
    .word 0
    .word 0
    .word 0
    .word 0
    .word 0
    .incbin "xg1-us-image.bin", 0x1B4C, 0x4

dlabel D_8004CF50
    .incbin "xg1-us-image.bin", 0x1B50, 0x8

dlabel D_8004CF58
    .incbin "xg1-us-image.bin", 0x1B58, 0x10

dlabel jtbl_8004CF68
    .word 0
    .word 0
    .word 0
    .word 0
    .word 0
    .word 0
    .word 0
    .word 0

dlabel g_dEffectParameterModulationDepthDivisor
    .incbin "xg1-us-image.bin", 0x1B88, 0x10

dlabel g_flPositiveCentPitchRatio
    .incbin "xg1-us-image.bin", 0x1B98, 0x4

dlabel g_flNegativeCentPitchRatio
    .incbin "xg1-us-image.bin", 0x1B9C, 0xC

dlabel jtbl_8004CFA8
    .word 0
    .word 0
    .word 0
    .word 0
    .word 0
    .word 0
    .word 0
    .incbin "xg1-us-image.bin", 0x1BC4, 0x4

.align 2

dlabel D_8004CFC8
    .incbin "xg1-us-image.bin", 0x1BC8, 0x4
    /* 686C4C00 */
.align 2

.align 2

dlabel D_8004CFCC
    .incbin "xg1-us-image.bin", 0x1BCC, 0x6
    /* 202B2D2330000000 */
.align 2

dlabel D_8004CFD4
    .incbin "xg1-us-image.bin", 0x1BD4, 0x18

dlabel jtbl_8004CFEC
    .word 0
    .word 0
    .word 0
    .word 0
    .word 0
    .word 0
    .word 0
    .word 0
    .word 0
    .word 0
    .word 0
    .word 0
    .word 0
    .word 0
    .word 0
    .word 0
    .word 0
    .word 0
    .word 0
    .word 0
    .word 0
    .word 0
    .word 0
    .word 0
    .word 0
    .word 0
    .word 0
    .word 0
    .word 0
    .word 0
    .word 0
    .word 0
    .word 0
    .word 0
    .word 0
    .word 0
    .word 0
    .word 0
    .word 0
    .word 0
    .word 0
    .word 0
    .word 0
    .word 0
    .word 0
    .word 0
    .word 0
    .word 0
    .word 0
    .word 0
    .word 0
    .word 0
    .incbin "xg1-us-image.bin", 0x1CBC, 0xC

dlabel g_adPrintfDecimalPowers
    .incbin "xg1-us-image.bin", 0x1CC8, 0x48

.align 2

dlabel g_szPrintfNaN
    .incbin "xg1-us-image.bin", 0x1D10, 0x4
    /* 4E614E00 */
.align 2

.align 2

dlabel g_szPrintfInfinity
    .incbin "xg1-us-image.bin", 0x1D14, 0x4
    /* 496E6600 */
.align 2

.align 2

dlabel g_szPrintfFloatingZero
    .incbin "xg1-us-image.bin", 0x1D18, 0x2
    /* 30000000 */
.align 2
.align 2
    .incbin "xg1-us-image.bin", 0x1D1C, 0x1
    /* 00000000 */
.align 2

dlabel g_dPrintfChunkBase
    .incbin "xg1-us-image.bin", 0x1D20, 0x8
