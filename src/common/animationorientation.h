#ifndef XG1_COMMON_ANIMATIONORIENTATION_H
#define XG1_COMMON_ANIMATIONORIENTATION_H

/**
 * @file
 * Scene animation keys, the animation slot record, its conversion constants, and slot
 * orientation updates.
 */

#include "bezierbuild.h"
#include "common/libultra/include/gu.h"
#include "sceneanimation.h"
#include "vector.h"

/** Orientation flag and cubic-curve storage extent. */
enum {
    ANIMATION_ORIENTATION_ENABLED = 1, /*!< Update orientation and interpolated scale. */
    ANIMATION_BEZIER_COORDINATES = 12  /*!< Four three-dimensional control points. */
};

/** Twelve-byte scalar animation key. */
typedef struct {
    u16 frame;          /*!< Encoded key frame. */
    u16 flags;          /*!< Orientation flags, including ANIMATION_ORIENTATION_ENABLED. */
    u16 scale;          /*!< Scale in units of 1/4096. */
    u16 soundParameter; /*!< Encoded sound parameter. */
    u16 sound;          /*!< Encoded sound identifier. */
    s16 roll;           /*!< Roll in units of 1/64 degree. */
} SceneAnimationScalarKey;

/** Scalar and curve interpolation parameters for an animation frame. */
typedef struct {
    u16 keyIndex;          /*!< Scalar and motion key index. */
    u16 scalarFraction;    /*!< Fraction between scalar keys, in units of 1/65536. */
    u16 positionFraction;  /*!< Position-curve parameter, in units of 1/65536. */
    u16 directionFraction; /*!< Direction-curve parameter, in units of 1/65536. */
} SceneAnimationFrameKey;

/** Motion key view selected by the presence of frame keys. */
typedef union {
    struct {
        s32 position[3];  /*!< Fixed position in units of 1/256. */
        s32 direction[3]; /*!< Fixed direction components in units of 1/256. */
    } fixed;              /*!< Motion view for a slot without frame keys. */
    struct {
        s32 position[ANIMATION_BEZIER_COORDINATES];  /*!< Position curve, in units of 1/256. */
        s32 direction[ANIMATION_BEZIER_COORDINATES]; /*!< Direction curve, in units of 1/256. */
    } curved; /*!< Four-point curves for a slot with frame keys. */
} SceneAnimationMotionKey;

/** Double-precision control-point views for a cubic curve. */
typedef union {
    f64 coordinates[ANIMATION_BEZIER_COORDINATES]; /*!< Contiguous XYZ coordinates. */
    f64 points[4][3];                              /*!< Four control points in curve order. */
} SceneAnimationBezierPoints;

/** One-byte parameter interpreted according to the animation slot kind. */
typedef union {
    u8 artworkVariant;     /*!< Artwork variant selected by the slot. */
    u8 alpha;              /*!< Opacity for slot kinds with alpha modulation. */
    u8 fogDepthAdjustment; /*!< Fog adjustment subtracted from 996 on a 0..1000 scale. */
    u8 transverseScale;    /*!< Kind-40 emitter and kind-41 quad X/Z scale, in units of 1/128. */
    u8 flareKind;          /*!< Lens-flare source style selected by a kind-42 slot. */
} SceneAnimationKindParameter;

/** Complete 152-byte N64 animation slot with naturally aligned doubles and pointers. */
typedef struct SceneAnimationSlot {
    s32 active;         /*!< Nonzero while the slot participates in playback. */
    s16 kind;           /*!< Kind that selects slot update and rendering behaviour. */
    u16 keyCount;       /*!< Scalar key count; counts below two select fixed motion. */
    u16 inactiveFrames; /*!< Frame counter for an inactive slot. */
    u8 color[3];        /*!< Red, green, and blue rendering components. */
    SceneAnimationKindParameter kindParameter; /*!< Kind-specific byte at offset 13. */
    s32 orientationEnabled;                    /*!< Scalar key orientation-enable bit. */
    f64 scale;               /*!< Interpolated object scale, or camera field-of-view multiplier. */
    f64 position[3];         /*!< Current position in animation coordinates. */
    f64 forward[3];          /*!< Current forward direction in animation coordinates. */
    f64 up[3];               /*!< Current up direction after roll. */
    f64 previousPosition[3]; /*!< Previous animation position. */
    SceneAnimationScalarKey *scalarKeys; /*!< Scalar keys required by orientation updates. */
    SceneAnimationMotionKey *motionKeys; /*!< Motion keys required by orientation updates. */
    SceneAnimationFrameKey *frameKeys;   /*!< Optional frame-to-key and curve parameters. */
    void *boundObject;                   /*!< Object associated with the slot kind. */
    s32 lastUpdateTick;                  /*!< Simulation tick of the last slot update. */
} SceneAnimationSlot;

/** Convert an encoded interpolation fraction to a double. */
#define ANIMATION_KEY_FRACTION_SCALE (1.0 / 65536.0)
/** Convert an encoded scalar scale to object units. */
#define ANIMATION_OBJECT_SCALE (1.0 / 4096.0)
/** Convert encoded motion coordinates to animation units. */
#define ANIMATION_POSITION_SCALE (1.0 / 256.0)
/** Convert encoded roll to degrees. */
#define ANIMATION_ROLL_SCALE (1.0 / 64.0)
/** Minimum squared direction length accepted during orientation construction. */
#define ANIMATION_DIRECTION_MINIMUM_SQUARED 0.001
/** Half a roll revolution in degrees. */
#define ANIMATION_ROLL_HALF_TURN 180.0f
/** Full roll revolution in degrees. */
#define ANIMATION_ROLL_FULL_TURN 360.0f
/** Squared length of a three-component vector; the argument is evaluated six times.
 * @param v Indexable three-component vector.
 */
#define ANIMATION_VECTOR_SQUARED(v) ((v)[0] * (v)[0] + (v)[1] * (v)[1] + (v)[2] * (v)[2])

/**
 * Interpolate scale and construct a forward/up frame when the scalar key enables orientation.
 * Curved motion uses frame-key parameters. A target slot supplies a look-at position;
 * otherwise the slot direction curve supplies forward. Degenerate directions preserve the
 * previous forward vector before normalisation. Roll interpolates through the shorter arc.
 * @param slot Writable animation slot with valid scalar and motion keys.
 * @param target Optional target slot with valid position keys.
 * @param firstFrame First frame-key index, when frame keys are present.
 * @param secondFrame Second frame-key index, when frame keys are present.
 * @param fraction Interpolation weight between the two frame samples.
 * @pre Key arrays include all selected keys and their scalar successors. Curve parameters and
 * vectors are finite, and selected frame indices are valid.
 * @ghidraAddress USA: 0x800f6818
 */
void UpdateSceneAnimationSlotOrientation(SceneAnimationSlot *slot,
                                         SceneAnimationSlot *target,
                                         s32 firstFrame,
                                         s32 secondFrame,
                                         f32 fraction);

#endif
