#ifndef XG1_TEXTURESCROLL_H
#define XG1_TEXTURESCROLL_H

#include "n64/drafts/weaponrender_types.h"

/** Incomplete decoration view with a verified 144-byte scene allocation extent.
 * Common scene and subtype ranges remain unreconstructed. Do not allocate or initialise this
 * view as a replacement for the original constructor until those ranges are understood.
 */
typedef struct {
    RenderableSceneObjectCandidate renderable; /*!< Verified scene prefix through flags at 0x20. */
    u8 unrecoveredDecorationState[92];         /*!< Unclassified bytes at 0x24 through 0x7f. */
    u32 firstPhase;               /*!< Wrapping S-coordinate phase for texture tile one at 0x80. */
    u32 secondPhase;              /*!< Wrapping T-coordinate phase for texture tile zero at 0x84. */
    u8 unrecoveredSubtypeWord[4]; /*!< Unclassified bytes at 0x88 through 0x8b. */
    u8 color[3]; /*!< Primitive RGB at 0x8c through 0x8e; final alignment byte is unclassified. */
} DecorationScroll;

/** Incomplete track-effect view through its two scroll phases; not an allocation type. */
typedef struct {
    u8 unknown[0x30]; /*!< Unreconstructed prefix at offsets zero through 0x2f. */
    u32 firstPhase;   /*!< Wrapping phase incremented at offset 0x30. */
    u32 secondPhase;  /*!< Wrapping phase decremented at offset 0x34. */
} TrackEffectScroll;

/** Advance both decoration texture phases by one with unsigned wrapping.
 * @param object Writable existing decoration with both phase fields accessible.
 * @param previous Unused scene-list callback argument; may be null.
 * @ghidraAddress USA: 0x801043bc
 */
void AdvanceTwoLayerDecorationScroll(DecorationScroll *object, void *previous);

/** Increment the first track-effect phase and decrement the second with unsigned wrapping.
 * @param object Writable existing track effect with both phase fields accessible.
 * @param previous Unused scene-list callback argument; may be null.
 * @ghidraAddress USA: 0x80105994
 */
void AdvanceTrackEffectTextureScroll(TrackEffectScroll *object, void *previous);

#endif
