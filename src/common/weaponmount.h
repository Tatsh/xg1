#ifndef XG1_WEAPONMOUNT_H
#define XG1_WEAPONMOUNT_H

#include "gbi.h"

enum { WEAPON_MOUNT_CONFIGURATION_COUNT = 33, WEAPON_MOUNT_TYPE_COUNT = 34 };

typedef struct {
    s32 animationType;
    s32 activeMountMask;
    f32 yawDegrees;
    f32 position[3];
    Gfx *displayList;
} WeaponMountConfiguration;

/** @ghidraAddress USA: 0x8010a328 */
extern WeaponMountConfiguration g_adWeaponMountConfigurations[WEAPON_MOUNT_CONFIGURATION_COUNT];

/** @ghidraAddress USA: 0x8010a6c4 */
extern WeaponMountConfiguration *g_apWeaponMountConfigurationsByType[WEAPON_MOUNT_TYPE_COUNT];

#endif
