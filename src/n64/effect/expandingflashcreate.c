#include "n64/effect/expandingflash.h"
#include "n64/track/recoveryportal.h"

void CreateExpandingRacerFlashEffect(struct RacerPhysicsStateCandidate *racer, f32 position[3]) {
    ExpandingRacerFlashPrefix *effect = AllocateCombatEffectSlot(EXPANDING_FLASH_POOL_KIND);

    if (effect != 0) {
        f32 scale;
        f32 z;

        effect->renderFlags = EXPANDING_FLASH_RENDER_FLAGS;
        effect->update = UpdateExpandingRacerFlashEffect;
        effect->render = RenderExpandingRacerFlashEffect;
        effect->position[0] = position[0];
        effect->position[1] = position[1];
        scale = g_flExpandingFlashInitialScale;
        z = *(volatile f32 *)&position[2];
        effect->fadeWeight = 0.0f;
        effect->remainingFrames = EXPANDING_FLASH_LIFETIME_FRAMES;
        effect->owner = racer;
        effect->scale = scale;
        effect->position[2] = z;
    }
}
