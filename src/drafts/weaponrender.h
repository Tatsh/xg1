#ifndef XG1_WEAPONRENDER_DRAFT_H
#define XG1_WEAPONRENDER_DRAFT_H

#include "weaponrender_types.h"

/** @ghidraAddress USA: 0x8012a428 */
extern Gfx g_adWeaponScaledArticulatedBody[];

/** @ghidraAddress USA: 0x8012a668 */
extern Gfx g_adWeaponScaledArticulatedPositiveBase[];

/** @ghidraAddress USA: 0x8012ab10 */
extern Gfx g_adWeaponScaledArticulatedPositiveTip[];

/** @ghidraAddress USA: 0x8012a8b8 */
extern Gfx g_adWeaponScaledArticulatedNegativeBase[];

/** @ghidraAddress USA: 0x8012ac78 */
extern Gfx g_adWeaponScaledArticulatedNegativeTip[];

/** @ghidraAddress USA: 0x8009db94 */
extern const f32 g_flWeaponScaledArticulatedScale;

/** @ghidraAddress USA: 0x8009db98 */
extern const f32 g_flWeaponScaledArticulatedPositivePivotX;

/** @ghidraAddress USA: 0x8009db9c */
extern const f32 g_flWeaponScaledArticulatedPositivePivotY;

/** @ghidraAddress USA: 0x8009dba0 */
extern const f32 g_flWeaponScaledArticulatedPositivePivotZ;

/** @ghidraAddress USA: 0x8009dba8 */
extern const f32 g_flWeaponScaledArticulatedNegativePivotX;

/** @ghidraAddress USA: 0x8009dbac */
extern const f32 g_flWeaponScaledArticulatedNegativePivotY;

/** @ghidraAddress USA: 0x8009dba4 */
extern const f32 g_flWeaponScaledArticulatedPositiveTipZ;

/** @ghidraAddress USA: 0x8009dbb0 */
extern const f32 g_flWeaponScaledArticulatedNegativeTipZ;

/** @ghidraAddress USA: 0x80123d18 */
extern Gfx g_adWeaponAimedFixedBody[];

/** @ghidraAddress USA: 0x80123958 */
extern Gfx g_adWeaponAimedBody[];

/** @ghidraAddress USA: 0x80124078 */
extern Gfx g_adWeaponAimedPositiveBase[];

/** @ghidraAddress USA: 0x80124268 */
extern Gfx g_adWeaponAimedPositiveTip[];

/** @ghidraAddress USA: 0x80124450 */
extern Gfx g_adWeaponAimedNegativeBase[];

/** @ghidraAddress USA: 0x80124640 */
extern Gfx g_adWeaponAimedNegativeTip[];

/** @ghidraAddress USA: 0x8009db70 */
extern const f32 g_flWeaponAimedPositivePivotX;

/** @ghidraAddress USA: 0x8009db74 */
extern const f32 g_flWeaponAimedPositivePivotY;

/** @ghidraAddress USA: 0x8009db78 */
extern const f32 g_flWeaponAimedPositivePivotZ;

/** @ghidraAddress USA: 0x8009db7c */
extern const f32 g_flWeaponAimedTipPivotY;

/** @ghidraAddress USA: 0x8009db80 */
extern const f32 g_flWeaponAimedTipPivotZ;

/** @ghidraAddress USA: 0x8009db84 */
extern const f32 g_flWeaponAimedNegativePivotX;

/** @ghidraAddress USA: 0x8009db88 */
extern const f32 g_flWeaponAimedNegativePivotY;

/** @ghidraAddress USA: 0x8009db8c */
extern const f32 g_flWeaponAimedNegativePivotZ;

/** @ghidraAddress USA: 0x8009db90 */
extern const f32 g_flWeaponAimedGlowScale;

/** @ghidraAddress USA: 0x800a1d9c */
extern void InterpolateTrackAmbientColorAtPosition(void *lighting, f32 x, f32 y, f32 z, s32 flags);

/** @ghidraAddress USA: 0x800a13e8 */
extern void SelectStrongestLocalPointLights(void *lighting, f32 x, f32 y, f32 z);

/** @ghidraAddress USA: 0x801755a4 */
extern s32 g_nSceneMatrixCount;

/** @ghidraAddress USA: 0x80056b40 */
extern s32 InterpolateIntegersFixed12(s32 first, s32 second, s32 weight);

/** @ghidraAddress USA: 0x80054c54 */
extern void MultiplyMatrices4x4AliasSafe(f32 first[4][4], f32 second[4][4], f32 result[4][4]);

