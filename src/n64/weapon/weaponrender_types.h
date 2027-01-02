#ifndef XG1_N64_WEAPONRENDER_TYPES_H
#define XG1_N64_WEAPONRENDER_TYPES_H

/**
 * @file
 * Camera views, mount-position frames, and the weapon controller layout shared by the weapon
 * renderers.
 */

#include "n64/race/camera.h"
#include "n64/race/racer.h"
#include "n64/scene/scene.h"
#include "n64/weapon/weaponcontroller.h"

/** Incomplete camera view through far clipping; not an allocation or array-stride type. */
typedef struct {
    RacerCameraState view;                   /*!< Existing camera eye and orientation prefix. */
    u8 unrecoveredCameraConfiguration[0x8c]; /*!< Unfinished configuration at 0x24..0xaf. */
    s32 farClipDistance; /*!< Signed world-distance clipping threshold at 0xb0. */
} WeaponRenderCameraCandidate;

/** Common 36-byte renderable prefix, not a complete scene allocation. */
typedef struct {
    SceneObject scene;     /*!< Update/render callbacks and scene linkage. */
    f32 position[3];       /*!< World-space origin used by the renderer. */
    Gfx *displayListStart; /*!< Most recently generated display-list start. */
    u32 flags;             /*!< Scene traversal and rendering flags. */
} RenderableSceneObjectCandidate;

/** Overlapping per-weapon render views beginning at controller offset 0x310. */
typedef union {
    /** Aimed weapon direction through the final three effect words. */
    struct {
        u8 unrecoveredControl[0x2c]; /*!< Unfinished aimed control storage at 0x310..0x33b. */
        f32 direction[3];            /*!< Aimed effect direction at 0x33c. */
    } aimed;                         /*!< Aimed-weapon render view. */
    /** Rotating-beam phase view through its elapsed-frame value. */
    struct {
        u8 unrecoveredControl[0x24]; /*!< Unfinished beam control storage at 0x310..0x333. */
        f32 elapsedFrames;           /*!< Elapsed animation frames at 0x334. */
    } rotatingBeam;                  /*!< Rotating-beam render view. */
    /** Two beam branches, their flash state, and cached endpoints. */
    struct {
        f32 lengthScale[2];              /*!< Length scales for the two beam branches. */
        u8 unrecoveredBeamControl[0x14]; /*!< Unfinished beam controls at 0x318..0x32b. */
        f32 impactFlashState[2];         /*!< Per-branch flash values at 0x32c. */
        u8 unrecoveredImpactTiming[8];   /*!< Unfinished timing words at 0x334..0x33b. */
        f32 endPositions[2][3];          /*!< Cached world-space branch endpoints at 0x33c. */
    } beam;                              /*!< Two-branch beam render view. */
    /** Launcher covers and slot states; the unread control word remains unfinished. */
    struct {
        f32 coverOffsets[2];              /*!< Offsets for the two launcher covers. */
        s16 slotStates[8];                /*!< Eight states in the render view at 0x318. */
        u8 unrecoveredLauncherControl[4]; /*!< Unfinished control word at 0x328, not padding. */
        f32 retractionOffsets[2];         /*!< Per-cover retraction offsets at 0x32c. */
    } launcher;                           /*!< Launcher render view. */
} WeaponRenderEffectCandidate;

/**
 * Existing 864-byte candidate controller layout with unfinished per-kind and trailing storage.
 * Verify each consumed view before copying or striding original controller allocations.
 */
typedef struct RacerWeaponControllerCandidate {
    RenderableSceneObjectCandidate renderable; /*!< Scene callbacks, position, list, and flags. */
    PairedLightingState lighting; /*!< Two-bank RSP lighting with shared selection state. */
    RacerState *racer; /*!< Racer supplying chassis orientation and receiving mount positions. */
    f32 deploymentOffset[3]; /*!< Deployment and detached origin relative to the racer. */
    f32 upVector[3]; /*!< Interpolated model-space up direction used for attachment orientation. */
    f32 addedOffset[3];        /*!< Additional displacement combined by the attachment helper. */
    f32 detachmentVelocity[3]; /*!< Per-update displacement during detached motion. */
    s32 activeMountMask; /*!< Bit per enabled firing mount; articulated updates test five bits. */
    s32 phase;           /*!< Weapon controller state-machine phase. */
    s32 weaponType; /*!< Current weapon identifier selecting render and mount configurations. */
    s32 transitionWeight;  /*!< Fixed-point deployment, firing, and detachment transition state. */
    f32 motionOscillation; /*!< Oscillating displacement used by weapon motion. */
    u32 motionOscillationAngle;   /*!< Packed sine/cosine phase for motion oscillation. */
    f32 baseHingeAngle;           /*!< Base articulation angle in degrees. */
    f32 tipHingeAngle;            /*!< Tip articulation angle in degrees. */
    f32 secondaryTipHingeAngle;   /*!< Additional tip angle used by multi-hinge weapon variants. */
    s32 updateHingeMatrices;      /*!< Nonzero requests rebuilding cached hinge matrices. */
    f32 attachmentVerticalOffset; /*!< Additional vertical attachment displacement. */
    f32 unrecoveredAttachmentWeight; /*!< Verified float at 0x188; its consumer role is unfinished.
                                      */
    WeaponMountConfiguration *mountConfiguration; /*!< Selected yaw, offsets, mask, and model. */
    f32 matrices[5][4][4];              /*!< Cached model transforms used by weapon rendering. */
    LookAt reflections[2];              /*!< RSP reflection vectors for two graphics banks. */
    WeaponRenderEffectCandidate effect; /*!< Overlapping per-kind effect controls. */
    s32 soundEffectHandle;              /*!< Tracked sound-effect slot handle. */
    u8 unrecoveredTail[8]; /*!< Unfinished controller bytes at 0x358..0x35f, not inferred padding.
                            */
} RacerWeaponControllerCandidate;

#endif
