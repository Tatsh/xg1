#include "n64/effect/combateffect.h"
#include "n64/track/recoveryportal.h"

void *AllocateCombatEffectSlot(s32 kind) {
    void **freeHead = &g_pFreeCombatEffects;
    RacerPortalEndpointPrefix *slot = *freeHead;

    if (!slot) {
        return 0;
    }
    {
        void *next = slot->next;
        void **activeHead = &g_pActiveCombatEffects;
        void *active = *activeHead;
        s32 *freeCount;

        *freeHead = next;
        freeCount = &g_nFreeCombatEffectSlots;
        slot->next = active;
        *activeHead = slot;
        slot->flags = 0;
        slot->poolKind = kind;
        slot->displayListStart = 0;
        *freeCount = *freeCount - 1;
        return slot;
    }
}