/** @ghidraAddress USA: 0x80054c08 */
extern void BuildScaleMatrix4x4(f32 matrix[4][4], f32 x, f32 y, f32 z);

/** @ghidraAddress USA: 0x8010a010 */
extern Gfx g_adWeaponRenderSetup[];

/** @ghidraAddress USA: 0x80114b40 */
extern Gfx g_adWeaponArticulatedBody[];

/** @ghidraAddress USA: 0x80114db8 */
extern Gfx g_adWeaponNegativeBase[];

/** @ghidraAddress USA: 0x80114f50 */
extern Gfx g_adWeaponNegativeTip[];

/** @ghidraAddress USA: 0x801150c8 */
extern Gfx g_adWeaponPositiveBase[];

/** @ghidraAddress USA: 0x801151f8 */
extern Gfx g_adWeaponPositiveTip[];

/** @ghidraAddress USA: 0x8010a070 */
extern Gfx g_adWeaponGlowSetup[];

/** @ghidraAddress USA: 0x80109fd0 */
extern Gfx g_adWeaponGlowQuad[];

/** @ghidraAddress USA: 0x8009d9a8 */
extern const f32 g_flWeaponNegativeBasePivotX;

/** @ghidraAddress USA: 0x8009d9ac */
extern const f32 g_flWeaponBasePivotY;

/** @ghidraAddress USA: 0x8009d9b0 */
extern const f32 g_flWeaponBasePivotZ;

/** @ghidraAddress USA: 0x8009d9b4 */
extern const f32 g_flWeaponTipPivotY;

/** @ghidraAddress USA: 0x8009d9b8 */
extern const f32 g_flWeaponTipPivotZ;

/** @ghidraAddress USA: 0x8009d9bc */
extern const f32 g_flWeaponPositiveBasePivotX;

/** @ghidraAddress USA: 0x8009d9c0 */
extern const f64 g_dWeaponHingeCacheAngle;

/** @ghidraAddress USA: 0x8009d9c8 */
extern const f64 g_dWeaponGlowScaleStep;

/** @ghidraAddress USA: 0x8009d9d0 */
extern const f64 g_dWeaponGlowBaseScale;

/** @ghidraAddress USA: 0x80113578 */
extern Gfx g_adWeaponRadialBody[];

/** @ghidraAddress USA: 0x80113768 */
extern Gfx g_adWeaponRadialBase[];

/** @ghidraAddress USA: 0x80113a00 */
extern Gfx g_adWeaponRadialArm[];

/** @ghidraAddress USA: 0x8014e950 */
extern Gfx g_adWeaponDefaultAttachment[];

/** @ghidraAddress USA: 0x8014ec30 */
extern Gfx g_adWeaponDefaultAttachmentDetail[];

/** @ghidraAddress USA: 0x8010a1f0 */
extern Gfx g_adWeaponReflectionSetup[];

/** @ghidraAddress USA: 0x80115788 */
extern Gfx g_adWeaponReflectiveAttachment[];

/** @ghidraAddress USA: 0x80109ff0 */
extern Gfx g_adWeaponFlareQuad[];

/** @ghidraAddress USA: 0x8012afe0 */
extern u8 g_abWeaponFlareTexture[];

/** @ghidraAddress USA: 0x8009d9d8 */
extern const f32 g_flWeaponRadialScale;

/** @ghidraAddress USA: 0x8009d9e0 */
extern const f64 g_dWeaponRadialPivotY;

/** @ghidraAddress USA: 0x8009d9e8 */
extern const f32 g_flWeaponRadialPivotZ;

/** @ghidraAddress USA: 0x8009d9ec */
extern const f32 g_flWeaponReflectionGlowY;

/** @ghidraAddress USA: 0x8009d9f4 */
extern const f32 g_flWeaponRadialGlowY;

/** @ghidraAddress USA: 0x8009d9f8 */
extern const f32 g_flWeaponRadialGlowZ;

/** @ghidraAddress USA: 0x8009da00 */
extern const f64 g_dWeaponRadialGlowScaleStep;

/** @ghidraAddress USA: 0x8009da08 */
extern const f64 g_dWeaponRadialGlowBaseScale;

/** @ghidraAddress USA: 0x8009da10 */
extern const f32 g_flWeaponFlareUpOffset;

/** @ghidraAddress USA: 0x8009da14 */
extern const f32 g_flWeaponFlareViewOffset;

/** @ghidraAddress USA: 0x8009da18 */
extern const f32 g_flWeaponFlareScale;

