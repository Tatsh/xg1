#ifndef XG1_N64_ROTATINGBEAMUPDATE_H
#define XG1_N64_ROTATINGBEAMUPDATE_H

/**
 * @file
 * Update view, constants, and the per-frame update of the rotating collision beam.
 */

#include "n64/effect/rotatingbeam.h"

/** Incomplete updater view within a complete combat-effect allocation. */
typedef struct RotatingCollisionBeamUpdateView RotatingCollisionBeamUpdateView;

/**
 * Incomplete 620-byte view of a 624-byte combat-effect slot.
 * Shared subtype ranges in beam remain unfinished. The final four allocation bytes are omitted.
 * Do not allocate, copy, or stride complete slots through this view.
 */
struct RotatingCollisionBeamUpdateView {
    RotatingCollisionBeamPrefix beam; /*!< Beam payload and alternate display-list pointer. */
    u16 flags;    /*!< Shared rendering flags; construction sets the deferred-rendering bit. */
    s16 poolKind; /*!< Shared combat-effect discriminator. */
    void *next;   /*!< Next object in the active combat-effect list. */
    void (*update)(RotatingCollisionBeamUpdateView *object,
                   void *previous); /*!< Update callback. */
    void (*render)(RacerCameraState *camera,
                   RotatingCollisionBeamPrefix *object,
                   s32 bufferIndex); /*!< Render callback for the selected matrix bank. */
    s32 soundHandle; /*!< Proximity sound handle; negative values indicate absent sound. */
};

/** Growth, expiry, and proximity sound parameters. */
enum {
    ROTATING_BEAM_GROWTH_STEP = 16,      /*!< Deployment weight added per update. */
    ROTATING_BEAM_FULL_GROWTH = 4096,    /*!< Maximum deployment interpolation weight. */
    ROTATING_BEAM_COLLIDED_LIFETIME = 1, /*!< Lifetime scheduling expiry on the next update. */
    ROTATING_BEAM_REMOVE = 1,            /*!< Shared pool removal request. */
    ROTATING_BEAM_NO_SOUND = -1,         /*!< Cleared sound handle after expiry. */
    ROTATING_BEAM_PROXIMITY_SOUND = 23,  /*!< Sound sample submitted while removal is absent. */
    ROTATING_BEAM_BLAST_KIND = 0         /*!< Value copied to the spawned blast's kind field. */
};

/** Initial angular speed in degrees per update. @ghidraAddress USA: 0x8009ee44 */
extern const f32 g_flRotatingBeamAngularSpeedStart;
/** Fully deployed angular speed in degrees per update. @ghidraAddress USA: 0x8009ee48 */
extern const f32 g_flRotatingBeamAngularSpeedEnd;
/** Initial endpoint-flare scale. @ghidraAddress USA: 0x8009ee4c */
extern const f32 g_flRotatingBeamEndpointScaleStart;
/** Fully deployed endpoint-flare scale. @ghidraAddress USA: 0x8009ee50 */
extern const f32 g_flRotatingBeamEndpointScaleEnd;
/** Double-precision base scale increment. @ghidraAddress USA: 0x8009ee58 */
extern const f64 g_dRotatingBeamBaseScaleStep;
/** Double-precision base scale clamp threshold. @ghidraAddress USA: 0x8009ee60 */
extern const f64 g_dRotatingBeamMaximumBaseScale;
/** Single-precision base scale replacement at the clamp. @ghidraAddress USA: 0x8009ee68 */
extern const f32 g_flRotatingBeamMaximumBaseScale;
/** Local Y displacement of the collision endpoint, in world units. @ghidraAddress USA: 0x8009ee6c
 */
extern const f32 g_flRotatingBeamCollisionHeight;
/** Exclusive racer separation threshold, in world units. @ghidraAddress USA: 0x8009ee70 */
extern const f64 g_dRotatingBeamCollisionRadius;

/**
 * Advance beam deployment, test racer chassis endpoints, and refresh proximity sound.
 * Decrement lifetime first. Exact zero clears a nonnegative sound handle and requests removal.
 * Other values advance growth, angular speed, endpoint scale, and base scale. Transform the local
 * endpoint by uniform scale, surface orientation, and then world Y rotation. Test each racer's
 * first chassis endpoint against the finite segment. An in-range miss overwrites the direction
 * vector used for subsequent racers. The first separation below 100 world units schedules expiry
 * for the next update and creates a spinning blast at the previously calculated world endpoint.
 * Refresh proximity sound only when the shared removal request is zero after collision handling.
 * @param object Writable view within a complete 624-byte slot; omitted bytes are preserved.
 * @param previous Unused prior-list argument; may be null.
 * @pre Signed lifetime decrement and growth increment fit 32 bits. Racer count fits its allocation.
 * Floating-point inputs and intermediate results are finite, and the transformed endpoint has
 * nonzero length for normalisation. Dependencies and sound state are initialised.
 * @ghidraAddress USA: 0x800fc14c
 */
void UpdateRotatingCollisionBeam(RotatingCollisionBeamUpdateView *object, void *previous);

#endif
