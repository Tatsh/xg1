#ifndef XG1_N64_BEAMEMITTER_H
#define XG1_N64_BEAMEMITTER_H

/**
 * @file
 * Layout, phases, tuning constants, and update of the deployable beam emitter combat effect.
 */

#include "common/vector.h"
#include "n64/effect/combateffect.h"
#include "n64/race/racerphysics.h"
#include "n64/weapon/pooledshots.h"

/** Emitter phases, contact kinds, durations, and pulse arithmetic of the emitter update. */
enum {
    BEAM_EMITTER_TRAVELLING = 0,     /*!< Phase that moves the emitter under path gravity. */
    BEAM_EMITTER_EXPANDING = 1,      /*!< Phase that grows the field after attachment. */
    BEAM_EMITTER_ACTIVE = 2,         /*!< Phase that pulses the field and tests for contact. */
    BEAM_EMITTER_COLLAPSING = 3,     /*!< Phase that drops the model before detonation. */
    BEAM_EMITTER_DETONATING = 4,     /*!< Phase that creates the shockwave burst once. */
    BEAM_EMITTER_REMOVING = 5,       /*!< Phase that requests removal from the combat pool. */
    BEAM_EMITTER_PROBE_RADIUS = 1,   /*!< Radius passed to the track movement probe. */
    BEAM_EMITTER_NO_CONTACT = -1,    /*!< Probe contact kind for no surface. */
    BEAM_EMITTER_ATTACH_CONTACT = 0, /*!< Probe contact kind that attaches the emitter. */
    BEAM_EMITTER_ACTIVE_PHASE_TICKS = 400, /*!< Phase ticks written on activation; unread there. */
    BEAM_EMITTER_COLLAPSE_TICKS = 2,       /*!< Updates spent in the collapsing phase. */
    BEAM_EMITTER_PULSE_STEP = 0x200,       /*!< Binary-angle advance of the pulse per update. */
    BEAM_EMITTER_RADIUS_PULSE_AMPLITUDE = 40, /*!< Radius pulse amplitude in world units. */
    BEAM_EMITTER_SINE_DIVISOR = 32768,        /*!< Full-scale magnitude of the sins result. */
    BEAM_EMITTER_RED_PULSE_DIVISOR = 256,     /*!< Divisor of the sine in the red pulse. */
    BEAM_EMITTER_RED_PULSE_CENTER = -128, /*!< Red centre, 128 after truncation to eight bits. */
    BEAM_EMITTER_INITIAL_RED = 127,       /*!< Field red written at creation and activation. */
    BEAM_EMITTER_INITIAL_GREEN = 255,     /*!< Field green written at creation and activation. */
    BEAM_EMITTER_EXPANDED_COLOR_CONTROL = 32, /*!< Unrecovered control byte set on activation. */
    BEAM_EMITTER_COLLAPSE_ROTATION_STEP = 20, /*!< Rotation in degrees per collapsing update. */
    BEAM_EMITTER_BURST_STORED_OPTION = 0      /*!< Stored option passed to the shockwave burst. */
};

/** Model scale growth per travelling update. */
#define BEAM_EMITTER_SCALE_STEP 0.05
/** Double-precision model scale above which travel clamps the scale. */
#define BEAM_EMITTER_SCALE_LIMIT 1.0
/** Model scale written by the travel clamp. */
#define BEAM_EMITTER_SCALE_MAXIMUM 1.0f
/** Decrement of the unrecovered travel value per travelling update. */
#define BEAM_EMITTER_TRAVEL_VALUE_STEP 0.1
/** X component written when the recomputed forward direction is zero. */
#define BEAM_EMITTER_AXIS_FALLBACK 1.0f
/** Distance from the active path sample, in world units, beyond which travel collapses. */
#define BEAM_EMITTER_TRAVEL_LIMIT 2048.0f
/** Rotation in degrees per expanding or active update. */
#define BEAM_EMITTER_ROTATION_STEP 2.0
/** Model offset rise in world units per expanding update. */
#define BEAM_EMITTER_RISE_STEP 2.0
/** Field radius growth in world units per expanding update. */
#define BEAM_EMITTER_RADIUS_STEP 10.0
/** Radius that ends expansion, also the centre of the active radius pulse, in world units. */
#define BEAM_EMITTER_RADIUS_LIMIT 200.0
/** Radius written when expansion ends, in world units. */
#define BEAM_EMITTER_RADIUS_MAXIMUM 200.0f
/** Health removed per active update by each racer beam crossing the field. */
#define BEAM_EMITTER_BEAM_DAMAGE (1.0 / 12.0)
/** Model offset drop in world units per collapsing update. */
#define BEAM_EMITTER_COLLAPSE_DROP 16.0

/** Deployable beam emitter combat-effect slot. */
typedef struct DeployableBeamEmitterPrefixCandidate DeployableBeamEmitterPrefixCandidate;

/**
 * Incomplete view of a 0x270-byte combat-effect pool slot. Do not allocate, copy, or stride
 * using this prefix.
 */
