#ifndef XG1_ANIMATIONORIENTATION_DRAFT_H
#define XG1_ANIMATIONORIENTATION_DRAFT_H

#include "bezierbuild.h"
#include "common/libultra/include/gu.h"
#include "sceneanimation.h"
#include "vector.h"

enum { ANIMATION_ORIENTATION_ENABLED = 1, ANIMATION_BEZIER_COORDINATES = 12 };

typedef struct {
    u16 frame;
    u16 flags;
    u16 scale;
    u16 soundParameter;
    u16 sound;
    s16 roll;
} SceneAnimationScalarKey;

typedef struct {
    u16 keyIndex;
    u16 scalarFraction;
    u16 positionFraction;
    u16 directionFraction;
} SceneAnimationFrameKey;

typedef union {
    struct {
        s32 position[3];
        s32 direction[3];
    } fixed;
    struct {
        s32 position[ANIMATION_BEZIER_COORDINATES];
        s32 direction[ANIMATION_BEZIER_COORDINATES];
    } curved;
} SceneAnimationMotionKey;

typedef union {
    f64 coordinates[ANIMATION_BEZIER_COORDINATES];
    f64 points[4][3];
} SceneAnimationBezierPoints;

typedef union {
    u8 artworkVariant;
    u8 alpha;
} SceneAnimationKindParameter;

/* Full 152-byte slot stride, including natural alignment gaps. */
typedef struct SceneAnimationSlot {
    s32 active;
    s16 kind;
    u16 frameEncoding;
    u16 inactiveFrames;
    u8 color[3];
    SceneAnimationKindParameter kindParameter;
    s32 orientationEnabled;
    f64 scale;
    f64 position[3];
    f64 forward[3];
    f64 up[3];
    f64 previousPosition[3];
    SceneAnimationScalarKey *scalarKeys;
    SceneAnimationMotionKey *motionKeys;
    SceneAnimationFrameKey *frameKeys;
    void *boundObject;
    s32 lastUpdateTick;
} SceneAnimationSlot;

#define ANIMATION_KEY_FRACTION_SCALE (1.0 / 65536.0)
#define ANIMATION_OBJECT_SCALE (1.0 / 4096.0)
#define ANIMATION_POSITION_SCALE (1.0 / 256.0)
#define ANIMATION_ROLL_SCALE (1.0 / 64.0)
#define ANIMATION_DIRECTION_MINIMUM_SQUARED 0.001
#define ANIMATION_ROLL_HALF_TURN 180.0f
#define ANIMATION_ROLL_FULL_TURN 360.0f
#define ANIMATION_VECTOR_SQUARED(v) ((v)[0] * (v)[0] + (v)[1] * (v)[1] + (v)[2] * (v)[2])

/** @ghidraAddress USA: 0x800f6818 */
void UpdateSceneAnimationSlotOrientation(SceneAnimationSlot *slot,
                                         SceneAnimationSlot *target,
                                         s32 firstFrame,
                                         s32 secondFrame,
                                         f32 fraction);

#endif
