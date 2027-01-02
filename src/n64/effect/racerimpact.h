#ifndef XG1_N64_RACERIMPACT_H
#define XG1_N64_RACERIMPACT_H

/**
 * @file
 * Racer impact flash and surrounding field effect, its phase and animation constants, and its
 * update and sound routines.
 */

#include "n64/weapon/weaponupdate.h"

/** Racer field modes, impact effect phases, and animation controls of the impact effect. */
enum {
    RACER_FIELD_NONE = 0,        /*!< Racer field mode with no active field. */
    RACER_FIELD_PROTECTIVE = 5,  /*!< Racer field mode that starts the protective field. */
    RACER_FIELD_AREA_DAMAGE = 7, /*!< Racer field mode that starts the pulsing area-damage field. */
    RACER_IMPACT_IDLE = 0, /*!< Effect phase that draws only an end command, waiting for a field
                              mode or an impact. */
    RACER_IMPACT_HOLD = 1, /*!< Impact flash phase at full opacity while the T offset advances. */
    RACER_IMPACT_FAST_FADE = 2, /*!< Impact flash phase fading by the fast weight step. */
    RACER_IMPACT_SLOW_FADE = 3, /*!< Impact flash phase fading by the slow weight step. */
    RACER_FIELD_GROW = 4,       /*!< Protective field phase raising the weight to full. */
    RACER_FIELD_HOLD =
        5, /*!< Protective field phase at full weight for a fixed number of updates. */
    RACER_FIELD_SHRINK = 6,    /*!< Protective field phase lowering the weight to zero. */
    RACER_FIELD_PULSE = 7,     /*!< Area-damage field phase of repeated expanding pulses. */
    RACER_IMPACT_OPAQUE = 255, /*!< Primitive opacity of the impact flash at full weight. */
    RACER_FIELD_OPACITY = 192, /*!< Field opacity at full weight. */
    RACER_FIELD_MINIMUM_ENVIRONMENT_OPACITY =
        16, /*!< Environment opacity at the end of the last pulse. */
    RACER_FIELD_HOLD_FRAMES =
        348,                /*!< Updates of the protective field at full weight before shrinking. */
    RACER_FIELD_PULSES = 6, /*!< Pulses of the area-damage field after the first. */
    RACER_IMPACT_RANDOM_TEXTURE_BOUND =
        0x3fff, /*!< Bound of the random S texture offset of the impact flash. */
    RACER_IMPACT_INITIAL_TEXTURE_OFFSET = 456, /*!< T texture offset at the start of each impact. */
    RACER_IMPACT_HOLD_TEXTURE_LIMIT = 512,     /*!< T texture offset that ends the hold phase. */
    RACER_IMPACT_FAST_FADE_TEXTURE_LIMIT =
        576, /*!< T texture offset that ends the fast fade phase. */
    RACER_IMPACT_SLOW_FADE_TEXTURE_LIMIT =
        640, /*!< T texture offset that ends the slow fade phase and the impact. */
    RACER_IMPACT_TEXTURE_STEP = 8, /*!< T texture offset added per update of an impact phase. */
    RACER_FIELD_TEXTURE_STEP = 2,  /*!< S texture offset subtracted per update of a field phase. */
    RACER_FIELD_WEIGHT_MAXIMUM = 4096, /*!< Full interpolation weight, 1.0 in 12-bit fixed point. */
    RACER_IMPACT_FAST_FADE_STEP = 384, /*!< Weight subtracted per update of the fast fade phase. */
    RACER_IMPACT_SLOW_FADE_STEP = 128, /*!< Weight subtracted per update of the slow fade phase. */
    RACER_FIELD_GROW_STEP = 256,       /*!< Weight added per update of the grow phase. */
    RACER_FIELD_SHRINK_STEP = 128,     /*!< Weight subtracted per update of the shrink phase. */
    RACER_FIELD_PULSE_STEP = 136,      /*!< Weight added per update of the pulse phase. */
    RACER_IMPACT_SOUND = 11,           /*!< Sound effect queued for an impact. */
    RACER_FIELD_INPUT_EFFECT_FRAMES =
        10,                       /*!< Input effect frames given to a racer inside a pulse. */
    RACER_IMPACT_CYCLE_LAST = 255 /*!< Cycle counter value after it wraps below zero. */
};

