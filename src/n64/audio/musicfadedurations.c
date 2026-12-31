#include "n64/audio/musicplayback.h"
#include "n64/audio/sound.h"

enum { MUSIC_FADE_FULL_SCALE = 65536, MUSIC_FADE_MINIMUM_DIVISOR = 2 };

void SetMusicFadeDurations(s32 stopTicks, s32 startTicks) {
    g_nMusicFadeOutStepFixed16 = MUSIC_FADE_FULL_SCALE;
    if ((stopTicks <= MUSIC_FADE_FULL_SCALE ? stopTicks : MUSIC_FADE_FULL_SCALE) >=
        MUSIC_FADE_MINIMUM_DIVISOR) {
        if (stopTicks > MUSIC_FADE_FULL_SCALE) {
            stopTicks = MUSIC_FADE_FULL_SCALE;
        }
        g_nMusicFadeOutStepFixed16 = MUSIC_FADE_FULL_SCALE / stopTicks;
    }

    g_nMusicFadeInStepFixed16 = MUSIC_FADE_FULL_SCALE;
    if ((startTicks <= MUSIC_FADE_FULL_SCALE ? startTicks : MUSIC_FADE_FULL_SCALE) >=
        MUSIC_FADE_MINIMUM_DIVISOR) {
        if (startTicks > MUSIC_FADE_FULL_SCALE) {
            startTicks = MUSIC_FADE_FULL_SCALE;
        }
        g_nMusicFadeInStepFixed16 = MUSIC_FADE_FULL_SCALE / startTicks;
    }
}
