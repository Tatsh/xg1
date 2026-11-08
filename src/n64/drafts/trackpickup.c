#include "trackpickup.h"

void UpdateTrackPickup(TrackPickupCandidate *object, SceneObject *previous) {
    s32 i;
    s32 j;
    s32 replacement;
    s16 variant;
    f32 direction[3];
    f32 distance;
    f32 farthest;
    f32 amount;
    f32 speed;
    RacerPhysicsStateCandidate *racer;

    switch (object->phase) {
    case TRACK_PICKUP_WAITING:
        if (object->remainingFrames) {
            object->remainingFrames--;
            break;
        }
        object->phase = TRACK_PICKUP_GROWING;
        object->remainingFrames = TRACK_PICKUP_GROWTH_FRAMES;
        object->angles[0] = TRACK_PICKUP_INITIAL_TILT;
        object->angles[2] = TRACK_PICKUP_INITIAL_TILT;
        object->angularVelocity[0] = 0;
        object->angularVelocity[2] = 0;
        object->variantIndex++;
        if (object->variants[object->variantIndex] == TRACK_PICKUP_SEQUENCE_RESTART) {
            object->variantIndex = 0;
        } else if (object->variants[object->variantIndex] == TRACK_PICKUP_SEQUENCE_END) {
            object->phase = TRACK_PICKUP_DORMANT;
        }
        object->model =
            g_adWeaponActivationConfigurations[object->variants[object->variantIndex]].displayList;
        variant = object->variants[object->variantIndex];
        if (variant < TRACK_PICKUP_REPAIR_FIRST) {
            object->category = TRACK_PICKUP_WEAPON;
        } else if (variant <= TRACK_PICKUP_REPAIR_LAST) {
            object->category = TRACK_PICKUP_REPAIR;
        } else if (variant == TRACK_PICKUP_BOOST_VARIANT) {
            object->category = TRACK_PICKUP_BOOST;
        } else {
            object->category = TRACK_PICKUP_WEAPON;
        }
        break;
    case TRACK_PICKUP_GROWING:
        object->scale += TRACK_PICKUP_SCALE_STEP;
        if (object->scale > TRACK_PICKUP_FULL_SCALE) {
            object->phase = TRACK_PICKUP_AVAILABLE;
            object->remainingFrames = TRACK_PICKUP_AVAILABLE_FRAMES;
            object->scale = TRACK_PICKUP_FULL_SCALE;
        }
        break;
    case TRACK_PICKUP_AVAILABLE:
    case TRACK_PICKUP_TIMED_SHRINK:
        if (object->angles[0] > 0.0) {
            object->angularVelocity[0] -= TRACK_PICKUP_TILT_X_STEP;
        }
        if (object->angles[0] < 0.0) {
            object->angularVelocity[0] += TRACK_PICKUP_TILT_X_STEP;
        }
        if (object->angles[2] > 0.0) {
            object->angularVelocity[2] -= TRACK_PICKUP_TILT_Z_STEP;
        }
        if (object->angles[2] < 0.0) {
            object->angularVelocity[2] += TRACK_PICKUP_TILT_Z_STEP;
        }
        object->angles[0] += object->angularVelocity[0];
        object->angles[1] += object->angularVelocity[1];
        object->angles[2] += object->angularVelocity[2];
        object->textureScroll =
            (object->textureScroll + TRACK_PICKUP_SCROLL_STEP) & TRACK_PICKUP_SCROLL_MASK;
        if (g_nFinishDetectionDisabled) {
            if (object->phase == TRACK_PICKUP_AVAILABLE) {
                if (object->remainingFrames) {
                    object->remainingFrames--;
                } else {
                    object->phase = TRACK_PICKUP_TIMED_SHRINK;
                    break;
                }
            } else {
                object->scale -= TRACK_PICKUP_SCALE_STEP;
                object->angles[2] += TRACK_PICKUP_SPIN_STEP;
                if (object->scale < 0.0) {
                    object->remainingFrames = 1;
                    object->scale = 0;
                    object->phase = TRACK_PICKUP_WAITING;
                }
            }
        }
        for (i = 0, racer = g_adRacerPhysicsStates; i < g_nRaceLocalPlayerCount; i++, racer++) {
            if ((u32)racer->controlMode >= RACER_CONTROL_TRACK_MOTION) {
                continue;
            }
            switch (object->category) {
            case TRACK_PICKUP_WEAPON:
                if (racer->weaponController->phase != TRACK_PICKUP_CONTROLLER_IDLE &&
                    racer->weaponController->phase != TRACK_PICKUP_CONTROLLER_RETRACTED) {
                    continue;
                }
                break;
            case TRACK_PICKUP_REPAIR:
                if (racer->health == TRACK_PICKUP_FULL_HEALTH) {
                    continue;
                }
                break;
            case TRACK_PICKUP_BOOST:
                if (object->racerCooldowns[i]) {
                    object->racerCooldowns[i]--;
                    continue;
                }
                break;
            }
            direction[0] = racer->position[0] - object->position[0];
            direction[1] = racer->position[1] - object->position[1];
            direction[2] = racer->position[2] - object->position[2];
            distance = sqrtf(direction[0] * direction[0] + direction[1] * direction[1] +
                             direction[2] * direction[2]);
            if (distance < TRACK_PICKUP_NEARBY_DISTANCE &&
                DotProduct3(direction, g_adRacerPhysicsStates[i].forwardDirection) < 0) {
                if (racer->nearbyPickupCount < TRACK_PICKUP_NEARBY_CAPACITY) {
                    racer->nearbyPickupDistances[racer->nearbyPickupCount] = distance;
                    racer->nearbyPickups[racer->nearbyPickupCount] = object;
                    racer->nearbyPickupCount++;
                } else {
                    replacement = TRACK_PICKUP_NO_REPLACEMENT;
                    farthest = distance;
                    for (j = 0; j < TRACK_PICKUP_NEARBY_CAPACITY; j++) {
                        if (farthest < racer->nearbyPickupDistances[j]) {
                            farthest = racer->nearbyPickupDistances[j];
                            replacement = j;
                        }
                    }
                    if (replacement != TRACK_PICKUP_NO_REPLACEMENT) {
                        racer->nearbyPickupDistances[replacement] = distance;
                        racer->nearbyPickups[replacement] = object;
                    }
                }
            }
            amount = TRACK_PICKUP_COLLECTION_DISTANCE;
            if (g_nFinishDetectionDisabled) {
                amount = TRACK_PICKUP_EXTENDED_COLLECTION_DISTANCE;
            }
            if (!(distance < amount)) {
                continue;
            }
            amount = TRACK_PICKUP_BASE_REPAIR;
            variant = object->variants[object->variantIndex];
            switch (variant) {
            case TRACK_PICKUP_REPAIR_100:
                amount += TRACK_PICKUP_REPAIR_STEP;
            case TRACK_PICKUP_REPAIR_95:
                amount += TRACK_PICKUP_REPAIR_STEP;
            case TRACK_PICKUP_REPAIR_90:
                amount += TRACK_PICKUP_REPAIR_STEP;
            case TRACK_PICKUP_REPAIR_85:
                amount += TRACK_PICKUP_REPAIR_STEP;
            case TRACK_PICKUP_REPAIR_80:
                amount += TRACK_PICKUP_REPAIR_STEP;
            case TRACK_PICKUP_REPAIR_75:
                amount += TRACK_PICKUP_REPAIR_STEP;
            case TRACK_PICKUP_REPAIR_70:
                amount += TRACK_PICKUP_REPAIR_STEP;
            case TRACK_PICKUP_REPAIR_65:
                amount += TRACK_PICKUP_REPAIR_STEP;
            case TRACK_PICKUP_REPAIR_60:
                amount += TRACK_PICKUP_REPAIR_STEP;
            case TRACK_PICKUP_REPAIR_55:
                amount += TRACK_PICKUP_REPAIR_STEP;
            case TRACK_PICKUP_REPAIR_50:
                amount += TRACK_PICKUP_REPAIR_STEP;
            case TRACK_PICKUP_REPAIR_45:
                amount += TRACK_PICKUP_REPAIR_STEP;
            case TRACK_PICKUP_REPAIR_40:
                amount += TRACK_PICKUP_REPAIR_STEP;
            case TRACK_PICKUP_REPAIR_35:
                amount += TRACK_PICKUP_REPAIR_STEP;
            case TRACK_PICKUP_REPAIR_30:
                amount += TRACK_PICKUP_REPAIR_STEP;
            case TRACK_PICKUP_REPAIR_25:
                amount += TRACK_PICKUP_REPAIR_STEP;
            case TRACK_PICKUP_REPAIR_20:
                amount += TRACK_PICKUP_REPAIR_STEP;
            case TRACK_PICKUP_REPAIR_15:
                amount += TRACK_PICKUP_REPAIR_STEP;
            case TRACK_PICKUP_REPAIR_10:
                amount += TRACK_PICKUP_REPAIR_STEP;
            case TRACK_PICKUP_REPAIR_5:
                racer->health += amount;
                if (racer->health > TRACK_PICKUP_FULL_HEALTH) {
                    racer->health = TRACK_PICKUP_FULL_HEALTH;
                }
                if (i < g_nActiveRaceViewportCount) {
                    PlayRacerSpatialSound(racer, TRACK_PICKUP_REPAIR_SOUND);
                }
                racer->raceEventFlags |= TRACK_PICKUP_COLLECTED_EVENT;
                break;
            case TRACK_PICKUP_BOOST_VARIANT:
                racer->boostStrength += TRACK_PICKUP_BOOST_STRENGTH;
                object->racerCooldowns[i] = TRACK_PICKUP_BOOST_COOLDOWN;
                speed = sqrtf(racer->frameDisplacement[0] * racer->frameDisplacement[0] +
                              racer->frameDisplacement[1] * racer->frameDisplacement[1] +
                              racer->frameDisplacement[2] * racer->frameDisplacement[2]) *
                        TRACK_PICKUP_BOOST_SPEED_SCALE;
                racer->velocity[0] += racer->weaponAimDirection[0] * speed;
                racer->velocity[1] += racer->weaponAimDirection[1] * speed;
                racer->velocity[2] += racer->weaponAimDirection[2] * speed;
                racer->previousVelocity[0] += racer->weaponAimDirection[0] * speed;
                racer->previousVelocity[1] += racer->weaponAimDirection[1] * speed;
                racer->previousVelocity[2] += racer->weaponAimDirection[2] * speed;
                break;
            default:
                SetRacerPendingWeapon((RacerState *)racer, object->variants[object->variantIndex]);
                if (i < g_nActiveRaceViewportCount) {
                    PlayRacerSpatialSound(racer, TRACK_PICKUP_WEAPON_SOUND);
                }
                racer->raceEventFlags |= TRACK_PICKUP_COLLECTED_EVENT;
                break;
            }
            if (object->category != TRACK_PICKUP_BOOST) {
                object->phase = TRACK_PICKUP_COLLECTED_SHRINK;
            }
            return;
        }
        break;
    case TRACK_PICKUP_COLLECTED_SHRINK:
        object->scale -= TRACK_PICKUP_SCALE_STEP;
        object->angles[2] += TRACK_PICKUP_SPIN_STEP;
        if (object->scale < 0.0) {
            object->remainingFrames = 1;
            object->scale = 0;
            object->phase = TRACK_PICKUP_WAITING;
        }
        break;
    case TRACK_PICKUP_DORMANT:
        break;
    }
}
