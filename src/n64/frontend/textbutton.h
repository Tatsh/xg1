#ifndef XG1_N64_TEXTBUTTON_H
#define XG1_N64_TEXTBUTTON_H

/**
 * @file
 * Localised menu text button widget.
 */

#include "n64/frontend/choicewidget.h"

/** One-third opacity retained by a disabled text button. */
#define MENU_TEXT_BUTTON_DIM_ALPHA (CHOICE_WIDGET_OPACITY_MAX / CHOICE_WIDGET_DISABLED_DIVISOR)

/** Draw a localised menu text button or accept A/Start input.
 * The rectangle-text event uses the entry's text identifier, geometry, selection colour,
 * alignment flag, and a reduced disabled opacity. Other non-input events have no effect.
 * @param entries Readable array of complete menu entries.
 * @param index Valid zero-based entry index.
 * @param event Menu entry callback event.
 * @param buttons Controller bits used only for the input event.
 * @param context Unused callback context.
 * @return One for A or Start during input, zero otherwise.
 * @pre The selected entry and localised text are valid, and the font and graphics command
 * storage can render the text.
 * @ghidraAddress USA: 0x8006fcf8
 */
s32 HandleMenuTextButtonEvent(MenuEntry *entries, s32 index, s32 event, u32 buttons, void *context);

#endif
