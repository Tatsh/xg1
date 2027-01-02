#ifndef XG1_WEAPONMOUNT_H
#define XG1_WEAPONMOUNT_H

/**
 * @file
 * Weapon mount configurations, glow-point tables, and deployment constants of racer weapons.
 */

#include "gbi.h"

/** Lengths of the mount configuration and glow-point tables. */
enum {
    WEAPON_MOUNT_CONFIGURATION_COUNT = 33, /*!< Entries in the mount configuration table. */
    WEAPON_MOUNT_TYPE_COUNT = 34,          /*!< Weapon types mapped to a mount configuration. */
    WEAPON_HINGED_GLOW_POINT_COUNT = 3,    /*!< Glow points of the hinged weapon model. */
    WEAPON_MOVING_GLOW_POINT_COUNT = 7,    /*!< Glow points of the moving weapon model. */
    WEAPON_COUNTER_ROTATING_GLOW_POINT_COUNT = 12, /*!< Counter-rotating model glow points. */
    WEAPON_ROTATING_BEAM_GLOW_POINT_COUNT = 3,     /*!< Glow points of the rotating beam model. */
    WEAPON_AIMED_GLOW_POINT_COUNT = 4,             /*!< Glow points of the aimed weapon model. */
    WEAPON_SCALED_ARTICULATED_GLOW_POINT_COUNT = 5 /*!< Glow points of the scaled model. */
};

/** 28-byte mount layout and model of one weapon type. */
typedef struct {
    s32 animationType;   /*!< Hinge animation, zero to three, used while retracting, at 0x0. */
    s32 activeMountMask; /*!< Initial bit per enabled mount of the five, at 0x4. */
    f32 yawDegrees;      /*!< Yaw of every mount about the Y axis in degrees, at 0x8. */
    f32 position[3];     /*!< Mount offset; X is multiplied by each mount's side sign, at 0xc. */
    Gfx *displayList;    /*!< Model drawn at each active mount, at 0x18. */
} WeaponMountConfiguration;

/** 16-byte glow point fixed to one of the controller's cached model matrices. */
typedef struct {
    f32 position[3]; /*!< Model-space position of the glow, at 0x0. */
    s32 matrixIndex; /*!< Index of the controller matrix that transforms the position, at 0xc. */
} WeaponGlowPointConfiguration;

/**
 * Mount configurations referenced from the table indexed by weapon type.
 * @ghidraAddress USA: 0x8010a328
 */
extern WeaponMountConfiguration g_adWeaponMountConfigurations[WEAPON_MOUNT_CONFIGURATION_COUNT];

/**
 * Mount configuration of each weapon type, copied to the controller when the weapon deploys.
 * @ghidraAddress USA: 0x8010a6c4
 */
extern WeaponMountConfiguration *g_apWeaponMountConfigurationsByType[WEAPON_MOUNT_TYPE_COUNT];

/**
 * Glow points that RenderRacerWeaponController draws on the hinged weapon model.
 * @ghidraAddress USA: 0x8010a800
 */
extern WeaponGlowPointConfiguration g_adWeaponHingedGlowPoints[WEAPON_HINGED_GLOW_POINT_COUNT];

/**
 * Glow points that RenderRacerWeaponController draws on the moving weapon model.
 * @ghidraAddress USA: 0x8010a830
 */
extern WeaponGlowPointConfiguration g_adWeaponMovingGlowPoints[WEAPON_MOVING_GLOW_POINT_COUNT];

/**
 * Glow points that RenderRacerWeaponController draws on the counter-rotating weapon model.
 * @ghidraAddress USA: 0x8010a8a0
 */
extern WeaponGlowPointConfiguration
    g_adWeaponCounterRotatingGlowPoints[WEAPON_COUNTER_ROTATING_GLOW_POINT_COUNT];

/**
 * Glow points that RenderRacerWeaponController draws on the rotating beam weapon model.
 * @ghidraAddress USA: 0x8010a960
 */
extern WeaponGlowPointConfiguration
    g_adWeaponRotatingBeamGlowPoints[WEAPON_ROTATING_BEAM_GLOW_POINT_COUNT];

/**
 * Glow points that RenderRacerWeaponController draws on the aimed weapon model.
 * @ghidraAddress USA: 0x8010a990
 */
extern WeaponGlowPointConfiguration g_adWeaponAimedGlowPoints[WEAPON_AIMED_GLOW_POINT_COUNT];

/**
 * Glow points that RenderRacerWeaponController draws on the scaled articulated weapon model.
 * @ghidraAddress USA: 0x8010a9f0
 */
extern WeaponGlowPointConfiguration
    g_adWeaponScaledArticulatedGlowPoints[WEAPON_SCALED_ARTICULATED_GLOW_POINT_COUNT];

/**
 * Distance along the racer's up vector of the deployment offset.
 * @ghidraAddress USA: 0x8009dbb4
 */
extern const f32 g_flWeaponDeploymentUpOffset;

/**
 * Distance behind the racer's weapon aim of the deployment offset.
 * @ghidraAddress USA: 0x8009dbb8
 */
extern const f32 g_flWeaponDeploymentForwardOffset;

/**
 * Height of the deployment arc, multiplied by the cosine of the transition weight.
 * @ghidraAddress USA: 0x8009dbc0
 */
extern const f64 g_dWeaponDeploymentArcAmplitude;

/**
 * Scale applied to the arc height and to the transition weight to give deployment progress.
 * @ghidraAddress USA: 0x8009dbc8
 */
extern const f64 g_dWeaponDeploymentWeightScale;

/**
 * Distance along the weapon aim per unit of deployment progress.
 * @ghidraAddress USA: 0x8009dbd0
 */
extern const f64 g_dWeaponDeploymentForwardDistance;

#endif
