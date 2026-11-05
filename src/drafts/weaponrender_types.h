#ifndef XG1_WEAPONRENDER_DRAFT_TYPES_H
#define XG1_WEAPONRENDER_DRAFT_TYPES_H

#include "camera.h"
#include "racer.h"
#include "scene.h"
#include "weaponcontroller.h"

/* Pending layouts must not allocate or stride original objects. */
typedef struct {
    RacerCameraState view;
    u8 unrecoveredCameraConfiguration[0x8c]; /* +0x24 */
    s32 farClipDistance;
} WeaponRenderCameraCandidate;

typedef struct {
    SceneObject scene;
    f32 position[3];
    Gfx *displayListStart;
    u32 flags;
} RenderableSceneObjectCandidate;

typedef union {
    struct {
        u8 unrecoveredControl[0x2c]; /* +0x310 */
        f32 direction[3];
    } aimed;
    struct {
        u8 unrecoveredControl[0x24]; /* +0x310 */
        f32 elapsedFrames;
    } rotatingBeam;
    struct {
        f32 lengthScale[2];
        u8 unrecoveredBeamControl[0x14]; /* +0x318 */
        f32 impactFlashState[2];
        u8 unrecoveredImpactTiming[8]; /* +0x334 */
        f32 endPositions[2][3];
    } beam;
    struct {
        f32 coverOffsets[2];
        s16 slotStates[8];
        u8 unrecoveredLauncherControl[4]; /* +0x328 */
        f32 retractionOffsets[2];
    } launcher;
} WeaponRenderEffectCandidate;

typedef struct RacerWeaponControllerCandidate {
    RenderableSceneObjectCandidate renderable;
    Lights7 lightSets[2];
    s32 ambientPlaneIndex;
    u8 unrecoveredLightBookkeeping[4]; /* +0x11c */
    s32 lightCounts[2];
    RacerState *racer;
    f32 deploymentOffset[3];
    f32 upVector[3];
    f32 addedOffset[3];
    f32 detachmentVelocity[3];
    s32 activeMountMask;
    s32 phase;
    s32 weaponType;
    s32 transitionWeight;
    f32 motionOscillation;
    u32 motionOscillationAngle;
    f32 baseHingeAngle;
    f32 tipHingeAngle;
    f32 secondaryTipHingeAngle;
    s32 updateHingeMatrices;
    f32 attachmentVerticalOffset;
    u8 unrecoveredAnimation[4]; /* +0x188 */
    WeaponMountConfiguration *mountConfiguration;
    f32 matrices[5][4][4];
    LookAt reflections[2];
    WeaponRenderEffectCandidate effect;
    s32 soundEffectHandle;
    u8 unrecoveredTail[8]; /* +0x358 */
} RacerWeaponControllerCandidate;

#endif
