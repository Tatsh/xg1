#ifndef XG1_PORTAL_H
#define XG1_PORTAL_H

/**
 * @file
 * Portal endpoints, transit phases, and the constants shared by portal routines.
 */

#include "common/vector.h"
#include "n64/graphics/lighting.h"
#include "n64/scene/scene.h"
#include "n64/track/trackpath.h"

/** Racer physics record associated with a portal endpoint. */
struct RacerPhysicsStateCandidate;

/** Incomplete transit prefix; enclosing pool records extend beyond this view. */
typedef struct PortalTransitState {
    TrackPathProbeCandidate path;   /*!< Paired path samples locating the endpoint. */
    PairedLightingState lighting;   /*!< Lighting from the racer or track probe. */
    GravityVectorCandidate gravity; /*!< Gravity copied during portal transfer. */
    LookAt reflections[2];          /*!< Per-buffer reflection axes, at offset 0x1b8. */
    u8 unrecoveredRenderTail[12];   /*!< Unfinished bytes at 0x1f8..0x203. */
    Vtx *membraneVertices[2];       /*!< Shared 100-vertex grid pointers, at offset 0x204. */
    struct RacerPhysicsStateCandidate *racer; /*!< Associated racer, or null for track portals. */
    struct PortalTransitState *paired;        /*!< Opposite endpoint transit state. */
    s32 phase;                                /*!< Phase from the PORTAL phase constants. */
    s32 kind;               /*!< Endpoint role from the PORTAL source and destination constants. */
    s32 remainingTicks;     /*!< Phase countdown in simulation ticks. */
    s32 textureScroll;      /*!< Horizontal tile origin; low twelve bits apply. */
    f32 widthScale;         /*!< Full width scale from path side widths. */
    f32 openingWeight;      /*!< Interpolation weight, normally zero through 4096. */
    s32 soundHandle;        /*!< Idle sound handle, or PORTAL_SOUND_NONE. */
    s32 unrecoveredTail[2]; /*!< Word zero starts at render frame minus one; meaning unfinished. */
} PortalTransitState;

/** Track endpoint scene allocation with a naturally aligned transit view at offset 0x28. */
typedef struct {
    SceneObject scene;          /*!< Scene callbacks and list linkage. */
    f32 position[3];            /*!< World position from the active path sample. */
    Gfx *displayListStart;      /*!< Alternate-list cursor recorded by the render wrapper. */
    u32 renderFlags;            /*!< Scene visibility and deferred-display-list flags. */
    PortalTransitState transit; /*!< Endpoint transit state; remains an incomplete pool view. */
} TrackPortalEndpoint;

/** Endpoint roles, transit phases, timers, effects, and sentinel values. */
enum {
    PORTAL_TELEPORT_SOURCE = 0,      /*!< Magenta entrance of a racer teleport pair. */
    PORTAL_TELEPORT_DESTINATION = 1, /*!< Yellow exit of a racer teleport pair. */
    PORTAL_TRACK_SOURCE = 2,         /*!< Cyan entrance of a linked track pair. */
    PORTAL_TRACK_DESTINATION = 3,    /*!< Cyan exit with half-width vertical scale. */
    PORTAL_RECOVERY_DESTINATION = 4, /*!< Red exit of a recovery pair. */
    PORTAL_RECOVERY_SOURCE = 5,      /*!< Red entrance with half-width vertical scale. */
    PORTAL_OPENING = 0,              /*!< Opening weight increases towards its full value. */
    PORTAL_DORMANT = 1,              /*!< Paired endpoint waits without membrane drawing. */
    PORTAL_WAITING_FOR_RETURN = 2,   /*!< Wait for a return request or timeout. */
    PORTAL_READY = 3,                /*!< Ready endpoint with a lifetime countdown. */
    PORTAL_CLOSING = 4,              /*!< Opening weight decreases towards zero. */
    PORTAL_ACTIVE = 5,               /*!< Active endpoint during transit. */
    PORTAL_OPENING_FOR_RECOVERY = 6, /*!< Recovery exit opens before transfer. */
    PORTAL_WAITING_FOR_RECOVERY = 7, /*!< Open recovery exit awaiting its racer. */
    PORTAL_RETURN_DISABLED = -1,     /*!< No pending return progress. */
    PORTAL_RETURN_EXPIRED = -2,      /*!< Return window expired. */
    PORTAL_LIFETIME_TICKS = 6000,    /*!< Normal ready lifetime in simulation ticks. */
    PORTAL_CLOSE_TICKS = 32,         /*!< Initial closing timer in simulation ticks. */
    PORTAL_TRANSIT_SOUND = 34,       /*!< Sound effect selected during racer transfer. */
    PORTAL_IDLE_SOUND = 35,          /*!< Looping portal sound effect. */
    PORTAL_FLASH_TELEPORT = 1,       /*!< Screen flash for racer teleport transfer. */
    PORTAL_FLASH_TRACK = 2,          /*!< Screen flash for linked track transfer. */
    PORTAL_FLASH_RECOVERY = 3,       /*!< Screen flash for recovery transfer. */
    PORTAL_RECOVERY_COMPLETE = 2,    /*!< Racer recovery state after portal transfer. */
    PORTAL_SOUND_NONE = -1           /*!< Sentinel for an absent idle sound. */
};

