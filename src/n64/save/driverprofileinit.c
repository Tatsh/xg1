#include "n64/save/driverprofileinit.h"

#include <stddef.h>

enum {
    DRIVER_PROFILE_HUMAN_VEHICLES = 8,
    DRIVER_PROFILE_AI_VEHICLES = 7,
    DRIVER_PROFILE_LOCAL_CONTROLLERS = 4,
    DRIVER_PROFILE_DECIMAL_BASE = 10,
    DRIVER_PROFILE_NO_CONTROLLER = -1,
    DRIVER_PROFILE_SPEED_BUTTON = 0x2000,
    DRIVER_PROFILE_SECONDARY_BUTTON = 0x10,
    DRIVER_PROFILE_CAMERA_BUTTON = 0x8,
    DRIVER_PROFILE_FORCED_MOVEMENT_BUTTON = 0x4000,
    DRIVER_PROFILE_BOOST_BUTTON = 0x4,
    DRIVER_PROFILE_PRIMARY_FIRE_BUTTON = 0x8000,
    DRIVER_PROFILE_WEAPON_FIRE_BUTTON = 0x1,
    DRIVER_PROFILE_LABEL_BUTTON = 0x20,
    DRIVER_PROFILE_EXTRA_BUTTON = 0x2
};

void InitializeDriverProfile(DriverSaveProfileCandidate *profile, s32 index, s32 human) {
    char *cursor = profile->identity.name;
    const u8 *source;
    s32 place;
    s32 number;
    u8 *finishCount;

    profile->identity.points = 0;
    profile->identity.vehicleIndex =
        human ? index % DRIVER_PROFILE_HUMAN_VEHICLES : index % DRIVER_PROFILE_AI_VEHICLES;
    profile->identity.controllerIndex =
        human ? index % DRIVER_PROFILE_LOCAL_CONTROLLERS : DRIVER_PROFILE_NO_CONTROLLER;
    place = GAME_SAVE_GRID_SLOTS - 1;
    finishCount = (u8 *)profile + GAME_SAVE_GRID_SLOTS - 1;
    /* Preserve the descending byte cursor and the verified field offset. */
    do {
        finishCount[offsetof(ResultsDriverProfilePrefixCandidate, finishPlaceCounts)] = 0;
        place--;
        finishCount--;
    } while (place >= 0);
    profile->identity.resultRating = 0;

    if (human) {
        *cursor++ = 'P';
        *cursor++ = 'l';
        *cursor++ = 'a';
        *cursor++ = 'y';
        *cursor++ = 'e';
        *cursor++ = 'r';
        number = index + 1;
        if (number >= DRIVER_PROFILE_DECIMAL_BASE) {
            *cursor++ = number / DRIVER_PROFILE_DECIMAL_BASE + '0';
            number %= DRIVER_PROFILE_DECIMAL_BASE;
        }
        *cursor++ = number + '0';
    } else {
        source = (const u8 *)g_apDefaultRacerNames[index];
        while (*source) {
            *cursor++ = *source++;
        }
    }
    *cursor = 0;
    profile->bindings.actions.speedControlMask = DRIVER_PROFILE_SPEED_BUTTON;
    profile->bindings.actions.secondaryActionMask = DRIVER_PROFILE_SECONDARY_BUTTON;
    profile->bindings.actions.cameraCycleMask = DRIVER_PROFILE_CAMERA_BUTTON;
    profile->bindings.actions.forcedMovementButtonMask = DRIVER_PROFILE_FORCED_MOVEMENT_BUTTON;
    profile->bindings.actions.boostButtonMask = DRIVER_PROFILE_BOOST_BUTTON;
    profile->bindings.actions.primaryFireMask = DRIVER_PROFILE_PRIMARY_FIRE_BUTTON;
    profile->bindings.actions.weaponFireMask = DRIVER_PROFILE_WEAPON_FIRE_BUTTON;
    profile->bindings.actions.racerLabelDisplayMask = DRIVER_PROFILE_LABEL_BUTTON;
    profile->identity.nameConfirmed = 0;
    profile->identity.humanControlled = human;
    profile->bindings.buttons[8] = DRIVER_PROFILE_EXTRA_BUTTON;
}
