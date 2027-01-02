#ifndef XG1_SCOREPICKUPUPDATE_H
#define XG1_SCOREPICKUPUPDATE_H

/**
 * @file
 * Update of score pickups, with collection by racers and contact with shots and beams.
 */

#include "gu.h"
#include "n64/effect/combateffect.h"
#include "n64/pickup/scorepickup.h"
#include "n64/weapon/pooledshots.h"

/** Update timing, sound, and effect selectors verified from the pickup updater. */
enum {
    SCORE_PICKUP_RESPAWN_TICKS = 1800,      /*!< Hidden updates before regrowth begins. */
    SCORE_PICKUP_GROWTH_STEP = 4,           /*!< Progress gained per growing update. */
    SCORE_PICKUP_COLLECTION_FADE_STEP = 32, /*!< Progress lost per collected update. */
    SCORE_PICKUP_EXPIRY_FADE_STEP = 4,      /*!< Progress lost per expiring update. */
    SCORE_PICKUP_MAX_CATCHUP_LAG = 4, /*!< Maximum artwork catch-up lag before snapping its tick. */
    SCORE_PICKUP_COLLECT_SOUND = 14,  /*!< Spatial sound requested after racer collection. */
    SCORE_PICKUP_EXPLOSION_EXCLUDED_RACERS = 0xff, /*!< All-racer blast exclusion mask. */
    SCORE_PICKUP_EXPLOSION_KIND = 12 /*!< Explosion selector emitted after weapon contact. */
};

/** Strict racer collection radius in world units. @ghidraAddress USA: 0x8009f2a0 */
#define SCORE_PICKUP_COLLECTION_RADIUS 120.0
/** Health points granted on collection before the cap. @ghidraAddress USA: 0x8009f2a8 */
#define SCORE_PICKUP_HEALTH_GAIN 25.0
/** Maximum health after collecting this pickup. @ghidraAddress USA: 0x8009f2b0 */
#define SCORE_PICKUP_HEALTH_MAXIMUM 100.0
/** Strict shot-contact radius in world units. @ghidraAddress USA: 0x8009f2b8 */
#define SCORE_PICKUP_SHOT_HIT_RADIUS 120.0
/** Beam coordinate multiplier to world units. @ghidraAddress USA: 0x8009f2c0 */
#define SCORE_PICKUP_BEAM_WORLD_SCALE 40.0
/** Strict beam-contact radius in world units. @ghidraAddress USA: 0x8009f2c8 */
#define SCORE_PICKUP_BEAM_HIT_RADIUS 120.0
/** Beam-length conversion to projection units. @ghidraAddress USA: 0x8009f2d0 */
#define SCORE_PICKUP_BEAM_LENGTH_SCALE 0.025

#endif
