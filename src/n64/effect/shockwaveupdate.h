#ifndef XG1_N64_SHOCKWAVEUPDATE_H
#define XG1_N64_SHOCKWAVEUPDATE_H

/**
 * @file
 * Pulse, damage, and impulse constants of the staggered shockwave burst update.
 */

#include "n64/effect/combateffect.h"
#include "n64/effect/shockwaveburst.h"

/** Input-effect duration and shared-pool removal request written by the updater. */
enum {
    SHOCK_UPDATE_INPUT_FRAMES = 10, /*!< Input-effect duration assigned to every impacted racer. */
    SHOCK_UPDATE_REMOVE = 1 /*!< Removal request when no pulse began the update in phases 0..2. */
};

/** Delay decrement per update; only exact zero starts a waiting pulse. */
#define SHOCK_UPDATE_DELAY_STEP 1.0f
/** Expanding pulse increment in units of 1/4096. */
#define SHOCK_UPDATE_EXPANSION_STEP 170.0f
/** Oscillating pulse increment in units of 1/4096. */
#define SHOCK_UPDATE_OSCILLATION_STEP 85.0f
/** Weight threshold that changes either active phase to finished. */
#define SHOCK_UPDATE_WEIGHT_LIMIT 4096.0f
/** Weight stored when an active pulse finishes. */
#define SHOCK_UPDATE_FINAL_WEIGHT 4095.0f
/** Expansion weight above which opacity begins changing. */
#define SHOCK_UPDATE_FADE_WEIGHT 3072.0f
/** First opacity endpoint for expanding pulses after the fade threshold. */
#define SHOCK_UPDATE_EXPANSION_ALPHA 1024.0f
/** Initial binary-turn sine angle for oscillating scale. */
#define SHOCK_UPDATE_ANGLE_FIRST 4096.0f
/** Final binary-turn sine angle for oscillating scale. */
#define SHOCK_UPDATE_ANGLE_LAST 16384.0f
/** Convert signed SDK sine values to a scale multiplier. */
#define SHOCK_UPDATE_SINE_SCALE (1.0f / 32768.0f)
/** First opacity endpoint for oscillating pulses. */
#define SHOCK_UPDATE_OSCILLATION_ALPHA 255.0f
/** World-space damage radius multiplier of pulse zero's maximum scale, evaluated as double. */
#define SHOCK_UPDATE_RADIUS_SCALE 150.0
/** Double-precision radial falloff endpoint at the effect origin. */
#define SHOCK_UPDATE_FALLOFF_FULL 1.0
/** Double-precision radial contribution to impulse magnitude. */
#define SHOCK_UPDATE_IMPULSE_RANGE 5.0
/** Double-precision impulse magnitude at the damage-radius boundary. */
#define SHOCK_UPDATE_IMPULSE_BASE 10.0
/** Mass offset in the double-precision impulse attenuation denominator. */
#define SHOCK_UPDATE_MASS_OFFSET 400.0
/** Numerator of the double-precision mass attenuation ratio. */
#define SHOCK_UPDATE_MASS_SCALE 800.0
/** Post-impact health multiplier before float velocity damping. */
#define SHOCK_UPDATE_HEALTH_DAMPING 0.008

/**
 * Advance all five shockwave pulses and consume a pending initial racer-damage event.
 * Waiting phases decrement nonzero delays by one and start only at exact zero, resetting
 * weight without expanding in the same update. Phase one expands linearly; phase two uses
 * the original signed sine-table scale. Both finish at weight 4096 and store 4095. Phases
 * outside zero through two remain unchanged and do not postpone removal.
 * A pulse active at the start of its update postpones removal even when it finishes during
 * the update. Damage runs after pulse updates when impactPending is nonzero, affects every
 * racer within the inclusive radius, then clears impactPending even with an empty racer list.
 * Damage radius uses pulse zero's maximum scale times 150, independently of current scale.
 * Impulse sign reverses only for a negative displacement dot cross(aim,gravity). Damage runs
 * before post-callback health damps both velocity histories and the saved impulse is added.
 * @param object Writable prefix within a complete 624-byte original pool slot.
 * @param previous Unused prior-list argument; may be null.
 * @pre Racer count is within its allocated array. Pulse values permit finite interpolation,
 * unsigned sine-angle conversion, and signed opacity conversion. Pending damage has a positive
 * radius, and racer mass plus 400 permits finite division. Impact dependencies are initialised.
 * Prefix size must not be used to allocate, copy, or stride slots; subtype storage is unfinished.
 * @ghidraAddress USA: 0x800b7f18
 */
void UpdateStaggeredShockwaveBurst(StaggeredShockwaveBurstPrefixCandidate *object, void *previous);

#endif
