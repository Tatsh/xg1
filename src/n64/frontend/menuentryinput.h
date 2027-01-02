#ifndef XG1_N64_MENUENTRYINPUT_H
#define XG1_N64_MENUENTRYINPUT_H

/**
 * @file
 * Dispatch of pending controller and synthetic stick bits to a menu widget.
 */

#include "n64/frontend/menuentry.h"

/** Widget input responses interpreted by DispatchMenuEntryButtonBits. */
enum {
    MENU_INPUT_UNHANDLED = 0,      /*!< Preserve input and continue dispatch. */
    MENU_INPUT_STOP = 1,           /*!< Consume input, play acceptance sound, and stop. */
    MENU_INPUT_STOP_SILENT = 2,    /*!< Consume input and stop without acceptance sound. */
    MENU_INPUT_CONTINUE = 3,       /*!< Consume input, play acceptance sound, and continue. */
    MENU_INPUT_CONTINUE_SILENT = 4 /*!< Consume input and continue without acceptance sound. */
};

/** Dispatch pending controller and synthetic stick bits to a menu widget.
 * Offer bits zero through nineteen in ascending order, rereading pending input and the
 * widget callback before each invocation. Higher bits are never offered. Pass event, the
 * individual bit, and a null context to the callback. Only responses one through four
 * consume input. Responses one and three play an acceptance sound with pan derived from
 * the widget's current horizontal centre, clamped to zero through 127.
 * After sound playback, clear the accepted bit from buttons, siblingButtons, and otherButtons
 * in argument order. Input pointers may alias. Callback and sound-service changes to input
 * words and widget geometry take effect before subsequent reads.
 * @param entries Writable menu-entry array with the original 52-byte N64 stride.
 * @param index Valid entry index with an initialised callback.
 * @param buttons Writable pending input word selected for dispatch.
 * @param siblingButtons Writable second input word from the same controller.
 * @param otherButtons Writable third input word from the same controller.
 * @param event Widget event; callers use eight for pressed, nine for repeated, and ten for down.
 * @return MENU_INPUT_STOP after either stopping response; MENU_INPUT_CONTINUE after any
 * continuing response; otherwise MENU_INPUT_UNHANDLED. Other callback results are ignored.
 * @pre All pointers remain valid during callbacks. For audible responses, widget width
 * division, horizontal centre addition, and multiplication by 63 fit signed 32-bit arithmetic.
 * Menu sound resources and the sound request service are initialised.
 * @ghidraAddress USA: 0x8006f400
 */
s32 DispatchMenuEntryButtonBits(
    MenuEntry *entries, s32 index, u32 *buttons, u32 *siblingButtons, u32 *otherButtons, s32 event);

#endif
