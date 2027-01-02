#ifndef XG1_N64_LAYEREDIMAGE_H
#define XG1_N64_LAYEREDIMAGE_H

/**
 * @file
 * The presentation artwork drawn from a sprite atlas as a black shadow layer and an RGBA layer.
 */

#include "n64/graphics/sprite.h"
#include "n64/scene/animationtransform.h"

/** Decoded sprite atlas for frame-zero layered presentation artwork.
 * Presentation selections zero and two load resource 27; other selections preserve the
 * pointer. Rendering rereads the pointer separately for the black and RGBA layers.
 * @ghidraAddress USA: 0x8017ac44
 */
extern SpriteFrame *g_pSceneAnimationLayeredAtlas;

/**
 * Render frame zero of the presentation atlas as offset black and RGBA layers.
 * Reserve a scene matrix before applying the slot's model transform. Rejection preserves
 * that reservation and returns without local drawing. On success rotate the cached matrix
 * by roll zero, pitch ninety, and yaw 180 degrees, then multiply the modelview without a
 * push. Draw a black layer at quarter-pixel origin (16,-84), alpha 192, and scale 1.75,
 * then explicitly flush the quad batch. Draw an RGBA layer at quarter-pixel origin (0,-96)
 * with the same scale. The sprite helper flushes each layer internally; the extra explicit
 * flush repeats that operation after the first layer. End sprite rendering and assign
 * two-cycle mode, back-face culling, fog, lighting, and half-scale texturing; these assignments
 * do not restore incoming state.
 * @param slot Readable complete animation slot forwarded unchanged to the transform helper.
 * @pre The slot satisfies ApplySceneAnimationModelTransform. Matrix storage has room for
 * both reservations, including culling, and the viewport matrix bank is zero or one.
 * Sprite atlas frame zero, command storage, sprite state, and quad-batch storage are valid
 * and have sufficient capacity. Helpers preserve allocated storage. Rendering is serialised.
 * @ghidraAddress USA: 0x800f9798
 */
void RenderSceneAnimationLayeredImage(SceneAnimationSlot *slot);

#endif
