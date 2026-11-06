#ifndef XG1_PORTAL_H
#define XG1_PORTAL_H

#include "lighting.h"
#include "trackpath.h"

struct RacerPhysicsStateCandidate;

/* Incomplete transit prefix; enclosing pool records extend beyond this view. */
typedef struct PortalTransitState {
    TrackPathProbeCandidate path;
    PairedLightingState lighting;
    u8 unrecoveredLightingTail[4]; /* +0x1a8 */
    f32 gravityAcceleration[3];
    u8 unrecoveredRenderState[0x54]; /* +0x1b8 */
    struct RacerPhysicsStateCandidate *racer;
    struct PortalTransitState *paired;
    s32 phase;
    s32 kind;
    s32 remainingTicks;
    s32 textureScroll;
    f32 widthScale;
    f32 openingWeight;
    s32 soundHandle;
    u8 unrecoveredTail[8]; /* +0x230. Storage ends with the enclosing endpoint. */
} PortalTransitState;

typedef struct {
    u8 unknown[16]; /* +0x00 */
    f32 position[3];
    u8 unknown1C[12]; /* +0x1C */
    PortalTransitState transit;
} TrackPortalEndpoint;

enum {
    PORTAL_TELEPORT_SOURCE = 0,
    PORTAL_TELEPORT_DESTINATION = 1,
    PORTAL_TRACK_SOURCE = 2,
    PORTAL_TRACK_DESTINATION = 3,
    PORTAL_RECOVERY_DESTINATION = 4,
    PORTAL_RECOVERY_SOURCE = 5,
    PORTAL_OPENING = 0,
    PORTAL_DORMANT = 1,
    PORTAL_WAITING_FOR_RETURN = 2,
    PORTAL_READY = 3,
    PORTAL_CLOSING = 4,
    PORTAL_ACTIVE = 5,
    PORTAL_OPENING_FOR_RECOVERY = 6,
    PORTAL_WAITING_FOR_RECOVERY = 7,
    PORTAL_RETURN_DISABLED = -1,
    PORTAL_RETURN_EXPIRED = -2,
    PORTAL_LIFETIME_TICKS = 6000,
    PORTAL_CLOSE_TICKS = 32,
    PORTAL_TRANSIT_SOUND = 34,
    PORTAL_IDLE_SOUND = 35,
    PORTAL_FLASH_TELEPORT = 1,
    PORTAL_FLASH_TRACK = 2,
    PORTAL_FLASH_RECOVERY = 3,
    PORTAL_RECOVERY_COMPLETE = 2,
    PORTAL_SOUND_NONE = -1
};

#define PORTAL_TEXTURE_SCROLL_STEP 2
#define PORTAL_MIDPOINT_WEIGHT 0.5f
#define PORTAL_OPENING_STEP 128.0f
#define PORTAL_OPENING_FULL 4096.0f
#define PORTAL_WIDTH_SCALE 0.0025
#define PORTAL_HALF_WIDTH_SCALE 100.0f
#define PORTAL_TELEPORT_HALF_HEIGHT 200.0f
#define PORTAL_OTHER_HALF_HEIGHT 600.0f
#define PORTAL_RACER_EXIT_UP_OFFSET 40.0f
#define PORTAL_RACER_ENDPOINT_SEPARATION 80.0f
#define PORTAL_RACER_ENTRY_DEPTH 200.0
#define PORTAL_PROJECTILE_EXIT_UP_OFFSET 90.0f
#define PORTAL_PROJECTILE_EXIT_SPEED 150.0
#define PORTAL_PROJECTILE_ENTRY_DEPTH 250.0
#define PORTAL_PROGRESS_HIGH_MASK 0xffff0000u

/** @ghidraAddress USA: 0x800d5b00 */
void UpdatePortalTransitState(PortalTransitState *state,
                              PortalTransitState *paired,
                              f32 position[3]);

/** @ghidraAddress USA: 0x800d58d8 */
void UpdateTrackPortalEndpoint(TrackPortalEndpoint *object, void *previous);

#endif
