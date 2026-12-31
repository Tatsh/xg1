#include "n64/effect/combateffect.h"
#include "n64/track/recoveryportal.h"

enum { COMBAT_EFFECT_POOL_SLOTS = 25 };

typedef struct CombatEffectPoolSlot CombatEffectPoolSlot;

struct CombatEffectPoolSlot {
    u8 effectStorage[0x254];
    void *displayListStart;
    u16 renderFlags;
    s16 poolKind;
    CombatEffectPoolSlot *next;
    void (*update)(CombatEffectPoolSlot *, CombatEffectPoolSlot *);
    void (*render)(void *, CombatEffectPoolSlot *, s32);
    u8 trailingStorage[8];
};

extern CombatEffectPoolSlot g_asCombatEffectPool[COMBAT_EFFECT_POOL_SLOTS];

void InitializeCombatEffectPool(void) {
    CombatEffectPoolSlot *slot = g_asCombatEffectPool;
    s32 index;

    for (index = 0; index < COMBAT_EFFECT_POOL_SLOTS; index++) {
        slot->next = slot + 1;
        slot->update = 0;
        slot->render = 0;
        slot->renderFlags = 0;
        slot->poolKind = -1;
        slot->displayListStart = 0;
        slot = slot->next;
    }
    g_pFreeCombatEffects = g_asCombatEffectPool;
    g_asCombatEffectPool[COMBAT_EFFECT_POOL_SLOTS - 1].next = 0;
    g_pActiveCombatEffects = 0;
    g_nCombatEffectRemovalRequested = 0;
    g_nFreeCombatEffectSlots = COMBAT_EFFECT_POOL_SLOTS;
}
