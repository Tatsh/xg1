#ifndef XG1_N64_AREAEXPLOSIONUPDATE_H
#define XG1_N64_AREAEXPLOSIONUPDATE_H

/**
 * @file
 * Shell expansion, damage pulse, and debris update of the area explosion effect, with the radial
 * racer screen flash.
 */

#include "n64/effect/areaexplosion.h"
#include "n64/effect/combateffect.h"

/** Shell damage-pulse, debris simulation, and removal transition values. */
enum {
    AREA_UPDATE_INITIAL_SHELL = 0,    /*!< Apply the initial radial damage pulse after expansion. */
    AREA_UPDATE_PULSED_SHELL = 1,     /*!< Expand without repeating the initial damage pulse. */
    AREA_UPDATE_EXPANDING_DEBRIS = 4, /*!< Integrate all ten debris records. */
    AREA_UPDATE_INPUT_EFFECT_FRAMES = 10, /*!< Input-effect duration assigned to impacted racers. */
    AREA_UPDATE_DEBRIS_FADE_FRAMES = 32,  /*!< Fade begins below this remaining-frame count. */
    AREA_UPDATE_DEBRIS_FADE_STEP = 8,     /*!< Debris opacity loss per fading update. */
    AREA_UPDATE_REMOVE = 1 /*!< Request unlinking when shell and debris are finished. */
};

/** Per-update increment of the shell's 12-bit interpolation weight. */
#define AREA_UPDATE_WEIGHT_STEP 85.0f
/** Expansion threshold that finishes the shell before the initial pulse check. */
#define AREA_UPDATE_WEIGHT_LIMIT 4096.0f
/** Weight stored when expansion crosses its limit. */
#define AREA_UPDATE_FINAL_WEIGHT 4095.0f
/** Endpoint for the integer expansion-progress field. */
#define AREA_UPDATE_PROGRESS_MAX 255.0f
/** Shell opacity starts changing only above this expansion weight. */
#define AREA_UPDATE_FADE_WEIGHT 1460.0f
/** First interpolation endpoint for late shell opacity. */
#define AREA_UPDATE_SHELL_OPACITY_BASE 396.0f
/** World-space damage radius multiplier applied in double precision. */
#define AREA_UPDATE_RADIUS_SCALE 86.0
/** Screen-flash radius relative to the damage radius. */
#define AREA_UPDATE_FLASH_SCALE 0.5f
/** Radial falloff endpoint at the explosion centre. */
#define AREA_UPDATE_FALLOFF_FULL 1.0
/** Double-precision radial contribution to lateral impulse magnitude. */
#define AREA_UPDATE_IMPULSE_RANGE 5.0
/** Double-precision impulse magnitude at the edge of the damage radius. */
#define AREA_UPDATE_IMPULSE_BASE 10.0
/** Mass offset in the impulse attenuation denominator. */
#define AREA_UPDATE_MASS_OFFSET 400.0
/** Numerator of the double-precision mass attenuation ratio. */
#define AREA_UPDATE_MASS_SCALE 800.0
/** Double-precision health multiplier before velocity damping. */
#define AREA_UPDATE_HEALTH_DAMPING 0.008
/** Multiplier for each debris spin-table component, in degrees per update. */
#define AREA_UPDATE_DEBRIS_SPIN_SCALE 10.0f

/** Maximum origin-to-racer distance affected by the radial screen flash.
 * @ghidraAddress USA: 0x8009ea50
 */
extern const f32 g_flRadialFlashDistanceLimit;
/** Full-intensity screen flash written inside the supplied radius.
 * @ghidraAddress USA: 0x8009ea54
 */
extern const f32 g_flRadialFlashFullIntensity;
/** Starting intensity for the 4096-unit linear falloff.
 * @ghidraAddress USA: 0x8009ea58
 */
extern const f32 g_flRadialFlashFalloffStart;

/**
 * Ten unnormalised XYZ angular increments used by debris integration.
 * Each component is multiplied by ten before addition to the corresponding angle.
 * @ghidraAddress USA: 0x80108f50
 */
extern f32 g_adAreaExplosionDebrisSpin[AREA_EXPLOSION_DEBRIS_COUNT][3];

/**
 * Update shell expansion, the initial damage pulse, and all active debris.
 * Shell phases zero and one expand; crossing 4096 stores 4095 and finishes the shell.
 * Only phase zero after expansion applies the pulse, then becomes phase one. The pulse
 * affects every racer within the inclusive damage radius, independently of includedRacerMask.
 * Impulse direction uses aim direction crossed with gravity, with the original X-axis fallback.
 * Damage callbacks precede health-dependent damping of both velocity histories and the impulse.
 * Active debris advances position before acceleration, adds table-driven angular increments,
 * decrements its lifetime, and fades below 32 remaining frames without clamping opacity.
 * Removal is requested only when shell phase is three and debris phase is five.
 * @param object Writable complete 624-byte effect allocation with valid shell and debris state.
 * @param previous Unused prior-list argument; may be null.
 * @pre Racer count is within the allocated array. Positive pulse radius and racer mass plus
 * 400 permit finite division. Interpolation-to-integer conversions and counters fit signed
 * 32 bits. Damage/flash dependencies are initialised. Existing subtype storage remains partial.
 * @ghidraAddress USA: 0x800b6de8
 */
void UpdateAreaExplosionWithDebris(AreaExplosion *object, void *previous);

/**
 * Apply the original distance-dependent screen flash to racers other than an optional exclusion.
 * Racers farther than 4096 world units are unchanged. Within the full-intensity radius,
 * intensity and delay become one. Other affected racers receive intensity interpolated
 * from one to zero with weight distance minus radius on a 4096-unit scale, and zero delay.
 * All affected racers receive the four colour bytes from the first shared flash-colour row.
 * @param excludedRacer Racer to skip, or null to include every racer.
 * @param position Readable three-component world-space flash origin.
 * @param radius Nonnegative full-intensity radius in world units; the 4096-unit cutoff remains.
 * @pre Racer count and flash-colour storage are initialised; inputs permit finite arithmetic.
 * @ghidraAddress USA: 0x800f485c
 */
void ApplyRadialRacerScreenFlash(RacerPhysicsStateCandidate *excludedRacer,
                                 f32 position[3],
                                 f32 radius);

#endif
