#include "sceneanimation.h"

#include "sound.h"

void PlaySceneAnimationSoundEvent(s32 identifier, void *animation, u32 parameter, u32 sound) {
    if (sound) {
        QueueSoundEffectWithControls(sound - 1, 1.0f, 0x10000, 0x40, 0);
    }
}
