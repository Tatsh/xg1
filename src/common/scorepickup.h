#ifndef XG1_SCOREPICKUP_H
#define XG1_SCOREPICKUP_H

#include "camera.h"

typedef struct {
    u8 unknown[24]; /* +0x00 */
    void *artwork;
    u8 unknownTail[16]; /* +0x1C: full state size is 44 bytes. */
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

/** @ghidraAddress USA: 0x8016f2c8 */
extern void *g_pAlternateDisplayListCursor;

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

/** @ghidraAddress USA: 0x80104b48 */
void UpdateScorePickupState(ScorePickupState *state, f32 position[3]);

/** @ghidraAddress USA: 0x80104914 */
void UpdateStaticScoreCollectible(StaticScoreCollectible *object, void *previous);

/** @ghidraAddress USA: 0x801101d0 */
extern void *g_pSharedScorePickupArtwork;

/** @ghidraAddress USA: 0x801045d8 */
void ResetSharedScorePickupArtwork(void);

#endif