/** @ghidraAddress USA: 0x80115fb8 */
extern Gfx g_adWeaponTwinBody[];

/** @ghidraAddress USA: 0x8010a150 */
extern Gfx g_adWeaponTwinBeamSetup[];

/** @ghidraAddress USA: 0x80116500 */
extern Gfx g_adWeaponTwinBeam[];

/** @ghidraAddress USA: 0x8009da20 */
extern const f64 g_dWeaponTwinLateralResponse;

/** @ghidraAddress USA: 0x8009da28 */
extern const f32 g_flWeaponTwinScale;

/** @ghidraAddress USA: 0x8009da30 */
extern const f64 g_dWeaponTwinPivotX;

/** @ghidraAddress USA: 0x8009da38 */
extern const f64 g_dWeaponTwinNegativeGlowX;

/** @ghidraAddress USA: 0x8009da40 */
extern const f64 g_dWeaponTwinPositiveGlowX;

/** @ghidraAddress USA: 0x8009da48 */
extern const f64 g_dWeaponTwinHalfTurn;

/** @ghidraAddress USA: 0x8009da50 */
extern const f64 g_dWeaponTwinQuarterTurn;

/** @ghidraAddress USA: 0x8009da58 */
extern const f64 g_dWeaponTwinGlowAngleScale;

/** @ghidraAddress USA: 0x8009da60 */
extern const f64 g_dWeaponTwinGlowBaseScale;

/** @ghidraAddress USA: 0x8009da68 */
extern const f64 g_dWeaponTwinGlowAddedScale;

/** @ghidraAddress USA: 0x8009da70 */
extern const f64 g_dWeaponTwinGlowHalfScale;

/** @ghidraAddress USA: 0x801170c8 */
extern Gfx g_adWeaponBurstFirstModel[];

/** @ghidraAddress USA: 0x80117270 */
extern Gfx g_adWeaponBurstSecondModel[];

/** @ghidraAddress USA: 0x80117488 */
extern Gfx g_adWeaponBurstThirdModel[];

/** @ghidraAddress USA: 0x801176a0 */
extern Gfx g_adWeaponBurstFourthModel[];

/** @ghidraAddress USA: 0x801177d8 */
extern Gfx g_adWeaponBurstFifthModel[];

/** @ghidraAddress USA: 0x8010b260 */
extern Gfx g_adWeaponImpactQuad[];

/** @ghidraAddress USA: 0x8012c5e0 */
extern u8 g_abWeaponImpactColorFrames[5][32 * 32 * 2];

/** @ghidraAddress USA: 0x8012bbe0 */
extern u8 g_abWeaponImpactAlphaFrames[5][32 * 32 / 2];

/** @ghidraAddress USA: 0x8009da78 */
extern const f32 g_flWeaponBurstRadialScale;

/** @ghidraAddress USA: 0x8009da80 */
extern const f64 g_dWeaponImpactFlashActive;

/** @ghidraAddress USA: 0x8011a538 */
extern Gfx g_adWeaponLauncherLeftCover[];

/** @ghidraAddress USA: 0x8011a7c8 */
extern Gfx g_adWeaponLauncherRightCover[];

/** @ghidraAddress USA: 0x8011aca8 */
extern Gfx g_adWeaponLauncherBase[];

/** @ghidraAddress USA: 0x8011a0f0 */
extern Gfx g_adWeaponLauncherSlot[];

/** @ghidraAddress USA: 0x8011aa68 */
extern Gfx g_adWeaponLauncherHousing[];

/** @ghidraAddress USA: 0x8011afb8 */
extern Gfx g_adWeaponLauncherCoverEffect[];

/** @ghidraAddress USA: 0x8011aed8 */
extern Gfx g_adWeaponLauncherCoverDetail[];

/** @ghidraAddress USA: 0x8012b9e0 */
extern u8 g_abWeaponLauncherCoverTexture[];

/** @ghidraAddress USA: 0x8009da88 */
extern const f64 g_dWeaponLauncherRowAngleStep;

/** @ghidraAddress USA: 0x8009da90 */
extern const f32 g_flWeaponLauncherLeftCoverPivotZ;

/** @ghidraAddress USA: 0x8009da94 */
extern const f32 g_flWeaponLauncherRightCoverPivotZ;

/** @ghidraAddress USA: 0x8009da98 */
extern const f32 g_flWeaponLauncherOddSlotPivotZ;

