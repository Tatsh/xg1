#ifndef XG1_N64_RACERIMPACTRENDER_H
#define XG1_N64_RACERIMPACTRENDER_H

/**
 * @file
 * Display lists, textures, and the renderer of the racer impact flash and surrounding field.
 */

#include "n64/effect/racerimpact.h"
#include "n64/graphics/matrix.h"
#include "n64/results/presentation.h"
#include "n64/runtime/graphicsmemory.h"

/** Width and height, in texels, of the four-bit intensity impact texture. */
#define RACER_IMPACT_TEXTURE_SIZE 32
/** Texture wrap mask for the 32-texel impact texture. */
#define RACER_IMPACT_TEXTURE_MASK 5
/** Width, in texels, of the secondary impact texture window. */
#define RACER_IMPACT_DETAIL_WIDTH 64
/** Height, in texels, of the secondary impact texture window. */
#define RACER_IMPACT_DETAIL_HEIGHT 3
/** Tile descriptor used for the secondary impact and field texture window. */
#define RACER_IMPACT_DETAIL_TILE 1
/**
 * Double-precision displacement applied when reflection eye and up vectors compare equal.
 * @ghidraAddress USA: 0x8009c2c0
 */
#define RACER_IMPACT_REFLECTION_INSET 0.1

/**
 * Configure the common transform and reflection rendering state.
 * The complete display list has 15 commands, including its terminator.
 * @ghidraAddress USA: 0x80107368
 */
extern Gfx g_adRacerImpactTransformSetup[15];
/**
 * Configure the health-coloured impact flash before loading its intensity texture.
 * The complete display list has ten commands, including its terminator.
 * @ghidraAddress USA: 0x801073e0
 */
extern Gfx g_adRacerImpactFlashSetup[10];
/**
 * Draw the shared reflective impact and field mesh.
 * The complete display list has 66 commands, including its terminator.
 * @ghidraAddress USA: 0x801484e0
 */
extern Gfx g_adRacerImpactFieldMesh[66];
/**
 * Health-indexed four-byte colour records; rendering consumes their first three bytes.
 * The renderer truncates health to a signed integer without checking the index.
 * The complete allocation extent remains unverified.
 * @ghidraAddress USA: 0x801486f0
 */
extern u8 g_aabRacerImpactHealthColors[][4];
/**
 * Packed four-bit intensity texels for a 32 by 32 impact flash.
 * @ghidraAddress USA: 0x80148988
 */
extern u8 g_abRacerImpactFlashTexture[RACER_IMPACT_TEXTURE_SIZE * RACER_IMPACT_TEXTURE_SIZE / 2];

/**
 * Build an alternate display list for a racer's impact flash or surrounding field.
 *
 * Rebuild cached orientation and scale once per render frame. Every call emits an end
 * command, including idle effects. Phase seven also draws an independently scaled field.
 *
 * @param camera Valid camera whose eye position supplies the world translation origin.
 * @param effect Valid impact effect with an associated racer and initialised scale vectors.
 * @param bufferIndex Double-buffer bank, either zero or one.
 * @pre The alternate display-list cursor and scene-matrix buffer have sufficient free space.
 * @pre Active flash phases have a health value whose truncated index exists in the colour table.
 * @ghidraAddress USA: 0x800b43d8
 */
void RenderRacerImpactAndAreaField(RacerCameraState *camera,
                                   RacerImpactEffectCandidate *effect,
                                   s32 bufferIndex);

#endif
