#ifndef XG1_TEXTURESCROLL_H
#define XG1_TEXTURESCROLL_H

/**
 * @file
 * Layouts and texture-phase updates of scrolling decorations and scrolling track effects.
 */

#include "n64/weapon/weaponrender_types.h"

/** Decoration view with a verified 144-byte scene allocation extent.
 * The constructor initialises only the fields it writes. Other bytes
 * retain the values the scene allocator supplies; their semantic layout is unfinished.
 */
typedef struct {
    RenderableSceneObjectCandidate renderable; /*!< Verified scene prefix through flags at 0x20. */
    u8 unrecoveredDecorationState[92];         /*!< Unclassified bytes at 0x24 through 0x7f. */
    u32 firstPhase;               /*!< Wrapping S-coordinate phase for texture tile one at 0x80. */
    u32 secondPhase;              /*!< Wrapping T-coordinate phase for texture tile zero at 0x84. */
    u8 unrecoveredSubtypeWord[4]; /*!< Unclassified bytes at 0x88 through 0x8b. */
    u8 color[3]; /*!< Primitive RGB at 0x8c through 0x8e; final alignment byte is unclassified. */
} DecorationScroll;

/**
 * Incomplete track-effect view within the verified 64-byte allocation; not an allocation type.
 * Common scene storage, bytes 0x24..0x27, and the final two alignment bytes remain unclassified.
 */
typedef struct {
    RenderableSceneObjectCandidate renderable; /*!< Scene callbacks, position, list, and flags. */
    u8 unrecovered24[4]; /*!< Unclassified word at 0x24; not proven padding. */
    const Gfx *geometry; /*!< Descriptor-selected geometry list at 0x28. */
    u32 renderFrameSeed; /*!< Shared render frame minus one at creation; unread by this renderer. */
    u32 firstPhase;      /*!< Incrementing tile-zero T coordinate at 0x30; low twelve bits used. */
    u32 secondPhase;     /*!< Decrementing tile-one T coordinate at 0x34; low twelve bits used. */
    u8 primitiveColor[3];   /*!< Primitive RGB at 0x38; rendering supplies alpha 128. */
    u8 environmentColor[3]; /*!< Environment RGB at 0x3b; rendering supplies alpha 128. */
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
