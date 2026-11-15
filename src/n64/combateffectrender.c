#include "n64/combateffect.h"
#include "n64/recoveryportal.h"

void RenderActiveCombatEffects(RacerCameraState *camera, s32 bufferIndex) {
    RacerPortalEndpointPrefix *effect = g_pActiveCombatEffects;

    while (effect) {
        effect->render(camera, effect, bufferIndex);
        effect = effect->next;
    }
}
