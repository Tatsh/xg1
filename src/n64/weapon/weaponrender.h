#ifndef XG1_N64_WEAPONRENDER_H
#define XG1_N64_WEAPONRENDER_H

#include "common/interpolate.h"
#include "n64/graphics/matrix.h"
#include "n64/weapon/weaponrender_types.h"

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

/** @ghidraAddress USA: 0x80115fb8 */
extern Gfx g_adWeaponTwinBody[];

/** @ghidraAddress USA: 0x8010a150 */
extern Gfx g_adWeaponTwinBeamSetup[];

/** @ghidraAddress USA: 0x80116500 */
extern Gfx g_adWeaponTwinBeam[];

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

/** @ghidraAddress USA: 0x8011dc40 */
extern Gfx g_adWeaponRotatingBody[];

/** @ghidraAddress USA: 0x8010a280 */
extern Gfx g_adWeaponRotatingReflectionSetup[];

/** @ghidraAddress USA: 0x8011de90 */
extern Gfx g_adWeaponRotatingSurface[];

/** @ghidraAddress USA: 0x8011df48 */
extern Gfx g_adWeaponRotatingDetail[];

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

/** @ghidraAddress USA: 0x8011e5d0 */
extern Gfx g_adWeaponMovingGlowBody[];

/** @ghidraAddress USA: 0x8011f1e8 */
extern Gfx g_adWeaponCounterRotatingFirstBody[];

/** @ghidraAddress USA: 0x8011f4c8 */
extern Gfx g_adWeaponCounterRotatingSecondBody[];

/** @ghidraAddress USA: 0x8011fe10 */
extern Gfx g_adWeaponSpinningBody[];

/** @ghidraAddress USA: 0x80120008 */
extern Gfx g_adWeaponSpinningRotor[];

/** @ghidraAddress USA: 0x8010b1c0 */
extern Gfx g_adWeaponSpinningFlashQuad[];

/** @ghidraAddress USA: 0x8012ede0 */
extern u8 g_abWeaponSpinningColorFrames[5][32 * 32 * 2];

/** @ghidraAddress USA: 0x80121d88 */
extern Gfx g_adWeaponFadingBody[];

/** @ghidraAddress USA: 0x80121f70 */
extern Gfx g_adWeaponFadingRotor[];

/** @ghidraAddress USA: 0x801221e8 */
extern Gfx g_adWeaponFadingRotorDetail[];

/** @ghidraAddress USA: 0x80109f10 */
extern Vtx g_avWeaponFadingGlowVertices[8];

/** @ghidraAddress USA: 0x80120c78 */
extern Gfx g_adWeaponRotatingBeamBody[];

/** @ghidraAddress USA: 0x80120f08 */
extern Gfx g_adWeaponRotatingBeamCenter[];

/** @ghidraAddress USA: 0x801211c8 */
extern Gfx g_adWeaponRotatingBeamBase[];

/** @ghidraAddress USA: 0x80121358 */
extern Gfx g_adWeaponRotatingBeamTip[];

/** @ghidraAddress USA: 0x800c93a4 */
void RenderRacerWeaponController(WeaponRenderCameraCandidate *camera,
                                 RenderableSceneObjectCandidate *object,
                                 s32 bufferIndex);

#endif
