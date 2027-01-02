#ifndef XG1_N64_AREAEXPLOSIONCREATE_H
#define XG1_N64_AREAEXPLOSIONCREATE_H

/**
 * @file
 * Constants, materials, debris tables, and the constructor of the area explosion effect.
 */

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

/** Initial shell radius. */
#define AREA_EXPLOSION_INITIAL_RADIUS 0.1f
/** Beam/homing maximum shell radius. */
#define AREA_EXPLOSION_BEAM_RADIUS 14.0f
/** Track-impact/formation maximum shell radius. */
#define AREA_EXPLOSION_TRACK_IMPACT_RADIUS 10.5f
/** Straight-projectile maximum shell radius. */
#define AREA_EXPLOSION_STRAIGHT_RADIUS 7.0f
/** Sequential/track-defeat maximum shell radius. */
#define AREA_EXPLOSION_SEQUENTIAL_RADIUS 5.0f
/** Beam impact minimum damage. */
#define AREA_EXPLOSION_BEAM_MINIMUM_DAMAGE 20.0f
/** Beam impact maximum damage. */
#define AREA_EXPLOSION_BEAM_MAXIMUM_DAMAGE 30.0f
/** Homing impact maximum damage; minimum is zero. */
#define AREA_EXPLOSION_HOMING_MAXIMUM_DAMAGE 30.0f
/** Track-impact maximum damage; minimum is zero. */
#define AREA_EXPLOSION_TRACK_IMPACT_MAXIMUM_DAMAGE 50.0f
/** Formation minimum damage. */
#define AREA_EXPLOSION_FORMATION_MINIMUM_DAMAGE 20.0f
/** Formation maximum damage. */
#define AREA_EXPLOSION_FORMATION_MAXIMUM_DAMAGE 40.0f
/** Straight-projectile maximum damage; minimum is zero. */
#define AREA_EXPLOSION_STRAIGHT_MAXIMUM_DAMAGE 25.0f
/** Sequential maximum damage; minimum is zero. */
#define AREA_EXPLOSION_SEQUENTIAL_MAXIMUM_DAMAGE 10.0f
/** Convert maximum radius to debris base scale in double precision. */
#define AREA_EXPLOSION_RADIUS_TO_DEBRIS_SCALE 0.07142857142857142
/** Debris launch-speed multiplier after narrowing the base scale to float. */
#define AREA_EXPLOSION_DEBRIS_SPEED_SCALE 16.0f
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
extern f32 g_adAreaExplosionDebrisLaunchDirections[10][3];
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
