#ifndef XG1_N64_WEAPONRENDER_H
#define XG1_N64_WEAPONRENDER_H

/**
 * @file
 * Display lists and textures of the weapon models mounted on racers, and the routine that draws a
 * racer's weapon controller.
 */

#include "common/interpolate.h"
#include "n64/graphics/matrix.h"
#include "n64/weapon/weaponrender_types.h"

/**
 * Body of the scaled articulated weapon model drawn for weapon type 29.
 *
 * @ghidraAddress USA: 0x8012a428
 */
extern Gfx g_adWeaponScaledArticulatedBody[];

/**
 * Base segment of the positive-side arm of weapon type 29.
 *
 * @ghidraAddress USA: 0x8012a668
 */
extern Gfx g_adWeaponScaledArticulatedPositiveBase[];

/**
 * Tip segment of the positive-side arm of weapon type 29.
 *
 * @ghidraAddress USA: 0x8012ab10
 */
extern Gfx g_adWeaponScaledArticulatedPositiveTip[];

/**
 * Base segment of the negative-side arm of weapon type 29.
 *
 * @ghidraAddress USA: 0x8012a8b8
 */
extern Gfx g_adWeaponScaledArticulatedNegativeBase[];

/**
 * Tip segment of the negative-side arm of weapon type 29.
 *
 * @ghidraAddress USA: 0x8012ac78
 */
extern Gfx g_adWeaponScaledArticulatedNegativeTip[];

/**
 * Fixed body of the aimed weapon model drawn for weapon type 28.
 *
 * @ghidraAddress USA: 0x80123d18
 */
extern Gfx g_adWeaponAimedFixedBody[];

/**
 * Aimed body of weapon type 28, drawn with the aiming matrix.
 *
 * @ghidraAddress USA: 0x80123958
 */
extern Gfx g_adWeaponAimedBody[];

/**
 * Base segment of the positive-side arm of weapon type 28.
 *
 * @ghidraAddress USA: 0x80124078
 */
extern Gfx g_adWeaponAimedPositiveBase[];

/**
 * Tip segment of the positive-side arm of weapon type 28.
 *
 * @ghidraAddress USA: 0x80124268
 */
extern Gfx g_adWeaponAimedPositiveTip[];

/**
 * Base segment of the negative-side arm of weapon type 28.
 *
 * @ghidraAddress USA: 0x80124450
 */
extern Gfx g_adWeaponAimedNegativeBase[];

/**
 * Tip segment of the negative-side arm of weapon type 28.
 *
 * @ghidraAddress USA: 0x80124640
 */
extern Gfx g_adWeaponAimedNegativeTip[];

/**
 * Render state set before the model of every weapon type.
 *
 * @ghidraAddress USA: 0x8010a010
 */
extern Gfx g_adWeaponRenderSetup[];

/**
 * Body of the articulated weapon model shared by weapon types 5 to 21.
 *
 * @ghidraAddress USA: 0x80114b40
 */
extern Gfx g_adWeaponArticulatedBody[];

/**
 * Base segment of the negative-side arm of weapon types 5 to 21.
 *
 * @ghidraAddress USA: 0x80114db8
 */
extern Gfx g_adWeaponNegativeBase[];

/**
 * Tip segment of the negative-side arm of weapon types 5 to 21.
 *
 * @ghidraAddress USA: 0x80114f50
 */
extern Gfx g_adWeaponNegativeTip[];

/**
 * Base segment of the positive-side arm of weapon types 5 to 21.
 *
 * @ghidraAddress USA: 0x801150c8
 */
extern Gfx g_adWeaponPositiveBase[];

/**
 * Tip segment of the positive-side arm of weapon types 5 to 21.
 *
 * @ghidraAddress USA: 0x801151f8
 */
extern Gfx g_adWeaponPositiveTip[];

/**
 * Render state set before the glow quads of a weapon model.
 *
 * @ghidraAddress USA: 0x8010a070
 */
