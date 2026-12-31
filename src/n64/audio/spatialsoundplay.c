#include "n64/audio/sound.h"
#include "n64/audio/spatialsound.h"

enum { SPATIAL_SOUND_INITIAL_PAN = 64 };

#define SPATIAL_SOUND_INITIAL_PITCH 1.0f

#ifndef XG1_SPATIAL_SOUND_PLAY_DEFINITION
#define XG1_SPATIAL_SOUND_PLAY_DEFINITION
#endif

XG1_SPATIAL_SOUND_PLAY_DEFINITION void PlaySpatialSoundWithParameters(f32 x,
                                                                      f32 y,
                                                                      f32 z,
                                                                      f32 velocityX,
                                                                      f32 velocityY,
                                                                      f32 velocityZ,
                                                                      s32 sample,
                                                                      s32 listenerIndex,
                                                                      s32 volumeFixed16) {
    f32 pitchMultiplier = SPATIAL_SOUND_INITIAL_PITCH;
    s32 pan = SPATIAL_SOUND_INITIAL_PAN;
    s32 effectsMix = 0;

    if (CalculateSpatialSoundParameters(x,
                                        y,
                                        z,
                                        velocityX,
                                        velocityY,
                                        velocityZ,
                                        &pitchMultiplier,
                                        &volumeFixed16,
                                        &pan,
                                        &effectsMix,
                                        listenerIndex)) {
        QueueSoundEffectWithControls(sample, pitchMultiplier, volumeFixed16, pan, effectsMix);
    }
}
