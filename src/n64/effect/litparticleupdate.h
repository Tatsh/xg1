#ifndef XG1_N64_LITPARTICLEUPDATE_H
#define XG1_N64_LITPARTICLEUPDATE_H

/**
 * @file
 * Layout, motion constants, and the per-frame update of lit track particle emitters.
 */

#include "n64/runtime/graphicsmemory.h"
#include "n64/weapon/weaponrender_types.h"

/** Slot count, age limit, and random sampling parameters. */
enum {
    LIT_PARTICLE_COUNT = 8,             /*!< Independent particle slots per emitter. */
    LIT_PARTICLE_LIFETIME = 96,         /*!< Age after which invisible particles expire. */
    LIT_PARTICLE_FIRST_BROAD_TRACK = 9, /*!< First track index without velocity smoothing. */
    LIT_PARTICLE_RANDOM_RANGE = 256,    /*!< Exclusive upper bound of each random draw. */
    LIT_PARTICLE_RANDOM_CENTER = 128,   /*!< Centre subtracted from jitter samples. */
    LIT_PARTICLE_SPAWN_THRESHOLD = 16   /*!< Samples below this value permit spawning. */
};

/** Complete 32-byte particle motion and visibility record. */
typedef struct {
    s32 age;         /*!< Positive active age; zero and negative values permit respawning. */
    f32 position[3]; /*!< World-space position, advanced before velocity smoothing. */
    f32 velocity[3]; /*!< Displacement per simulation update. */
    s32 wasVisible;  /*!< Renderer writes one after drawing, zero after distance rejection. */
} LitTrackParticle;

/** Full 352-byte emitter allocation with unfinished common scene storage at 0x24. */
typedef struct {
    RenderableSceneObjectCandidate renderable; /*!< Scene callbacks, origin, list, and flags. */
    u8 unrecoveredSceneHeaderTail[4]; /*!< Constructor and particle consumers do not access 0x24. */
    f32 launchVelocity[3]; /*!< Initial velocity copied from signed level-record components. */
    f32 targetVelocity[3]; /*!< Smoothed velocity target derived from the track surface normal. */
    f32 size;              /*!< Base render scale derived from the signed level record. */
    s32 emissionFrames; /*!< Negative disables spawning, zero is continuous, positive counts down.
                         */
    LitTrackParticle particles[LIT_PARTICLE_COUNT]; /*!< Eight fixed-stride particle records. */
    Lights1 lighting; /*!< Ambient and one directional RSP light, initialised by the constructor. */
} LitTrackParticleEmitter;

/** Previous-velocity multiplier before addition of the target velocity.
 * @ghidraAddress USA: 0x8009f1b4
 */
#define LIT_PARTICLE_VELOCITY_MEMORY 15.0f
/** Reciprocal total weight for the previous velocity and target.
 * @ghidraAddress USA: 0x8009f1b8
 */
#define LIT_PARTICLE_VELOCITY_RECIPROCAL 0.0625f
/** Velocity jitter scale per signed random sample and launch-speed unit.
 * @ghidraAddress USA: 0x8009f1bc
 */
#define LIT_PARTICLE_VELOCITY_JITTER 0.0009765625f
/** Spawn-position jitter scale on tracks below index nine.
 * @ghidraAddress USA: 0x8009f1c0
 */
#define LIT_PARTICLE_NARROW_POSITION_JITTER 0.03125f
/** Spawn-position jitter scale on tracks at index nine or above.
 * @ghidraAddress USA: 0x8009f1c4
 */
#define LIT_PARTICLE_BROAD_POSITION_JITTER 0.25f

/**
 * Advance active particles and attempt to spawn each inactive slot.
 * Tracks below index nine smooth velocity with weights 15:1 after position integration.
 * Invisible particles above age 96 become inactive; visible particles continue ageing.
 * Spawning requires nonnegative emissionFrames and a random sample below sixteen.
 * Copy origin and launch velocity, then apply independent velocity and position jitter
 * proportional to the original launch-speed magnitude. New age and visibility are one.
 * After all slots, decrement positive emissionFrames and replace a resulting zero with -1.
 * @param object Nonnull writable full emitter allocation with finite motion values.
 * @param previous Unused predecessor supplied by the common scene-update callback.
 * @pre Positive ages permit increment without signed overflow. Launch-speed squares and
 * motion arithmetic are finite. The bounded random generator is initialised.
 * @ghidraAddress USA: 0x80102d18
 */
void UpdateLitTrackParticles(LitTrackParticleEmitter *object, void *previous);

#endif
