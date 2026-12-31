#include "n64/frontend/menuentryinput.h"
#include "n64/frontend/menunavigation.h"

s32 UpdateMenuEntryInput(MenuEntry *entries, MenuControllerInput *input, s32 active) {
    u32 *pressedButtons = &input[g_nFrontendActiveControllerPort].pressedButtons;
    u32 *repeatedButtons = &input[g_nFrontendActiveControllerPort].repeatedButtons;
    u32 *heldButtons = &input[g_nFrontendActiveControllerPort].heldButtons;
    s32 index = 0;

    while (entries[index].callback != 0) {
        if (active && (entries[index].flags & MENU_ENTRY_SELECTED)) {
            if (DispatchMenuEntryButtonBits(entries,
                                            index,
                                            pressedButtons,
                                            repeatedButtons,
                                            heldButtons,
                                            MENU_ENTRY_EVENT_INPUT) == MENU_INPUT_STOP) {
                return index;
            }
            if (DispatchMenuEntryButtonBits(entries,
                                            index,
                                            repeatedButtons,
                                            pressedButtons,
                                            heldButtons,
                                            MENU_ENTRY_EVENT_REPEAT_INPUT) == MENU_INPUT_STOP) {
                return index;
            }
            if (DispatchMenuEntryButtonBits(entries,
                                            index,
                                            heldButtons,
                                            pressedButtons,
                                            repeatedButtons,
                                            MENU_ENTRY_EVENT_HELD_INPUT) == MENU_INPUT_STOP) {
                return index;
            }
        }
        if (entries[index].callback(entries, index, MENU_ENTRY_EVENT_UPDATE, 0, 0) ==
            MENU_INPUT_STOP) {
            return index;
        }
        index++;
    }
    if (active) {
        MoveMenuSelectionByDirection(entries, *repeatedButtons);
    }
    return MENU_ENTRY_NOT_FOUND;
}
