#ifndef XG1_SHOCKWAVEBURST_H
#define XG1_SHOCKWAVEBURST_H

/**
 * @file
 * Layout, display lists, update, and rendering of the staggered five-pulse shockwave burst.
 */

#include "n64/effect/areaexplosion.h"

/** Pulse count and phases, render colours and texture scales, and halo suppression limits. */
enum {
    SHOCKWAVE_PULSE_COUNT = 5,              /*!< Pulses in one burst. */
    SHOCKWAVE_PULSE_WAITING = 0,            /*!< Pulse phase counting down its delay. */
    SHOCKWAVE_PULSE_EXPANDING = 1,          /*!< Pulse phase drawn as a growing ring. */
    SHOCKWAVE_PULSE_OSCILLATING = 2,        /*!< Pulse phase drawn as a randomly rotated shell. */
    SHOCKWAVE_PULSE_FINISHED = 4,           /*!< Pulse phase that is neither updated nor drawn. */
    SHOCKWAVE_RANDOM_ANGLE_BOUND = 360,     /*!< Exclusive bound of each random shell angle. */
    SHOCKWAVE_ALPHA_MAX = 255,              /*!< Primitive red, green, and blue of every pulse. */
    SHOCKWAVE_HALO_GRAY = 128,              /*!< Primitive red, green, and blue of the halo. */
    SHOCKWAVE_PULSE_TEXTURE_SCALE = 0x1000, /*!< Pulse S and T scale in unsigned 0.16 units. */
    SHOCKWAVE_HALO_TEXTURE_SCALE = 0x4000,  /*!< Halo S and T scale in unsigned 0.16 units. */
    SHOCKWAVE_DETAIL_TILE = 1,              /*!< Tile whose size each pulse sets. */
    SHOCKWAVE_REDUCED_RACE_MODE = 2,        /*!< Race configuration mode that omits the halo. */
    SHOCKWAVE_REDUCED_PLAYER_COUNT = 3, /*!< Local player count from which the halo is omitted. */
    SHOCKWAVE_PULSE_MATERIAL_COMMANDS = 15 /*!< Commands in the pulse material display list. */
};

/** Reduction of the expanding ring height per pulse index. */
#define SHOCKWAVE_HEIGHT_STEP 0.5
/** Expanding ring height scale of pulse zero. */
#define SHOCKWAVE_HEIGHT_MAXIMUM 2.5
/** Local Y offset of the expanding ring before orientation, in world units. */
#define SHOCKWAVE_LOCAL_Y_OFFSET 40.0f
/** Y component of the up vector in the camera-facing billboard orientation. */
#define SHOCKWAVE_UP_AXIS 1.0f
/** Initial scale of each inactive shockwave pulse. */
#define SHOCKWAVE_INITIAL_PULSE_SCALE 0.1f
/** Initial maximum scale for each pulse before the final pulse override. */
#define SHOCKWAVE_INITIAL_MAXIMUM_PULSE_SCALE 6.0f
/** Final pulse maximum scale after allocation. */
#define SHOCKWAVE_FINAL_MAXIMUM_PULSE_SCALE 4.0f
/** Minimum damage applied by the initial impact. */
#define SHOCKWAVE_MINIMUM_DAMAGE 20.0f
/** Maximum damage applied by the initial impact. */
#define SHOCKWAVE_MAXIMUM_DAMAGE 30.0f

/** Staggered shockwave burst combat-effect slot. */
typedef struct StaggeredShockwaveBurstPrefixCandidate StaggeredShockwaveBurstPrefixCandidate;

/**
 * Incomplete view of a 0x270-byte combat-effect pool slot. Do not allocate, copy, or stride
 * using this prefix.
 */
