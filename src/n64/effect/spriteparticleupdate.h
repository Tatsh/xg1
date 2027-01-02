#ifndef XG1_N64_SPRITEPARTICLEUPDATE_H
#define XG1_N64_SPRITEPARTICLEUPDATE_H

/**
 * @file
 * Motion constants and the per-frame update of animated sprite particle emitters.
 */

#include "n64/effect/spriteparticles.h"

/** Particle lifetime, visibility, and random-selection limits verified in the updater. */
enum {
    ANIMATED_PARTICLE_LIFETIME = 384,          /*!< Final active age in simulation ticks. */
    ANIMATED_PARTICLE_VISIBLE_GRACE = 3,       /*!< Maximum ticks since visibility for spawning. */
    ANIMATED_PARTICLE_RANDOM_RANGE = 256,      /*!< Exclusive upper bound for jitter samples. */
    ANIMATED_PARTICLE_RANDOM_CENTER = 128,     /*!< Offset producing jitter samples -128..127. */
    ANIMATED_PARTICLE_RETARGET_THRESHOLD = 16, /*!< Samples below this value change the target. */
    ANIMATED_PARTICLE_SPAWN_RANGE = 18 /*!< Slot samples 12..17 suppress the spawn attempt. */
};

/**
 * Weight of the previous velocity in each smoothing update.
 * @ghidraAddress USA: 0x8009f148
 */
#define ANIMATED_PARTICLE_VELOCITY_WEIGHT 0.8
/**
 * Weight of the target velocity in each smoothing update.
 * @ghidraAddress USA: 0x8009f150
 */
#define ANIMATED_PARTICLE_TARGET_WEIGHT 0.2
/**
 * Direction and up-vector multiplier for particle velocity in world units per tick.
 * Identical spawn literals occur at 0x8009f168 and 0x8009f178.
 * @ghidraAddress USA: 0x8009f158
 */
#define ANIMATED_PARTICLE_LAUNCH_SPEED 12.0f
/**
 * World-space displacement per signed jitter sample.
 * Identical spawn literals occur at 0x8009f170 and 0x8009f180.
 * @ghidraAddress USA: 0x8009f160
 */
#define ANIMATED_PARTICLE_JITTER_SCALE 0.025

/**
 * Advance active particles, update their ages, and attempt one recently visible spawn.
 * Positions advance with the entry velocity before double-precision smoothing. Nondirectional
 * emitters retarget each active particle with probability 1/16. Ages above the lifetime become
 * zero after motion. A randomly selected inactive slot starts at age one at the emitter origin.
 * Initial velocity follows up; target velocity follows direction for directional emitters and
 * up otherwise. Every initial and target component receives a separate signed jitter sample.
 * @param object Writable complete emitter; all motion components must be finite, and positive
 *               entry ages must not exceed ANIMATED_PARTICLE_LIFETIME.
 * @param previous Unused predecessor supplied by the common scene-update callback.
 * @pre The simulation tick permits subtraction of ANIMATED_PARTICLE_VISIBLE_GRACE without signed
 * overflow. The bounded random generator has valid global state. Updates run once per tick.
 * @ghidraAddress USA: 0x80101fa0
 */
void UpdateAnimatedSpriteParticles(AnimatedSpriteParticleEmitter *object, void *previous);

#endif
