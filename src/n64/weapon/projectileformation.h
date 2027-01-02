#ifndef XG1_N64_PROJECTILEFORMATION_H
#define XG1_N64_PROJECTILEFORMATION_H

/**
 * @file
 * Layout, spread constants, and the update callback of a track-guided projectile formation.
 */

#include "n64/weapon/weaponprojectile.h"

/** Surface-normal offset of guided formation members, in world units.
 * @ghidraAddress USA: 0x8009cd54
 */
#define PROJECTILE_FORMATION_UP_OFFSET 30.0f
/** Shared forward velocity multiplier, applied in double precision.
 * @ghidraAddress USA: 0x8009cd58
 */
#define PROJECTILE_FORMATION_FORWARD_SPEED (-150.0)
/** Spread threshold above which expansion stops; the last step may overshoot.
 * @ghidraAddress USA: 0x8009cd60
 */
#define PROJECTILE_FORMATION_MAXIMUM_SPREAD 1.0
/** Spread increment per update, added in double precision before float rounding.
 * @ghidraAddress USA: 0x8009cd68
 */
#define PROJECTILE_FORMATION_SPREAD_STEP 0.01

/**
 * Incomplete 616-byte view of a 624-byte shared combat-effect slot.
 * The constructor, updater, rendering stub, and projectile removal paths do not
 * establish the interior span at 0xc8..0x247. Do not allocate, copy, or stride slots
 * with this prefix. Sound storage and the final pool tail remain outside the view.
 */
typedef struct TrackGuidedProjectileFormationCandidate {
    ProjectileFormationPrefixCandidate formation; /*!< Path, velocity, and five member pointers. */
    f32 spread; /*!< Lateral factor multiplied by each member's fixed signed offset. */
    u8 unrecoveredPoolInterior[0x180]; /*!< Unfinished shared-pool span at 0xc8..0x247. */
    f32 position[3];  /*!< Shared world centre, advanced then replaced by active path position. */
    Gfx *displayList; /*!< Deferred display list shared with pool traversal. */
    u16 flags;        /*!< Shared visibility flags; the constructor clears them. */
    s16 poolKind;     /*!< Allocation kind preserved independently of member projectiles. */
    void *next;       /*!< Successor in the heterogeneous active or free pool list. */
    void (*update)(struct TrackGuidedProjectileFormationCandidate *,
                   void *);              /*!< Formation update callback and predecessor argument. */
    void (*render)(void *, void *, s32); /*!< Shared camera, object, and render-bank callback. */
} TrackGuidedProjectileFormationCandidate;

/**
 * Advance a formation centre and place surviving projectiles across the track.
 * Resolve the shared path, normalise its negated active up vector, and apply a
 * thirty-unit offset along the normalised vector. Forward velocity is active direction times -150.
 * Member factors are 0, -0.35, -0.7, 0.35, and 0.7. Negative factors use side width one;
 * the other factors use side width zero. Multiply lateral direction by width before
 * the member factor and spread. Copy the resulting shared velocity to each member.
 * Increase spread by 0.01 while below one, without a clamp. Request removal when
 * all five member pointers are null; a surviving member does not clear an earlier request.
 * @param object Nonnull writable complete pool slot with the documented formation view.
 * @param previous Unused predecessor supplied by common combat-effect traversal.
 * @pre Level path data and branch traversal are valid. Active path samples are zero or one.
 * The selected up vector is finite and nonzero. Motion values and arithmetic are finite.
 * Every nonnull member pointer references writable projectile storage separate from the controller.
 * @ghidraAddress USA: 0x800c49e0
 */
void UpdateTrackGuidedProjectileFormation(TrackGuidedProjectileFormationCandidate *object,
                                          void *previous);

#endif
