#ifndef XG1_WEAPONCONTROLLER_H
#define XG1_WEAPONCONTROLLER_H

/**
 * @file
 * Weapon controller prefix, the attachment displacement of a racer weapon, and the compound-scale
 * mount update.
 */

#include "n64/race/racer.h"
#include "n64/scene/scene.h"
#include "n64/weapon/weaponmount.h"

/** Controller phases that the attachment displacement treats specially. */
enum {
    WEAPON_CONTROLLER_DEPLOYING = 1, /*!< The weapon rises from the racer along an arc. */
    WEAPON_CONTROLLER_DETACHED = 5   /*!< The weapon is placed at its deployment offset. */
};

/* shortcut: this prefix excludes later controller state, extend before allocation or array use. */
/** Leading fields of a racer weapon controller, through the motion oscillation at 0x16c. */
typedef struct {
    SceneObject scene;       /*!< Scene list links and callbacks, at 0x0. */
    f32 position[3];         /*!< Attachment displacement relative to the racer, at 0x10. */
    Gfx *displayListStart;   /*!< Start of the controller's display list, at 0x1c. */
    u32 flags;               /*!< Scene rendering flags, at 0x20. */
    Lights7 lightSets[2];    /*!< Ambient and directional lights for two banks, at 0x28. */
    s32 ambientPlaneIndex;   /*!< Ambient-plane cursor of the lighting state, at 0x118. */
    s32 frameParity;         /*!< Lighting parity word toggled after HUD rendering, at 0x11c. */
    s32 lightCounts[2];      /*!< Directional-light counts of the two banks, at 0x120. */
    RacerState *racer;       /*!< Racer to which the weapon is attached, at 0x128. */
    f32 deploymentOffset[3]; /*!< Deployment and detached origin relative to the racer, at 0x12c. */
    f32 upVector[3];         /*!< Interpolated model-space up direction, at 0x138. */
    f32 addedOffset[3];      /*!< Displacement added after the phase offset, at 0x144. */
    f32 detachmentVelocity[3]; /*!< Displacement per update during detached motion, at 0x150. */
    s32 activeMountMask;       /*!< Bit per enabled firing mount, at 0x15c. */
    s32 phase;                 /*!< Controller state-machine phase, at 0x160. */
    s32 weaponType;            /*!< Weapon selecting render and mount configurations, at 0x164. */
    s32 transitionWeight;      /*!< Binary-angle deployment progress, at 0x168. */
    f32 motionOscillation;     /*!< Oscillating displacement used by weapon motion, at 0x16c. */
} RacerWeaponControllerPrefix;

/**
 * Calculate the controller position relative to its racer for the current phase.
 * While deploying, combine the fixed up and backward offset with an arc whose height follows the
 * cosine of the transition weight and whose forward distance grows with the weight. While
 * detached, use the stored deployment offset. Every other phase starts from zero. The added
 * offset is then applied.
 * @param object Controller scene object, the start of a RacerWeaponControllerPrefix.
 * @return The alternate display-list cursor while deploying or detached, otherwise the main
 *     graphics command cursor.
 * @ghidraAddress USA: 0x800d1258
 */
Gfx *CalculateWeaponAttachmentDisplacement(SceneObject *object);

/** Uniform scale applied before chassis orientation.
 * @ghidraAddress USA: 0x8009dbf8
 */
extern const f32 g_flCompoundMountFirstScale;
/** Uniform scale applied after chassis orientation.
 * @ghidraAddress USA: 0x8009dbfc
 */
extern const f32 g_flCompoundMountSecondScale;
/** Local point transformed to the first racer weapon mount.
 * @ghidraAddress USA: 0x8009dc00
 */
extern const f32 g_adCompoundMountLocalPoint[3];

/** Compose two scales with the racer's chassis direction and controller up vector.
 * Add attachment displacement to the racer's second chassis endpoint, then transform
 * the local point. The first weapon mount receives the resulting world position.
 * @param controller Writable controller with a valid racer and attachment displacement state.
 * @pre Matrix helpers are available; vectors and matrix arithmetic are finite.
 * @ghidraAddress USA: 0x800d193c
 */
void UpdateCompoundScaleWeaponMount(struct RacerWeaponControllerCandidate *controller);

#endif
