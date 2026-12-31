#include "n64/audio/sound.h"
#include "n64/audio/spatialsound.h"
#include "n64/scene/scene.h"

enum { OBJECT_PROX_SOUND_REFRESH_MASK = 3 };

/** Listener distance used to start a stationary object sound, in world units. */
#define OBJECT_PROX_SOUND_RANGE 19114.666f

void UpdateObjectProxSfx(s32 sample, f32 position[3], s32 *soundHandle) {
    if (*soundHandle < 0 && (g_nSimulationTick & OBJECT_PROX_SOUND_REFRESH_MASK) == 0 &&
        IsPointWithinAudioListenerRange(position, OBJECT_PROX_SOUND_RANGE)) {
        *soundHandle = QueueCallbackSoundEffect(
            sample, HandleDecayingPositionalSound, (u32)position, (u32)soundHandle);
    }
}
