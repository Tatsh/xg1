#include "n64/frontend/progresspassword.h"

#include "n64/save/gamesavestate.h"

enum {
    PASSWORD_PAYLOAD_DIGITS = 4,
    PASSWORD_TRACK_COUNT = 12,
    PASSWORD_LOWERCASE_OFFSET = 'a' - 'A',
    PASSWORD_LETTER_COUNT = 'z' - 'a' + 1,
    PASSWORD_SECRET_LEVEL_HIGH_BIT = 2,
    PASSWORD_PAYLOAD_XOR_MASK = 0x7368
};

void EncodeProgressUnlockPassword(char *buffer) {
    s32 i;
    u32 bits;

    bits = 0;
    for (i = 0; i < PASSWORD_TRACK_COUNT; i++) {
        bits <<= 1;
        if (g_sLiveGameSave.tracks[i].unlocked) {
            bits |= 1;
        }
    }
    bits <<= 1;
    if (g_sLiveGameSave.unlocks.secondSeriesUnlocked) {
        bits |= 1;
    }
    bits <<= 1;
    if (g_sLiveGameSave.unlocks.thirdSeriesUnlocked) {
        bits |= 1;
    }
    bits <<= 1;
    if (g_sLiveGameSave.unlocks.secretRacerUnlocked) {
        bits |= 1;
    }
    bits <<= 1;
    if (g_sLiveGameSave.unlocks.secretRacerLevel & 1) {
        bits |= 1;
    }
    bits <<= 1;
    if (g_sLiveGameSave.unlocks.secretRacerLevel & PASSWORD_SECRET_LEVEL_HIGH_BIT) {
        bits |= 1;
    }
    bits ^= PASSWORD_PAYLOAD_XOR_MASK;
    buffer[0] = bits % PROGRESS_PASSWORD_RADIX;
    buffer[1] = (bits / PROGRESS_PASSWORD_RADIX) % PROGRESS_PASSWORD_RADIX;
    buffer[2] =
        (bits / PROGRESS_PASSWORD_RADIX / PROGRESS_PASSWORD_RADIX) % PROGRESS_PASSWORD_RADIX;
    buffer[3] =
        (bits / PROGRESS_PASSWORD_RADIX / PROGRESS_PASSWORD_RADIX / PROGRESS_PASSWORD_RADIX) %
        PROGRESS_PASSWORD_RADIX;
    buffer[4] = ((u32)buffer[0] + buffer[2]) % PROGRESS_PASSWORD_RADIX;
    buffer[5] = ((u32)buffer[1] + buffer[3]) % PROGRESS_PASSWORD_RADIX;
    buffer[PROGRESS_PASSWORD_DIGITS] = 0;
    for (i = 0; i < PROGRESS_PASSWORD_DIGITS; i++) {
        buffer[i] = g_szProgressPasswordAlphabet[(u8)buffer[i]];
    }
}

s32 DecodeProgressUnlockPassword(char *buffer) {
    s32 i;
    u32 index;
    u32 bits;

    for (i = 0; i < PROGRESS_PASSWORD_DIGITS; i++) {
        for (index = 0; index < PROGRESS_PASSWORD_RADIX; index++) {
            s32 character = buffer[i];

            if ((u8)character == (u8)g_szProgressPasswordAlphabet[index] ||
                ((u32)(character - 'a') < PASSWORD_LETTER_COUNT &&
                 (u8)character ==
                     (u8)g_szProgressPasswordAlphabet[index] + PASSWORD_LOWERCASE_OFFSET)) {
                buffer[i] = index;
                break;
            }
        }
        if (index >= PROGRESS_PASSWORD_RADIX) {
            return 0;
        }
    }
    if (buffer[PASSWORD_PAYLOAD_DIGITS] != ((u32)buffer[0] + buffer[2]) % PROGRESS_PASSWORD_RADIX) {
        return 0;
    }
    if (buffer[PASSWORD_PAYLOAD_DIGITS + 1] !=
        ((u32)buffer[1] + buffer[3]) % PROGRESS_PASSWORD_RADIX) {
        return 0;
    }
    if (buffer[PROGRESS_PASSWORD_DIGITS] != 0) {
        return 0;
    }
    bits = buffer[0];
    bits += buffer[1] * PROGRESS_PASSWORD_RADIX;
    bits += buffer[2] * (PROGRESS_PASSWORD_RADIX * PROGRESS_PASSWORD_RADIX);
    bits +=
        buffer[3] * (PROGRESS_PASSWORD_RADIX * PROGRESS_PASSWORD_RADIX * PROGRESS_PASSWORD_RADIX);
    bits ^= PASSWORD_PAYLOAD_XOR_MASK;
    if (bits & 1) {
        g_sLiveGameSave.unlocks.secretRacerLevel = PASSWORD_SECRET_LEVEL_HIGH_BIT;
    } else {
        g_sLiveGameSave.unlocks.secretRacerLevel = 0;
    }
    bits >>= 1;
    g_sLiveGameSave.unlocks.secretRacerLevel |= bits & 1 ? 1 : 0;
    bits >>= 1;
    g_sLiveGameSave.unlocks.secretRacerUnlocked = bits & 1;
    bits >>= 1;
    g_sLiveGameSave.unlocks.thirdSeriesUnlocked = bits & 1;
    bits >>= 1;
    g_sLiveGameSave.unlocks.secondSeriesUnlocked = bits & 1;
    bits >>= 1;
    for (i = PASSWORD_TRACK_COUNT - 1; i >= 0; i--) {
        g_sLiveGameSave.tracks[i].unlocked = bits & 1;
        bits >>= 1;
    }
    return 1;
}
