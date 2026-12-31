#include "n64/weapon/weaponcontrols.h"

#include "n64/weapon/tripwirecreate.h"

void ProcessRacerWeaponControls(RacerPhysicsInput *input,
                                RacerPhysicsStateCandidate *racer,
                                u32 previousButtons,
                                RacerPhysicsInputMapping *mapping) {
    s32 mount = 0;
    s16 mounts[RACER_WEAPON_MOUNT_COUNT][RACER_WEAPON_MOUNT_COUNT] = {
        {0,
         RACER_WEAPON_MOUNT_INACTIVE,
         RACER_WEAPON_MOUNT_INACTIVE,
         RACER_WEAPON_MOUNT_INACTIVE,
         RACER_WEAPON_MOUNT_INACTIVE},
        {1,
         3,
         RACER_WEAPON_MOUNT_INACTIVE,
         RACER_WEAPON_MOUNT_INACTIVE,
         RACER_WEAPON_MOUNT_INACTIVE},
        {0, 2, 4, RACER_WEAPON_MOUNT_INACTIVE, RACER_WEAPON_MOUNT_INACTIVE},
        {2, 3, 1, 4, RACER_WEAPON_MOUNT_INACTIVE},
        {4, 2, 3, 1, 0}};
    s32 sound = RACER_WEAPON_SOUND_INACTIVE;

    if (racer->finishMotionFlag) {
        return;
    }
    if (racer->primaryWeaponCooldown != 0.0f) {
        racer->primaryWeaponCooldown -= PRIMARY_WEAPON_COOLDOWN_STEP;
    }
    if (racer->steeringDisruption != 0.0f) {
        return;
    }
    if (!g_nWeaponsEnabled && !g_nFinishDetectionDisabled &&
        g_sPhysicsRaceConfiguration.mode != RACE_CONFIGURATION_SOLO_SCORE) {
        return;
    }
    if (input->buttons & mapping->primaryFireMask) {
        if ((f64)racer->weaponEnergy > 0.0) {
            switch (racer->primaryWeaponType) {
            case RACER_SHOT_OPERATION_BEAM:
                DispatchRacerShotOperation(racer, 0, RACER_SHOT_OPERATION_BEAM);
                if (g_nFinishDetectionDisabled) {
                    racer->weaponEnergy -=
                        racer->primaryWeaponEnergyScale * PRIMARY_BEAM_REDUCED_ENERGY_COST;
                } else if (g_sPhysicsRaceConfiguration.mode != RACE_CONFIGURATION_SOLO_SCORE) {
                    racer->weaponEnergy -=
                        racer->primaryWeaponEnergyScale * PRIMARY_BEAM_ENERGY_COST;
                }
                sound = RACER_WEAPON_SOUND_BEAM;
                break;
            case RACER_SHOT_OPERATION_LARGE:
                if (racer->primaryWeaponCooldown == 0.0f) {
                    DispatchRacerShotOperation(racer, 0, RACER_SHOT_OPERATION_LARGE);
                    racer->primaryWeaponCooldown = PRIMARY_LARGE_SHOT_COOLDOWN;
                    if (g_nFinishDetectionDisabled) {
                        racer->weaponEnergy -= racer->primaryWeaponEnergyScale *
                                               PRIMARY_LARGE_SHOT_REDUCED_ENERGY_COST;
                    } else if (g_sPhysicsRaceConfiguration.mode != RACE_CONFIGURATION_SOLO_SCORE) {
                        racer->weaponEnergy -=
                            racer->primaryWeaponEnergyScale * PRIMARY_LARGE_SHOT_ENERGY_COST;
                    }
                    sound = RACER_WEAPON_SOUND_LARGE_SHOT;
                }
                break;
            case RACER_SHOT_OPERATION_SMALL:
                if (racer->primaryWeaponCooldown == 0.0f) {
                    DispatchRacerShotOperation(racer, 0, RACER_SHOT_OPERATION_SMALL);
                    racer->primaryWeaponCooldown = PRIMARY_SMALL_SHOT_COOLDOWN;
                    if (g_nFinishDetectionDisabled) {
                        racer->weaponEnergy -= racer->primaryWeaponEnergyScale *
                                               PRIMARY_SMALL_SHOT_REDUCED_ENERGY_COST;
                    } else if (g_sPhysicsRaceConfiguration.mode != RACE_CONFIGURATION_SOLO_SCORE) {
                        racer->weaponEnergy -=
                            racer->primaryWeaponEnergyScale * PRIMARY_SMALL_SHOT_ENERGY_COST;
                    }
                    sound = RACER_WEAPON_SOUND_SMALL_SHOT;
                }
                break;
            }
            racer->raceEventFlags |= RACER_WEAPON_FIRED_EVENT;
        } else {
            racer->weaponEnergy = 0;
            if (racer->lastRateLimitedSoundTick <
                (s32)((u32)g_nSimulationTick - RACER_WEAPON_EMPTY_SOUND_INTERVAL)) {
                PlayRacerSpatialSound(racer, RACER_WEAPON_SOUND_EMPTY);
                racer->lastRateLimitedSoundTick = g_nSimulationTick;
            }
        }
    }
    if (racer->nWeaponCode == RACER_SECONDARY_PORTAL_RETURN &&
        racer->storedPortalProgress == PORTAL_RETURN_EXPIRED) {
        input->buttons |= mapping->weaponFireMask;
        previousButtons &= !mapping->weaponFireMask;
    }
    if ((input->buttons & mapping->weaponFireMask) &&
        !(previousButtons & mapping->weaponFireMask)) {
        racer->weaponFireEvent = 1;
        switch (racer->nWeaponCode) {
        case RACER_SECONDARY_BEAM_EMITTER:
            sound = RACER_WEAPON_SOUND_DEPLOYED;
            UpdateHalfScaleWeaponMount(racer->weaponController);
            CreateDeployableBeamEmitter(racer, racer->weaponMountPositions[0]);
            SelectRacerWeaponCode61((RacerState *)racer);
            RequestRacerControllerRumble(racer, RACER_WEAPON_RUMBLE_DEPLOYED, 0);
            break;
        case PROJECTILE_TRACK_IMPACT_LAST:
            mount++;
            /* Fall through. */
        case PROJECTILE_TRACK_IMPACT_FIRST + 3:
            mount++;
            /* Fall through. */
        case PROJECTILE_TRACK_IMPACT_FIRST + 2:
            mount++;
            /* Fall through. */
        case PROJECTILE_TRACK_IMPACT_FIRST + 1:
            mount++;
            /* Fall through. */
        case PROJECTILE_TRACK_IMPACT_FIRST:
            UpdateArticulatedWeaponMounts(racer->weaponController);
            mount = mounts[mount][racer->remainingWeaponShots - 1];
            CreateRacerWeaponProjectile(racer, racer->weaponMountPositions[mount], 0, 0, 1);
            racer->weaponFireEvent = racer->remainingWeaponShots;
            if (--racer->remainingWeaponShots == 0) {
                SelectRacerWeaponCode61((RacerState *)racer);
                racer->weaponFireEvent = RACER_WEAPON_FINAL_SHOT_EVENT;
            }
            RequestRacerControllerRumble(racer, RACER_WEAPON_RUMBLE_PROJECTILE, 0);
            sound = RACER_WEAPON_SOUND_PROJECTILE;
            racer->lastProjectileLaunchTick = g_nSimulationTick;
            break;
        case PROJECTILE_HOMING_LAST:
            mount++;
            /* Fall through. */
        case PROJECTILE_HOMING_FIRST + 3:
            mount++;
            /* Fall through. */
        case PROJECTILE_HOMING_FIRST + 2:
            mount++;
            /* Fall through. */
        case PROJECTILE_HOMING_FIRST + 1:
            mount++;
            /* Fall through. */
        case PROJECTILE_HOMING_FIRST:
            UpdateArticulatedWeaponMounts(racer->weaponController);
            mount = mounts[mount][racer->remainingWeaponShots - 1];
            CreateRacerWeaponProjectile(racer, racer->weaponMountPositions[mount], 0, 0, 1);
            racer->weaponFireEvent = racer->remainingWeaponShots;
            if (--racer->remainingWeaponShots == 0) {
                SelectRacerWeaponCode61((RacerState *)racer);
                racer->weaponFireEvent = RACER_WEAPON_FINAL_SHOT_EVENT;
            }
            RequestRacerControllerRumble(racer, RACER_WEAPON_RUMBLE_PROJECTILE, 0);
            sound = RACER_WEAPON_SOUND_PROJECTILE;
            racer->lastProjectileLaunchTick = g_nSimulationTick;
            break;
        case PROJECTILE_STRAIGHT_FIRST:
        case PROJECTILE_STRAIGHT_LAST:
            UpdateArticulatedWeaponMounts(racer->weaponController);
            FireRacerSpreadVolley(racer);
            SelectRacerWeaponCode61((RacerState *)racer);
            RequestRacerControllerRumble(racer, RACER_WEAPON_RUMBLE_PROJECTILE, 0);
            sound = RACER_WEAPON_SOUND_PROJECTILE;
            racer->lastProjectileLaunchTick = g_nSimulationTick;
            break;
        case PROJECTILE_FORMATION_FIRST:
        case PROJECTILE_FORMATION_FIRST + 1:
        case PROJECTILE_FORMATION_FIRST + 2:
        case PROJECTILE_FORMATION_FIRST + 3:
        case PROJECTILE_FORMATION_LAST:
            sound = RACER_WEAPON_SOUND_PROJECTILE;
            UpdateArticulatedWeaponMounts(racer->weaponController);
            CreateTrackGuidedProjectileFormation(racer);
            SelectRacerWeaponCode61((RacerState *)racer);
            RequestRacerControllerRumble(racer, RACER_WEAPON_RUMBLE_PROJECTILE, 0);
            break;
        case RACER_SECONDARY_TRIPWIRE:
            sound = RACER_WEAPON_SOUND_DEPLOYED;
            UpdateCompoundScaleWeaponMount(racer->weaponController);
            CreateTrackTripwireTrap(racer, racer->weaponMountPositions[0]);
            SelectRacerWeaponCode61((RacerState *)racer);
            RequestRacerControllerRumble(racer, RACER_WEAPON_RUMBLE_DEPLOYED, 0);
            break;
        case RACER_SECONDARY_COLLISION_TRAIL:
            CreateRacerCollisionTrail(racer);
            SelectRacerWeaponCode61((RacerState *)racer);
            break;
        case RACER_SECONDARY_SEQUENTIAL_LAUNCHER_FIRST:
        case RACER_SECONDARY_SEQUENTIAL_LAUNCHER_FIRST + 1:
        case RACER_SECONDARY_SEQUENTIAL_LAUNCHER_FIRST + 2:
        case RACER_SECONDARY_SEQUENTIAL_LAUNCHER_LAST:
            SelectRacerWeaponCode61((RacerState *)racer);
            RequestRacerControllerRumble(racer, RACER_WEAPON_RUMBLE_PROJECTILE, 0);
            sound = RACER_WEAPON_SOUND_PROJECTILE;
            racer->lastProjectileLaunchTick = g_nSimulationTick;
            break;
        case RACER_SECONDARY_DAMAGE_FIELD:
            racer->activeFieldMode = RACER_FIELD_AREA_DAMAGE;
            SelectRacerWeaponCode61((RacerState *)racer);
            break;
        case RACER_SECONDARY_PROTECTIVE_FIELD:
            racer->activeFieldMode = RACER_FIELD_PROTECTIVE;
            SelectRacerWeaponCode61((RacerState *)racer);
            break;
        case RACER_SECONDARY_RISING_LAUNCHER:
            SelectRacerWeaponCode61((RacerState *)racer);
            break;
        case RACER_SECONDARY_AREA_PROJECTILE:
            CreateTrackGuidedAreaProjectile(racer);
            SelectRacerWeaponCode61((RacerState *)racer);
            racer->lastProjectileLaunchTick = g_nSimulationTick;
            break;
        case RACER_SECONDARY_AIMED_BEAM:
            SelectRacerWeaponCode61((RacerState *)racer);
            racer->lastProjectileLaunchTick = g_nSimulationTick;
            break;
        case RACER_SECONDARY_EXPANDING_FLASH:
            sound = RACER_WEAPON_SOUND_FLASH;
            UpdateHalfScaleWeaponMount(racer->weaponController);
            CreateExpandingRacerFlashEffect(racer, racer->weaponMountPositions[0]);
            SelectRacerWeaponCode61((RacerState *)racer);
            RequestRacerControllerRumble(racer, RACER_WEAPON_RUMBLE_DEPLOYED, 0);
            break;
        case RACER_SECONDARY_PORTAL_PAIR:
            CreateRacerTeleportPortalPair(racer);
            racer->nWeaponCode = RACER_SECONDARY_PORTAL_RETURN;
            sound = RACER_WEAPON_SOUND_DEPLOYED;
            RequestRacerControllerRumble(racer, RACER_WEAPON_RUMBLE_DEPLOYED, 0);
            break;
        case RACER_SECONDARY_ROTATING_BEAM:
        case RACER_SECONDARY_PORTAL_RETURN:
            SelectRacerWeaponCode61((RacerState *)racer);
            sound = RACER_WEAPON_SOUND_DEPLOYED;
            RequestRacerControllerRumble(racer, RACER_WEAPON_RUMBLE_DEPLOYED, 0);
            break;
        case RACER_SECONDARY_CLOAK:
            racer->nWeaponCode = RACER_WEAPON_UNEQUIPPED;
            break;
        case RACER_WEAPON_UNEQUIPPED:
            racer->weaponFireEvent = 0;
            if ((g_dwRacerInputOptions & RACER_WEAPON_RANDOM_REFILL_ENABLED) &&
                racer->soundRacerIndex < g_nRaceLocalPlayerCount) {
                SetRacerPendingWeapon((RacerState *)racer,
                                      g_anRandomRefillWeaponChoices[GenerateBoundedGameRandom(
                                          RACER_WEAPON_RANDOM_REFILL_CHOICES)]);
                PlayRacerSpatialSound(racer, RACER_WEAPON_SOUND_PICKUP);
            }
            break;
        }
        if (racer->weaponFireEvent) {
            racer->raceEventFlags |= RACER_WEAPON_FIRED_EVENT;
        }
    }
    PlayRacerWeaponSound(racer, sound);
}
