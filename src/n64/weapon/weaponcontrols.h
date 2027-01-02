#ifndef XG1_WEAPONCONTROLS_H
#define XG1_WEAPONCONTROLS_H

/**
 * @file
 * Secondary weapon codes, primary weapon costs, weapon sounds, and the processing of a racer's
 * fire buttons.
 */

#include "n64/audio/sound.h"
#include "n64/effect/beamemitter.h"
#include "n64/effect/collisiontrail.h"
#include "n64/effect/expandingflash.h"
#include "n64/effect/racerimpact.h"
#include "n64/frontend/gameoptions.h"
#include "n64/race/raceconfiguration.h"
#include "n64/track/portal.h"
#include "n64/track/teleportpair.h"
#include "n64/weapon/articulatedmounts.h"
#include "n64/weapon/guidedformationcreate.h"
#include "n64/weapon/guidedprojectilecreate.h"
#include "n64/weapon/pooledshots.h"
#include "n64/weapon/projectilecreate.h"
#include "n64/weapon/spreadvolley.h"
#include "n64/weapon/weaponcontroller.h"

/** Secondary weapon codes, fire events, weapon sounds, rumble, and random refill controls. */
enum {
    RACER_SECONDARY_BEAM_EMITTER = 0, /*!< Create a deployable beam emitter at the first mount. */
    RACER_SECONDARY_TRIPWIRE = 1,     /*!< Create a track tripwire trap at the first mount. */
    RACER_SECONDARY_COLLISION_TRAIL = 2, /*!< Create a collision trail behind the racer. */
    RACER_SECONDARY_ROTATING_BEAM = 3,   /*!< Consume the weapon with the deployment sound. */
    RACER_SECONDARY_RISING_LAUNCHER = 4, /*!< Consume the weapon without a sound. */
    RACER_SECONDARY_SEQUENTIAL_LAUNCHER_FIRST = 22, /*!< First code that plays the projectile
                                                      sound and records a launch tick. */
    RACER_SECONDARY_SEQUENTIAL_LAUNCHER_LAST = 25,  /*!< Last code of the sequential launchers. */
    RACER_SECONDARY_DAMAGE_FIELD = 26,              /*!< Activate the area damage field. */
    RACER_SECONDARY_PROTECTIVE_FIELD = 27,          /*!< Activate the protective field. */
    RACER_SECONDARY_AIMED_BEAM = 28,        /*!< Consume the weapon and record a launch tick. */
    RACER_SECONDARY_AREA_PROJECTILE = 29,   /*!< Create a track-guided area projectile. */
    RACER_SECONDARY_EXPANDING_FLASH = 30,   /*!< Create an expanding flash at the first mount. */
    RACER_SECONDARY_PORTAL_PAIR = 31,       /*!< Create a teleport portal pair. */
    RACER_SECONDARY_PORTAL_RETURN = 32,     /*!< Return through the portal pair placed earlier. */
    RACER_SECONDARY_CLOAK = 33,             /*!< Clear the weapon code on the press. */
    RACER_WEAPON_MOUNT_INACTIVE = -1,       /*!< Unused entry of a mount firing order. */
    RACER_WEAPON_FIRED_EVENT = 2,           /*!< Race event flag set when a weapon fires. */
    RACER_WEAPON_FINAL_SHOT_EVENT = -1,     /*!< Fire event recorded for the last shot. */
    RACER_WEAPON_EMPTY_SOUND_INTERVAL = 10, /*!< Ticks between empty-weapon sounds. */
    RACER_WEAPON_SOUND_INACTIVE = -1,       /*!< No weapon sound is requested. */
    RACER_WEAPON_SOUND_EMPTY = 16,          /*!< Sound of primary fire without energy. */
    RACER_WEAPON_SOUND_BEAM = 17,           /*!< Sustained sound of the primary beam. */
    RACER_WEAPON_SOUND_SMALL_SHOT = 18,     /*!< Sound of a small primary shot. */
    RACER_WEAPON_SOUND_LARGE_SHOT = 19,     /*!< Sound of a large primary shot. */
    RACER_WEAPON_SOUND_DEPLOYED = 20,       /*!< Sound of a deployed secondary weapon. */
    RACER_WEAPON_SOUND_PROJECTILE = 26,     /*!< Sound of a secondary projectile launch. */
    RACER_WEAPON_SOUND_FLASH = 33,          /*!< Sound of the expanding flash. */
    RACER_WEAPON_SOUND_PICKUP = 12,         /*!< Sound of a random weapon refill. */
    RACER_WEAPON_RUMBLE_DEPLOYED = 8,       /*!< Rumble request of a deployed weapon. */
    RACER_WEAPON_RUMBLE_PROJECTILE = 12,    /*!< Rumble request of a projectile launch. */
    RACER_WEAPON_RANDOM_REFILL_ENABLED = 0x400, /*!< Input option bit for random refills. */
    RACER_WEAPON_RANDOM_REFILL_CHOICES = 4      /*!< Entries in the random refill weapon table. */
};

