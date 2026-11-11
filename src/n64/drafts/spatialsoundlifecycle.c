#include "n64/drafts/spatialsoundlifecycle.h"

#include "n64/spatialsound.h"

enum {
    SPATIAL_SOUND_INITIAL_VOLUME = 0x10000,
    SPATIAL_SOUND_DEFAULT_PAN = 64,
    SPATIAL_SOUND_FADE_STEP = 0x2000,
    SPATIAL_SOUND_RELEASED_HANDLE = -1
};

s32 HandleSpatialSoundLifecycle(u32 event,
                                SoundEffectSlot *slot,
                                const f32 *position,
                                const f32 *velocity,
                                s32 listenerIndex,
                                s32 stopWhenSilent,
                                s32 *requestHandle) {
    switch (event) {
    case SOUND_EFFECT_CALLBACK_START:
        slot->volumeFixed16 = 0;
        slot->pan = SPATIAL_SOUND_DEFAULT_PAN;
        slot->effectsMix = 0;
        slot->pitchMultiplier = 1.0f;
        return 0;
    case SOUND_EFFECT_CALLBACK_RELEASE:
        if (requestHandle) {
            *requestHandle = SPATIAL_SOUND_RELEASED_HANDLE;
        }
        return 0;
    case SOUND_EFFECT_CALLBACK_UPDATE:
        break;
    default:
        return 0;
    }

    if (position) {
        f32 *pitchMultiplier;
        s32 *volumeFixed16;
        s32 *pan;
        s32 *effectsMix;

        slot->volumeFixed16 = SPATIAL_SOUND_INITIAL_VOLUME;
        slot->pan = SPATIAL_SOUND_DEFAULT_PAN;
        pitchMultiplier = &slot->pitchMultiplier;
        volumeFixed16 = &slot->volumeFixed16;
        pan = &slot->pan;
        effectsMix = &slot->effectsMix;
        slot->effectsMix = 0;
        slot->pitchMultiplier = 1.0f;
        if (velocity) {
            f32 velocityY = velocity[1];
            f32 velocityZ = velocity[2];

            CalculateSpatialSoundParameters(position[0],
                                            position[1],
                                            position[2],
                                            velocity[0],
                                            velocityY,
                                            velocityZ,
                                            pitchMultiplier,
                                            volumeFixed16,
                                            pan,
                                            effectsMix,
                                            listenerIndex);
        } else {
            CalculateSpatialSoundParameters(position[0],
                                            position[1],
                                            position[2],
                                            0.0f,
                                            0.0f,
                                            0.0f,
                                            pitchMultiplier,
                                            volumeFixed16,
                                            pan,
                                            effectsMix,
                                            listenerIndex);
        }
        if (stopWhenSilent) {
            if (slot->volumeFixed16 > 0) {
                return 0;
            }
            goto stop;
        }
        return 0;
    }

    {
        s32 volume = slot->volumeFixed16;
        s32 remaining = 0;

        if (volume >= SPATIAL_SOUND_FADE_STEP) {
            remaining = volume - SPATIAL_SOUND_FADE_STEP;
        }
        slot->volumeFixed16 = remaining;
        if (remaining <= 0) {
            goto stop;
        }
    }
    return 0;

stop:
    return -1;
}
