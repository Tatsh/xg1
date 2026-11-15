#ifndef XG1_COMBATEFFECT_H
#define XG1_COMBATEFFECT_H

#include "camera.h"
#include "n64/drafts/areaexplosioncreate.h"
#include "ultratypes.h"

/** Request code consumed after an active combat-effect update. */
enum {
    COMBAT_EFFECT_REMOVAL_REQUESTED = 1 /*!< Recycle the current effect slot. */
};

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

/** Render every active combat effect in list order for one camera buffer.
 * @param camera Camera whose view and projection the callbacks use.
 * @param bufferIndex Target graphics buffer selected by the caller.
 * @pre The active list is valid, each slot has a render callback, and callbacks preserve its links.
 * @ghidraAddress USA: 0x800b4c40
 */
void RenderActiveCombatEffects(RacerCameraState *camera, s32 bufferIndex);

/** Spinning area-blast constructor values verified in the ROM. */
enum {
    SPINNING_BLAST_POOL_KIND = 58,           /*!< Combat-effect pool kind. */
    SPINNING_BLAST_RENDER_FLAGS = 1,         /*!< Enable ordinary effect rendering. */
    SPINNING_BLAST_SOUND_SAMPLE = 36,        /*!< Spatial blast sound sample. */
    SPINNING_BLAST_SOUND_ALL_LISTENERS = -1, /*!< Select listeners by position. */
    SPINNING_BLAST_SOUND_VOLUME = 0xc000     /*!< Sound volume in unsigned 16.16 units. */
};

/** Initial blast radius. @ghidraAddress USA: 0x8009c860 */
extern const f32 g_flSpinningBlastInitialRadius;
/** Maximum blast radius. @ghidraAddress USA: 0x8009c854 */
extern const f32 g_flSpinningBlastMaximumRadius;
/** Minimum impact damage. @ghidraAddress USA: 0x8009c858 */
extern const f32 g_flSpinningBlastMinimumDamage;
/** Maximum impact damage. @ghidraAddress USA: 0x8009c85c */
extern const f32 g_flSpinningBlastMaximumDamage;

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
