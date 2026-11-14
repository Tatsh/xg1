#include "n64/combateffect.h"
#include "n64/racer.h"
#include "n64/recoveryportal.h"

enum {
    COMBAT_EFFECT_REMOVAL_REQUESTED = 1,
    COMBAT_EFFECT_FREE_KIND = -1,
    COMBAT_EFFECT_KIND_OFFSET = 0x25a
};

typedef struct CombatEffectListNode CombatEffectListNode;

struct CombatEffectListNode {
    u8 state[COMBAT_EFFECT_KIND_OFFSET];
    s16 poolKind;
    CombatEffectListNode *next;
    void (*update)(CombatEffectListNode *effect, CombatEffectListNode *previous);
};

void UpdateActiveCombatEffects(void) {
    CombatEffectListNode *effect = g_pActiveCombatEffects;
    CombatEffectListNode *previous = 0;

    while (effect) {
        effect->update(effect, previous);
        if (g_nCombatEffectRemovalRequested == COMBAT_EFFECT_REMOVAL_REQUESTED) {
            CombatEffectListNode *next = effect->next;

            effect->poolKind = COMBAT_EFFECT_FREE_KIND;
            if (previous) {
                previous->next = next;
            } else {
                g_pActiveCombatEffects = next;
            }
            effect->next = g_pFreeCombatEffects;
            g_nCombatEffectRemovalRequested = 0;
            g_pFreeCombatEffects = effect;
            effect = next;
            g_nFreeCombatEffectSlots++;
        } else {
            previous = effect;
            effect = effect->next;
        }
    }
}