/**
 * Primary weapon cooldown removed each update while nonzero.
 * @ghidraAddress USA: 0x8009c3e4
 */
#define PRIMARY_WEAPON_COOLDOWN_STEP 1.0f
/**
 * Beam energy cost per update, scaled by the racer's energy scale, with finish detection off.
 * @ghidraAddress USA: 0x8009c3e8
 */
#define PRIMARY_BEAM_REDUCED_ENERGY_COST 0.0415
/**
 * Beam energy cost per update, scaled by the racer's energy scale.
 * @ghidraAddress USA: 0x8009c3f0
 */
#define PRIMARY_BEAM_ENERGY_COST 0.166
/**
 * Updates between large primary shots.
 * @ghidraAddress USA: 0x8009c3f8
 */
#define PRIMARY_LARGE_SHOT_COOLDOWN 15.0f
/**
 * Large shot energy cost, scaled by the racer's energy scale, with finish detection off.
 * @ghidraAddress USA: 0x8009c400
 */
#define PRIMARY_LARGE_SHOT_REDUCED_ENERGY_COST 0.20825
/**
 * Large shot energy cost, scaled by the racer's energy scale.
 * @ghidraAddress USA: 0x8009c408
 */
#define PRIMARY_LARGE_SHOT_ENERGY_COST 0.833
/**
 * Updates between small primary shots.
 * @ghidraAddress USA: 0x8009c410
 */
#define PRIMARY_SMALL_SHOT_COOLDOWN 7.0f
/**
 * Small shot energy cost, scaled by the racer's energy scale, with finish detection off.
 * @ghidraAddress USA: 0x8009c418
 */
#define PRIMARY_SMALL_SHOT_REDUCED_ENERGY_COST 0.20825
/**
 * Small shot energy cost, scaled by the racer's energy scale.
 * @ghidraAddress USA: 0x8009c420
 */
#define PRIMARY_SMALL_SHOT_ENERGY_COST 0.833

/**
 * Weapons from which a local player without a weapon receives a random refill.
 * @ghidraAddress USA: 0x801078c0
 */
extern s32 g_anRandomRefillWeaponChoices[RACER_WEAPON_RANDOM_REFILL_CHOICES];

/** Request a racer weapon sound, updating its pending sound code.
 * The beam sound is sustained and queued only once until its callback releases it.
 * Other sounds receive a small random pitch shift and a randomized volume, then pass
 * through the racer's spatial audio controls. Remote small and large shots are quieter.
 * @param racer Racer whose sound state and spatial controls are read and updated.
 * @param sound Weapon sound sample, or a negative value to clear the request.
 * @ghidraAddress USA: 0x800b6168
 */
void PlayRacerWeaponSound(RacerPhysicsStateCandidate *racer, s32 sound);
/** Apply the racer's position and velocity to pending sound controls.
 * @param racer Source racer.
 * @param pitch Writable pitch multiplier.
 * @param volume Writable 16.16 volume.
 * @param pan Writable stereo pan.
 * @param effectsMix Writable effects mix.
 * @return Nonzero when the sound is audible and can be queued.
 * @ghidraAddress USA: 0x8005a5c0
 */