extern Gfx g_adWeaponGlowSetup[];

/**
 * Textured quad drawn at each glow point of a weapon model.
 *
 * @ghidraAddress USA: 0x80109fd0
 */
extern Gfx g_adWeaponGlowQuad[];

/**
 * Body of the radial weapon model drawn for weapon types 0 and 30.
 *
 * @ghidraAddress USA: 0x80113578
 */
extern Gfx g_adWeaponRadialBody[];

/**
 * Base of the radial weapon model drawn for weapon types 0 and 30.
 *
 * @ghidraAddress USA: 0x80113768
 */
extern Gfx g_adWeaponRadialBase[];

/**
 * Arm of the radial weapon model, drawn three times with separate matrices.
 *
 * @ghidraAddress USA: 0x80113a00
 */
extern Gfx g_adWeaponRadialArm[];

/**
 * Attachment drawn on the radial model for weapon type 0.
 *
 * @ghidraAddress USA: 0x8014e950
 */
extern Gfx g_adWeaponDefaultAttachment[];

/**
 * Detail drawn after the attachment of weapon type 0.
 *
 * @ghidraAddress USA: 0x8014ec30
 */
extern Gfx g_adWeaponDefaultAttachmentDetail[];

/**
 * Reflection render state set before the attachment of weapon type 30.
 *
 * @ghidraAddress USA: 0x8010a1f0
 */
extern Gfx g_adWeaponReflectionSetup[];

/**
 * Reflective attachment drawn on the radial model for weapon type 30.
 *
 * @ghidraAddress USA: 0x80115788
 */
extern Gfx g_adWeaponReflectiveAttachment[];

/**
 * Quad drawn with the flare texture for weapon types 0, 30, and 4.
 *
 * @ghidraAddress USA: 0x80109ff0
 */
extern Gfx g_adWeaponFlareQuad[];

/**
 * Flare texture, 64 by 64 texels in intensity format.
 *
 * @ghidraAddress USA: 0x8012afe0
 */
extern u8 g_abWeaponFlareTexture[];

/**
 * Body of the twin weapon model of weapon type 4, drawn once for each side.
 *
 * @ghidraAddress USA: 0x80115fb8
 */
extern Gfx g_adWeaponTwinBody[];

/**
 * Render state set before the beams of weapon type 4.
 *
 * @ghidraAddress USA: 0x8010a150
 */
extern Gfx g_adWeaponTwinBeamSetup[];

/**
 * Beam drawn from each side of weapon type 4 while it fires.
 *
 * @ghidraAddress USA: 0x80116500
 */
extern Gfx g_adWeaponTwinBeam[];

/**
 * First of five burst models drawn twice each with random colours and rotations by weapon type 4.
 *
 * @ghidraAddress USA: 0x801170c8
 */
extern Gfx g_adWeaponBurstFirstModel[];

/**
 * Second burst model of weapon type 4.
 *
 * @ghidraAddress USA: 0x80117270
 */
extern Gfx g_adWeaponBurstSecondModel[];

/**
 * Third burst model of weapon type 4.
 *
 * @ghidraAddress USA: 0x80117488
 */
extern Gfx g_adWeaponBurstThirdModel[];

/**
 * Fourth burst model of weapon type 4.
 *
 * @ghidraAddress USA: 0x801176a0
 */
extern Gfx g_adWeaponBurstFourthModel[];

/**
 * Fifth burst model of weapon type 4.
 *
 * @ghidraAddress USA: 0x801177d8
 */
extern Gfx g_adWeaponBurstFifthModel[];

/**
 * Quad drawn at each beam impact of weapon type 4 with a random impact frame.
 *
 * @ghidraAddress USA: 0x8010b260
 */
extern Gfx g_adWeaponImpactQuad[];

