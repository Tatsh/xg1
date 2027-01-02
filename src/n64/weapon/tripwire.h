#ifndef XG1_N64_TRIPWIRE_H
#define XG1_N64_TRIPWIRE_H

/**
 * @file
 * Combat-effect slot of the tripwire trap, its tuning constants, and its update and render
 * callbacks.
 */

#include "n64/audio/sound.h"
#include "n64/effect/combateffect.h"
#include "n64/race/racerphysics.h"

/** Tripwire phases, probe and sound parameters, and the endpoint angle mask. */
enum {
    TRIPWIRE_TRAVELLING = 0, /*!< The trap falls along its velocity until it touches the track. */
    TRIPWIRE_EXTENDING = 1,  /*!< The two endpoints spread sideways until both stop. */
    TRIPWIRE_ARMED = 2,      /*!< The beam spans both endpoints and counts down its lifetime. */
    TRIPWIRE_REMOVING = 3,   /*!< The trap stops its sound and requests removal of its slot. */
    TRIPWIRE_PROBE_RADIUS = 20,   /*!< Radius passed to each track movement probe. */
    TRIPWIRE_NO_CONTACT = -1,     /*!< Contact kind reported by a probe that found no surface. */
    TRIPWIRE_ANGLE_MASK = 0xffff, /*!< Mask that wraps each endpoint angle to 16 bits. */
    TRIPWIRE_IDLE_SOUND = 21,     /*!< Proximity sound sample played while the trap exists. */
    TRIPWIRE_NO_SOUND = -1        /*!< Sound handle value with no active request. */
};

/** Three-component world-space vector of the tripwire trap. */
typedef struct {
    f32 values[3]; /*!< X, Y, and Z components. */
} TripwireVector;

/** Combat-effect slot of a tripwire trap. */
typedef struct TrackTripwireTrap TrackTripwireTrap;

/** Full pool stride of a tripwire trap, with two control ranges still unrecovered. */
struct TrackTripwireTrap {
    TrackPathProbeCandidate path; /*!< Track path state copied from the creating racer. */
    PairedLightingState lighting; /*!< Light sets sampled at the trap position. */
    Vtx *cachedBeamVertices;      /*!< Four beam vertices built for cachedBeamBufferIndex. */
    TripwireVector velocity;      /*!< Travelling velocity, gaining twice the gravity per update. */
    TripwireVector forwardDirection; /*!< Path direction at creation, used to orient endpoints. */
    TripwireVector previousPosition; /*!< Position before the latest travelling step. */
    TripwireVector gravityAcceleration;   /*!< Gravity of the racer at creation. */
    TripwireVector endpointPositions[2];  /*!< World positions of the two beam endpoints. */
    TripwireVector endpointVelocities[2]; /*!< Velocities of the two endpoints while extending. */
    s32 endpointMoving[2];       /*!< Non-zero while the endpoint has not touched a surface. */
    s32 endpointAngles[2];       /*!< Wobble angles of the endpoints in 16-bit angle units. */
    s32 endpointAngleSteps[2];   /*!< Per-update wobble angle steps, from 512 to 601. */
    s32 phase;                   /*!< Current tripwire phase. */
    s32 remainingArmedTicks;     /*!< Updates remaining in the armed phase, 1000 at creation. */
    f32 beamRadius;              /*!< Beam height along gravity, growing from 10 to 40. */
    s32 unrecoveredContactState; /*!< Unrecovered word at 0x230, cleared on initial contact. */
    f32 endpointScale;           /*!< Vertical endpoint scale, growing from 0.78 to 1.5. */
    s32 cachedBeamBufferIndex;   /*!< Buffer of cachedBeamVertices, or -1 before the first build. */
    u8 unrecoveredRenderTail[12]; /*!< Unrecovered bytes at 0x23c without an identified access. */
    TripwireVector position;      /*!< World position of the trap body. */
    Gfx *displayListStart;        /*!< Start of the display list written by the render callback. */
    u16 flags;                    /*!< Visible-scene flags, deferred and ignoring facing. */
    s16 poolKind;                 /*!< Combat-effect pool kind, 1 for a tripwire. */
    TrackTripwireTrap *next;      /*!< Next slot in the combat-effect list. */
    void (*update)(TrackTripwireTrap *object, void *previous); /*!< Update callback. */
    void (*render)(RacerCameraState *camera,
                   TrackTripwireTrap *object,
                   s32 bufferIndex); /*!< Render callback. */
    s32 soundHandle;                 /*!< Proximity sound handle, or TRIPWIRE_NO_SOUND. */
};

/** Factor of the path lateral direction that sets the first endpoint velocity. */
#define TRIPWIRE_NEGATIVE_SPREAD_SPEED -6.0
/** Factor of the path lateral direction that sets the second endpoint velocity. */
#define TRIPWIRE_POSITIVE_SPREAD_SPEED 6.0
/** Distance from the path sample beyond which a travelling trap detonates. */
#define TRIPWIRE_TRAVEL_LIMIT 2048.0f
/** Distance from the path sample beyond which an extending endpoint detonates the trap. */
#define TRIPWIRE_ENDPOINT_TRAVEL_LIMIT 2048.0
/** Largest endpoint scale. */
#define TRIPWIRE_ENDPOINT_SCALE_LIMIT 1.5
/** Endpoint scale added each update while extending or armed. */
#define TRIPWIRE_ENDPOINT_SCALE_STEP 0.024
/** Largest beam radius. */
#define TRIPWIRE_BEAM_RADIUS_LIMIT 40.0
/** Beam radius added each update while extending or armed. */
#define TRIPWIRE_BEAM_RADIUS_STEP 1.0
/** Distance from the beam line below which the first chassis endpoint of a racer detonates it. */
#define TRIPWIRE_TRIGGER_DISTANCE 100.0
/**
 * Euclidean length of a tripwire vector.
 *
 * @param v The vector.
 */
#define TRIPWIRE_LENGTH(v)                                                                         \
    __builtin_sqrtf((v).values[0] * (v).values[0] + (v).values[1] * (v).values[1] +                \
                    (v).values[2] * (v).values[2])

/**
 * Advance a tripwire trap by one update.
 *
 * A travelling trap falls until it touches the track, then spreads its endpoints sideways. Both
 * endpoints touching a surface arms the beam. A racer within TRIPWIRE_TRIGGER_DISTANCE of the beam,
 * an endpoint or trap too far from the path, or the end of the armed time detonates the trap with
 * a spinning area blast at each endpoint.
 *
 * @param object The trap.
 * @param previous The previous slot in the combat-effect list, unused.
 * @ghidraAddress USA: 0x800d2d5c
 */
void UpdateTrackTripwireTrap(TrackTripwireTrap *object, void *previous);

/**
 * Draw the two endpoints of a tripwire trap and, outside the travelling phase, its beam.
 *
 * The beam vertices are built once for each buffer index and reused on later calls with the same
 * index.
 *
 * @param camera The camera of the view being drawn.
 * @param object The trap.
 * @param bufferIndex The index of the matrix and light buffer of the current frame.
 * @ghidraAddress USA: 0x800d37b0
 */
void RenderTrackTripwireTrap(RacerCameraState *camera, TrackTripwireTrap *object, s32 bufferIndex);

#endif