/** @ghidraAddress USA: 0x8009da9c */
extern const f32 g_flWeaponLauncherEvenSlotPivotZ;

/** @ghidraAddress USA: 0x8009daa0 */
extern const f32 g_flWeaponLauncherGlowAimOffset;

/** @ghidraAddress USA: 0x8009daa4 */
extern const f32 g_flWeaponLauncherGlowGravityOffset;

/** @ghidraAddress USA: 0x8009daa8 */
extern const f32 g_flWeaponLauncherGlowScale;

/** @ghidraAddress USA: 0x8009daac */
extern const f32 g_flWeaponLauncherLeftCoverAlphaScale;

/** @ghidraAddress USA: 0x8009dab8 */
extern const f64 g_dWeaponLauncherLeftCoverHeightScale;

/** @ghidraAddress USA: 0x8009dac0 */
extern const f32 g_flWeaponLauncherLeftCoverWidthScale;

/** @ghidraAddress USA: 0x8009dac8 */
extern const f64 g_dWeaponLauncherLeftCoverEffectY;

/** @ghidraAddress USA: 0x8009dad0 */
extern const f32 g_flWeaponLauncherLeftCoverEffectZ;

/** @ghidraAddress USA: 0x8009dad4 */
extern const f32 g_flWeaponLauncherRightCoverAlphaScale;

/** @ghidraAddress USA: 0x8009dae0 */
extern const f64 g_dWeaponLauncherRightCoverHeightScale;

/** @ghidraAddress USA: 0x8009dae8 */
extern const f32 g_flWeaponLauncherRightCoverWidthScale;

/** @ghidraAddress USA: 0x8009daf0 */
extern const f64 g_dWeaponLauncherRightCoverEffectY;

/** @ghidraAddress USA: 0x8009daf8 */
extern const f32 g_flWeaponLauncherRightCoverEffectZ;

/** @ghidraAddress USA: 0x8011dc40 */
extern Gfx g_adWeaponRotatingBody[];

/** @ghidraAddress USA: 0x8010a280 */
extern Gfx g_adWeaponRotatingReflectionSetup[];

/** @ghidraAddress USA: 0x8011de90 */
extern Gfx g_adWeaponRotatingSurface[];

/** @ghidraAddress USA: 0x8011df48 */
extern Gfx g_adWeaponRotatingDetail[];

/** @ghidraAddress USA: 0x8009db00 */
extern const f32 g_flWeaponRotatingGlowScale;

/** @ghidraAddress USA: 0x8009db04 */
extern const f32 g_flWeaponRotatingGlowZ;

/** @ghidraAddress USA: 0x8009db08 */
extern const f32 g_flWeaponRotatingNegativeGlowX;

/** @ghidraAddress USA: 0x8009db0c */
extern const f32 g_flWeaponRotatingPairGlowY;

/** @ghidraAddress USA: 0x8009db10 */
extern const f32 g_flWeaponRotatingPositiveGlowX;

/** @ghidraAddress USA: 0x8009db14 */
extern const f32 g_flWeaponRotatingLowIndicatorY;

/** @ghidraAddress USA: 0x8009db18 */
extern const f32 g_flWeaponRotatingHighIndicatorY;

/** @ghidraAddress USA: 0x8009db1c */
extern const f32 g_flWeaponRotatingNegativeIndicatorX;

/** @ghidraAddress USA: 0x8009db20 */
extern const f32 g_flWeaponRotatingPositiveIndicatorX;

/** @ghidraAddress USA: 0x8011c7a8 */
extern Gfx g_adWeaponHingedBody[];

/** @ghidraAddress USA: 0x8011ca28 */
extern Gfx g_adWeaponHingedYawMount[];

/** @ghidraAddress USA: 0x8011cc00 */
extern Gfx g_adWeaponHingedBase[];

/** @ghidraAddress USA: 0x8011ce00 */
extern Gfx g_adWeaponHingedTip[];

/** @ghidraAddress USA: 0x8011d0b8 */
extern Gfx g_adWeaponHingedAttachment[];

/** @ghidraAddress USA: 0x8011d2d0 */
extern Gfx g_adWeaponHingedAttachmentDetail[];

/** @ghidraAddress USA: 0x8009db24 */
extern const f32 g_flWeaponHingedRootScale;

/** @ghidraAddress USA: 0x8009db28 */
extern const f32 g_flWeaponHingedBasePivotZ;

/** @ghidraAddress USA: 0x8009db2c */
extern const f32 g_flWeaponHingedAttachmentScale;