/** Three-component vector copied as a unit between the racer and the effect. */
typedef struct {
    f32 values[3]; /*!< X, Y, and Z components. */
} RacerImpactVectorCandidate;

/**
 * Racer impact flash and surrounding field effect, a complete 344-byte scene allocation.
 * The bytes at 0x24 through 0x27 and the marked ranges remain unrecovered.
 */
typedef struct {
    RenderableSceneObjectCandidate
        renderable;        /*!< Scene callbacks, position, display-list start, and flags, at 0x0. */
    LookAt reflections[2]; /*!< Reflection look-at structure per buffer bank, at 0x28. */
    f32 orientation[4][4]; /*!< Model translation and racer orientation, rebuilt once per render
                              frame, at 0x68. */
    f32 scaledOrientation[4][4]; /*!< Orientation with the base scale applied, at 0xa8. */
    RacerImpactVectorCandidate
        impactDirection; /*!< Normalised direction of the latest impact, at 0xe8. */
    RacerImpactVectorCandidate facingDirection; /*!< Reflection eye direction, at 0xf4. */
    RacerImpactVectorCandidate upVector;        /*!< Reflection up direction, at 0x100. */
    f32 baseScale[3];                           /*!< Vehicle mesh scale, at 0x10c. */
    f32 modelTranslation[3];                    /*!< Vehicle model-space translation, at 0x118. */
    f32 animatedScale[3]; /*!< Scale of the pulse mesh relative to the base scale, at 0x124. */
    RacerPhysicsStateCandidate *racer; /*!< Racer that the effect follows, at 0x130. */
    u8 unrecovered134[4];  /*!< Unrecovered word at 0x134; no reader or writer is recovered. */
    Gfx *fieldSetup;       /*!< Setup display list of the active field, at 0x138. */
    u8 environmentOpacity; /*!< Opacity of the field mesh, at 0x13c. */
    u8 unrecovered13d[2];  /*!< Unrecovered bytes at 0x13d; the constructor writes 255 to both. */
    u8 primitiveOpacity;   /*!< Opacity of the impact flash or the pulse mesh, at 0x13f. */
    s16 textureOffsetS;    /*!< S texture offset of the render tile, at 0x140. */
    s16 textureOffsetT;    /*!< T texture offset of the detail tile, at 0x142. */
    s16 phase;             /*!< Current effect phase, at 0x144. */
    s16 remainingFrames;   /*!< Remaining hold updates or remaining pulses, at 0x146. */
    s16 weight;            /*!< Interpolation weight in 12-bit fixed point, at 0x148. */
    s16 cycleTick; /*!< Counter decremented per update and wrapped to 255; no reader is recovered,
                      at 0x14a. */
    s16 unrecovered14c;    /*!< Unrecovered halfword at 0x14c; the constructor writes zero and no
                              reader is recovered. */
    s32 soundEffectHandle; /*!< Queued impact sound handle, or -1 when none is queued, at 0x150. */
    s32 lastRenderFrame;   /*!< Render frame in which the orientation was last rebuilt, at 0x154. */
} RacerImpactEffectCandidate;

/**
 * Setup display list of the protective field.
 * @ghidraAddress USA: 0x80107430
 */
extern Gfx g_adProtectiveRacerFieldSetup[24];
/**
 * Setup display list of the area-damage field.
 * @ghidraAddress USA: 0x801074f0
 */
extern Gfx g_adAreaDamageRacerFieldSetup[24];

/** Impact-sound callback controls recovered from the ROM. */
enum {
    RACER_IMPACT_SOUND_INITIAL_VOLUME = 0xAFC8,    /*!< Fixed-point starting volume. */
    RACER_IMPACT_SOUND_CENTER_PAN = 64,            /*!< Center pan before listener offset. */
    RACER_IMPACT_SOUND_ATTACHED_FADE_STEP = 0x400, /*!< Volume decay while effect is attached. */
    RACER_IMPACT_SOUND_DETACH_VOLUME = 0x9C3F,     /*!< Detach when volume is at most this value. */
    RACER_IMPACT_SOUND_FREE_FADE_STEP = 0x800      /*!< Volume decay after detaching the effect. */
};