struct DeployableBeamEmitterPrefixCandidate {
    LookAt reflections[2];        /*!< Field reflection records, one per graphics bank. */
    PairedLightingState lighting; /*!< Ambient and local point lights sampled at the position. */
    TrackPathProbeCandidate path; /*!< Racer path probe, resolved on each travelling update. */
    f32 modelOffset[3]; /*!< Model-space offset; Y rises on expansion, falls on collapse. */
    f32 velocity[3];    /*!< Travel velocity per update, then the negated contact correction. */
    f32 forwardDirection[3]; /*!< Orientation direction, from the racer aim until attachment. */
    f32 upVector[3];         /*!< Path gravity from path resolution, added to velocity in travel. */
    f32 unrecoveredInitialValue;  /*!< Unrecovered float at 0x214, 0.1 at creation; no reader. */
    f32 unrecoveredTravelValue;   /*!< Unrecovered float at 0x218, less 0.1 per travel update. */
    s32 remainingActiveTicks;     /*!< Active updates left, 1800 or 7200 by finish detection. */
    s32 phase;                    /*!< Current BEAM_EMITTER_TRAVELLING through REMOVING phase. */
    s32 phaseTicks;               /*!< Countdown of the collapsing phase. */
    f32 modelScale;               /*!< Uniform model scale, 0.5 at creation and growing to one. */
    f32 radius;                   /*!< Field radius in world units, used for contact tests. */
    s32 rotationDegrees;          /*!< Y rotation of the model and field, in degrees. */
    s32 pulseAngle;               /*!< Binary angle of the active radius and red pulse. */
    u8 color[3];                  /*!< Field primitive red, green, and blue. */
    u8 unrecoveredColorControl;   /*!< Unrecovered byte, 0x80 at creation and 32 on activation. */
    u32 triggeringRacerMask;      /*!< Bit of the racer inside the field, passed to the burst. */
    f32 health;                   /*!< Remaining health, 40 at creation; zero or less collapses. */
    u8 unrecoveredRenderState[4]; /*!< Unrecovered word at 0x244; no access identified. */
    f32 position[3];              /*!< World position of the emitter. */
    Gfx *displayListStart;        /*!< Alternate display-list start recorded by the renderer. */
    u16 flags;    /*!< Scene visibility flags; creation sets the deferred-list bit. */
    s16 poolKind; /*!< Combat-effect pool discriminator, zero for the emitter. */
    void *next;   /*!< Next slot in the active or free combat-effect list. */
    void (*update)(DeployableBeamEmitterPrefixCandidate *object,
                   void *previous); /*!< UpdateDeployableBeamEmitter. */
    void (*render)(RacerCameraState *camera,
                   DeployableBeamEmitterPrefixCandidate *object,
                   s32 bufferIndex); /*!< RenderDeployableBeamEmitter. */
};

/**
 * Advance a beam emitter through one update of its phase.
 * Travel grows the model scale, moves by the velocity, adds path gravity, and probes the track.
 * An attaching contact starts expansion with the negated contact correction as velocity.
 * Another contact adds the correction to the velocity. Without contact, a distance above 2048
 * from the active path sample starts collapse while finish detection is enabled. Expansion
 * rotates, raises the model, and grows the radius to 200, then activates. An active emitter
 * pulses its radius and red, and collapses when a racer enters the field, when its active ticks
 * end, or when its health is zero or less. The first flying racer shot inside the field switches
 * to impact and removes its damage from health. The first active racer beam crossing the field
 * removes a twelfth from health, is shortened to the field edge, and dispatches an impact. Collapse
 * rotates and drops the model for two updates, detonation creates a staggered shockwave burst, and
 * removal requests pool removal.
 * @param object Writable active emitter slot.
 * @param previous Unused scene-list callback argument.
 * @ghidraAddress USA: 0x800b4ca4
 */
void UpdateDeployableBeamEmitter(DeployableBeamEmitterPrefixCandidate *object, void *previous);
/**
 * Allocate and initialise a travelling beam emitter from the racer's aim and path probe.
 * The emitter starts three world units above the supplied position and inherits gravity.
 * When the combat pool is exhausted, the function does not write state.
 * @param racer Readable racer supplying aim direction, gravity, and path probe.
 * @param position Readable three-component launch position.
 * @pre The combat pool and paired-light initialisation are available.
 * @ghidraAddress USA: 0x800b5e4c
 */
void CreateDeployableBeamEmitter(RacerPhysicsStateCandidate *racer, f32 position[3]);
/** Allocate a staggered five-pulse shockwave, initialise its impact state, and play its sound.
 * Pulse delays begin at zero and increase by six updates; the last pulse oscillates. Allocation
 * failure returns zero without initialising a burst or playing sound. The triggering mask is
 * unused.
 * @param position Readable three-component world origin.
 * @param up Readable four-component vector; elements one through three provide the up direction.
 * @param forward Readable three-component forward direction.
 * @param unusedTriggeringRacerMask Ignored by the original routine.
 * @param storedOption Copied into the effect slot for later use.
 * @return One when allocated and initialised; zero when the effect pool is full.
 * @ghidraAddress USA: 0x800b7d6c
 */
s32 CreateStaggeredShockwaveBurst(
    f32 position[3], f32 up[4], f32 forward[3], u32 unusedTriggeringRacerMask, s32 storedOption);

#endif
