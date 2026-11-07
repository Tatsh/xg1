#ifndef XG1_N64_DRAFTS_SCATTEREDTILE_H
#define XG1_N64_DRAFTS_SCATTEREDTILE_H

#include "n64/graphicsmemory.h"

/** Captured mixed-generator state used to reproduce a frame's scattered tile trajectories.
 * Preparation at 0x800ef69c copies the full generator state; each tile multiplies a coordinate
 * hash by the snapshot and passes only the low 32 bits to SeedMixed64RandomGenerator.
 * @ghidraAddress USA: 0x8017abf0
 */
extern u64 g_qwFramebufferScatterSeed;

/** Unit scale for the scattered tile model matrix.
 * @ghidraAddress USA: 0x8009e930
 */
extern const f32 g_flFramebufferScatterMatrixScale;

/** Scatter one captured framebuffer tile with deterministic rotation, depth, and fading.
 * Progress divided by 256 truncates towards zero and clamps to 0..255. Three quadratic motion
 * components and one linear yaw component use four random draws. The generator is reseeded for
 * every tile and its state after the fourth draw is retained. Vertices receive local positions
 * spanning 40 by 30 pixels and angle-dependent alpha; flags, texture coordinates, and RGB persist.
 * One scene matrix slot is allocated before random calls. Three commands load the modelview,
 * load four vertices, and draw triangles (0,2,1) and (0,3,2).
 * @param progress Transition progress in signed 16.16 units, normally 0..65536.
 * @param column Tile column, normally 0..7.
 * @param row Tile row, normally 0..7.
 * @param vertices Four writable Vtx records with valid existing texture coordinates and RGB.
 * @pre Graphics storage, the captured seed, projection, texture, and render material are valid.
 * The current matrix bank is zero or one, with one available scene slot. Command storage has
 * room for three entries. Coordinate-hash and tile-centre arithmetic fits signed 32 bits.
 * @ghidraAddress USA: 0x800f0260
 */
void RenderScatteredFramebufferTile(s32 progress, s32 column, s32 row, Vtx *vertices);

#endif
