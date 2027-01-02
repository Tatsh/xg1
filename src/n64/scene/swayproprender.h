#ifndef XG1_N64_SWAYPROPRENDER_H
#define XG1_N64_SWAYPROPRENDER_H

/**
 * @file
 * Layout of swaying track props, their shared display lists, and their renderer.
 */

#include "n64/graphics/matrix.h"
#include "n64/runtime/graphicsmemory.h"
#include "n64/weapon/weaponrender_types.h"

/** Texture coordinates, setup extent, and rotating-mode angular rates. */
enum {
    SWAY_PROP_SETUP_COMMANDS = 13,    /*!< Commands including the material-list terminator. */
    SWAY_PROP_TEXTURE_SCALE = 0x8000, /*!< Texture coordinate scale in unsigned 0.16 units. */
    SWAY_PROP_ROTATION_PER_TICK = 2,  /*!< Y rotation degrees added per simulation tick. */
    SWAY_PROP_ROTATION_PER_PHASE = 55 /*!< Y rotation degrees added per creation sequence number. */
};

/** Sine phase advance per tick after single-precision tick conversion.
 * @ghidraAddress USA: 0x8009f230
 */
#define SWAY_PROP_PHASE_RATE 0.05
/** Lateral sine amplitude in world units.
 * @ghidraAddress USA: 0x8009f238
 */
#define SWAY_PROP_SWAY_AMPLITUDE 24.0f
/** Uniform scale in sine-driven mode.
 * @ghidraAddress USA: 0x8009f23c
 */
#define SWAY_PROP_SWAY_SCALE 1.0f
/** Double-precision coupling of axial direction to bending orientation.
 * @ghidraAddress USA: 0x8009f240
 */
#define SWAY_PROP_BEND_FACTOR 0.00390625
/** Uniform scale in rotating mode.
 * @ghidraAddress USA: 0x8009f248
 */
#define SWAY_PROP_ROTATING_SCALE 0.5f

/** Full 128-byte allocation; common scene-header storage remains unfinished. */
typedef struct {
    RenderableSceneObjectCandidate renderable; /*!< Scene callbacks, position, list, and flags. */
    u8 unrecoveredSceneHeaderTail[4]; /*!< Offset 0x24; no verified access classifies this word. */
    s32 phase;                        /*!< Creation sequence used as sine and rotation phase. */
    s32 swayEnabled;                  /*!< Nonzero selects bending; zero selects rotating mode. */
    f32 axialOffset;          /*!< Distance along axis from base position, in world units. */
    f32 axis[3];              /*!< Axial direction; sine-driven constructors double its length. */
    f32 direction[3];         /*!< Cross-product direction for orientation and bending. */
    f32 deflection[3];        /*!< Racer-induced translation used by rotating rendering. */
    RacerState *nearestRacer; /*!< Racer selected by the updater for proximity deflection. */
    Lights1 lighting;         /*!< Aligned ambient and single directional RSP light records. */
    SceneObject *flare;       /*!< Optional lens flare following the axial offset. */
    SceneObject *billboard;   /*!< Optional billboard following an adjusted axial offset. */
} SwayingTrackPropCandidate;

/** Shared lit-particle and prop material setup including its terminator.
 * @ghidraAddress USA: 0x8010e598
 */
extern Gfx g_adLitTrackPropSetup[SWAY_PROP_SETUP_COMMANDS];
/** Relocated prop geometry selected by scene-presentation resource loading.
 * @ghidraAddress USA: 0x801827d4
 */
extern Gfx *g_pSwayingTrackPropDisplayList;

/**
 * Render a lit, camera-relative prop with sine bending or rotation and deflection.
 * Consume one scene matrix pair slot before constructing the transform. Sine mode converts
 * ticks to single precision before double phase arithmetic and a single-precision sine.
 * Rotating mode uses integer tick/phase degrees followed by direction/up orientation.
 * Both paths subtract camera eye coordinates after offsets and emit eight graphics commands.
 * @param camera Readable camera with finite eye coordinates.
 * @param object Readable full prop allocation with finite orientation and displacement.
 * @param bufferIndex Matrix bank zero or one within the current scene matrix allocation.
 * @pre One matrix pair slot and eight command slots are available. Graphics resources,
 * matrix storage, and direction vectors are valid. Matrix elements fit signed 16.16 conversion.
 * Rotation arithmetic and the matrix-count increment fit signed 32 bits.
 * @ghidraAddress USA: 0x80103a6c
 */
void RenderSwayingTrackProp(const RacerCameraState *camera,
                            SwayingTrackPropCandidate *object,
                            s32 bufferIndex);

#endif
