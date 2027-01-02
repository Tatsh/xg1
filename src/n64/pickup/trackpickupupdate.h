#ifndef XG1_N64_TRACKPICKUPUPDATE_H
#define XG1_N64_TRACKPICKUPUPDATE_H

/**
 * @file
 * Phases, categories, variant codes, and tuning values of track pickups, and the routine that
 * advances a pickup and grants its weapon, repair, or boost to a racer in range.
 */

#include "n64/pickup/trackpickup.h"
#include "n64/weapon/weaponupdate.h"

/** Pickup phases, categories, sequence markers, timers, sounds, and variant codes. */
enum {
    TRACK_PICKUP_WAITING,          /*!< Hidden; counts down before advancing to the next variant. */
    TRACK_PICKUP_GROWING,          /*!< Scale rises by the scale step until it exceeds one. */
    TRACK_PICKUP_AVAILABLE,        /*!< Full size, animated, and collectable by racers in range. */
    TRACK_PICKUP_TIMED_SHRINK,     /*!< Collectable while it spins and shrinks after its timer. */
    TRACK_PICKUP_COLLECTED_SHRINK, /*!< Spins and shrinks after a racer collected it. */
    TRACK_PICKUP_DORMANT,    /*!< Inactive after a sequence end or while a pool slot is unused. */
    TRACK_PICKUP_WEAPON = 0, /*!< Category of a variant that grants a pending weapon. */
    TRACK_PICKUP_REPAIR = 1, /*!< Category of a variant that restores racer health. */
    TRACK_PICKUP_BOOST = 2,  /*!< Category of the variant that adds boost and speed. */
    TRACK_PICKUP_SEQUENCE_RESTART = -1,  /*!< Variant-list marker that wraps to the first entry. */
    TRACK_PICKUP_SEQUENCE_END = -2,      /*!< Variant-list marker that makes the pickup dormant. */
    TRACK_PICKUP_AVAILABLE_FRAMES = 120, /*!< Updates available before the timed shrink. */
    TRACK_PICKUP_GROWTH_FRAMES = 100,    /*!< Timer value stored when growth begins. */
    TRACK_PICKUP_BOOST_COOLDOWN = 120,   /*!< Updates a racer waits before reusing a boost. */
    TRACK_PICKUP_SCROLL_STEP = 4,        /*!< Halo texture-scroll advance per update. */
    TRACK_PICKUP_SCROLL_MASK = 0x3fff,   /*!< Wrap mask applied to the halo texture scroll. */
    TRACK_PICKUP_NEARBY_CAPACITY = 4,    /*!< Nearby pickups recorded per racer. */
    TRACK_PICKUP_NO_REPLACEMENT = -1,    /*!< No recorded nearby pickup is farther away. */
    TRACK_PICKUP_CONTROLLER_IDLE = 0,    /*!< Weapon-controller phase that accepts a weapon. */
    TRACK_PICKUP_CONTROLLER_RETRACTED = 5, /*!< Second weapon-controller phase that accepts one. */
    TRACK_PICKUP_COLLECTED_EVENT = 0x10,   /*!< Racer event flag set on weapon or repair pickup. */
    TRACK_PICKUP_WEAPON_SOUND = 12,        /*!< Sound played to a viewport racer for a weapon. */
    TRACK_PICKUP_REPAIR_SOUND = 14,        /*!< Sound played to a viewport racer for a repair. */
    TRACK_PICKUP_REPAIR_FIRST = 34,        /*!< First repair variant code. */
    TRACK_PICKUP_REPAIR_LAST = 53,         /*!< Last repair variant code. */
    TRACK_PICKUP_BOOST_VARIANT = 55,       /*!< Variant code of the boost pickup. */
    TRACK_PICKUP_REPAIR_5 = TRACK_PICKUP_REPAIR_FIRST, /*!< Repair variant restoring 5 health. */
    TRACK_PICKUP_REPAIR_10,                            /*!< Repair variant restoring 10 health. */
    TRACK_PICKUP_REPAIR_15,                            /*!< Repair variant restoring 15 health. */
    TRACK_PICKUP_REPAIR_20,                            /*!< Repair variant restoring 20 health. */
    TRACK_PICKUP_REPAIR_25,                            /*!< Repair variant restoring 25 health. */
    TRACK_PICKUP_REPAIR_30,                            /*!< Repair variant restoring 30 health. */
    TRACK_PICKUP_REPAIR_35,                            /*!< Repair variant restoring 35 health. */
    TRACK_PICKUP_REPAIR_40,                            /*!< Repair variant restoring 40 health. */
    TRACK_PICKUP_REPAIR_45,                            /*!< Repair variant restoring 45 health. */
    TRACK_PICKUP_REPAIR_50,                            /*!< Repair variant restoring 50 health. */
    TRACK_PICKUP_REPAIR_55,                            /*!< Repair variant restoring 55 health. */
    TRACK_PICKUP_REPAIR_60,                            /*!< Repair variant restoring 60 health. */
    TRACK_PICKUP_REPAIR_65,                            /*!< Repair variant restoring 65 health. */
    TRACK_PICKUP_REPAIR_70,                            /*!< Repair variant restoring 70 health. */
    TRACK_PICKUP_REPAIR_75,                            /*!< Repair variant restoring 75 health. */
    TRACK_PICKUP_REPAIR_80,                            /*!< Repair variant restoring 80 health. */
    TRACK_PICKUP_REPAIR_85,                            /*!< Repair variant restoring 85 health. */
    TRACK_PICKUP_REPAIR_90,                            /*!< Repair variant restoring 90 health. */
    TRACK_PICKUP_REPAIR_95,                            /*!< Repair variant restoring 95 health. */
    TRACK_PICKUP_REPAIR_100                            /*!< Repair variant restoring 100 health. */
};

