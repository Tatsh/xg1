#ifndef XG1_N64_DRAFTS_GUIDEDPROJECTILECREATE_H
#define XG1_N64_DRAFTS_GUIDEDPROJECTILECREATE_H

#include "n64/drafts/guidedprojectileupdate.h"
#include "n64/sound.h"

/** Constructor lifetime, visibility, and spatial sound parameters. */
enum {
    GUIDED_CREATE_RENDER_FLAGS = 1, /*!< Enable the shared deferred-render visibility flag. */
    GUIDED_CREATE_LIFETIME = 600,   /*!< Remaining updates before exact-zero expiry. */
    GUIDED_CREATE_SOUND_SAMPLE = 32 /*!< Spatial sound sample associated with the projectile. */
};

/** Initial uniform visual scale, one half.
 * @ghidraAddress USA: 0x8009efd0
 */
extern const f32 g_flGuidedProjectileInitialScale;
/** Double-precision distance of 120 world units used for initial path prediction.
 * @ghidraAddress USA: 0x8009efd8
 */
extern const f64 g_dGuidedProjectileLaunchForwardDistance;
/** Launch position interpolation weight, 512 out of 4096.
 * @ghidraAddress USA: 0x8009efe0
 */
extern const f32 g_flGuidedProjectileLaunchPositionWeight;

/**
 * Forward projectile position and velocity to the shared spatial sound lifecycle service.
 * A zero payload supplies null position and velocity pointers. The listener selector is
 * minus one and the final two control arguments are zero.
 * @param event Sound slot lifecycle event forwarded unchanged.
 * @param slot Sound slot forwarded unchanged.
 * @param userData1 Zero or a complete projectile-slot pointer encoded as a 32-bit payload.
 * @param userData2 Unused second callback payload.
 * @return Result forwarded from the shared spatial lifecycle service; dispatcher ignores it.
 * @pre A nonzero payload provides readable position at 0x248 and velocity at 0x1c0 for the
 * lifecycle service. Slot and spatial sound state satisfy the service's requirements.
 * @ghidraAddress USA: 0x8005aa34
 */
s32 HandleTrackGuidedProjectileSound(s32 event,
                                     SoundEffectSlot *slot,
                                     u32 userData1,
                                     u32 userData2);

/**
 * Allocate and initialise a track-guided area projectile and its six-sample trail.
 * Request the racer's current weapon pool kind. Allocation failure returns without further
 * reads or writes. Copy chassis endpoint zero and the complete path probe, retain owner,
 * enable the render flag, install callbacks, and initialise lifetime, phase, scroll, scale,
 * and the existing unfinished cleared word. Predict from the entry active path position and
 * direction using double intermediates, then resolve branches. Fill all history samples from
 * fresh racer endpoint, aim, and up vectors. Interpolate current position towards the original
 * selected position slot even if resolution changes the active sample. Refresh history zero
 * from current position and the newly active direction/up frame, clear velocity, and queue
 * spatial sound with the projectile pointer and zero second payload.
 * @param racer Readable complete racer; allocation and path services may change its fields.
 * @pre Pool slots and racer storage do not overlap. Both entry and updated path samples are
 * zero or one. Path, interpolation, and sound services are initialised and return valid state.
 * Vector and intermediate values are finite. Unfinished shared-slot ranges remain preserved
 * except for the explicitly cleared word. The updater view is not a slot allocation or stride.
 * @ghidraAddress USA: 0x800fe418
 */
void CreateTrackGuidedAreaProjectile(RacerPhysicsStateCandidate *racer);

#endif
