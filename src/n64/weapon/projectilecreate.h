#ifndef XG1_N64_PROJECTILECREATE_H
#define XG1_N64_PROJECTILECREATE_H

/**
 * @file
 * Trail and model display lists, initial constants, and the constructor of racer weapon
 * projectiles.
 */

#include "n64/weapon/weaponprojectile.h"

/** Projectile allocation, initial rotation, and lifetime controls. */
enum {
    PROJECTILE_INITIAL_ANGLE_RANGE = -32768, /*!< Signed argument to the binary-angle generator. */
    PROJECTILE_INITIAL_ANGLE_STEP = 4096,    /*!< One sixteenth of a binary turn per update. */
    PROJECTILE_ANGLE_TURN_CHOICES = 2,     /*!< Random choices of positive or negative rotation. */
    PROJECTILE_INITIAL_LIFETIME = 600,     /*!< Initial updates before the terminal transition. */
    PROJECTILE_INITIAL_IMPACT_DELAY = 4,   /*!< Initial collision delay for ordinary projectiles. */
    PROJECTILE_FORMATION_IMPACT_DELAY = 2, /*!< Initial collision delay for formation members. */
    PROJECTILE_TRACKING_SOUND_DISABLED = -1, /*!< Owner is outside the sound-racer range. */
    PROJECTILE_TRAIL_BUFFER_UNCACHED = -1 /*!< Trail vertices have not been generated for a bank. */
};

/** Default maximum trail radius, in world units. @ghidraAddress USA: 0x8009cd70 */
extern const f32 g_flProjectileInitialTrailRadius;
/** Default radius restart fraction, applied in double precision. @ghidraAddress USA: 0x8009cd78 */
extern const f64 g_dProjectileTrailRestartFraction;
/** Default radius increment per trail update. @ghidraAddress USA: 0x8009cd80 */
extern const f32 g_flProjectileInitialRadiusStep;
/** Straight-projectile maximum trail radius. @ghidraAddress USA: 0x8009cdcc */
extern const f32 g_flStraightProjectileTrailRadius;
/** Straight-projectile restart fraction, in double precision. @ghidraAddress USA: 0x8009cdd0 */
extern const f64 g_dStraightProjectileRestartFraction;
/** Straight-projectile radius increment per update. @ghidraAddress USA: 0x8009cdd8 */
extern const f32 g_flStraightProjectileRadiusStep;
/** Owner aim-vector multiplier, evaluated in double precision. @ghidraAddress USA: 0x8009cde0 */
extern const f64 g_dProjectileInitialSpeed;

/** Track-impact trail texture commands. @ghidraAddress USA: 0x80109d30 */
extern Gfx g_adTrackImpactProjectileTrailMaterial[15];
/** Homing trail texture commands. @ghidraAddress USA: 0x80109da8 */
extern Gfx g_adHomingProjectileTrailMaterial[15];
/** Straight-projectile trail texture commands. @ghidraAddress USA: 0x80109e20 */
extern Gfx g_adStraightProjectileTrailMaterial[15];
/** Formation-member trail texture commands. @ghidraAddress USA: 0x80109e98 */
extern Gfx g_adFormationProjectileTrailMaterial[15];
/** Track-impact projectile model commands. @ghidraAddress USA: 0x801343c0 */
extern Gfx g_adTrackImpactProjectileModel[197];
/** Homing projectile model commands. @ghidraAddress USA: 0x801349e8 */
extern Gfx g_adHomingProjectileModel[184];
/** Straight-projectile model commands. @ghidraAddress USA: 0x801355b0 */
extern Gfx g_adStraightProjectileModel[135];
/** Formation-member model commands. @ghidraAddress USA: 0x80134fa8 */
extern Gfx g_adFormationProjectileModel[193];

/**
 * Allocate a racer projectile, initialise its trail, and acquire a reusable lens flare.
 * Failure returns null before random generation or flare acquisition. Successful allocation
 * preserves effect-specific fields not written for the selected kind. Homing kinds clear the
 * target and enable a search interval; other kinds preserve the prior target/search storage.
 * @param racer Nonnull complete racer with valid weapon, aim, up-vector, and path fields.
 * @param position Readable three-float initial position in world units.
 * @param formation Formation controller pointer stored without dereferencing; null is allowed.
 * @param formationIndex Member index stored as a signed halfword.
 * @param requestSound Nonzero selects pending sound; zero selects the absent-sound sentinel.
 * @return Allocated projectile, or null when the free combat list is empty.
 * @pre Pool, random state, reusable flares, and racer array are initialised and disjoint.
 * @pre Formation-member indices used by later updates address the supplied controller.
 * @ghidraAddress USA: 0x800c4dcc
 */
RacerWeaponProjectileCandidate *
CreateRacerWeaponProjectile(RacerPhysicsStateCandidate *racer,
                            f32 position[3],
                            ProjectileFormationPrefixCandidate *formation,
                            s32 formationIndex,
                            s32 requestSound);

#endif
