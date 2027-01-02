#ifndef XG1_N64_EXPANDINGFLASH_H
#define XG1_N64_EXPANDINGFLASH_H

/**
 * @file
 * Expanding racer flash effect, its constants and display lists, and its construction, update,
 * and render routines.
 */

#include "n64/race/camera.h"
#include "n64/runtime/graphicsmemory.h"

/** Racer state referenced by the flash effect without accessing its fields here. */
struct RacerPhysicsStateCandidate;

/** View of an expanding flash effect through its render callback.
 * The intervening combat-pool storage is not yet reconstructed; do not allocate,
 * copy, or stride objects using this prefix.
 */
typedef struct ExpandingRacerFlashPrefix {
    f32 scale;           /*!< Equal scale applied to all three matrix axes. */
    f32 fadeWeight;      /*!< Expansion phase, truncated to a fixed-12 fade weight. */
    s32 remainingFrames; /*!< Lifetime assigned by the constructor. */
    void *owner; /*!< Racer whose gravity orients the flash and who is excluded from the screen
                    flash. */
    u8 poolStorage[0x238]; /*!< Unreconstructed combat-pool state through offset 0x247. */
    f32 position[3];       /*!< World-space flash centre at offset 0x248. */
    Gfx *displayListStart; /*!< First emitted command at offset 0x254. */
    u16 renderFlags;       /*!< Combat pool visibility flags at offset 0x258. */
    s16 poolKind;          /*!< Effect kind assigned by the pool allocator. */
    void *next;            /*!< Active or free combat-effect successor. */
    void (*update)(struct ExpandingRacerFlashPrefix *, void *); /*!< Per-frame update callback. */
    void (*render)(RacerCameraState *,
                   struct ExpandingRacerFlashPrefix *,
                   s32); /*!< Render callback. */
} ExpandingRacerFlashPrefix;

/** Maximum primitive colour and initial fade value. */
enum {
    EXPANDING_FLASH_COLOR_MAXIMUM = 255,  /*!< Maximum primitive colour component. */
    EXPANDING_FLASH_POOL_KIND = 1,        /*!< Combat pool kind assigned to this effect. */
    EXPANDING_FLASH_RENDER_FLAGS = 1,     /*!< Enable ordinary effect rendering. */
    EXPANDING_FLASH_LIFETIME_FRAMES = 100 /*!< Initial effect lifetime. */
};

/** Initial flash scale, 1.0f. @ghidraAddress USA: 0x8009ea70 */
extern const f32 g_flExpandingFlashInitialScale;

/** Allocate an expanding racer flash at a world-space position.
 * @param racer Racer excluded from the flash's radial effect.
 * @param position Readable three-component flash centre.
 * @pre The combat-effect pool is initialised.
 * @ghidraAddress USA: 0x800f4c1c
 */
void CreateExpandingRacerFlashEffect(struct RacerPhysicsStateCandidate *racer, f32 position[3]);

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
