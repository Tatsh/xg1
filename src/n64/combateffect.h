#ifndef XG1_COMBATEFFECT_H
#define XG1_COMBATEFFECT_H

#include "ultratypes.h"

/** @ghidraAddress USA: 0x801807cc */
extern s32 g_nCombatEffectRemovalRequested;

/** @ghidraAddress USA: 0x8017b000 */
extern void *g_pActiveCombatEffects;

/**
 * The direction vector occupies elements one through three.
 * @ghidraAddress USA: 0x800b6a90
 */
s32 CreateAreaExplosionWithDebris(f32 position[3], f32 direction[4], s32 excludedMask, s32 kind);

/**
 * The direction vector occupies elements one through three.
 * @ghidraAddress USA: 0x800b8d30
 */
s32 CreateSpinningAreaBlast(f32 position[3], f32 direction[4], s32 unusedOpacity, s32 kind);

#endif
