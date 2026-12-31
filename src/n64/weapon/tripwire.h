#ifndef XG1_N64_TRIPWIRE_H
#define XG1_N64_TRIPWIRE_H

#include "n64/audio/sound.h"
#include "n64/effect/combateffect.h"
#include "n64/race/racerphysics.h"

enum {
    TRIPWIRE_TRAVELLING = 0,
    TRIPWIRE_EXTENDING = 1,
    TRIPWIRE_ARMED = 2,
    TRIPWIRE_REMOVING = 3,
    TRIPWIRE_PROBE_RADIUS = 20,
    TRIPWIRE_NO_CONTACT = -1,
    TRIPWIRE_ANGLE_MASK = 0xffff,
    TRIPWIRE_IDLE_SOUND = 21,
    TRIPWIRE_NO_SOUND = -1
};

typedef struct {
    f32 values[3];
} TripwireVector;

typedef struct TrackTripwireTrap TrackTripwireTrap;

/* Full pool stride; two control ranges remain unfinished. */
struct TrackTripwireTrap {
    TrackPathProbeCandidate path;
    PairedLightingState lighting;
    Vtx *cachedBeamVertices;
    TripwireVector velocity;
    TripwireVector forwardDirection;
    TripwireVector previousPosition;
    TripwireVector gravityAcceleration;
    TripwireVector endpointPositions[2];
    TripwireVector endpointVelocities[2];
    s32 endpointMoving[2];
    s32 endpointAngles[2];
    s32 endpointAngleSteps[2];
    s32 phase;
    s32 remainingArmedTicks;
    f32 beamRadius;
    s32 unrecoveredContactState; /* +0x230, cleared on initial contact */
    f32 endpointScale;
    s32 cachedBeamBufferIndex;
    u8 unrecoveredRenderTail[12]; /* +0x23c */
    TripwireVector position;
    Gfx *displayListStart;
    u16 flags;
    s16 poolKind;
    TrackTripwireTrap *next;
    void (*update)(TrackTripwireTrap *object, void *previous);
    void (*render)(RacerCameraState *camera, TrackTripwireTrap *object, s32 bufferIndex);
    s32 soundHandle;
};

#define TRIPWIRE_NEGATIVE_SPREAD_SPEED -6.0
#define TRIPWIRE_POSITIVE_SPREAD_SPEED 6.0
#define TRIPWIRE_TRAVEL_LIMIT 2048.0f
#define TRIPWIRE_ENDPOINT_TRAVEL_LIMIT 2048.0
#define TRIPWIRE_ENDPOINT_SCALE_LIMIT 1.5
#define TRIPWIRE_ENDPOINT_SCALE_STEP 0.024
#define TRIPWIRE_BEAM_RADIUS_LIMIT 40.0
#define TRIPWIRE_BEAM_RADIUS_STEP 1.0
#define TRIPWIRE_TRIGGER_DISTANCE 100.0
#define TRIPWIRE_LENGTH(v)                                                                         \
    __builtin_sqrtf((v).values[0] * (v).values[0] + (v).values[1] * (v).values[1] +                \
                    (v).values[2] * (v).values[2])

/** @ghidraAddress USA: 0x800d2d5c */
void UpdateTrackTripwireTrap(TrackTripwireTrap *object, void *previous);

/**
 * @ghidraAddress USA: 0x800d37b0
 */
void RenderTrackTripwireTrap(RacerCameraState *camera, TrackTripwireTrap *object, s32 bufferIndex);

#endif
