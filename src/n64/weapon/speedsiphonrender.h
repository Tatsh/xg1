#ifndef XG1_N64_SPEEDSIPHONRENDER_H
#define XG1_N64_SPEEDSIPHONRENDER_H

/**
 * @file
 * Display lists, texture-coordinate constants, and the renderer of the racer speed-siphon beam.
 */

#include "n64/runtime/graphicsmemory.h"
#include "n64/weapon/speedsiphon.h"

/** Fixed display-list dimensions and texture-coordinate ranges. */
enum {
    SPEED_SIPHON_SETUP_COMMANDS = 12,    /*!< Common material commands including the terminator. */
    SPEED_SIPHON_TEXTURE_COMMANDS = 8,   /*!< Commands in each body or core texture list. */
    SPEED_SIPHON_MESH_COMMANDS = 54,     /*!< Commands in the shared beam geometry list. */
    SPEED_SIPHON_TEXTURE_SIZE = 32,      /*!< Width and height of both intensity textures. */
    SPEED_SIPHON_RANDOM_SCROLL = 128,    /*!< Exclusive bound for the first tile's random S. */
    SPEED_SIPHON_TEXTURE_S_SCALE = 32768 /*!< Fixed half-scale texture S value. */
};

/** Fixed local muzzle offset transformed through the owner's weapon direction and up vector.
 * @ghidraAddress USA: 0x8009efac
 */
extern const f32 g_adSpeedSiphonMuzzleOffset[3];
/** Length multiplier before narrowing the double product to the texture interpolation weight.
 * @ghidraAddress USA: 0x8009efb8
 */
extern const f64 g_dSpeedSiphonTextureWeightScale;
/** Texture T scale at interpolation weight zero, 2048 in unsigned fractional units.
 * @ghidraAddress USA: 0x8009efc0
 */
extern const f32 g_flSpeedSiphonTextureStart;
/** Texture T scale at interpolation weight 4096, 32768 in unsigned fractional units.
 * @ghidraAddress USA: 0x8009efc4
 */
extern const f32 g_flSpeedSiphonTextureEnd;
/** Shared render mode, combine mode, geometry mode, and texture-filter setup.
 * @ghidraAddress USA: 0x8010dee8
 */
extern Gfx g_adSpeedSiphonSetup[SPEED_SIPHON_SETUP_COMMANDS];
/** Body intensity-texture load and tile setup, including its end marker.
 * @ghidraAddress USA: 0x8010df48
 */
extern Gfx g_adSpeedSiphonBodyTexture[SPEED_SIPHON_TEXTURE_COMMANDS];
/** Core intensity-texture load and tile setup, including its end marker.
 * @ghidraAddress USA: 0x8010df88
 */
extern Gfx g_adSpeedSiphonCoreTexture[SPEED_SIPHON_TEXTURE_COMMANDS];
/** Shared beam mesh, drawn once at body width and again at half width.
 * @ghidraAddress USA: 0x8014d6d0
 */
extern Gfx g_adSpeedSiphonMesh[SPEED_SIPHON_MESH_COMMANDS];

/** Generate a two-pass speed-siphon display list and two scene matrices.
 * The controller aim and up vectors orient the fixed muzzle offset. Beam direction, width, and
 * length then establish the body transform, translated by origin minus camera eye plus the
 * transformed offset. The core halves local X/Y while preserving Z scale and world translation.
 * Each packed matrix is followed by a fresh matrix-count/buffer read for its load command.
 * Texture T scale uses a mixed-precision interpolation weighted by beam length times 100; the
 * unsigned result narrows to sixteen bits. Body scrolling combines random S with the second
 * texture offset; core scrolling uses the first texture offset as S and zero T. Both tile ranges
 * end at texel 31. Body primitive RGBA is (0,255,64,160); core RGBA is (128,255,255,192).
 * The final matrix, material, tile, texture scale, and primitive colour remain configured.
 * @param camera Readable eye position in world coordinates.
 * @param beam Writable effect prefix with valid owner and weapon controller.
 * @param bufferIndex Scene matrix bank, zero or one.
 * @pre Direction/up vectors are nondegenerate. Matrix elements fit signed 16.16 packing.
 * The alternate arena has room for thirteen commands, and two scene matrix slots are free.
 * Interpolated texture scale is finite and convertible to unsigned 32 bits.
 * @ghidraAddress USA: 0x800fdfb8
 */
void RenderRacerSpeedSiphonBeam(RacerCameraState *camera,
                                RacerSpeedSiphonBeamPrefix *beam,
                                s32 bufferIndex);

#endif
