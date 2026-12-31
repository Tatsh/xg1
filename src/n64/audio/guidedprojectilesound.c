#include "n64/audio/sound.h"
#include "n64/audio/spatialsound.h"
#include "n64/audio/spatialsoundlifecycle.h"
#include "n64/weapon/guidedprojectilerender.h"

enum { GUIDED_PROJECTILE_SOUND_KEEP_WHEN_SILENT = 0 };

s32 HandleTrackGuidedProjectileSound(s32 event,
                                     SoundEffectSlot *slot,
                                     u32 userData1,
                                     u32 userData2) {
    register TrackGuidedAreaProjectilePrefix *object;
    const f32 *position;
    const f32 *velocity;

    object = (TrackGuidedAreaProjectilePrefix *)userData1;
    if (object == 0) {
        position = 0;
        velocity = 0;
    } else {
        position = object->position;
        velocity = object->velocity;
    }
    return HandleSpatialSoundLifecycle(event,
                                       slot,
                                       position,
                                       velocity,
                                       SPATIAL_SOUND_NEAREST_LISTENER,
                                       GUIDED_PROJECTILE_SOUND_KEEP_WHEN_SILENT,
                                       0);
}
