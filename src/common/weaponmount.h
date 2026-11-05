#ifndef XG1_WEAPONMOUNT_H
#define XG1_WEAPONMOUNT_H

#include "gbi.h"

enum {
    WEAPON_MOUNT_CONFIGURATION_COUNT = 33,
    WEAPON_MOUNT_TYPE_COUNT = 34,
    WEAPON_HINGED_GLOW_POINT_COUNT = 3,
    WEAPON_MOVING_GLOW_POINT_COUNT = 7,
    WEAPON_COUNTER_ROTATING_GLOW_POINT_COUNT = 12,
    WEAPON_ROTATING_BEAM_GLOW_POINT_COUNT = 3,
    WEAPON_AIMED_GLOW_POINT_COUNT = 4,
    WEAPON_SCALED_ARTICULATED_GLOW_POINT_COUNT = 5
};

typedef struct {
    s32 animationType;
    s32 activeMountMask;
    f32 yawDegrees;
    f32 position[3];
    Gfx *displayList;
} WeaponMountConfiguration;

typedef struct {
    f32 position[3];
    s32 matrixIndex;
} WeaponGlowPointConfiguration;

/** @ghidraAddress USA: 0x8010a328 */
extern WeaponMountConfiguration g_adWeaponMountConfigurations[WEAPON_MOUNT_CONFIGURATION_COUNT];

/** @ghidraAddress USA: 0x8010a6c4 */
extern WeaponMountConfiguration *g_apWeaponMountConfigurationsByType[WEAPON_MOUNT_TYPE_COUNT];

/** @ghidraAddress USA: 0x8010a800 */
extern WeaponGlowPointConfiguration g_adWeaponHingedGlowPoints[WEAPON_HINGED_GLOW_POINT_COUNT];

/** @ghidraAddress USA: 0x8010a830 */
extern WeaponGlowPointConfiguration g_adWeaponMovingGlowPoints[WEAPON_MOVING_GLOW_POINT_COUNT];

/** @ghidraAddress USA: 0x8010a8a0 */
extern WeaponGlowPointConfiguration
    g_adWeaponCounterRotatingGlowPoints[WEAPON_COUNTER_ROTATING_GLOW_POINT_COUNT];

/** @ghidraAddress USA: 0x8010a960 */
extern WeaponGlowPointConfiguration
    g_adWeaponRotatingBeamGlowPoints[WEAPON_ROTATING_BEAM_GLOW_POINT_COUNT];

/** @ghidraAddress USA: 0x8010a990 */
extern WeaponGlowPointConfiguration g_adWeaponAimedGlowPoints[WEAPON_AIMED_GLOW_POINT_COUNT];

/** @ghidraAddress USA: 0x8010a9f0 */
extern WeaponGlowPointConfiguration
    g_adWeaponScaledArticulatedGlowPoints[WEAPON_SCALED_ARTICULATED_GLOW_POINT_COUNT];

/** @ghidraAddress USA: 0x8009dbb4 */
extern const f32 g_flWeaponDeploymentUpOffset;

/** @ghidraAddress USA: 0x8009dbb8 */
extern const f32 g_flWeaponDeploymentForwardOffset;

/** @ghidraAddress USA: 0x8009dbc0 */
extern const f64 g_dWeaponDeploymentArcAmplitude;

/** @ghidraAddress USA: 0x8009dbc8 */
extern const f64 g_dWeaponDeploymentWeightScale;

/** @ghidraAddress USA: 0x8009dbd0 */
extern const f64 g_dWeaponDeploymentForwardDistance;

#endif