/** Initial X and Z rotation of a spawned or regrowing pickup, in degrees. */
#define TRACK_PICKUP_INITIAL_TILT 20.0f
/** Scale change per update while a pickup grows or shrinks. */
#define TRACK_PICKUP_SCALE_STEP 0.05
/** Scale at which growth ends and the pickup becomes available. */
#define TRACK_PICKUP_FULL_SCALE 1.0
/** Angular acceleration that returns the X rotation towards zero, per update. */
#define TRACK_PICKUP_TILT_X_STEP 0.02
/** Angular acceleration that returns the Z rotation towards zero, per update. */
#define TRACK_PICKUP_TILT_Z_STEP 0.05
/** Z rotation added per update while a pickup shrinks, in degrees. */
#define TRACK_PICKUP_SPIN_STEP 10.0
/** Health added for each repair variant above the first. */
#define TRACK_PICKUP_REPAIR_STEP 5.0
/** Maximum racer health; a racer at this value ignores repair pickups. */
#define TRACK_PICKUP_FULL_HEALTH 100.0
/** Distance below which a pickup ahead of a racer is recorded as nearby, in world units. */
#define TRACK_PICKUP_NEARBY_DISTANCE 4000.0f
/** Collection distance while g_nFinishDetectionDisabled is clear, in world units. */
#define TRACK_PICKUP_COLLECTION_DISTANCE 150.0f
/** Collection distance while g_nFinishDetectionDisabled is set, in world units. */
#define TRACK_PICKUP_EXTENDED_COLLECTION_DISTANCE 300.0f
/** Health restored by the first repair variant. */
#define TRACK_PICKUP_BASE_REPAIR 5.0f
/** Boost strength added to a racer that collects a boost. */
#define TRACK_PICKUP_BOOST_STRENGTH 0.5
/** Fraction of the racer's frame displacement added along its aim direction by a boost. */
#define TRACK_PICKUP_BOOST_SPEED_SCALE 0.2

/**
 * Advance a track pickup through its phases and apply it to the first eligible racer in range.
 *
 * Waiting pickups count down, then advance to the next variant, select its model and category,
 * and start growing. Available and timed-shrink pickups damp their tilt, scroll the halo, record
 * themselves in each racer's nearby-pickup list, and test collection. Weapon pickups require an
 * idle or retracted weapon controller, repair pickups require health below full, and boost
 * pickups apply a per-racer cooldown. Racers at or beyond RACER_CONTROL_TRACK_MOTION are
 * skipped. Collecting a weapon or repair pickup starts the collected shrink.
 *
 * @param object The pickup to advance.
 * @param previous The preceding scene object; unused.
 * @ghidraAddress USA: 0x800a01d8
 */
void UpdateTrackPickup(TrackPickupCandidate *object, SceneObject *previous);

#endif
