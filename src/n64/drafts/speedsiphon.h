#ifndef XG1_N64_DRAFTS_SPEEDSIPHON_H
#define XG1_N64_DRAFTS_SPEEDSIPHON_H

#include "n64/drafts/weaponupdate.h"

/** Speed-siphon phases, timer thresholds, and texture motion per update. */
enum {
    SPEED_SIPHON_SEARCHING = 0,  /*!< Acquire targets; decrement grace only without a candidate. */
    SPEED_SIPHON_FADING = 1,     /*!< Retract without transferring speed until timer expiry. */
    SPEED_SIPHON_NO_TARGET = -1, /*!< No eligible racer was found in the current update. */
    SPEED_SIPHON_FADE_FRAMES = 60,        /*!< Remaining lifetime assigned when fading begins. */
    SPEED_SIPHON_FIRST_TEXTURE_STEP = -8, /*!< First texture-coordinate offset change per update. */
    SPEED_SIPHON_SECOND_TEXTURE_STEP = 4 /*!< Second texture-coordinate offset change per update. */
};

/** Length interpolation weight while tracking a target, in 4096ths. */
#define SPEED_SIPHON_TRACKING_LENGTH_WEIGHT 256.0f

/**
 * Incomplete speed-siphon effect prefix through its render callback at offset 0x264.
 * Never allocate, copy, or stride pool slots with this prefix; the slot stride is 0x270.
 * Constructor and both callbacks do not access offsets 0x34 through 0x247. Their original
 * shared-pool storage declarations remain unrecovered; the range is not proven padding.
 */
typedef struct RacerSpeedSiphonBeamPrefix {
    f32 direction[3]; /*!< Smoothed owner-to-target vector, initially the weapon aim direction. */
    RacerPhysicsStateCandidate *racer; /*!< Required owning racer. */
    u8 unrecoveredInitialControl[4];   /*!< Offset 0x10; cleared at creation, purpose unproven. */
    f32 width;  /*!< Equal X/Y render scale, interpolated towards the current phase target. */
    f32 length; /*!< Z render scale, interpolated towards range or phase-dependent length. */
    u8 unrecoveredSecondaryControl[4]; /*!< Offset 0x1c; cleared at creation, purpose unproven. */
    s32 remainingFrames;               /*!< Decremented first; exactly zero triggers removal. */
    s32 firstTextureOffset;            /*!< Low twelve bits rendered; subtract eight per update. */
    s32 secondTextureOffset;           /*!< Low twelve bits rendered; add four per update. */
    s32 acquisitionGraceFrames; /*!< Decremented only while searching without an eligible racer. */
    s32 phase; /*!< Searching or fading; other values use searching visual interpolation. */
    u8 unrecoveredPoolStorage[0x214]; /*!< Offset 0x34; shared-pool declarations unrecovered. */
    f32 origin[3];                    /*!< World-space position plus the controller added offset. */
    Gfx *displayListStart; /*!< Private beam and core display list for the current view. */
    u16 flags;             /*!< Combat effect rendering flags at offset 0x258. */
    s16 poolKind;          /*!< Effect code set by the combat pool allocator. */
    void *next;            /*!< Active or free combat-list successor. */
    void (*update)(struct RacerSpeedSiphonBeamPrefix *, void *); /*!< Per-frame update callback. */
    void (*render)(RacerCameraState *,
                   struct RacerSpeedSiphonBeamPrefix *,
                   s32); /*!< Render callback. */
} RacerSpeedSiphonBeamPrefix;

/** Initial scale shared by the width and length of a newly created beam.
 * @ghidraAddress USA: 0x8009ef60
 */
extern const f32 g_flSpeedSiphonInitialScale;

/**
 * Update one live speed-siphon effect, including nearest-target selection and velocity changes.
 * Candidates must be nontransparent, in the forward hemisphere, within the gravity dot limits,
 * and at a strictly positive distance below the current nearest range. Transfers are applied
 * before the track collision test. The owner gains a fraction of its own displacement while
 * the target loses a fraction of its displacement. Both velocity histories are updated.
 * @param beam Valid effect prefix with an owning racer and weapon controller.
 * @param previous Previous combat-list slot; unused by this callback.
 * @ghidraAddress USA: 0x800fd950
 */
void UpdateRacerSpeedSiphonBeam(RacerSpeedSiphonBeamPrefix *beam, void *previous);

/** Maximum target distance in world units. @ghidraAddress USA: 0x8009ef64 */
extern const f32 g_flSpeedSiphonMaximumRange;
/** Upper gravity-relative dot-product limit. @ghidraAddress USA: 0x8009ef68 */
extern const f64 g_dSpeedSiphonMaximumGravityDot;
/** Lower gravity-relative dot-product limit. @ghidraAddress USA: 0x8009ef70 */
extern const f64 g_dSpeedSiphonMinimumGravityDot;
/** Width/length interpolation weight while fading, in 4096ths. @ghidraAddress USA: 0x8009ef78 */
extern const f32 g_flSpeedSiphonFadeWeight;
/** Width approached during fading. @ghidraAddress USA: 0x8009ef7c */
extern const f32 g_flSpeedSiphonFadeWidth;
/**
 * Width/length interpolation weight without a target, in 4096ths.
 * @ghidraAddress USA: 0x8009ef80
 */
extern const f32 g_flSpeedSiphonSearchWeight;
/** Length approached without a target. @ghidraAddress USA: 0x8009ef84 */
extern const f32 g_flSpeedSiphonSearchLength;
/** Width approached without a target. @ghidraAddress USA: 0x8009ef88 */
extern const f32 g_flSpeedSiphonSearchWidth;
/** Convert target world distance to beam Z scale. @ghidraAddress USA: 0x8009ef90 */
extern const f64 g_dSpeedSiphonLengthScale;
/** Width approached while tracking a target. @ghidraAddress USA: 0x8009ef98 */
extern const f32 g_flSpeedSiphonTrackingWidth;
/**
 * Displacement fraction subtracted from the target and added for the owner.
 * @ghidraAddress USA: 0x8009efa0
 */
extern const f64 g_dSpeedSiphonVelocityFraction;
/** Direction interpolation weight, in 4096ths. @ghidraAddress USA: 0x8009efa8 */
extern const f32 g_flSpeedSiphonDirectionWeight;

#endif
