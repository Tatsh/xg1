#ifndef XG1_N64_CHEATLABEL_H
#define XG1_N64_CHEATLABEL_H

/**
 * @file
 * Cheat-code name table and the renderer of the animated label for an unlocked cheat.
 */

#include "common/animationorientation.h"

/** Dimensions of the ROM cheat-name pointer table. */
enum {
    CHEAT_CODE_NAME_COUNT = 16 /*!< Nonnull names before the final null pointer. */
};

/** Byte-string names for sixteen cheat codes, followed by a null pointer.
 * Original names are immutable, nonempty ASCII strings of at most eight bytes.
 * Pointers are indexed by the selected cheat code before byte-to-code-unit widening.
 * @ghidraAddress USA: 0x8010c45c
 */
extern const char *g_adCheatCodeNames[CHEAT_CODE_NAME_COUNT + 1];

/** Cheat-code index zero through fifteen selected for the result-notification presentation.
 * The notification initialiser copies the unlocked cheat index when selecting model eleven.
 * @ghidraAddress USA: 0x8010dbcc
 */
extern s32 g_nSceneAnimationCheatCodeIndex;
/** Styled-text commands for alignment, font height, primary/secondary colour, region, and text.
 * @ghidraAddress USA: 0x8009ed98
 */
extern const char g_szCheatCodeLabelFormat[8];
/** Uniform label transform scale, the stored single-precision representation of 1.2.
 * @ghidraAddress USA: 0x8009eda0
 */
extern const f32 g_flCheatCodeLabelScale;

/** Render the selected cheat-code name on an animated model transform.
 * Reserve a matrix before applying the slot's model transform. The transform helper reserves
 * another matrix even when culling rejects the slot. Rejection returns without label commands.
 * Otherwise, rotate the reserved matrix by pitch ninety and yaw 180 degrees at scale 1.2, then
 * multiply the current modelview matrix without a push. Render localised text 203 with the
 * selected byte name widened as unsigned code units into a sixteen-element stack buffer.
 * Restore pipeline synchronisation, two-cycle rendering, back-face culling, fog, lighting,
 * and half-scale texturing after the font pass. Restoration assigns fixed states rather than
 * restoring their incoming values. Matrix selection precedes all nested services.
 * @param slot Complete animation slot forwarded unchanged to the model-transform helper.
 * @pre The slot satisfies ApplySceneAnimationModelTransform. The selected cheat-name pointer
 * is nonnull and its terminated byte string has at most fifteen characters. Matrix, command,
 * font, localisation, and substitution storage are initialised and have sufficient capacity.
 * Helper calls preserve allocated storage. Viewport bank is zero or one; matrix count has room
 * for both reservations, including culling. Rendering and substitution are serialised.
 * @ghidraAddress USA: 0x800f99f8
 */
void RenderAnimatedCheatCodeLabel(SceneAnimationSlot *slot);

#endif
