#ifndef XG1_SHOTDISPATCH_DRAFT_H
#define XG1_SHOTDISPATCH_DRAFT_H

#include "pooledshots.h"

enum {
    RACER_SHOT_DAMAGE_PROFILE_COUNT = 3,
    RACER_SHOT_IMPACT_RANDOM_RANGE = 30,
    RACER_SHOT_IMPACT_RANDOM_CENTER = 15,
    RACER_SHOT_INITIAL_TICKS = 200,
    RACER_SHOT_BARREL_OFFSET = 20
};

/** @ghidraAddress USA: 0x8009cc88 */
#define RACER_SHOT_BEAM_DAMAGE (1.0f / 12.0f)
/** @ghidraAddress USA: 0x8009cc8c */
#define RACER_SHOT_LARGE_DAMAGE 2.0f
/** @ghidraAddress USA: 0x8009cc90 */
#define RACER_SHOT_SMALL_DAMAGE 3.0f
/** @ghidraAddress USA: 0x8009ccb0 */
#define RACER_BEAM_EXTENSION_PER_REQUEST 5.0
/** @ghidraAddress USA: 0x8009ccb8 */
#define RACER_BEAM_MAXIMUM_LENGTH 50.0
/** @ghidraAddress USA: 0x8009ccc0 */
#define RACER_BEAM_MAXIMUM_LENGTH_FLOAT 50.0f
/** @ghidraAddress USA: 0x8009ccc8 */
#define RACER_SHOT_TARGET_DISTANCE_LIMIT 4096.0
/** @ghidraAddress USA: 0x8009ccd0 */
#define RACER_SHOT_FORWARD_SPEED 100.0
/** @ghidraAddress USA: 0x8009ccd8 */
#define RACER_SHOT_TARGET_LEAD_SCALE 0.5
/** @ghidraAddress USA: 0x8009cce0 */
#define RACER_SHOT_SPAWN_HEIGHT 40.0f

#endif