s32 CalculateRacerSpatialSoundParameters(
    RacerPhysicsStateCandidate *racer, f32 *pitch, s32 *volume, s32 *pan, s32 *effectsMix);
/** Initial pitch of the sustained weapon sound, 1.2f.
 * @ghidraAddress USA: 0x8009c37c
 */
extern const f32 g_flSustainedWeaponSoundInitialPitch;
/** Pitch decrement for an orphaned sustained sound, 0.02.
 * @ghidraAddress USA: 0x8009c380
 */
extern const f64 g_dSustainedWeaponSoundFadePitchStep;
/** Pitch threshold while the sustained weapon remains requested, 0.8.
 * @ghidraAddress USA: 0x8009c388
 */
extern const f64 g_dSustainedWeaponSoundActivePitchFloor;
/** Pitch decrement while the sustained weapon remains requested, 0.04.
 * @ghidraAddress USA: 0x8009c390
 */
extern const f64 g_dSustainedWeaponSoundActivePitchStep;
/** Maintain the sustained beam sound through start, update, and release callbacks.
 * On start, initialise pitch and controls and apply racer spatialisation. On update,
 * fade an orphaned slot or lower pitch while the racer still requests the beam.
 * Cancellation clears the stored racer pointer and queued sound code.
 * @param event Sound slot lifecycle event.
 * @param slot Writable sound slot.
 * @param userData1 Racer pointer supplied when the beam was queued; zero during orphan fade.
 * @param userData2 Unused callback payload.
 * @return Minus one when the orphan fade reaches its stop volume; zero otherwise.
 * @pre The slot is valid. A start callback supplies a valid racer pointer.
 * @ghidraAddress USA: 0x800b6014
 */
s32 HandleSustainedRacerWeaponSound(s32 event, SoundEffectSlot *slot, u32 userData1, u32 userData2);
/** Uniform scale for the single lower weapon mount, 0.5f.
 * @ghidraAddress USA: 0x8009dbf0
 */
extern const f32 g_flHalfScaleWeaponMountScale;
/** Local up-axis coordinate for the lower weapon mount, -85.0f.
 * @ghidraAddress USA: 0x8009dbf4
 */
extern const f32 g_flHalfScaleWeaponMountLocalHeight;
/** Update the half-scale weapon mount from chassis direction and controller up vector.
 * Add the rear chassis endpoint to the attachment displacement, transform a local
 * point at the fixed mount height, and store the resulting world-space mount position.
 * @param controller Writable controller with an initialised racer and attachment state.
 * @pre Chassis direction and controller up vector form a valid orientation basis.
 * @ghidraAddress USA: 0x800d17e8
 */
void UpdateHalfScaleWeaponMount(struct RacerWeaponControllerCandidate *controller);
/**
 * Process held primary fire and new secondary presses. An expired portal forces a return
 * even when the racer holds the fire button.
 * Finished racers are skipped, and the primary cooldown falls by one each update. Disrupted
 * steering, or disabled weapons outside solo score races, block both weapons. Primary fire
 * spends energy on a beam or a shot, or plays the empty sound at most every ten ticks. A new
 * secondary press fires the equipped weapon and then requests the resulting weapon sound.
 * @param input Writable input of the update; a forced portal return sets the fire button.
 * @param racer Writable racer whose weapons, energy, and fire events are updated.
 * @param previousButtons Buttons of the previous update, used to detect a new press.
 * @param mapping Button masks of the primary and secondary fire controls.
 * @ghidraAddress USA: 0x800b6320
 */
void ProcessRacerWeaponControls(RacerPhysicsInput *input,
                                RacerPhysicsStateCandidate *racer,
                                u32 previousButtons,
                                RacerPhysicsInputMapping *mapping);

#endif
