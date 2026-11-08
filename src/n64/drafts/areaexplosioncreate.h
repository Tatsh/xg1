#ifndef XG1_N64_DRAFTS_AREAEXPLOSIONCREATE_H
#define XG1_N64_DRAFTS_AREAEXPLOSIONCREATE_H

#include "gbi.h"

/** Constructor pool kind, special source kinds, and initial simulation state. */
enum {
    AREA_CREATE_POOL_KIND = 56,         /*!< Common effect-pool code for the debris explosion. */
    AREA_CREATE_BEAM_KIND = 0,          /*!< Beam-family impact, sharing homing material/radius. */
    AREA_CREATE_TRACK_DEFEAT_KIND = 60, /*!< Track-motion defeat/detach effect with zero damage. */
    AREA_CREATE_RENDER_FLAGS = 1,       /*!< Enable the effect's ordinary visibility path. */
    AREA_CREATE_DEBRIS_FRAMES = 80,     /*!< Number of debris integration updates before expiry. */
    AREA_CREATE_SOUND_SAMPLE = 38,      /*!< Spatial explosion sound sample. */
    AREA_CREATE_SOUND_ALL_LISTENERS = -1, /*!< Let spatial sound select listeners by position. */
    AREA_CREATE_SOUND_VOLUME = 65536      /*!< Unit sound volume in unsigned 16.16 units. */
};

/** Initial shell radius. @ghidraAddress USA: 0x8009c520 */
extern const f32 g_flAreaExplosionInitialRadius;
/** Beam/homing maximum shell radius. @ghidraAddress USA: 0x8009c61c */
extern const f32 g_flAreaExplosionBeamRadius;
/** Track-impact/formation maximum shell radius. @ghidraAddress USA: 0x8009c620 */
extern const f32 g_flAreaExplosionTrackImpactRadius;
/** Straight-projectile maximum shell radius. @ghidraAddress USA: 0x8009c624 */
extern const f32 g_flAreaExplosionStraightRadius;
/** Sequential/track-defeat maximum shell radius. @ghidraAddress USA: 0x8009c628 */
extern const f32 g_flAreaExplosionSequentialRadius;
/** Beam impact minimum damage. @ghidraAddress USA: 0x8009c724 */
extern const f32 g_flAreaExplosionBeamMinimumDamage;
/** Beam impact maximum damage. @ghidraAddress USA: 0x8009c728 */
extern const f32 g_flAreaExplosionBeamMaximumDamage;
/** Homing impact maximum damage; minimum is zero. @ghidraAddress USA: 0x8009c72c */
extern const f32 g_flAreaExplosionHomingMaximumDamage;
/** Track-impact maximum damage; minimum is zero. @ghidraAddress USA: 0x8009c730 */
extern const f32 g_flAreaExplosionTrackImpactMaximumDamage;
/** Formation minimum damage. @ghidraAddress USA: 0x8009c734 */
extern const f32 g_flAreaExplosionFormationMinimumDamage;
/** Formation maximum damage. @ghidraAddress USA: 0x8009c738 */
extern const f32 g_flAreaExplosionFormationMaximumDamage;
/** Straight-projectile maximum damage; minimum is zero. @ghidraAddress USA: 0x8009c73c */
extern const f32 g_flAreaExplosionStraightMaximumDamage;
/** Sequential maximum damage; minimum is zero. @ghidraAddress USA: 0x8009c740 */
extern const f32 g_flAreaExplosionSequentialMaximumDamage;
/** Convert maximum radius to debris base scale in double precision.
 * @ghidraAddress USA: 0x8009c748
 */
extern const f64 g_dAreaExplosionRadiusToDebrisScale;
/** Debris launch-speed multiplier after narrowing the base scale to float.
 * @ghidraAddress USA: 0x8009c750
 */
extern const f32 g_flAreaExplosionDebrisSpeedScale;
/** Fifteen-command common projectile shell texture material.
 * @ghidraAddress USA: 0x80108d70
 */
extern Gfx g_adAreaExplosionProjectileMaterial[15];
/** Fifteen-command beam/homing shell texture material.
 * @ghidraAddress USA: 0x80108de8
 */
extern Gfx g_adAreaExplosionBeamMaterial[15];
/** Ten fixed XYZ launch directions, multiplied by radius-dependent debris speed.
 * @ghidraAddress USA: 0x80108ed8
 */
extern const f32 g_adAreaExplosionDebrisLaunchDirections[10][3];
/** Ten debris display-list pointers, cycling through three verified meshes.
 * @ghidraAddress USA: 0x80108fc8
 */
extern Gfx *g_apAreaExplosionDebrisModels[10];

/**
 * Allocate and initialise an expanding shell, ten debris pieces, and spatial sound.
 * Select radius/material and damage from the source kind's verified family. Unlisted kinds
 * preserve previous radius, material, and damage values in the reused pool slot. Track-defeat
 * kind explicitly clears damage. Derive speed using a double radius scale, narrow to float,
 * then multiply by the float speed multiplier. Initialise debris positions to the copied
 * origin, angles to zero, velocities from the launch table, and models from the pointer table.
 * Include every racer whose excluded-mask bit is clear. A random degree value initialises
 * texture phase. Play sound using the original position pointer after the random call.
 * @param position Readable three-component world-space origin.
 * @param direction Readable four-float vector; elements one through three supply acceleration.
 * Element zero is ignored, matching callers passing the gravity magnitude before its vector.
 * @param excludedMask Racer bits omitted from the stored included mask; independent of damage.
 * @param kind Source weapon/effect kind retained in the effect.
 * @return One after successful initialisation; zero if the pool allocator returns null.
 * @pre Inputs remain readable through the sound call. Racer count is between zero and eight.
 * Launch/model tables, random service, and spatial sound are initialised. Existing pool tail
 * storage remains unfinished. Unlisted kinds require valid retained radius/material/damage.
 * @ghidraAddress USA: 0x800b6a90
 */
s32 CreateAreaExplosionWithDebris(f32 position[3], f32 direction[4], s32 excludedMask, s32 kind);

#endif
