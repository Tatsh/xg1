#ifndef XG1_TRACKPICKUP_H
#define XG1_TRACKPICKUP_H

/**
 * @file
 * Scene object of a weapon, repair, or boost pickup placed on the track, and its renderer.
 */

#include "gbi.h"
#include "n64/scene/scene.h"

/** Array lengths of the track pickup object. */
enum {
    TRACK_PICKUP_RACER_CAPACITY = 8, /*!< Racers with a boost cooldown counter. */
    TRACK_PICKUP_LOCAL_VARIANTS = 2  /*!< Entries of the variant list of a reusable pickup. */
};

/**
 * Track pickup scene object. The constructor allocates 0xf8 bytes; storage at 0xd2 remains
 * unfinished.
 */
typedef struct TrackPickupCandidate {
    SceneObject scene;     /*!< Scene callbacks and list linkage. */
    f32 position[3];       /*!< World position, at 0x10. */
    Gfx *displayListStart; /*!< Alternate-list command recorded by the renderer. */
    u32 flags;             /*!< Scene render flags, set to one by the loader. */
    Ambient ambient;       /*!< Ambient light loaded before the model, at 0x28. */
    Light lights[2];       /*!< Green light along the surface normal and white light opposite it. */
    f32 cachedModelTransform[4][4]; /*!< Rotation, scale, and lift of the model, at 0x50. */
    Gfx *model;                     /*!< Display list of the current variant, at 0x90. */
    f32 upVector[3];                /*!< Unit surface normal at the pickup, at 0x94. */
    f32 angles[3];                  /*!< Model rotation about X, Y, and Z, in degrees. */
    f32 angularVelocity[3];         /*!< Per-update change of each rotation angle. */
    f32 orientationTarget[3];       /*!< Point 100 units along the surface normal, at 0xb8. */
    f32 trackSideOffset;            /*!< Lateral path offset at load, read by racer AI, at 0xc4. */
    f32 scale;                      /*!< Model scale and halo height scale, from zero to one. */
    f32 trackDirectionY;            /*!< Y component of the path direction at load, at 0xcc. */
    u16 textureScroll;   /*!< Halo texture scroll, wrapped by the scroll mask, at 0xd0. */
    u16 unrecoveredD2;   /*!< Unrecovered halfword at 0xd2, cleared by the loader. */
    u8 variantSet;       /*!< Index into the variant-set table, at 0xd4. */
    u8 variantIndex;     /*!< Current entry of the variant list; 255 before the first. */
    s16 phase;           /*!< Phase from the TRACK_PICKUP phase constants, at 0xd6. */
    s16 remainingFrames; /*!< Remaining updates of the waiting or available phase, at 0xd8. */
    s16 *variants;       /*!< Variant list ending in a restart or end marker, at 0xdc. */
    s16 category;        /*!< Category of the current variant, at 0xe0. */
    u8 racerCooldowns[TRACK_PICKUP_RACER_CAPACITY]; /*!< Boost cooldown per racer, at 0xe2. */
    s16 cachedRenderTick; /*!< Render frame of the cached model transform, at 0xea. */
    s16 reusable;         /*!< Non-zero for a pickup in a reusable pool slot, at 0xec. */
    s16 localVariants[TRACK_PICKUP_LOCAL_VARIANTS]; /*!< Variant list of a reusable pickup. */
    s16 variantCount; /*!< Variant entries before the marker, counted in alternate mode, at 0xf2. */
} TrackPickupCandidate;

/**
 * Draw a track pickup and generate its deferred halo list.
 *
 * @param camera The camera whose eye position is the origin of the view.
 * @param sceneObject The pickup, as a scene object.
 * @param bufferIndex Matrix bank, zero or one.
 * @ghidraAddress USA: 0x800a0a9c
 */
void RenderTrackPickup(const RacerCameraState *camera, SceneObject *sceneObject, s32 bufferIndex);

#endif