/**
 * Five impact colour frames, each 32 by 32 texels in 16-bit RGBA.
 *
 * @ghidraAddress USA: 0x8012c5e0
 */
extern u8 g_abWeaponImpactColorFrames[5][32 * 32 * 2];

/**
 * Five impact masks, each 32 by 32 texels at four bits per texel, loaded as the second texture.
 *
 * @ghidraAddress USA: 0x8012bbe0
 */
extern u8 g_abWeaponImpactAlphaFrames[5][32 * 32 / 2];

/**
 * Left cover of the launcher model drawn for weapon types 22 to 25.
 *
 * @ghidraAddress USA: 0x8011a538
 */
extern Gfx g_adWeaponLauncherLeftCover[];

/**
 * Right cover of the launcher model drawn for weapon types 22 to 25.
 *
 * @ghidraAddress USA: 0x8011a7c8
 */
extern Gfx g_adWeaponLauncherRightCover[];

/**
 * Base of the launcher model drawn for weapon types 22 to 25.
 *
 * @ghidraAddress USA: 0x8011aca8
 */
extern Gfx g_adWeaponLauncherBase[];

/**
 * Launcher slot of weapon types 22 to 25, drawn for each of the eight slots with a state below 3.
 *
 * @ghidraAddress USA: 0x8011a0f0
 */
extern Gfx g_adWeaponLauncherSlot[];

/**
 * Housing of the launcher model drawn for weapon types 22 to 25.
 *
 * @ghidraAddress USA: 0x8011aa68
 */
extern Gfx g_adWeaponLauncherHousing[];

/**
 * Effect drawn over each launcher cover with the cover texture.
 *
 * @ghidraAddress USA: 0x8011afb8
 */
extern Gfx g_adWeaponLauncherCoverEffect[];

/**
 * Detail drawn after each launcher cover effect.
 *
 * @ghidraAddress USA: 0x8011aed8
 */
extern Gfx g_adWeaponLauncherCoverDetail[];

/**
 * Launcher cover texture, 32 by 32 texels in intensity format.
 *
 * @ghidraAddress USA: 0x8012b9e0
 */
extern u8 g_abWeaponLauncherCoverTexture[];

/**
 * Body of the rotating weapon model drawn for weapon types 31 and 32.
 *
 * @ghidraAddress USA: 0x8011dc40
 */
extern Gfx g_adWeaponRotatingBody[];

/**
 * Reflection render state set before the rotating surface.
 *
 * @ghidraAddress USA: 0x8010a280
 */
extern Gfx g_adWeaponRotatingReflectionSetup[];

/**
 * Reflective surface of the rotating weapon model.
 *
 * @ghidraAddress USA: 0x8011de90
 */
extern Gfx g_adWeaponRotatingSurface[];

/**
 * Detail drawn after the rotating surface.
 *
 * @ghidraAddress USA: 0x8011df48
 */
extern Gfx g_adWeaponRotatingDetail[];

/**
 * Body of the hinged weapon model drawn for weapon type 1.
 *
 * @ghidraAddress USA: 0x8011c7a8
 */
extern Gfx g_adWeaponHingedBody[];

/**
 * Yaw mount of the hinged weapon model.
 *
 * @ghidraAddress USA: 0x8011ca28
 */
extern Gfx g_adWeaponHingedYawMount[];

/**
 * Base segment of the hinged model, drawn once for each side.
 *
 * @ghidraAddress USA: 0x8011cc00
 */
extern Gfx g_adWeaponHingedBase[];

/**
 * Tip segment of the hinged model, drawn once for each side.
 *
 * @ghidraAddress USA: 0x8011ce00
 */
extern Gfx g_adWeaponHingedTip[];

/**
 * Attachment drawn at 1.3 times scale on the hinged model outside controller phases 4 and 5.
 *
 * @ghidraAddress USA: 0x8011d0b8
 */
extern Gfx g_adWeaponHingedAttachment[];

