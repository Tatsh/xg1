#include "n64/effect/combateffect.h"
#include "n64/track/recoveryportal.h"

void RenderActiveCombatEffects(RacerCameraState *camera, s32 bufferIndex) {
    RacerPortalEndpointPrefix *effect = g_pActiveCombatEffects;

    while (effect) {
        effect->render(camera, effect, bufferIndex);
        effect = effect->next;
    }
}
