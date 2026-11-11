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
