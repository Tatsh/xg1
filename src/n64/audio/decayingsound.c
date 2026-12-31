#include "n64/audio/sound.h"
#include "n64/audio/spatialsoundlifecycle.h"

enum { DECAYING_POSITIONAL_SOUND_LISTENER_AUTO = -1, DECAYING_POSITIONAL_SOUND_STOP = -1 };

s32 HandleDecayingPositionalSound(s32 event, SoundEffectSlot *slot, u32 userData1, u32 userData2) {
    const f32 *position;
    s32 *requestHandle;
    s32 result;
    s32 volume;

    position = (const f32 *)userData1;
    requestHandle = (s32 *)userData2;
    if (position != 0) {
        result = HandleSpatialSoundLifecycle(
            event, slot, position, 0, DECAYING_POSITIONAL_SOUND_LISTENER_AUTO, 0, requestHandle);
        if (result == 0) {
            volume = (s32)((f64)slot->volumeFixed16 * g_dDecayingPositionalSoundVolumeGain -
                           g_dDecayingPositionalSoundVolumeOffset);
            slot->volumeFixed16 = volume;
            if (volume <= 0) {
                return DECAYING_POSITIONAL_SOUND_STOP;
            }
        }
        return result;
    } else {
        return HandleSpatialSoundLifecycle(
            event, slot, 0, 0, DECAYING_POSITIONAL_SOUND_LISTENER_AUTO, 0, requestHandle);
    }
}
