#ifndef XG1_N64_IMPACTINIT_H
#define XG1_N64_IMPACTINIT_H

/**
 * @file
 * Vehicle impact parameters and the constructor of the racer impact and surrounding field effect.
 */

#include "n64/race/racerphysics.h"

/** Vehicle-indexed impact transform and combat multipliers, with 32-byte stride. */
typedef struct {
    f32 scale[3];          /*!< Base mesh scale along each model axis. */
    f32 translation[3];    /*!< Model-space translation before orientation. */
    f32 damageScale;       /*!< Multiplier applied to incoming health damage. */
    f32 weaponEnergyScale; /*!< Multiplier applied to primary weapon energy costs. */
} RacerImpactVehicleParameters;

/**
 * Transform and combat parameters indexed by vehicleParameters->vehicleIndex.
 * The complete table extent remains unverified. Each consumed record must exist.
 * @ghidraAddress USA: 0x801075b0
 */
extern const RacerImpactVehicleParameters g_adRacerImpactVehicleParameters[];

/** Initial positive-Z direction magnitude. @ghidraAddress USA: 0x8009c238 */
#define RACER_IMPACT_INITIAL_DIRECTION_LENGTH 200.0f

/** Constructor constants verified from stores and the return register. */
enum {
    RACER_IMPACT_CREATE_RESULT = 22,       /*!< Return value for either allocation outcome. */
    RACER_IMPACT_INITIAL_HOLD_FRAMES = 20, /*!< Initial remaining-frame count while idle. */
    RACER_IMPACT_SCENE_ENABLED = 1,        /*!< Scene flag bit enabled by the constructor. */
    RACER_IMPACT_NO_SOUND = -1             /*!< No queued sound-effect handle. */
};

/**
 * Allocate and initialise a racer's 344-byte impact and surrounding-field effect.
 * On success install update/render callbacks, copy the rear chassis position and vehicle
 * transform, initialise direction vectors and animation controls, and replace the racer's
 * damage and primary-weapon energy multipliers. Allocation failure preserves racer state.
 * Unwritten effect bytes retain allocation contents. Some written controls remain unrecovered.
 * The frame cache starts at the wrapping render-frame counter minus one.
 * @param racer Writable complete racer with readable vehicle parameters and a valid table index.
 * The racer and its parameter storage must remain valid for the effect's lifetime.
 * @return RACER_IMPACT_CREATE_RESULT on both success and allocation failure.
 * @pre Scene allocation and frame-counter services are initialised. The allocator returns a
 * suitably aligned 344-byte region or null. Racer and returned region do not overlap.
 * @ghidraAddress USA: 0x800b34a8
 */
s32 CreateRacerImpactEffect(RacerPhysicsStateCandidate *racer);

#endif
