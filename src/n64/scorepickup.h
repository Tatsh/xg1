#ifndef XG1_SCOREPICKUP_H
#define XG1_SCOREPICKUP_H

#include "camera.h"
#include "graphicsmemory.h"
#include "wavingartwork.h"

struct RacerPhysicsStateCandidate;

typedef struct {
    f32 forwardDirection[3];
    f32 upVector[3];
    WavingArtworkPanel *artwork;
    s32 phase;
    s32 phaseProgress;
    struct RacerPhysicsStateCandidate *excludedRacer;
    s32 exclusionFrames;
} ScorePickupState;

typedef struct {
    u8 unknown[16]; /* +0x00 */
    f32 position[3];
    void *displayListStart;
    u8 unknown20[8]; /* +0x20 */
    ScorePickupState pickup;
} StaticScoreCollectible;

typedef struct {
    ScorePickupState pickup;
    u8 unknown2C[540]; /* +0x02C */
    f32 position[3];
    void *displayListStart;
    u8 unknownTail[24]; /* +0x258: pool stride is 624 bytes. */
} DroppedScoreCollectible;

/** @ghidraAddress USA: 0x801052ac */
void RenderScorePickupArtwork(const f32 cameraPosition[3],
                              ScorePickupState *state,
                              f32 position[3],
                              s32 bufferIndex);

/** @ghidraAddress USA: 0x80104b18 */
void RenderDroppedRacerScorePickup(const RacerCameraState *camera,
                                   DroppedScoreCollectible *object,
                                   s32 bufferIndex);

/** @ghidraAddress USA: 0x8010493c */
void RenderStaticScoreCollectible(const RacerCameraState *camera,
                                  StaticScoreCollectible *object,
                                  s32 bufferIndex);

/**
 * @stub Exact instruction matching remains unfinished.
 * @ghidraAddress USA: 0x80104b48
 */
void UpdateScorePickupState(ScorePickupState *state, f32 position[3]);

/** @ghidraAddress USA: 0x80104914 */
void UpdateStaticScoreCollectible(StaticScoreCollectible *object, void *previous);

/** @ghidraAddress USA: 0x801101d0 */
extern WavingArtworkPanel *g_pSharedScorePickupArtwork;

/** @ghidraAddress USA: 0x801045d8 */
void ResetSharedScorePickupArtwork(void);

#endif
