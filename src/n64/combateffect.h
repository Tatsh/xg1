#ifndef XG1_COMBATEFFECT_H
#define XG1_COMBATEFFECT_H

#include "n64/drafts/areaexplosioncreate.h"
#include "ultratypes.h"

/** One requests recycling the current effect after its update callback.
 * The active-list traversal clears the request after removing that effect.
 * @ghidraAddress USA: 0x801807cc
 */
extern s32 g_nCombatEffectRemovalRequested;

/** Head of the active combat-effect list, or null when the list is empty.
 * @ghidraAddress USA: 0x8017b000
 */
extern void *g_pActiveCombatEffects;

/** Head of the free combat-effect pool, or null when exhausted.
 * @ghidraAddress USA: 0x80183394
 */
extern void *g_pFreeCombatEffects;

/**
 * Allocate a spinning area-blast effect and queue its spatial sound.
 * @param position Readable three-component world-space origin, also used for sound.
 * @param direction Readable four-float vector; elements one through three supply acceleration.
 * Element zero is ignored.
 * @param unusedOpacity Ignored argument retained by the original calling interface.
 * @param kind Source effect kind stored in the allocated slot.
 * @return One after initialisation and sound submission; zero when the pool is exhausted.
 * @pre Combat-effect pool and spatial sound services are initialised.
 * @ghidraAddress USA: 0x800b8d30
 */
s32 CreateSpinningAreaBlast(f32 position[3], f32 direction[4], s32 unusedOpacity, s32 kind);

#endif
