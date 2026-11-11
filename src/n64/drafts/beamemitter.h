#ifndef XG1_BEAMEMITTER_DRAFT_H
#define XG1_BEAMEMITTER_DRAFT_H

#include "common/vector.h"
#include "n64/combateffect.h"
#include "n64/drafts/racerphysics.h"
#include "n64/pooledshots.h"

enum {
    BEAM_EMITTER_TRAVELLING = 0,
    BEAM_EMITTER_EXPANDING = 1,
    BEAM_EMITTER_ACTIVE = 2,
    BEAM_EMITTER_COLLAPSING = 3,
    BEAM_EMITTER_DETONATING = 4,
    BEAM_EMITTER_REMOVING = 5,
    BEAM_EMITTER_PROBE_RADIUS = 1,
    BEAM_EMITTER_NO_CONTACT = -1,
    BEAM_EMITTER_ATTACH_CONTACT = 0,
    BEAM_EMITTER_ACTIVE_PHASE_TICKS = 400,
    BEAM_EMITTER_COLLAPSE_TICKS = 2,
    BEAM_EMITTER_PULSE_STEP = 0x200,
    BEAM_EMITTER_RADIUS_PULSE_AMPLITUDE = 40,
    BEAM_EMITTER_SINE_DIVISOR = 32768,
    BEAM_EMITTER_RED_PULSE_DIVISOR = 256,
    BEAM_EMITTER_RED_PULSE_CENTER = -128,
    BEAM_EMITTER_INITIAL_RED = 127,
    BEAM_EMITTER_INITIAL_GREEN = 255,
    BEAM_EMITTER_EXPANDED_COLOR_CONTROL = 32,
    BEAM_EMITTER_COLLAPSE_ROTATION_STEP = 20,
    BEAM_EMITTER_BURST_STORED_OPTION = 0
};

#define BEAM_EMITTER_SCALE_STEP 0.05
#define BEAM_EMITTER_SCALE_LIMIT 1.0
#define BEAM_EMITTER_SCALE_MAXIMUM 1.0f
#define BEAM_EMITTER_TRAVEL_VALUE_STEP 0.1
#define BEAM_EMITTER_AXIS_FALLBACK 1.0f
#define BEAM_EMITTER_TRAVEL_LIMIT 2048.0f
#define BEAM_EMITTER_ROTATION_STEP 2.0
#define BEAM_EMITTER_RISE_STEP 2.0
#define BEAM_EMITTER_RADIUS_STEP 10.0
#define BEAM_EMITTER_RADIUS_LIMIT 200.0
#define BEAM_EMITTER_RADIUS_MAXIMUM 200.0f
#define BEAM_EMITTER_BEAM_DAMAGE (1.0 / 12.0)
#define BEAM_EMITTER_COLLAPSE_DROP 16.0

typedef struct DeployableBeamEmitterPrefixCandidate DeployableBeamEmitterPrefixCandidate;

/* Incomplete view of a 0x270-byte pool slot; do not allocate, copy, or stride using this prefix. */
struct DeployableBeamEmitterPrefixCandidate {
    LookAt reflections[2];
    PairedLightingState lighting;
    TrackPathProbeCandidate path;
    f32 modelOffset[3];
    f32 velocity[3];
    f32 forwardDirection[3];
    f32 upVector[3];
    f32 unrecoveredInitialValue; /* +0x214, initialised to float 0.1 */
    f32 unrecoveredTravelValue;  /* +0x218, decremented during travel */
    s32 remainingActiveTicks;
    s32 phase;
    s32 phaseTicks;
    f32 modelScale;
    f32 radius;
    s32 rotationDegrees;
    s32 pulseAngle;
    u8 color[3];
    u8 unrecoveredColorControl;
    u32 triggeringRacerMask;
    f32 health;
    u8 unrecoveredRenderState[4]; /* +0x244 */
    f32 position[3];
    Gfx *displayListStart;
    u16 flags;
    s16 poolKind;
    void *next;
    void (*update)(DeployableBeamEmitterPrefixCandidate *object, void *previous);
    void (*render)(RacerCameraState *camera,
                   DeployableBeamEmitterPrefixCandidate *object,
                   s32 bufferIndex);
};

/** @ghidraAddress USA: 0x800b4ca4 */
void UpdateDeployableBeamEmitter(DeployableBeamEmitterPrefixCandidate *object, void *previous);
/**
 * @stub
 * Exact instruction matching remains unfinished.
 * @ghidraAddress USA: 0x800b5650
 */
void RenderDeployableBeamEmitter(RacerCameraState *camera,
                                 DeployableBeamEmitterPrefixCandidate *object,
                                 s32 bufferIndex);
/**
 * Allocate and initialise a travelling beam emitter from the racer's aim and path probe.
 * The emitter starts three world units above the supplied position and inherits gravity.
 * When the combat pool is exhausted, the function leaves all state untouched.
 * @param racer Readable racer supplying aim direction, gravity, and path probe.
 * @param position Readable three-component launch position.
 * @pre The combat pool and paired-light initialisation are available.
 * @ghidraAddress USA: 0x800b5e4c
 */
void CreateDeployableBeamEmitter(RacerPhysicsStateCandidate *racer, f32 position[3]);
/** Allocate a staggered five-pulse shockwave, initialize its impact state, and play its sound.
 * Pulse delays begin at zero and increase by six updates; the last pulse oscillates. Allocation
 * failure returns zero without initializing a burst or playing sound. The triggering mask is
 * unused.
 * @param position Readable three-component world origin.
 * @param up Readable four-component vector; elements one through three provide the up direction.
 * @param forward Readable three-component forward direction.
 * @param unusedTriggeringRacerMask Ignored by the original routine.
 * @param storedOption Copied into the effect slot for later use.
 * @return One when allocated and initialized; zero when the effect pool is full.
 * @ghidraAddress USA: 0x800b7d6c
 */
s32 CreateStaggeredShockwaveBurst(
    f32 position[3], f32 up[4], f32 forward[3], u32 unusedTriggeringRacerMask, s32 storedOption);

#endif
