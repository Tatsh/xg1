#ifndef XG1_SHOCKWAVEBURST_DRAFT_H
#define XG1_SHOCKWAVEBURST_DRAFT_H

#include "n64/drafts/areaexplosion.h"

enum {
    SHOCKWAVE_PULSE_COUNT = 5,
    SHOCKWAVE_PULSE_WAITING = 0,
    SHOCKWAVE_PULSE_EXPANDING = 1,
    SHOCKWAVE_PULSE_OSCILLATING = 2,
    SHOCKWAVE_PULSE_FINISHED = 4,
    SHOCKWAVE_RANDOM_ANGLE_BOUND = 360,
    SHOCKWAVE_ALPHA_MAX = 255,
    SHOCKWAVE_HALO_GRAY = 128,
    SHOCKWAVE_PULSE_TEXTURE_SCALE = 0x1000,
    SHOCKWAVE_HALO_TEXTURE_SCALE = 0x4000,
    SHOCKWAVE_DETAIL_TILE = 1,
    SHOCKWAVE_REDUCED_RACE_MODE = 2,
    SHOCKWAVE_REDUCED_PLAYER_COUNT = 3,
    SHOCKWAVE_PULSE_MATERIAL_COMMANDS = 15 /*!< Commands in the pulse material display list. */
};

#define SHOCKWAVE_HEIGHT_STEP 0.5
#define SHOCKWAVE_HEIGHT_MAXIMUM 2.5
#define SHOCKWAVE_LOCAL_Y_OFFSET 40.0f
#define SHOCKWAVE_UP_AXIS 1.0f

typedef struct StaggeredShockwaveBurstPrefixCandidate StaggeredShockwaveBurstPrefixCandidate;

/* Incomplete view of a 0x270-byte pool slot; do not allocate, copy, or stride using this prefix. */
struct StaggeredShockwaveBurstPrefixCandidate {
    LookAt reflections[SCENE_MATRIX_BANK_COUNT];
    f32 upVector[3];
    f32 forwardDirection[3];
    Gfx *pulseTextureSetups[SHOCKWAVE_PULSE_COUNT];
    s32 pulsePhases[SHOCKWAVE_PULSE_COUNT];
    s32 pulseOpacities[SHOCKWAVE_PULSE_COUNT];
    f32 pulseScales[SHOCKWAVE_PULSE_COUNT];
    f32 pulseWeights[SHOCKWAVE_PULSE_COUNT];
    f32 pulseDelays[SHOCKWAVE_PULSE_COUNT];
    f32 pulseMaximumScales[SHOCKWAVE_PULSE_COUNT];
    s32 impactPending;
    s32 storedOption; /*!< Constructor option at 0xe8; no reader has been identified. */
    f32 minimumDamage;
    f32 maximumDamage;
    u8 unrecoveredSubtypeStorage[0x154]; /* +0xf4; shared pool storage, not proven padding. */
    f32 position[3];
    Gfx *displayListStart;
    u16 renderFlags;
    s16 poolKind;
    StaggeredShockwaveBurstPrefixCandidate *next;
    void (*update)(StaggeredShockwaveBurstPrefixCandidate *object, void *previous);
    void (*render)(RacerCameraState *camera,
                   StaggeredShockwaveBurstPrefixCandidate *object,
                   s32 bufferIndex);
};

/** @ghidraAddress USA: 0x8013de90 */
extern Gfx g_adShockwaveRingShell[45];

/** Pulse material selected by the shockwave constructor.
 * @ghidraAddress USA: 0x80108e60
 */
extern Gfx g_adShockwavePulseMaterial[SHOCKWAVE_PULSE_MATERIAL_COMMANDS];
/** Initial scale of each inactive shockwave pulse.
 * @ghidraAddress USA: 0x8009c7c0
 */
extern const f32 g_flShockwaveInitialPulseScale;
/** Initial maximum scale for each pulse before the final pulse override.
 * @ghidraAddress USA: 0x8009c7c4
 */
extern const f32 g_flShockwaveInitialMaximumPulseScale;
/** Final pulse maximum scale after allocation.
 * @ghidraAddress USA: 0x8009c7c8
 */
extern const f32 g_flShockwaveFinalMaximumPulseScale;
/** Minimum damage applied by the initial impact.
 * @ghidraAddress USA: 0x8009c7cc
 */
extern const f32 g_flShockwaveMinimumDamage;
/** Maximum damage applied by the initial impact.
 * @ghidraAddress USA: 0x8009c7d0
 */
extern const f32 g_flShockwaveMaximumDamage;

/** @ghidraAddress USA: 0x800b7f18 */
void UpdateStaggeredShockwaveBurst(StaggeredShockwaveBurstPrefixCandidate *object, void *previous);

/**
 * @stub
 * @ghidraAddress USA: 0x800b8424
 */
void RenderStaggeredShockwaveBurst(RacerCameraState *camera,
                                   StaggeredShockwaveBurstPrefixCandidate *object,
                                   s32 bufferIndex);

#endif
