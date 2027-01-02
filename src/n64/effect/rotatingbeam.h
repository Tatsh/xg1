#ifndef XG1_N64_ROTATINGBEAM_H
#define XG1_N64_ROTATINGBEAM_H

/**
 * @file
 * Layout, display lists, and the renderer of the rotating collision beam.
 */

#include "common/random.h"
#include "n64/graphics/matrix.h"
#include "n64/race/camera.h"
#include "n64/runtime/graphicsmemory.h"
#include "n64/weapon/weaponrender.h"
#include "n64/weapon/weaponupdate.h"

/** Flare colour bounds and fixed opacity. */
enum {
    ROTATING_BEAM_RANDOM_RED_BOUND = 128, /*!< Exclusive bound before adding the red bias. */
    ROTATING_BEAM_RED_BIAS = 128,         /*!< Minimum red component of the endpoint flare. */
    ROTATING_BEAM_FLARE_ALPHA = 160       /*!< Fixed endpoint flare opacity. */
};

/**
 * Incomplete 600-byte prefix of a shared 624-byte combat-effect slot.
 * Constructor, updater, renderer, pool initialisation, allocation, and list traversal do not access
 * the ranges before 0x100 or from 0x184 through 0x247 for this subtype. Those shared subtype ranges
 * remain unrecovered; they are not padding. The common list/callback/sound suffix is omitted.
 * Do not allocate, copy, or stride complete pool slots with this prefix.
 */
typedef struct {
    u8 unrecoveredSharedPrefix[256]; /*!< Unrecovered shared subtype storage before orientation. */
    f32 orientation[4]
                   [4]; /*!< Surface-aligned orientation built from direction and negated normal. */
    f32 surfaceNormal[3]; /*!< Normalised negative collision normal established at construction. */
    f32 surfaceDirection[3]; /*!< Surface direction derived from the launching racer's frame. */
    f32 gravity[3];          /*!< Racer gravity vector copied for the terminal spinning blast. */
    s32 remainingFrames; /*!< Lifetime decremented before updates; exact zero requests removal. */
    s32 growthWeight; /*!< Fixed-twelve deployment weight, increased by sixteen and clamped to 4096.
                       */
    f32 radius; /*!< Current local endpoint distance, interpolated from zero to maximumRadius. */
    f32 maximumRadius; /*!< One third of the verified surface distance at construction. */
    f32 angle;         /*!< Current Y rotation in degrees, advanced by angularSpeed every update. */
    f32 angularSpeed;  /*!< Degrees per update, interpolated from twenty to five during growth. */
    f32 endpointScale; /*!< Uniform endpoint-flare scale, interpolated from one to 3.5. */
    f32 baseScale; /*!< Uniform base scale; initially one, increased by 0.1, and clamped to 2.5. */
    u8 unrecoveredSharedTail[196]; /*!< Unrecovered shared subtype storage at 0x184..0x247. */
    f32 position[3];  /*!< Surface collision point used as the beam's world-space origin. */
    Gfx *displayList; /*!< Start of the alternate beam and flare list for the current view. */
} RotatingCollisionBeamPrefix;

/**
 * Main-list base material, thirteen commands including its terminator.
 * @ghidraAddress USA: 0x8010dcc8
 */
extern Gfx g_adRotatingCollisionBeamBaseMaterial[13];
/**
 * Beam textures and quad, twenty-five commands including its terminator.
 * @ghidraAddress USA: 0x8010de20
 */
extern Gfx g_adRotatingCollisionBeamMesh[25];
/**
 * Endpoint flare geometry, six commands including a primitive-colour reset and terminator.
 * @ghidraAddress USA: 0x8010ddb0
 */
extern Gfx g_adRotatingCollisionBeamFlare[6];
/**
 * Local Y displacement of the rotating beam and its endpoint, equal to 28 world units.
 * @ghidraAddress USA: 0x8009ee78
 */
#define ROTATING_BEAM_HEIGHT 28.0f
/**
 * Double-precision local X mesh scale per unit radius, equal to 0.01.
 * @ghidraAddress USA: 0x8009ee80
 */
#define ROTATING_BEAM_RADIUS_SCALE 0.01
/**
 * Fixed local Z scale and fully deployed Y scale, equal to one.
 * @ghidraAddress USA: 0x8009ee88
 */
#define ROTATING_BEAM_THICKNESS 1.0f
/**
 * Initial local Y scale before deployment, equal to 0.1.
 * @ghidraAddress USA: 0x8009ee8c
 */
#define ROTATING_BEAM_INITIAL_THICKNESS 0.1f

/**
 * Draw the surface-aligned base and build the deferred rotating beam and endpoint-flare list.
 * Consume three scene matrices from the selected bank. The endpoint uses local (radius,28,0),
 * rotated by the beam angle and transformed by the scaled surface frame. Its flare faces the
 * camera's backward direction and up vector. Primitive red is random in 128..255, with green and
 * blue zero and opacity 160. Rendering mutates only displayList within the object prefix.
 * @param camera Readable eye, target, and up vectors defining a valid billboard frame.
 * @param object Writable prefix within a complete slot; remaining subtype storage is preserved.
 * @param bufferIndex Matrix bank, zero or one.
 * @pre Main and alternate command storage have room for three and seven commands, respectively.
 * The scene matrix pool has three free pairs. Matrix values are finite and fit signed 16.16.
 * @ghidraAddress USA: 0x800fc518
 */
void RenderRotatingCollisionBeam(RacerCameraState *camera,
                                 RotatingCollisionBeamPrefix *object,
                                 s32 bufferIndex);

#endif
