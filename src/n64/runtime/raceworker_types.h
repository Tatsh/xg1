#ifndef XG1_N64_RACEWORKER_TYPES_H
#define XG1_N64_RACEWORKER_TYPES_H

/**
 * @file
 * The graphics frame that the scheduler allocates twice and that the race and menu workers
 * fill with commands.
 */

#include "gbi.h"
#include "io.h"
#include "n64/scene/scenebillboard.h"

/**
 * One graphics frame of the double-buffered task memory. The scheduler and the allocation
 * establish the stride; the ranges outside the task, the commands, the scratch arena, and the
 * frame buffer pointer remain unfinished reconstruction.
 */
typedef struct {
    u8 unrecoveredHeader[16];  /*!< Unrecovered bytes at 0x00; no recovered routine uses them. */
    OSTask task;               /*!< RSP task descriptor that runs the commands, at 0x10. */
    u8 unrecoveredTaskLink[8]; /*!< Unrecovered bytes at 0x50; no recovered routine uses them. */
    Gfx commands[8625];        /*!< Display list of the frame, at 0x58. */
    u8 renderScratch[0xc5c8];  /*!< Shared command and vertex arena, at 0x10de0. */
    u16 *framebuffer;          /*!< Colour image that the frame draws into, at 0x1d3a8. */
    u8 unrecoveredTaskTail[4]; /*!< Unrecovered bytes at 0x1d3ac; no padding claim. */
} RaceWorkerGraphicsFrameCandidate;

#endif
