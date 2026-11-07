#ifndef XG1_TRACKPICKUP_H
#define XG1_TRACKPICKUP_H

#include "gbi.h"
#include "scene.h"

enum { TRACK_PICKUP_RACER_CAPACITY = 8, TRACK_PICKUP_LOCAL_VARIANTS = 2 };

/* The constructor allocates 0xf8 bytes; storage at +0xd2 remains unfinished. */
typedef struct TrackPickupCandidate {
    SceneObject scene;
    f32 position[3];
    Gfx *displayListStart;
    u32 flags;
    Ambient ambient;
    Light lights[2];
    f32 cachedModelTransform[4][4];
    Gfx *model;
    f32 upVector[3];
    f32 angles[3];
    f32 angularVelocity[3];
    f32 orientationTarget[3];
    f32 trackSideOffset;
    f32 scale;
    f32 trackDirectionY;
    u16 textureScroll;
    u8 unrecoveredD2[2]; /* +0xd2; initialised, but no reader established. */
    u8 variantSet;
    u8 variantIndex;
    s16 phase;
    s16 remainingFrames;
    s16 *variants;
    s16 category;
    u8 racerCooldowns[TRACK_PICKUP_RACER_CAPACITY];
    s16 cachedRenderTick;
    s16 reusable;
    s16 localVariants[TRACK_PICKUP_LOCAL_VARIANTS];
    s16 variantCount;
} TrackPickupCandidate;

/** @ghidraAddress USA: 0x800a0a9c */
void RenderTrackPickup(const RacerCameraState *camera,
                       TrackPickupCandidate *object,
                       s32 bufferIndex);

#endif
