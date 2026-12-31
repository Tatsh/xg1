#include "common/vector.h"
#include "n64/effect/areaexplosionupdate.h"
#include "n64/effect/combateffect.h"
#include "n64/effect/expandingflash.h"
#include "n64/race/racerphysics.h"
#include "n64/weapon/weaponupdate.h"

enum { EXPANDING_FLASH_REMOVE = 1 };

void UpdateExpandingRacerFlashEffect(ExpandingRacerFlashPrefix *effect, void *previous) {
    RacerPhysicsStateCandidate *racer = effect->owner;
    f32 opposingGravity[3];
    f32 radius;

    opposingGravity[0] = -racer->gravity.acceleration[0];
    opposingGravity[1] = -racer->gravity.acceleration[1];
    opposingGravity[2] = -racer->gravity.acceleration[2];
    NormalizeVectorComponentsUnchecked(
        &opposingGravity[0], &opposingGravity[1], &opposingGravity[2]);

    effect->fadeWeight += g_flExpandingFlashFadeStep;
    if (effect->fadeWeight > g_flExpandingFlashFadeLimit) {
        effect->fadeWeight = g_flExpandingFlashFadeLimit;
        g_nCombatEffectRemovalRequested = EXPANDING_FLASH_REMOVE;
    }
    radius = InterpolateFloatWith4096Weight(
        g_flExpandingFlashInitialRadius, g_flExpandingFlashFinalRadius, effect->fadeWeight);
    effect->scale = radius;
    ApplyRadialRacerScreenFlash(
        racer, effect->position, (f64)radius * g_dExpandingFlashScreenRadiusScale);
}