struct StaggeredShockwaveBurstPrefixCandidate {
    LookAt reflections[SCENE_MATRIX_BANK_COUNT]; /*!< Reflection records, one per graphics bank. */
    f32 upVector[3];         /*!< Up direction, negated as the up of the ring orientation. */
    f32 forwardDirection[3]; /*!< Forward direction of the ring orientation. */
    Gfx *pulseTextureSetups[SHOCKWAVE_PULSE_COUNT]; /*!< Material list drawn for each pulse. */
    s32 pulsePhases[SHOCKWAVE_PULSE_COUNT];    /*!< SHOCKWAVE_PULSE_WAITING through FINISHED. */
    s32 pulseOpacities[SHOCKWAVE_PULSE_COUNT]; /*!< Primitive alpha of each pulse, 255 at start. */
    f32 pulseScales[SHOCKWAVE_PULSE_COUNT];    /*!< Current scale of each pulse. */
    f32 pulseWeights[SHOCKWAVE_PULSE_COUNT];   /*!< Phase progress of each pulse out of 4096. */
    f32 pulseDelays[SHOCKWAVE_PULSE_COUNT];    /*!< Updates before each waiting pulse starts. */
    f32 pulseMaximumScales[SHOCKWAVE_PULSE_COUNT]; /*!< Scale of each pulse at full weight. */
    s32 impactPending; /*!< Non-zero until the update applies the racer damage once. */
    s32 storedOption;  /*!< Constructor option at 0xe8; no reader has been identified. */
    f32 minimumDamage; /*!< Damage at the edge of the damage radius. */
    f32 maximumDamage; /*!< Damage at the burst origin. */
    u8 unrecoveredSubtypeStorage[0x154]; /*!< Unrecovered pool storage at 0xf4, not padding. */
    f32 position[3];                     /*!< World origin of the burst. */
    Gfx *displayListStart;               /*!< Alternate display-list start from the renderer. */
    u16 renderFlags;                     /*!< Scene visibility flags; creation sets one. */
    s16 poolKind;                        /*!< Combat-effect pool discriminator, 57. */
    StaggeredShockwaveBurstPrefixCandidate *next; /*!< Next slot in the combat-effect list. */
    void (*update)(StaggeredShockwaveBurstPrefixCandidate *object,
                   void *previous); /*!< UpdateStaggeredShockwaveBurst. */
    void (*render)(RacerCameraState *camera,
                   StaggeredShockwaveBurstPrefixCandidate *object,
                   s32 bufferIndex); /*!< RenderStaggeredShockwaveBurst. */
};

/**
 * Ring geometry of expanding pulses and the halo.
 * @ghidraAddress USA: 0x8013de90
 */
extern Gfx g_adShockwaveRingShell[45];

/** Pulse material selected by the shockwave constructor.
 * @ghidraAddress USA: 0x80108e60
 */
extern Gfx g_adShockwavePulseMaterial[SHOCKWAVE_PULSE_MATERIAL_COMMANDS];

/**
 * Advance the pulses of a shockwave burst and apply its pending racer damage.
 * @param object Writable burst slot.
 * @param previous Unused scene-list callback argument.
 * @ghidraAddress USA: 0x800b7f18
 */
void UpdateStaggeredShockwaveBurst(StaggeredShockwaveBurstPrefixCandidate *object, void *previous);

/**
 * Append the pulses of a shockwave burst to the alternate display list.
 * Record the list start and the reflection for the bank, then draw pulses from the last to
 * the first. Expanding pulses draw a ring whose height scale shrinks by pulse index, and
 * oscillating pulses draw the area explosion shell at three random angles. Every pulse faces
 * the camera about the vertical axis. While pulse zero expands outside race mode two and with
 * fewer than three local players, add a grey halo at twice the scale of pulse zero.
 * @param camera Readable camera supplying the eye, target, and up vectors.
 * @param object Writable burst slot; the display-list start and reflection records are written.
 * @param bufferIndex Graphics bank for reflections and scene matrices.
 * @ghidraAddress USA: 0x800b8424
 */
void RenderStaggeredShockwaveBurst(RacerCameraState *camera,
                                   StaggeredShockwaveBurstPrefixCandidate *object,
                                   s32 bufferIndex);

#endif
