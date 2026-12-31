#include "n64/pickup/trackpickupupdate.h"

void UpdateTrackPickup(TrackPickupCandidate *object, SceneObject *previous) {
    s32 i;
    s32 j;
    s32 replacement;
    s16 variant;
    f32 direction[3];
    f32 offsetX;
    f32 offsetY;
    f32 offsetZ;
    f32 distance;
    f32 farthest;
    f32 amount;
    f32 speed;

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
        switch (variant) {
        case TRACK_PICKUP_REPAIR_FIRST ... TRACK_PICKUP_REPAIR_LAST:
            object->category = TRACK_PICKUP_REPAIR;
            break;
        case TRACK_PICKUP_BOOST_VARIANT:
            object->category = TRACK_PICKUP_BOOST;
            break;
        default:
            object->category = TRACK_PICKUP_WEAPON;
            break;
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
                object->angles[2] += TRACK_PICKUP_SPIN_STEP;
                object->scale -= TRACK_PICKUP_SCALE_STEP;
                if (object->scale < 0.0) {
                    object->scale = 0;
                    object->remainingFrames = 1;
                    object->phase = TRACK_PICKUP_WAITING;
                }
            }
        }
        for (i = 0; i < g_nCollisionRacerLimit; i++) {
            if ((u32)g_adRacerPhysicsStates[i].controlMode >= RACER_CONTROL_TRACK_MOTION) {
                continue;
            }
            switch (object->category) {
            case TRACK_PICKUP_WEAPON:
                if (g_adRacerPhysicsStates[i].weaponController->phase !=
                        TRACK_PICKUP_CONTROLLER_IDLE &&
                    g_adRacerPhysicsStates[i].weaponController->phase !=
                        TRACK_PICKUP_CONTROLLER_RETRACTED) {
                    continue;
                }
                break;
            case TRACK_PICKUP_REPAIR:
                if (g_adRacerPhysicsStates[i].health == TRACK_PICKUP_FULL_HEALTH) {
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
            offsetX = g_adRacerPhysicsStates[i].position[0] - object->position[0];
            offsetY = g_adRacerPhysicsStates[i].position[1] - object->position[1];
            offsetZ = g_adRacerPhysicsStates[i].position[2] - object->position[2];
            distance = sqrtf(offsetX * offsetX + offsetY * offsetY + offsetZ * offsetZ);
            if (distance < TRACK_PICKUP_NEARBY_DISTANCE) {
                direction[0] = offsetX;
                direction[1] = offsetY;
                direction[2] = offsetZ;
                if (DotProduct3(direction, g_adRacerPhysicsStates[i].forwardDirection) < 0) {
                    if (g_adRacerPhysicsStates[i].nearbyPickupCount <
                        TRACK_PICKUP_NEARBY_CAPACITY) {
                        g_adRacerPhysicsStates[i]
                            .nearbyPickupDistances[g_adRacerPhysicsStates[i].nearbyPickupCount] =
                            distance;
                        g_adRacerPhysicsStates[i]
                            .nearbyPickups[g_adRacerPhysicsStates[i].nearbyPickupCount] = object;
                        g_adRacerPhysicsStates[i].nearbyPickupCount++;
                    } else {
                        replacement = TRACK_PICKUP_NO_REPLACEMENT;
                        farthest = distance;
                        for (j = 0; j < TRACK_PICKUP_NEARBY_CAPACITY; j++) {
                            if (farthest < g_adRacerPhysicsStates[i].nearbyPickupDistances[j]) {
                                farthest = g_adRacerPhysicsStates[i].nearbyPickupDistances[j];
                                replacement = j;
                            }
                        }
                        if (replacement != TRACK_PICKUP_NO_REPLACEMENT) {
                            g_adRacerPhysicsStates[i].nearbyPickupDistances[replacement] = distance;
                            g_adRacerPhysicsStates[i].nearbyPickups[replacement] = object;
                        }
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
                g_adRacerPhysicsStates[i].health += amount;
                if (g_adRacerPhysicsStates[i].health > TRACK_PICKUP_FULL_HEALTH) {
                    g_adRacerPhysicsStates[i].health = TRACK_PICKUP_FULL_HEALTH;
                }
                if (i < g_nActiveRaceViewportCount) {
                    PlayRacerSpatialSound(&g_adRacerPhysicsStates[i], TRACK_PICKUP_REPAIR_SOUND);
                }
                g_adRacerPhysicsStates[i].raceEventFlags |= TRACK_PICKUP_COLLECTED_EVENT;
                break;
            case TRACK_PICKUP_BOOST_VARIANT:
                g_adRacerPhysicsStates[i].boostStrength += TRACK_PICKUP_BOOST_STRENGTH;
                object->racerCooldowns[i] = TRACK_PICKUP_BOOST_COOLDOWN;
                speed = sqrtf(g_adRacerPhysicsStates[i].frameDisplacement[0] *
                                  g_adRacerPhysicsStates[i].frameDisplacement[0] +
                              g_adRacerPhysicsStates[i].frameDisplacement[1] *
                                  g_adRacerPhysicsStates[i].frameDisplacement[1] +
                              g_adRacerPhysicsStates[i].frameDisplacement[2] *
                                  g_adRacerPhysicsStates[i].frameDisplacement[2]) *
                        TRACK_PICKUP_BOOST_SPEED_SCALE;
                g_adRacerPhysicsStates[i].velocity[0] +=
                    g_adRacerPhysicsStates[i].weaponAimDirection[0] * speed;
                g_adRacerPhysicsStates[i].velocity[1] +=
                    g_adRacerPhysicsStates[i].weaponAimDirection[1] * speed;
                g_adRacerPhysicsStates[i].velocity[2] +=
                    g_adRacerPhysicsStates[i].weaponAimDirection[2] * speed;
                g_adRacerPhysicsStates[i].previousVelocity[0] +=
                    g_adRacerPhysicsStates[i].weaponAimDirection[0] * speed;
                g_adRacerPhysicsStates[i].previousVelocity[1] +=
                    g_adRacerPhysicsStates[i].weaponAimDirection[1] * speed;
                g_adRacerPhysicsStates[i].previousVelocity[2] +=
                    g_adRacerPhysicsStates[i].weaponAimDirection[2] * speed;
                break;
            default:
                SetRacerPendingWeapon((RacerState *)&g_adRacerPhysicsStates[i],
                                      object->variants[object->variantIndex]);
                if (i < g_nActiveRaceViewportCount) {
                    PlayRacerSpatialSound(&g_adRacerPhysicsStates[i], TRACK_PICKUP_WEAPON_SOUND);
                }
                g_adRacerPhysicsStates[i].raceEventFlags |= TRACK_PICKUP_COLLECTED_EVENT;
                break;
            }
            if (object->category != TRACK_PICKUP_BOOST) {
                object->phase = TRACK_PICKUP_COLLECTED_SHRINK;
            }
            return;
        }
        break;
    case TRACK_PICKUP_COLLECTED_SHRINK:
        object->angles[2] += TRACK_PICKUP_SPIN_STEP;
        object->scale -= TRACK_PICKUP_SCALE_STEP;
        if (object->scale < 0.0) {
            object->scale = 0;
            object->remainingFrames = 1;
            object->phase = TRACK_PICKUP_WAITING;
        }
        break;
    case TRACK_PICKUP_DORMANT:
        break;
    }
}
