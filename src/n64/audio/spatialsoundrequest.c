#include "n64/audio/sound.h"

void PlaySpatialSound(f32 x,
                      f32 y,
                      f32 z,
                      f32 velocityX,
                      f32 velocityY,
                      f32 velocityZ,
                      s32 sample,
                      s32 listenerIndex) {
    PlaySpatialSoundWithParameters(x,
                                   y,
                                   z,
                                   velocityX,
                                   velocityY,
                                   velocityZ,
                                   sample,
                                   listenerIndex,
                                   SOUND_VOLUME_UNITY_FIXED16);
}
