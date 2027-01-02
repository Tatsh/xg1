#ifndef XG1_FRONTENDEXIT_H
#define XG1_FRONTENDEXIT_H

/**
 * @file
 * State of the scattered-tile presentation that ends the frontend and starts a race.
 */

#include "ultratypes.h"

/**
 * Exit presentation state. Zero is idle, MENU_TRANSITION_VISUAL_START captures the frame,
 * MENU_WORKER_VISUAL_CLOSE_SCREENS requests closure of every screen, and
 * MENU_WORKER_VISUAL_SCREENS_CLOSING follows that request until the race resumes.
 * @ghidraAddress USA: 0x8015c254
 */
extern s32 g_nFrontendExitVisualState;

/**
 * Exit presentation progress in signed 16.16 fixed point, advanced by MENU_WORKER_VISUAL_STEP
 * each menu update up to MENU_WORKER_FADE_FULL.
 * @ghidraAddress USA: 0x8015c258
 */
extern s32 g_nFrontendExitVisualProgressFixed16;

/**
 * Start the exit presentation at zero progress unless one is already running. The race
 * interface passes this routine as the completion callback of the Controller Pak status poll.
 * @param context Poll update context; not read.
 * @param result Poll session result; not read.
 * @ghidraAddress USA: 0x8005e50c
 */
void BeginRaceInterfacePresentation(void *context, s32 result);

#endif
