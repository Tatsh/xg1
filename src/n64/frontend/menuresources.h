#ifndef XG1_N64_MENURESOURCES_H
#define XG1_N64_MENURESOURCES_H

/**
 * @file
 * Reset of the menu heaps and allocation of menu geometry before the next frontend screen.
 */

#include "common/libultra/include/ultratypes.h"

/**
 * Reset work and movable heaps, allocate menu geometry, and select the next frontend screen.
 * Allocate font batches, thirty-two quad entries, and two complete graphics frames. Clear the
 * localisation handle before loading the configured locale, then load the procedural wave table.
 * Configure a white left-to-right opening at step eight and dissolve closing at step four.
 * Initial sessions request startup. Returning sessions reset music fades and restore configured
 * volume before selecting a screen. A race-settings override restores the previous mode, track,
 * difficulty, and split layout, marks session initialisation, and requests presentation or mode
 * selection according to the pause-transition request. Otherwise a pause transition outside
 * tournament mode restarts presentation music and requests presentation unless saved feature bit
 * 0x4000 suppresses restarting music. Remaining paths advance a requested restart stage or request
 * results. Finally request framebuffer clearing, release rumble suppression, and sample the
 * simulation frame counter. Helper changes to configuration and routing globals remain visible.
 * @param firstSession Nonzero requests startup; zero routes the return from a previous session.
 * @pre Allocators, resources, music, menu, and live-save services are initialised. Existing menu
 * graphics work is drained before heap reset. Allocation and loading failures are not checked;
 * service contracts must provide storage and valid descriptors for subsequent consumers.
 * @ghidraAddress USA: 0x8005bbd0
 */
void InitializeMenuResources(s32 firstSession);

#endif
