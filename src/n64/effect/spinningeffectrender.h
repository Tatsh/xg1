#ifndef XG1_N64_SPINNINGEFFECTRENDER_H
#define XG1_N64_SPINNINGEFFECTRENDER_H

/**
 * @file
 * Opacity ramp, material list, and the renderer of oriented spinning track effects.
 */

#include "n64/effect/spinningeffect.h"
#include "n64/weapon/weaponrender_types.h"

/** Opacity ramp and original material extent. */
enum {
    SPINNING_EFFECT_NEAR_DISTANCE = 512, /*!< Axial distances below this value are transparent. */
    SPINNING_EFFECT_FAR_DISTANCE = 1024, /*!< Axial distances at or above this value are opaque. */
    SPINNING_EFFECT_OPACITY_MAXIMUM = 255, /*!< Low eight-bit alpha used beyond the ramp. */
    SPINNING_EFFECT_SETUP_COMMANDS = 28 /*!< Material commands through the original terminator. */
};

/** Half an alpha unit per axial world unit within the distance ramp. */
#define SPINNING_EFFECT_OPACITY_SCALE 0.5f

/**
 * Two-texture spinning-effect material with 64 by 64 I4 images in tiles zero and one.
 * @ghidraAddress USA: 0x8010f608
 */
extern Gfx g_adSpinningTrackEffectSetup[SPINNING_EFFECT_SETUP_COMMANDS];

/**
 * Append an oriented, distance-faded spinning-effect list and one scene matrix.
 * Opacity uses the absolute dot product of direction and position minus camera eye. Distances
 * below 512 produce zero; the interval below 1024 truncates (distance minus 512) times one half;
 * larger distances produce 255. Only the low alpha byte is emitted. Transform rebuilding occurs
 * once per render frame and combines scale, Z rotation, and direction/up orientation. Camera
 * translation, matrix packing, and six graphics commands occur on every call, including alpha
 * zero. The cached frame is published before matrix helpers run.
 * @param camera Readable eye coordinates; the renderer does not write camera storage.
 * @param renderable Scene prefix of a writable full SpinningTrackEffect allocation.
 * @param bufferIndex Matrix bank, zero or one.
 * @pre Graphics storage has room for six commands and one scene matrix. Inputs and intermediate
 * matrix values are finite and permit signed fixed-point conversion. Scene matrix count has a
 * free slot. Camera, effect, matrix storage, and command storage do not overlap. Matrix services
 * run synchronously. Unfinished inherited storage and the word at 0x24 are preserved.
 * @ghidraAddress USA: 0x8010403c
 */
void RenderOrientedSpinningTrackEffect(const RacerCameraState *camera,
                                       RenderableSceneObjectCandidate *renderable,
                                       s32 bufferIndex);

#endif
