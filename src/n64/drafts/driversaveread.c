#include "n64/drafts/driversaveread.h"

#include "n64/libultra/include/io.h"

static __inline__ s8 ReadDriverByte(const u8 **source, s32 *remaining) {
    u8 value;

    if (*remaining >= 1) {
        value = **source;
        ++*source;
        --*remaining;
        return value;
    }
    return 0;
}

static __inline__ s16 ReadDriverHalfword(const u8 **source, s32 *remaining) {
    u32 high, low;
    const u8 *cursor;

    if (*remaining >= 2) {
        cursor = *source;
        high = *cursor++;
        low = *cursor++;
        *source = cursor;
        *remaining -= 2;
        return low | (high << 8);
    }
    return 0;
}

static __inline__ s32 ClampDriverValue(s32 value, s32 low, s32 high) {
    if (value < low) {
        value = low;
    } else if (high < value) {
        value = high;
    }
    return value;
}

void DeserializeDriverSaveRecord(const u8 **source,
                                 s32 *remaining,
                                 DriverSaveProfileCandidate *profile) {
    const u8 *cursor = *source;
    s32 length = *remaining;
    s32 index;
    s32 value;

    profile->identity.points = ReadDriverHalfword(&cursor, &length);
    value = (s8)ReadDriverByte(&cursor, &length);
    profile->identity.controllerIndex = ClampDriverValue(value, -1, MAXCONTROLLERS - 1);
    value = (s8)ReadDriverByte(&cursor, &length);
    profile->identity.vehicleIndex = ClampDriverValue(value, 0, DRIVER_SAVE_MAX_VEHICLE);
    for (index = 0; index < GAME_SAVE_GRID_SLOTS; index++) {
        profile->identity.finishPlaceCounts[index] = ReadDriverByte(&cursor, &length);
    }
    value = (s8)ReadDriverByte(&cursor, &length);
    value = ClampDriverValue(value, 0, DRIVER_SAVE_MAX_RATING);
    profile->identity.resultRating = value;
    for (index = 0; index < SAVE_NAME_CHARACTERS; index++) {
        profile->identity.name[index] = ReadDriverByte(&cursor, &length);
    }
    profile->identity.name[index] = 0;
    profile->identity.nameConfirmed = (s8)ReadDriverByte(&cursor, &length);
    profile->identity.humanControlled = (s8)ReadDriverByte(&cursor, &length);
    profile->bindings.actions.speedControlMask = 1U << ReadDriverByte(&cursor, &length);
    profile->bindings.actions.secondaryActionMask = 1U << ReadDriverByte(&cursor, &length);
    profile->bindings.actions.cameraCycleMask = 1U << ReadDriverByte(&cursor, &length);
    profile->bindings.actions.forcedMovementButtonMask = 1U << ReadDriverByte(&cursor, &length);
    profile->bindings.actions.boostButtonMask = 1U << ReadDriverByte(&cursor, &length);
    profile->bindings.actions.primaryFireMask = 1U << ReadDriverByte(&cursor, &length);
    profile->bindings.actions.weaponFireMask = 1U << ReadDriverByte(&cursor, &length);
    profile->bindings.actions.racerLabelDisplayMask = 1U << ReadDriverByte(&cursor, &length);
    *source = cursor;
    *remaining = length;
}
