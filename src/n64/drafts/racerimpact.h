#ifndef XG1_RACERIMPACT_DRAFT_H
#define XG1_RACERIMPACT_DRAFT_H

#include "weaponupdate.h"

enum {
    RACER_FIELD_NONE = 0,
    RACER_FIELD_PROTECTIVE = 5,
    RACER_FIELD_AREA_DAMAGE = 7,
    RACER_IMPACT_IDLE = 0,
    RACER_IMPACT_HOLD = 1,
    RACER_IMPACT_FAST_FADE = 2,
    RACER_IMPACT_SLOW_FADE = 3,
    RACER_FIELD_GROW = 4,
    RACER_FIELD_HOLD = 5,
    RACER_FIELD_SHRINK = 6,
    RACER_FIELD_PULSE = 7,
    RACER_IMPACT_OPAQUE = 255,
    RACER_FIELD_OPACITY = 192,
    RACER_FIELD_MINIMUM_ENVIRONMENT_OPACITY = 16,
    RACER_FIELD_HOLD_FRAMES = 348,
    RACER_FIELD_PULSES = 6,
    RACER_IMPACT_RANDOM_TEXTURE_BOUND = 0x3fff,
    RACER_IMPACT_INITIAL_TEXTURE_OFFSET = 456,
    RACER_IMPACT_HOLD_TEXTURE_LIMIT = 512,
    RACER_IMPACT_FAST_FADE_TEXTURE_LIMIT = 576,
    RACER_IMPACT_SLOW_FADE_TEXTURE_LIMIT = 640,
    RACER_IMPACT_TEXTURE_STEP = 8,
    RACER_FIELD_TEXTURE_STEP = 2,
    RACER_FIELD_WEIGHT_MAXIMUM = 4096,
    RACER_IMPACT_FAST_FADE_STEP = 384,
    RACER_IMPACT_SLOW_FADE_STEP = 128,
    RACER_FIELD_GROW_STEP = 256,
    RACER_FIELD_SHRINK_STEP = 128,
    RACER_FIELD_PULSE_STEP = 136,
    RACER_IMPACT_SOUND = 11,
    RACER_FIELD_INPUT_EFFECT_FRAMES = 10,
    RACER_IMPACT_CYCLE_LAST = 255
};

typedef struct {
    f32 values[3];
} RacerImpactVectorCandidate;

/* Full 344-byte allocation; the marked ranges remain unfinished. */
typedef struct {
    RenderableSceneObjectCandidate renderable;
    LookAt reflections[2];
    f32 orientation[4][4];
    f32 scaledOrientation[4][4];
    RacerImpactVectorCandidate impactDirection;
    RacerImpactVectorCandidate facingDirection;
    RacerImpactVectorCandidate upVector;
    f32 baseScale[3];
    f32 modelTranslation[3];
    f32 animatedScale[3];
    RacerPhysicsStateCandidate *racer;
    u8 unrecovered134[4]; /* +0x134; no padding claim. */
    Gfx *fieldSetup;
    u8 environmentOpacity;
    u8 unrecovered13d[2]; /* +0x13d; constructor writes, but renderer does not consume them. */
    u8 primitiveOpacity;
    s16 textureOffsetS;
    s16 textureOffsetT;
    s16 phase;
    s16 remainingFrames;
    s16 weight;
    s16 cycleTick;
    s16 unrecovered14c;
    s32 soundEffectHandle;
    s32 lastRenderFrame;
} RacerImpactEffectCandidate;

/** @ghidraAddress USA: 0x80107430 */
extern Gfx g_adProtectiveRacerFieldSetup[24];
/** @ghidraAddress USA: 0x801074f0 */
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
 * The attached effect holds volume in its active phase. During fading it detaches when
 * volume reaches the threshold, then later updates decay volume and raise pitch until stop.
 * @param event Sound slot callback event selector.
 * @param slot Writable active sound slot.
 * @param userData1 Impact-effect pointer as a 32-bit payload, or zero after detachment.
 * @param userData2 Unused second payload word.
 * @return Minus one only when detached fading reaches zero volume; otherwise zero.
 * @pre Start events have a valid effect and racer; the sound listener index and split-screen
 * layout select a valid pan-offset table entry.
 * @ghidraAddress USA: 0x800b3a20
 */
SoundEffectSlotCallback HandleRacerImpactSoundEvent;
/**
 * @stub
 * @ghidraAddress USA: 0x800b3b44
 */
void UpdateRacerImpactAndAreaField(RacerImpactEffectCandidate *effect, SceneObject *previous);

/** @ghidraAddress USA: 0x8009c290 */
#define RACER_PROTECTIVE_FIELD_INITIAL_SCALE 1.0f
/** @ghidraAddress USA: 0x8009c294 */
#define RACER_AREA_FIELD_INITIAL_SCALE 1.0f
/** @ghidraAddress USA: 0x8009c298 */
#define RACER_IMPACT_INITIAL_SCALE 1.0f
/** @ghidraAddress USA: 0x8009c29c */
#define RACER_FIELD_SCALE_START 1.0f
/** @ghidraAddress USA: 0x8009c2a0 */
#define RACER_FIELD_SCALE_X_END 6.0f
/** @ghidraAddress USA: 0x8009c2a4 */
#define RACER_FIELD_SCALE_Z_END 3.0f
/** @ghidraAddress USA: 0x8009c2a8 */
#define RACER_FIELD_RADIUS_SCALE 40.0
/** @ghidraAddress USA: 0x8009c2b0 */
#define RACER_FIELD_DAMAGE_START 20.0f
/** @ghidraAddress USA: 0x8009c2b4 */
#define RACER_FIELD_PUSH_SPEED 10.0f
/** @ghidraAddress USA: 0x8009c2b8 */
#define RACER_FIELD_VELOCITY_HEALTH_SCALE 0.009000000000000001

#endif
