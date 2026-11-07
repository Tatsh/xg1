#ifndef XG1_WEAPONCONTROLS_DRAFT_H
#define XG1_WEAPONCONTROLS_DRAFT_H

#include "beamemitter.h"
#include "collisiontrail.h"
#include "gameoptions.h"
#include "pooledshots.h"
#include "portal.h"
#include "raceconfiguration.h"
#include "racerimpact.h"
#include "weaponprojectile.h"

enum {
    RACER_SECONDARY_BEAM_EMITTER = 0,
    RACER_SECONDARY_TRIPWIRE = 1,
    RACER_SECONDARY_COLLISION_TRAIL = 2,
    RACER_SECONDARY_ROTATING_BEAM = 3,
    RACER_SECONDARY_RISING_LAUNCHER = 4,
    RACER_SECONDARY_SEQUENTIAL_LAUNCHER_FIRST = 22,
    RACER_SECONDARY_SEQUENTIAL_LAUNCHER_LAST = 25,
    RACER_SECONDARY_DAMAGE_FIELD = 26,
    RACER_SECONDARY_PROTECTIVE_FIELD = 27,
    RACER_SECONDARY_AIMED_BEAM = 28,
    RACER_SECONDARY_AREA_PROJECTILE = 29,
    RACER_SECONDARY_EXPANDING_FLASH = 30,
    RACER_SECONDARY_PORTAL_PAIR = 31,
    RACER_SECONDARY_PORTAL_RETURN = 32,
    RACER_SECONDARY_CLOAK = 33,
    RACER_WEAPON_MOUNT_INACTIVE = -1,
    RACER_WEAPON_FIRED_EVENT = 2,
    RACER_WEAPON_FINAL_SHOT_EVENT = -1,
    RACER_WEAPON_EMPTY_SOUND_INTERVAL = 10,
    RACER_WEAPON_SOUND_INACTIVE = -1,
    RACER_WEAPON_SOUND_EMPTY = 16,
    RACER_WEAPON_SOUND_BEAM = 17,
    RACER_WEAPON_SOUND_SMALL_SHOT = 18,
    RACER_WEAPON_SOUND_LARGE_SHOT = 19,
    RACER_WEAPON_SOUND_DEPLOYED = 20,
    RACER_WEAPON_SOUND_PROJECTILE = 26,
    RACER_WEAPON_SOUND_FLASH = 33,
    RACER_WEAPON_SOUND_PICKUP = 12,
    RACER_WEAPON_RUMBLE_DEPLOYED = 8,
    RACER_WEAPON_RUMBLE_PROJECTILE = 12,
    RACER_WEAPON_RANDOM_REFILL_ENABLED = 0x400,
    RACER_WEAPON_RANDOM_REFILL_CHOICES = 4
};

/** @ghidraAddress USA: 0x8009c3e4 */
#define PRIMARY_WEAPON_COOLDOWN_STEP 1.0f
/** @ghidraAddress USA: 0x8009c3e8 */
#define PRIMARY_BEAM_REDUCED_ENERGY_COST 0.0415
/** @ghidraAddress USA: 0x8009c3f0 */
#define PRIMARY_BEAM_ENERGY_COST 0.166
/** @ghidraAddress USA: 0x8009c3f8 */
#define PRIMARY_LARGE_SHOT_COOLDOWN 15.0f
/** @ghidraAddress USA: 0x8009c400 */
#define PRIMARY_LARGE_SHOT_REDUCED_ENERGY_COST 0.20825
/** @ghidraAddress USA: 0x8009c408 */
#define PRIMARY_LARGE_SHOT_ENERGY_COST 0.833
/** @ghidraAddress USA: 0x8009c410 */
#define PRIMARY_SMALL_SHOT_COOLDOWN 7.0f
/** @ghidraAddress USA: 0x8009c418 */
#define PRIMARY_SMALL_SHOT_REDUCED_ENERGY_COST 0.20825
/** @ghidraAddress USA: 0x8009c420 */
#define PRIMARY_SMALL_SHOT_ENERGY_COST 0.833

/** @ghidraAddress USA: 0x801078c0 */
extern s32 g_anRandomRefillWeaponChoices[RACER_WEAPON_RANDOM_REFILL_CHOICES];

/** @ghidraAddress USA: 0x800b6168 */
void PlayRacerWeaponSound(RacerPhysicsStateCandidate *racer, s32 sound);
/** @ghidraAddress USA: 0x800d1474 */
void UpdateArticulatedWeaponMounts(struct RacerWeaponControllerCandidate *controller);
/** @ghidraAddress USA: 0x800d17e8 */
void UpdateHalfScaleWeaponMount(struct RacerWeaponControllerCandidate *controller);
/** @ghidraAddress USA: 0x800d193c */
void UpdateCompoundScaleWeaponMount(struct RacerWeaponControllerCandidate *controller);
/** @ghidraAddress USA: 0x800c4dcc */
RacerWeaponProjectileCandidate *
CreateRacerWeaponProjectile(RacerPhysicsStateCandidate *racer,
                            f32 position[3],
                            ProjectileFormationPrefixCandidate *formation,
                            s32 formationIndex,
                            s32 requestSound);
/** @ghidraAddress USA: 0x800c44b8 */
void FireRacerSpreadVolley(RacerPhysicsStateCandidate *racer);
/** @ghidraAddress USA: 0x800c46b0 */
void CreateTrackGuidedProjectileFormation(RacerPhysicsStateCandidate *racer);
/** @ghidraAddress USA: 0x800d2b88 */
void CreateTrackTripwireTrap(RacerPhysicsStateCandidate *racer, f32 position[3]);
/** @ghidraAddress USA: 0x800d4f8c */
void CreateRacerTeleportPortalPair(RacerPhysicsStateCandidate *racer);
/** @ghidraAddress USA: 0x800f4c1c */
void CreateExpandingRacerFlashEffect(RacerPhysicsStateCandidate *racer, f32 position[3]);
/** @ghidraAddress USA: 0x800fe418 */
void CreateTrackGuidedAreaProjectile(RacerPhysicsStateCandidate *racer);

/**
 * @stub Exact instruction matching remains unfinished.
 * @ghidraAddress USA: 0x800b6320
 */
void ProcessRacerWeaponControls(RacerPhysicsInput *input,
                                RacerPhysicsStateCandidate *racer,
                                u32 previousButtons,
                                RacerPhysicsInputMapping *mapping);

#endif