/** @ghidraAddress USA: 0x8009db30 */
extern const f32 g_flWeaponHingedAttachmentPivotZ;

/** @ghidraAddress USA: 0x8009db34 */
extern const f32 g_flWeaponHingedGlowScale;

/** @ghidraAddress USA: 0x8011e5d0 */
extern Gfx g_adWeaponMovingGlowBody[];

/** @ghidraAddress USA: 0x8009db38 */
extern const f32 g_flWeaponMovingGlowScale;

/** @ghidraAddress USA: 0x8011f1e8 */
extern Gfx g_adWeaponCounterRotatingFirstBody[];

/** @ghidraAddress USA: 0x8011f4c8 */
extern Gfx g_adWeaponCounterRotatingSecondBody[];

/** @ghidraAddress USA: 0x8009db3c */
extern const f32 g_flWeaponCounterRotatingGlowScale;

/** @ghidraAddress USA: 0x8011fe10 */
extern Gfx g_adWeaponSpinningBody[];

/** @ghidraAddress USA: 0x80120008 */
extern Gfx g_adWeaponSpinningRotor[];

/** @ghidraAddress USA: 0x8010b1c0 */
extern Gfx g_adWeaponSpinningFlashQuad[];

/** @ghidraAddress USA: 0x8012ede0 */
extern u8 g_abWeaponSpinningColorFrames[5][32 * 32 * 2];

/** @ghidraAddress USA: 0x8009db40 */
extern const f32 g_flWeaponSpinningPivotZ;

/** @ghidraAddress USA: 0x80121d88 */
extern Gfx g_adWeaponFadingBody[];

/** @ghidraAddress USA: 0x80121f70 */
extern Gfx g_adWeaponFadingRotor[];

/** @ghidraAddress USA: 0x801221e8 */
extern Gfx g_adWeaponFadingRotorDetail[];

/** @ghidraAddress USA: 0x80109f10 */
extern Vtx g_avWeaponFadingGlowVertices[8];

/** @ghidraAddress USA: 0x8009db44 */
extern const f32 g_flWeaponFadingGlowScale;

/** @ghidraAddress USA: 0x8009db48 */
extern const f32 g_flWeaponFadingGlowX;

/** @ghidraAddress USA: 0x8009db4c */
extern const f32 g_flWeaponFadingGlowY;

/** @ghidraAddress USA: 0x8009db50 */
extern const f32 g_flWeaponFadingGlowZ;

/** @ghidraAddress USA: 0x80120c78 */
extern Gfx g_adWeaponRotatingBeamBody[];

/** @ghidraAddress USA: 0x80120f08 */
extern Gfx g_adWeaponRotatingBeamCenter[];

/** @ghidraAddress USA: 0x801211c8 */
extern Gfx g_adWeaponRotatingBeamBase[];

/** @ghidraAddress USA: 0x80121358 */
extern Gfx g_adWeaponRotatingBeamTip[];

/** @ghidraAddress USA: 0x8009db54 */
extern const f32 g_flWeaponRotatingBeamBaseY;

/** @ghidraAddress USA: 0x8009db58 */
extern const f32 g_flWeaponRotatingBeamBaseZ;

/** @ghidraAddress USA: 0x8009db5c */
extern const f32 g_flWeaponRotatingBeamTipZ;

/** @ghidraAddress USA: 0x8009db60 */
extern const f32 g_flWeaponRotatingBeamGlowScale;

/** @ghidraAddress USA: 0x8009db68 */
extern const f64 g_dWeaponRotatingBeamCenterGlowY;

/** @ghidraAddress USA: 0x8005493c */
extern void BuildClockwiseEulerZYXRotationMatrix(f32 matrix[4][4], f32 x, f32 y, f32 z);

/** @ghidraAddress USA: 0x80054b18 */
extern void BuildTranslationMatrixF(f32 matrix[4][4], f32 x, f32 y, f32 z);

/** @ghidraAddress USA: 0x800546b0 */
extern void NormalizeVectorComponentsOrZero(f32 *x, f32 *y, f32 *z);

/** @ghidraAddress USA: 0x800560bc */
extern void BuildDirectionUpOrientationMatrixF(
    f32 matrix[4][4], f32 directionX, f32 directionY, f32 directionZ, f32 upX, f32 upY, f32 upZ);

/** @ghidraAddress USA: 0x800c93a4 */
void RenderRacerWeaponController(WeaponRenderCameraCandidate *camera,
                                 RenderableSceneObjectCandidate *object,
                                 s32 bufferIndex);

#endif
