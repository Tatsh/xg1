#ifndef XG1_N64_GUIDEDPROJECTILEUPDATE_H
#define XG1_N64_GUIDEDPROJECTILEUPDATE_H

/**
 * @file
 * Updater view, steering constants, and the update callback of the track-guided area projectile.
 */

#include "n64/weapon/guidedprojectilerender.h"

/** Three-float record copied intact between path and history storage. */
typedef struct {
    f32 values[3]; /*!< World-space vector components in X, Y, Z order. */
} GuidedProjectileHistoryVector;

/** Incomplete updater view within a complete combat-effect allocation. */
typedef struct TrackGuidedAreaProjectileUpdateView TrackGuidedAreaProjectileUpdateView;

/**
 * Incomplete view through byte 619 of a 624-byte combat-effect slot.
 * N64 C tail alignment rounds sizeof to 624; the omitted final allocation word has no
 * established meaning. Unrecovered subtype ranges in projectile remain unfinished.
 * Do not allocate, copy, or stride complete slots through this view.
 */
struct TrackGuidedAreaProjectileUpdateView {
    TrackGuidedAreaProjectilePrefix projectile; /*!< Path, history, motion, and display prefix. */
    u16 flags;                                  /*!< Shared visibility flags. */
    s16 poolKind;                               /*!< Shared combat-effect discriminator. */
    void *next; /*!< Next object in the active combat-effect list. */
    void (*update)(TrackGuidedAreaProjectileUpdateView *object,
                   void *previous); /*!< Update callback. */
    void (*render)(RacerCameraState *camera,
                   TrackGuidedAreaProjectilePrefix *object,
                   s32 bufferIndex); /*!< Renderer for the selected matrix bank. */
    s32 soundHandle;                 /*!< Sound handle; negative values indicate absent sound. */
};

/** History cadence, expiry, growth, and racer influence parameters. */
enum {
    GUIDED_PROJECTILE_PHASE_COUNT = 12,   /*!< Two ticks for each of six history samples. */
    GUIDED_PROJECTILE_FADE_FRAMES = 32,   /*!< Remaining lifetime at which scale targets zero. */
    GUIDED_PROJECTILE_SCALE_WEIGHT = 256, /*!< Scale interpolation weight out of 4096. */
    GUIDED_PROJECTILE_SCROLL_TICK = 4,    /*!< Texture-coordinate increment per update. */
    GUIDED_PROJECTILE_INPUT_EFFECT_FRAMES = 10, /*!< Refreshed input-effect duration on contact. */
    GUIDED_PROJECTILE_REMOVE = 1,   /*!< Shared pool removal request on exact-zero lifetime. */
    GUIDED_PROJECTILE_NO_SOUND = -1 /*!< Sound handle after clearing its user data. */
};

/** Forward path prediction distance in world units.
 * @ghidraAddress USA: 0x8009efe8
 */
extern const f64 g_dGuidedProjectileForwardDistance;
/** Position interpolation weight out of 4096.
 * @ghidraAddress USA: 0x8009eff0
 */
extern const f32 g_flGuidedProjectilePositionWeight;
/** Multiplier converting the smaller path side width to the target visual scale.
 * @ghidraAddress USA: 0x8009eff8
 */
extern const f64 g_dGuidedProjectileWidthScale;
/** Steering disruption assigned to racers inside the smaller path side width.
 * @ghidraAddress USA: 0x8009f000
 */
extern const f32 g_flGuidedProjectileSteeringDisruption;

/**
 * Follow the current track frame, refresh trail history, and disrupt nearby racers.
 * Decrement lifetime first; exact zero clears a nonnegative sound handle and requests
 * removal, then continues the update. Predict from the entry active path position and
 * direction, resolve both branches, and interpolate towards that same position slot.
 * Advance the history phase before copying current position and the newly active frame.
 * Use the smaller side width for influence distance, including during the final fade.
 * Assign disruption, input duration, and current simulation tick to each in-range racer
 * except the owner. Velocity receives current position minus its value before resolution.
 * @param object Writable view within a complete 624-byte combat-effect slot.
 * @param previous Unused prior-list argument; may be null.
 * @pre Path sample is zero or one, history phase is in 0..11, and the racer count fits
 * its allocation. Signed counters do not overflow. Inputs and intermediate results are
 * finite. Path resolution and interpolation dependencies are initialised.
 * @ghidraAddress USA: 0x800fe6f4
 */
void UpdateTrackGuidedAreaProjectile(TrackGuidedAreaProjectileUpdateView *object, void *previous);

#endif
