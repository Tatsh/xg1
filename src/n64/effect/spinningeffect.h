#ifndef XG1_SPINNINGEFFECT_H
#define XG1_SPINNINGEFFECT_H

/**
 * @file
 * Layout and per-frame advance of oriented spinning track effects.
 */

#include "n64/runtime/graphicsmemory.h"
#include "n64/scene/scene.h"

/**
 * Verified 164-byte spinning-effect allocation with an unfinished common scene word.
 * The inherited scene bytes at 0x08 and stored range at 0x24 remain unresolved.
 * Do not infer padding from their absence in the constructor and effect callbacks.
 */
typedef struct {
    SceneObject scene;     /*!< Scene callbacks and list linkage. */
    f32 position[3];       /*!< World-space centre at 0x10. */
    Gfx *displayListStart; /*!< First command of the most recent deferred list, at 0x1c. */
    u32 renderFlags;       /*!< Constructor enables deferred rendering and bypasses facing culls. */
    u8 unrecovered24[4];   /*!< Unfinished common scene word; not established padding. */
    f32 transform[4][4];   /*!< Cached scale, Z rotation, and direction/up transform at 0x28. */
    f32 direction[3];      /*!< Normalised construction direction at 0x68. */
    f32 upVector[3];       /*!< Construction direction rearranged to negative X, Z, Y. */
    f32 scale[3];          /*!< Equal constructor scales from direction length, at 0x80. */
    u32 texturePhase;      /*!< Unsigned S coordinate incremented once per update, at 0x8c. */
    u32 textureT;          /*!< T coordinate initialised to zero; renderer uses its low 12 bits. */
    f32 angle;             /*!< Z rotation in degrees, at 0x94. */
    f32 angleStep;         /*!< Degrees added per update, at 0x98. */
    u8 color[3];           /*!< Primitive red, green, and blue components, at 0x9c. */
    u32 cachedRenderFrame; /*!< Last frame whose transform was rebuilt, at 0xa0. */
} SpinningTrackEffect;

/**
 * Advance the effect angle and scrolling texture coordinate once.
 * @param object Writable effect; angle addition uses single precision and S wraps modulo 2^32.
 * @param previous Unused predecessor forwarded by scene traversal.
 * @ghidraAddress USA: 0x8010401c
 */
void AdvanceSpinningTrackEffect(SpinningTrackEffect *object, void *previous);

#endif
