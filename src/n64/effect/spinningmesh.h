#ifndef XG1_N64_SPINNINGMESH_H
#define XG1_N64_SPINNINGMESH_H

/**
 * @file
 * Rendering of scene animation slots that draw the shared spinning mesh.
 */

#include "n64/scene/animationtransform.h"

/** Render a spinning mesh after applying the slot's model transform.
 * Reserve a matrix even if distance culling rejects the slot. On success rotate the
 * reserved matrix using the simulation tick, with roll, pitch, and yaw divided by
 * slot scale. Multiply it onto the modelview stack, enable lighting, set the render
 * and combine modes, then submit the shared rotating-model display list.
 * @param slot Readable complete spinning-mesh animation slot.
 * @pre Scale is finite and nonzero. Scene matrix storage has room for the reservation,
 * the viewport bank is valid, and graphics command storage has room for six commands
 * in addition to commands submitted by ApplySceneAnimationModelTransform.
 * @ghidraAddress USA: 0x800fa20c
 */
void RenderSceneAnimationSpinningMesh(SceneAnimationSlot *slot);

#endif
