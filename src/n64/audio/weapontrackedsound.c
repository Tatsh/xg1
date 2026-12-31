#include "n64/audio/continuoussound.h"
#include "n64/audio/spatialsoundlifecycle.h"
#include "n64/weapon/weaponupdate.h"

enum { TRACKED_SOUND_KEEP_WHEN_SILENT = 0 };

s32 HandleTrackedSourceSpatialSound(s32 event,
                                    SoundEffectSlot *slot,
                                    u32 userData1,
                                    u32 userData2) {
    AudioRacerSnapshot *source;
    f32 position[3];

    source = (AudioRacerSnapshot *)userData1;
    if (source) {
        position[0] = source->position[0];
        position[1] = source->position[1];
        position[2] = source->position[2];
        return HandleSpatialSoundLifecycle(event,
                                           slot,
                                           position,
                                           source->displacement.values,
                                           source->soundRacerIndex,
                                           TRACKED_SOUND_KEEP_WHEN_SILENT,
                                           0);
    } else {
        return HandleSpatialSoundLifecycle(
            event, slot, 0, 0, SPATIAL_SOUND_NEAREST_LISTENER, TRACKED_SOUND_KEEP_WHEN_SILENT, 0);
    }
}
