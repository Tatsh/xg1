#ifndef XG1_N64_DRAFTS_EXPANDINGFLASH_H
#define XG1_N64_DRAFTS_EXPANDINGFLASH_H

#include "n64/camera.h"
#include "n64/graphicsmemory.h"

/** View of an expanding flash effect through its render-time display-list pointer.
 * The intervening combat-pool storage is not yet reconstructed; do not allocate,
 * copy, or stride objects using this prefix.
 */
typedef struct {
    f32 scale;             /*!< Equal scale applied to all three matrix axes. */
    f32 fadeWeight;        /*!< Expansion phase, truncated to a fixed-12 fade weight. */
    s32 remainingFrames;   /*!< Lifetime assigned by the constructor. */
    void *owner;           /*!< Racer associated with the screen flash. */
    u8 poolStorage[0x238]; /*!< Unreconstructed combat-pool state through offset 0x247. */
    f32 position[3];       /*!< World-space flash centre at offset 0x248. */
    Gfx *displayListStart; /*!< First emitted command at offset 0x254. */
} ExpandingRacerFlashPrefix;

/** Maximum primitive colour and initial fade value. */
enum { EXPANDING_FLASH_COLOR_MAXIMUM = 255 };

/** Fade-weight increment per update. @ghidraAddress USA: 0x8009ea74 */
extern const f32 g_flExpandingFlashFadeStep;
/** Fixed-12 fade-weight limit. @ghidraAddress USA: 0x8009ea78 */
extern const f32 g_flExpandingFlashFadeLimit;
/** Initial radius supplied to interpolation. @ghidraAddress USA: 0x8009ea7c */
extern const f32 g_flExpandingFlashInitialRadius;
/** Final radius supplied to interpolation. @ghidraAddress USA: 0x8009ea80 */
extern const f32 g_flExpandingFlashFinalRadius;

/** Screen-flash radius multiplier following the fade interpolation.
 * @ghidraAddress USA: 0x8009ea88
 */
extern const f64 g_dExpandingFlashScreenRadiusScale;

/**
 * Advance a flash effect, clamp its fade, and apply its growing radial screen flash.
 * The owner racer is excluded from the radial flash. The opposing gravity vector is
 * normalised as in the ROM even though the result is not used after that call.
 * @param effect Existing writable flash effect with a valid racer owner and position.
 * @param previous Previous active combat effect; unused by this callback.
 * @pre The effect pool and racer states are initialised.
 * @ghidraAddress USA: 0x800f4cb0
 */
void UpdateExpandingRacerFlashEffect(ExpandingRacerFlashPrefix *effect, void *previous);

/** Material display list for the expanding flash. @ghidraAddress USA: 0x8010d8d0 */
extern Gfx g_adExpandingRacerFlashMaterial[];
/** Geometry display list for the expanding flash. @ghidraAddress USA: 0x801156b0 */
extern Gfx g_adExpandingRacerFlashGeometry[];

/** Draw an expanding flash at its eye-relative position.
 * Records the generated list, allocates one scene matrix, sets white primitive
 * colour with fade alpha, draws the material and geometry, then ends the list.
 * @param camera Camera with a readable eye position.
 * @param effect Existing writable combat-pool effect with valid scale and position.
 * @param bufferIndex Scene matrix bank, zero or one.
 * @pre The matrix pool and alternate display-list cursor have room for one matrix
 * and four graphics commands. The fade weight fits the integer conversion.
 * @ghidraAddress USA: 0x800f4d90
 */
void RenderExpandingRacerFlashEffect(RacerCameraState *camera,
                                     ExpandingRacerFlashPrefix *effect,
                                     s32 bufferIndex);

#endif
