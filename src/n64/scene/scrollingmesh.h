#ifndef XG1_N64_SCROLLINGMESH_H
#define XG1_N64_SCROLLINGMESH_H

/**
 * @file
 * Shared images, the static display list, and the renderer of scene animation scrolling meshes.
 */

#include "common/animationorientation.h"
#include "gbi.h"

/** Static scrolling-mesh command extent. */
enum {
    SCROLLING_MESH_DISPLAY_COMMANDS = 11 /*!< Setup, four vertices, two triangles, and list end. */
};

/**
 * Decoded intensity images, or null when the presentation has no shared resources.
 * The renderer references two consecutive 512-byte, 32-by-32 I4 images when nonnull.
 * @ghidraAddress USA: 0x8017ac40
 */
extern u8 *g_pSceneAnimationScrollingImages;

/**
 * Scrolling-mesh render setup and four-vertex geometry, terminated by an end command.
 * Uses two texture inputs, environment alpha 32, and the vertices at 0x8010dc30.
 * @ghidraAddress USA: 0x8010dc70
 */
extern const Gfx g_adSceneAnimationScrollingMeshDisplayList[SCROLLING_MESH_DISPLAY_COMMANDS];

/**
 * Apply a slot transform and submit a coloured mesh with two optional intensity textures.
 * A rejected transform does not append commands here. Otherwise append pipe sync and slot RGBA.
 * When shared images are present, load two 32-by-32 I4 images into TMEM words 0 and 256.
 * Both wrap with five-bit masks; the second tile shifts T by the RDP encoding 12.
 * Its final tile bounds are frame and frame times eight modulo 4096 for the upper-left,
 * and zero for the lower-right. The frame counter uses the menu worker clock.
 * Always append the static mesh list after a successful transform, including when images
 * are null. Existing texture state then supplies the mesh. Emit 18 commands with images
 * or three without images, in addition to commands from the transform helper.
 * @param slot Complete writable kind-38 slot satisfying the transform helper requirements.
 * RGBA is sampled after the transform helper returns.
 * @pre Graphics command capacity includes helper output and up to 18 additional commands.
 * Nonnull image storage provides at least 1024 decoded bytes. Slot, image, globals, and
 * command allocations do not overlap. The static mesh list and its vertices are resident.
 * @ghidraAddress USA: 0x800faf2c
 */
void RenderSceneAnimationScrollingTextureMesh(SceneAnimationSlot *slot);

#endif
