#include "n64/audio/musicplayback.h"

#include "n64/audio/audioinit.h"
#include "n64/audio/sound.h"

/* The USA coefficient is one ULP below 32767 divided by 2^32. */
#define MUSIC_VOLUME_NORMALIZATION 7.629161700606345e-06
#define MUSIC_MAXIMUM_VOLUME 32767.0
#define MUSIC_VOLUME_MIN(first, second) ((first) <= (second) ? (first) : (second))

enum {
    MUSIC_FADE_FULL = 65536,
    MUSIC_FADE_LAST = 65535,
    MUSIC_DMA_ALIGNMENT = 8,
    MUSIC_DMA_LENGTH_MASK = 0xfff8,
    MUSIC_VOLUME_REFRESH = 1
};

void UpdateMusicPlaybackAndFade(void) {
    u32 length;
    u32 address;
    f64 volume;
    f64 attenuation;

    switch (g_nMusicPlaybackControllerState) {
    case MUSIC_PLAYBACK_IDLE:
        if (g_nRequestedMusicSequenceIndex >= 0) {
            length = (g_pMusicSequenceFile->sequences[g_nRequestedMusicSequenceIndex].length +
                      MUSIC_DMA_ALIGNMENT - 1) &
                     MUSIC_DMA_LENGTH_MASK;
            address = g_pMusicSequenceFile->sequences[g_nRequestedMusicSequenceIndex].romAddress;
            osInvalDCache(g_pbMusicSequenceDmaBuffer, length);
            osPiStartDma(&g_sMusicSequenceDmaMessage,
                         OS_MESG_PRI_NORMAL,
                         OS_READ,
                         address,
                         g_pbMusicSequenceDmaBuffer,
                         length,
                         &g_sMusicSequenceDmaCompletionQueue);
            osRecvMesg(&g_sMusicSequenceDmaCompletionQueue, 0, OS_MESG_BLOCK);
            alCSeqNew(g_pMusicCompressedSequence, g_pbMusicSequenceDmaBuffer);
            alCSPSetSeq(g_pMusicSequencePlayer, g_pMusicCompressedSequence);
            alCSPPlay(g_pMusicSequencePlayer);
            g_nMusicFadeLevelFixed16 = 0;
            g_nMusicPlaybackControllerState = MUSIC_PLAYBACK_FADING_IN;
            g_nMusicVolumeRefreshRequested = MUSIC_VOLUME_REFRESH;
        }
        break;
    case MUSIC_PLAYBACK_FADING_IN:
        g_nMusicFadeLevelFixed16 =
            (s32)((u32)g_nMusicFadeLevelFixed16 + (u32)g_nMusicFadeInStepFixed16);
        if (g_nMusicFadeLevelFixed16 > MUSIC_FADE_LAST) {
            g_nMusicPlaybackControllerState = MUSIC_PLAYBACK_PLAYING;
            g_nMusicFadeLevelFixed16 = MUSIC_FADE_FULL;
        }
        g_nMusicVolumeRefreshRequested = MUSIC_VOLUME_REFRESH;
        break;
    case MUSIC_PLAYBACK_PLAYING:
        break;
    case MUSIC_PLAYBACK_FADING_OUT:
        g_nMusicFadeLevelFixed16 =
            (s32)((u32)g_nMusicFadeLevelFixed16 - (u32)g_nMusicFadeOutStepFixed16);
        if (g_nMusicFadeLevelFixed16 <= 0) {
            alCSPStop(g_pMusicSequencePlayer);
            g_nMusicPlaybackControllerState = MUSIC_PLAYBACK_WAITING_FOR_STOP;
            g_nMusicFadeLevelFixed16 = 0;
        }
        g_nMusicVolumeRefreshRequested = MUSIC_VOLUME_REFRESH;
        break;
    case MUSIC_PLAYBACK_WAITING_FOR_STOP:
        if (alCSPGetState(g_pMusicSequencePlayer) == AL_STOPPED) {
            g_nMusicPlaybackControllerState = MUSIC_PLAYBACK_IDLE;
        }
        break;
    }
    if (g_nMusicVolumeRefreshRequested) {
        attenuation = 0.75;
        volume = g_nMusicVolumeScale * (g_nMusicFadeLevelFixed16 * attenuation);
        alCSPSetVol(
            g_pMusicSequencePlayer,
            MUSIC_VOLUME_MIN(MUSIC_VOLUME_NORMALIZATION * volume, MUSIC_MAXIMUM_VOLUME) <= 0 ?
                0 :
                (s16)MUSIC_VOLUME_MIN(MUSIC_VOLUME_NORMALIZATION * volume, MUSIC_MAXIMUM_VOLUME));
        g_nMusicVolumeRefreshRequested = 0;
    }
}