/**
 * Detail drawn after the hinged attachment.
 *
 * @ghidraAddress USA: 0x8011d2d0
 */
extern Gfx g_adWeaponHingedAttachmentDetail[];

/**
 * Body of the moving-glow weapon model drawn for weapon type 26.
 *
 * @ghidraAddress USA: 0x8011e5d0
 */
extern Gfx g_adWeaponMovingGlowBody[];

/**
 * First body of the counter-rotating weapon model drawn for weapon type 27.
 *
 * @ghidraAddress USA: 0x8011f1e8
 */
extern Gfx g_adWeaponCounterRotatingFirstBody[];

/**
 * Second body of weapon type 27, drawn with a separate rotation.
 *
 * @ghidraAddress USA: 0x8011f4c8
 */
extern Gfx g_adWeaponCounterRotatingSecondBody[];

/**
 * Body of the spinning weapon model drawn for weapon type 2.
 *
 * @ghidraAddress USA: 0x8011fe10
 */
extern Gfx g_adWeaponSpinningBody[];

/**
 * Rotor of the spinning weapon model.
 *
 * @ghidraAddress USA: 0x80120008
 */
extern Gfx g_adWeaponSpinningRotor[];

/**
 * Flash quad of the spinning weapon model, at the same address as the small shot mesh.
 *
 * @ghidraAddress USA: 0x8010b1c0
 */
extern Gfx g_adWeaponSpinningFlashQuad[];

/**
 * Five flash colour frames of weapon type 2, each 32 by 32 texels in 16-bit RGBA.
 *
 * @ghidraAddress USA: 0x8012ede0
 */
extern u8 g_abWeaponSpinningColorFrames[5][32 * 32 * 2];

/**
 * Body of the fading weapon model drawn for weapon type 33.
 *
 * @ghidraAddress USA: 0x80121d88
 */
extern Gfx g_adWeaponFadingBody[];

/**
 * Rotor of the fading weapon model.
 *
 * @ghidraAddress USA: 0x80121f70
 */
extern Gfx g_adWeaponFadingRotor[];

/**
 * Detail drawn after the fading rotor.
 *
 * @ghidraAddress USA: 0x801221e8
 */
extern Gfx g_adWeaponFadingRotorDetail[];

/**
 * Vertices of the two glow quads of weapon type 33, four for each quad.
 *
 * @ghidraAddress USA: 0x80109f10
 */
extern Vtx g_avWeaponFadingGlowVertices[8];

/**
 * Body of the rotating-beam weapon model drawn for weapon type 3.
 *
 * @ghidraAddress USA: 0x80120c78
 */
extern Gfx g_adWeaponRotatingBeamBody[];

/**
 * Centre piece of the rotating-beam model.
 *
 * @ghidraAddress USA: 0x80120f08
 */
extern Gfx g_adWeaponRotatingBeamCenter[];

/**
 * Base segment of the rotating-beam model, drawn three times.
 *
 * @ghidraAddress USA: 0x801211c8
 */
extern Gfx g_adWeaponRotatingBeamBase[];

/**
 * Tip segment of the rotating-beam model, drawn three times.
 *
 * @ghidraAddress USA: 0x80121358
 */
extern Gfx g_adWeaponRotatingBeamTip[];

/**
 * Draw the weapon model, glows, and effects of a racer's weapon controller.
 *
 * The routine skips the model when the camera is farther than its far clip distance plus 500 from
 * the racer on any axis, or when the controller phase is 0.
 *
 * @param camera The camera of the view being drawn.
 * @param object The weapon controller, as a renderable scene object.
 * @param bufferIndex The index of the matrix and light buffer of the current frame.
 * @ghidraAddress USA: 0x800c93a4
 */
void RenderRacerWeaponController(WeaponRenderCameraCandidate *camera,
                                 RenderableSceneObjectCandidate *object,
                                 s32 bufferIndex);

#endif