/** Starting pitch for the impact sound, exactly 1.2f in the ROM.
 * @ghidraAddress USA: 0x8009c260
 */
extern const f32 g_flRacerImpactSoundInitialPitch;
/** Double-precision pitch increment after the effect detaches.
 * @ghidraAddress USA: 0x8009c268
 */
extern const f64 g_dRacerImpactSoundFreePitchStep;

/** Manage the racer impact sound through its start, update, and release events.
 * The attached effect retains volume in its hold phase. During fading it detaches when
 * volume falls to the threshold, then later updates decay volume and raise pitch until stop.
 * @param event Sound slot callback event selector.
 * @param slot Writable active sound slot.
 * @param userData1 Impact-effect pointer as a 32-bit payload, or zero after detachment.
 * @param userData2 Unused second payload word.
 * @return Minus one only when detached fading lowers the volume to zero; otherwise zero.
 * @pre Start events have a valid effect and racer; the sound listener index and split-screen
 * layout select a valid pan-offset table entry.
 * @ghidraAddress USA: 0x800b3a20
 */
SoundEffectSlotCallback HandleRacerImpactSoundEvent;
/**
 * Advance the impact flash or the racer field by one update.
 * Move the effect to the rear chassis point and decrement the racer flash duration. An idle
 * effect starts the field that the racer mode selects, or an impact when one is pending. Impact
 * phases advance the T offset and fade out, and restart on a new impact. An active field mode
 * returns an impact phase to idle. Field phases follow the racer up vector and negated lateral
 * direction. Each pulse damages every other racer within the pulse radius, scales its velocities
 * by its health, pushes it away, and sets its input effect frames. Ending a field clears the
 * racer mode. Every update clears the pending impact and decrements the cycle counter.
 * @param effect Writable impact effect with a valid racer.
 * @param previous Unused previous scene object in the update chain.
 * @ghidraAddress USA: 0x800b3b44
 */
void UpdateRacerImpactAndAreaField(RacerImpactEffectCandidate *effect, SceneObject *previous);

/**
 * Animated scale at the start of the protective field.
 * @ghidraAddress USA: 0x8009c290
 */
#define RACER_PROTECTIVE_FIELD_INITIAL_SCALE 1.0f
/**
 * Animated scale at the start of the area-damage field.
 * @ghidraAddress USA: 0x8009c294
 */
#define RACER_AREA_FIELD_INITIAL_SCALE 1.0f
/**
 * Animated scale at the start of an impact.
 * @ghidraAddress USA: 0x8009c298
 */
#define RACER_IMPACT_INITIAL_SCALE 1.0f
/**
 * Pulse X and Z scale at zero weight.
 * @ghidraAddress USA: 0x8009c29c
 */
#define RACER_FIELD_SCALE_START 1.0f
/**
 * Pulse X scale at full weight.
 * @ghidraAddress USA: 0x8009c2a0
 */
#define RACER_FIELD_SCALE_X_END 6.0f
/**
 * Pulse Z scale at full weight.
 * @ghidraAddress USA: 0x8009c2a4
 */
#define RACER_FIELD_SCALE_Z_END 3.0f
/**
 * World units of pulse radius per unit of scaled mesh X scale.
 * @ghidraAddress USA: 0x8009c2a8
 */
#define RACER_FIELD_RADIUS_SCALE 40.0
/**
 * Pulse damage at zero weight, falling to zero at full weight.
 * @ghidraAddress USA: 0x8009c2b0
 */
#define RACER_FIELD_DAMAGE_START 20.0f
/**
 * Speed subtracted from a damaged racer along the direction towards the field racer.
 * @ghidraAddress USA: 0x8009c2b4
 */
#define RACER_FIELD_PUSH_SPEED 10.0f
/**
 * Velocity multiplier per unit of health of a damaged racer.
 * @ghidraAddress USA: 0x8009c2b8
 */
#define RACER_FIELD_VELOCITY_HEALTH_SCALE 0.009000000000000001

#endif
