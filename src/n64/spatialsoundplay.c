#include "n64/sound.h"
#include "n64/spatialsound.h"

enum { SPATIAL_SOUND_INITIAL_PAN = 64 };

void PlaySpatialSoundWithParameters(f32 x,
                                    f32 y,
                                    f32 z,
                                    f32 velocityX,
                                    f32 velocityY,
                                    f32 velocityZ,
                                    s32 sample,
                                    s32 listenerIndex,
                                    s32 volumeFixed16) {
    f32 pitchMultiplier = g_flSpatialSoundInitialPitch;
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
