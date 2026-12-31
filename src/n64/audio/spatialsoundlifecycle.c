#include "n64/audio/spatialsoundlifecycle.h"

#include "n64/audio/spatialsound.h"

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
    f32 *positionData = (f32 *)position;
    f32 *velocityData = (f32 *)velocity;
    switch (event) {
    case SOUND_EFFECT_CALLBACK_START:
        slot->volumeFixed16 = 0;
        slot->pan = SPATIAL_SOUND_DEFAULT_PAN;
        slot->effectsMix = 0;
        slot->pitchMultiplier = 1.0f;
        goto done;
    case SOUND_EFFECT_CALLBACK_RELEASE:
        if (requestHandle) {
            *requestHandle = SPATIAL_SOUND_RELEASED_HANDLE;
        }
        goto done;
    case SOUND_EFFECT_CALLBACK_UPDATE:
        break;
    default:
        return 0;
    }

    if (positionData) {
        f32 *pitchMultiplier;
        s32 *volumeFixed16;
        s32 *pan;
        s32 *effectsMix;

        slot->pitchMultiplier = 1.0f;
        slot->volumeFixed16 = SPATIAL_SOUND_INITIAL_VOLUME;
        slot->pan = SPATIAL_SOUND_DEFAULT_PAN;
        pitchMultiplier = &slot->pitchMultiplier;
        volumeFixed16 = &slot->volumeFixed16;
        pan = &slot->pan;
        effectsMix = &slot->effectsMix;
        slot->effectsMix = 0;
        if (velocityData) {
            CalculateSpatialSoundParameters(positionData[0],
                                            positionData[1],
                                            positionData[2],
                                            velocityData[0],
                                            velocityData[1],
                                            velocityData[2],
                                            pitchMultiplier,
                                            volumeFixed16,
                                            pan,
                                            effectsMix,
                                            listenerIndex);
        } else {
            CalculateSpatialSoundParameters(positionData[0],
                                            positionData[1],
                                            positionData[2],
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
                goto done;
            }
            goto stop;
        }
        goto done;
    }
    goto fade;

stop:
    return -1;

fade:
    {
        s32 volume = slot->volumeFixed16;
        s32 remaining = 0;

        if (volume >= SPATIAL_SOUND_FADE_STEP) {
            remaining = volume - SPATIAL_SOUND_FADE_STEP;
        }
        slot->volumeFixed16 = remaining;
        if (remaining > 0) {
            goto done;
        }
        goto stop;
    }
done:
    return 0;
}
