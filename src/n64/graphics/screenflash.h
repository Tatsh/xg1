#ifndef XG1_N64_SCREENFLASH_H
#define XG1_N64_SCREENFLASH_H

/**
 * @file
 * The translucent full-viewport flash drawn for a racer.
 */

#include "gbi.h"

/** Display-list command count for the verified flash setup. */
enum { RACER_SCREEN_FLASH_SETUP_COMMANDS = 11 /*!< Commands through the end marker. */ };

/** Display-list setup for the per-racer translucent screen flash.
 * @ghidraAddress USA: 0x8010d930
 */
extern Gfx g_adRacerScreenFlashSetup[RACER_SCREEN_FLASH_SETUP_COMMANDS];

/** Draw the screen flash associated with a racer when its intensity is nonzero.
 * Primitive colour uses the racer's RGB components and intensity scaled to unsigned alpha.
 * The screen rectangle keeps its original near-corner coordinates and scales the far corner
 * to RDP quarter-pixel units before drawing. The graphics command cursor advances six entries.
 * @param racerIndex Valid racer and viewport index with initialized flash and graphics storage.
 * @ghidraAddress USA: 0x800f4a74
 */
void DrawRacerScreenFlash(s32 racerIndex);

#endif
