#ifndef XG1_N64_WEAPONHUD_H
#define XG1_N64_WEAPONHUD_H

/**
 * @file
 * The rotating model of the current weapon in the race HUDs, and its combiner and rotation
 * constants.
 */

#include "n64/race/racerphysics.h"

/** HUD model selection, opacity, and activity-colour limits. */
enum {
    WEAPON_HUD_MODEL_COUNT = 34, /*!< Weapon identifiers below this unsigned limit have models. */
    WEAPON_HUD_OPAQUE = 255,     /*!< Maximum environment alpha after transition scaling. */
    WEAPON_HUD_ACTIVITY_COLOR_STEP = 17 /*!< Grayscale intensity per activity countdown frame. */
};

/** Two-cycle interpolation of primitive colour towards white using environment RGB and alpha. */
#define WEAPON_HUD_CC_ACTIVITY 1, PRIMITIVE, ENVIRONMENT, PRIMITIVE, 0, 0, 0, ENVIRONMENT

/** Simulation-tick scale for the oscillating Y rotation, in radians per tick.
 * @ghidraAddress USA: 0x8009c8f0
 */
extern const f64 g_dWeaponHudYRotationFrequency;
/** Simulation-tick scale for the oscillating Z rotation, in radians per tick.
 * @ghidraAddress USA: 0x8009c8f8
 */
extern const f64 g_dWeaponHudZRotationFrequency;
/** Oscillation amplitude in degrees, added to the weapon activity angle for Z rotation.
 * @ghidraAddress USA: 0x8009c900
 */
extern const f64 g_dWeaponHudRotationAmplitude;

/**
 * Draw the current weapon model with an animated orientation in the race HUD.
 * Null controllers, unsigned weapon identifiers at least 34, and idle controllers do not emit
 * commands.
 * Deploying and detached phases use transition weight times 255 divided by 32768, truncated
 * towards zero and clamped to zero through 255 for environment alpha. Other phases are opaque.
 * A nonzero activity countdown adds two commands for an environment tint using its low-byte
 * product with 17. Rendering consumes one scene matrix slot and five or seven graphics commands.
 * @param racer Readable full racer with a readable attached weapon controller, or a null
 * controller.
 * @param x Horizontal screen position in pixels, converted to float for matrix translation.
 * @param y Vertical screen position in pixels, converted to float for matrix translation.
 * @param scale Finite model scale; the Y axis uses its negative.
 * @pre Simulation tick and graphics state are initialised. Both integer products fit s32.
 * Rotation and scale calculations are finite and packed matrix conversions fit signed 16.16.
 * Graphics and matrix buffers have capacity; the matrix bank is zero or one. The model table
 * has valid relocated lists for visible weapon identifiers. Inputs and global buffers do not
 * overlap writable command, matrix, or stack storage.
 * @ghidraAddress USA: 0x800ba9e0
 */
void DrawRacerWeaponHudModel(RacerPhysicsStateCandidate *racer, s32 x, s32 y, f32 scale);

#endif