/** Texture-origin change per update, in RDP tile-coordinate units. */
#define PORTAL_TEXTURE_SCROLL_STEP 2
/** Equal weighting of paired portal trail points. */
#define PORTAL_MIDPOINT_WEIGHT 0.5f
/** Opening-weight change per update. */
#define PORTAL_OPENING_STEP 128.0f
/** Fully opened interpolation weight. */
#define PORTAL_OPENING_FULL 4096.0f
/** Convert the sum of path side widths to the membrane width scale. */
#define PORTAL_WIDTH_SCALE 0.0025
/** Convert the membrane width scale to a transit half-width in world units. */
#define PORTAL_HALF_WIDTH_SCALE 100.0f
/** Teleport entrance half-height in world units. */
#define PORTAL_TELEPORT_HALF_HEIGHT 200.0f
/** Other tested entrance half-height in world units. */
#define PORTAL_OTHER_HALF_HEIGHT 600.0f
/** Racer exit displacement along the destination up vector, in world units. */
#define PORTAL_RACER_EXIT_UP_OFFSET 40.0f
/** Separation of racer chassis endpoints after transfer, in world units. */
#define PORTAL_RACER_ENDPOINT_SEPARATION 80.0f
/** Racer entrance plane-distance limit in world units. */
#define PORTAL_RACER_ENTRY_DEPTH 200.0
/** Projectile exit displacement along the destination up vector, in world units. */
#define PORTAL_PROJECTILE_EXIT_UP_OFFSET 90.0f
/** Projectile speed along the destination forward vector, in world units per update. */
#define PORTAL_PROJECTILE_EXIT_SPEED 150.0
/** Projectile entrance plane-distance limit in world units. */
#define PORTAL_PROJECTILE_ENTRY_DEPTH 250.0
/** Mask preserving the high half of stored racer path progress. */
#define PORTAL_PROGRESS_HIGH_MASK 0xffff0000u

/**
 * Advance portal phases and transfer eligible racers and projectiles across its plane.
 * @param state Writable endpoint state with valid path samples and associated runtime storage.
 * @param paired Writable opposite endpoint; required when the current phase uses the pair.
 * @param position Writable world position used for spatial sound and track lighting.
 * @ghidraAddress USA: 0x800d5b00
 */
void UpdatePortalTransitState(PortalTransitState *state,
                              PortalTransitState *paired,
                              f32 position[3]);

/**
 * Advance a track endpoint through UpdatePortalTransitState.
 * @param object Writable track endpoint with an initialised transit pair.
 * @param previous Unused scene-list callback argument.
 * @ghidraAddress USA: 0x800d58d8
 */
void UpdateTrackPortalEndpoint(TrackPortalEndpoint *object, void *previous);

#endif
