#ifndef XG1_N64_ANIMATIONLIGHTING_H
#define XG1_N64_ANIMATIONLIGHTING_H

/**
 * @file
 * Light records, light sets, and application of scene animation lighting.
 */

#include "n64/libultra/include/gbi.h"

/** Intermediate record count, including ambient and seven directional lights. */
enum {
    SCENE_ANIMATION_LIGHT_RECORD_COUNT = NUMLIGHTS_7 + 1 /*!< Complete intermediate array. */
};

/** Six-byte intermediate light record in animation coordinates. */
typedef struct {
    s8 direction[3]; /*!< Signed XYZ components; ambient record zero ignores these bytes. */
    u8 color[3];     /*!< Red, green, and blue intensities, each zero through 255. */
} SceneAnimationRenderLight;

/** Intermediate records reset for each ordered render pass; record zero supplies ambient RGB.
 * @ghidraAddress USA: 0x8017ae68
 */
extern SceneAnimationRenderLight g_adSceneAnimationRenderLights[SCENE_ANIMATION_LIGHT_RECORD_COUNT];
/** Two contiguous RSP lighting banks selected from the current animation allocation.
 * @ghidraAddress USA: 0x8017ae60
 */
extern Lights7 *g_pSceneAnimationLightSets;
/** Nonzero after the intermediate lights have been copied and graphics commands submitted.
 * @ghidraAddress USA: 0x8017ae98
 */
extern s32 g_nSceneAnimationLightingApplied;
/** Animation coordinate-system selector; nonzero swaps lighting direction Y/Z components.
 * @ghidraAddress USA: 0x8010dbd4
 */
extern s32 g_nSceneAnimationWorldCoordinatesEnabled;

/** Copy intermediate animation lights into the current RSP bank and emit nine light commands.
 * Record zero supplies ambient RGB; records one through seven supply directional RGB and
 * direction bytes. Duplicate every RGB triplet into both hardware colour copies. A nonzero
 * world-coordinate mode swaps direction Y/Z; zero preserves XYZ. Preserve all hardware
 * padding and the other bank. Set the lighting-applied flag and emit seven-light count,
 * seven directional loads, and the ambient load, without an end marker.
 * @pre Lighting storage addresses two writable Lights7 banks and the selected bank is zero
 * or one. Eight intermediate records are readable. Command storage has room for nine Gfx
 * records. Command, light, intermediate, and global-state allocations do not overlap.
 * @ghidraAddress USA: 0x800f8a84
 */
void ApplySceneAnimationLighting(void);

#endif
