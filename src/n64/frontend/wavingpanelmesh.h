#ifndef XG1_WAVINGPANELMESH_H
#define XG1_WAVINGPANELMESH_H

/**
 * @file
 * Rendering of the waving artwork panel as a displaced, shaded vertex mesh.
 */

#include "n64/frontend/wavingartwork.h"

/**
 * Rebuild the vertex bank of the current viewport from the displacement history, then emit the
 * triangles of the 320 by 240 pixel mesh. Greater displacement moves a vertex right, down, and
 * forward and darkens its shade.
 * @param panel Waving artwork panel whose vertices, texture, and palette are used.
 * @param opacity Primitive alpha of the texture; values below 255 select a translucent mode.
 * @param depthTest Nonzero to compare and update depth, zero for no depth test.
 * @param alternate Nonzero to emit only vertices and triangles to the alternate display list,
 *     without render-mode, combiner, or texture commands.
 * @param decal Nonzero with depth testing and translucency for decal depth mode without depth
 *     update.
 * @ghidraAddress USA: 0x800fcf8c
 */
void RenderWavingPanelMesh(
    WavingArtworkPanel *panel, s32 opacity, s32 depthTest, s32 alternate, s32 decal);

#endif
