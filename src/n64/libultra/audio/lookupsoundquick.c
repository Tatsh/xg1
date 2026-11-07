#include "audio.h"

ALSound *__lookupSoundQuick(ALSeqPlayer *player, u8 key, u8 velocity, u8 channel) {
    ALInstrument *instrument = player->channels[channel].instrument;
    ALKeyMap *keyMap;
    s32 low = 1;
    s32 high = instrument->soundCount;
    s32 middle;

    while (low <= high) {
        middle = (low + high) / 2;
        keyMap = instrument->sounds[middle - 1]->keyMap;
        if (key >= keyMap->keyMin && key <= keyMap->keyMax && velocity >= keyMap->velocityMin &&
            velocity <= keyMap->velocityMax) {
            return instrument->sounds[middle - 1];
        }
        if (key < keyMap->keyMin || (velocity < keyMap->velocityMin && key <= keyMap->keyMax)) {
            high = middle - 1;
        } else {
            low = middle + 1;
        }
    }
    return 0;
}
