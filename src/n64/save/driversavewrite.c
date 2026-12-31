#include "n64/save/gamesavewrite.h"

static __inline__ void WriteDriverByte(u8 **destination, u32 *size, u8 value) {
    u8 *cursor = *destination;

    if (cursor) {
        *cursor++ = value;
        *destination = cursor;
    }
    ++*size;
}

static __inline__ void WriteDriverHalfword(u8 **destination, u32 *size, u16 value) {
    u8 *cursor = *destination;

    if (cursor) {
        *cursor++ = value >> 8;
        *cursor++ = (u8)value;
        *destination = cursor;
    }
    *size += 2;
}

static __inline__ u32 EncodeDriverButton(u32 buttons) {
    u32 index = 0;

    while ((1U << index) < buttons) {
        index++;
    }
    return index;
}

void SerializeDriverSaveRecord(u8 **destination, u32 *size, DriverSaveProfileCandidate *profile) {
    u8 *cursor = *destination;
    u32 length = *size;
    s32 index;
    u8 button;

    WriteDriverHalfword(&cursor, &length, profile->identity.points);
    WriteDriverByte(&cursor, &length, profile->identity.controllerIndex);
    WriteDriverByte(&cursor, &length, profile->identity.vehicleIndex);
    for (index = 0; index < GAME_SAVE_GRID_SLOTS; index++) {
        WriteDriverByte(&cursor, &length, profile->identity.finishPlaceCounts[index]);
    }
    WriteDriverByte(&cursor, &length, profile->identity.resultRating);
    for (index = 0; index < SAVE_NAME_CHARACTERS; index++) {
        WriteDriverByte(&cursor, &length, profile->identity.name[index]);
    }
    WriteDriverByte(&cursor, &length, profile->identity.nameConfirmed);
    WriteDriverByte(&cursor, &length, profile->identity.humanControlled);
    button = EncodeDriverButton(profile->bindings.actions.speedControlMask);
    WriteDriverByte(&cursor, &length, button);
    button = EncodeDriverButton(profile->bindings.actions.secondaryActionMask);
    WriteDriverByte(&cursor, &length, button);
    button = EncodeDriverButton(profile->bindings.actions.cameraCycleMask);
    WriteDriverByte(&cursor, &length, button);
    button = EncodeDriverButton(profile->bindings.actions.forcedMovementButtonMask);
    WriteDriverByte(&cursor, &length, button);
    button = EncodeDriverButton(profile->bindings.actions.boostButtonMask);
    WriteDriverByte(&cursor, &length, button);
    button = EncodeDriverButton(profile->bindings.actions.primaryFireMask);
    WriteDriverByte(&cursor, &length, button);
    button = EncodeDriverButton(profile->bindings.actions.weaponFireMask);
    WriteDriverByte(&cursor, &length, button);
    button = EncodeDriverButton(profile->bindings.actions.racerLabelDisplayMask);
    WriteDriverByte(&cursor, &length, button);
    *destination = cursor;
    *size = length;
}
