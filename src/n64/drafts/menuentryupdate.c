#include "n64/drafts/menunavigation.h"
#include "n64/menuentryinput.h"

s32 UpdateMenuEntryInput(MenuEntry *entries, MenuControllerInput *input, s32 active) {
    MenuControllerInput *controller = &input[g_nFrontendActiveControllerPort];
    MenuEntry *entry = entries;
    s32 index = 0;

    while (entry->callback != 0) {
        if (active && (entry->flags & MENU_ENTRY_SELECTED)) {
            if (DispatchMenuEntryButtonBits(entries,
                                            index,
                                            &controller->pressedButtons,
                                            &controller->repeatedButtons,
                                            &controller->heldButtons,
                                            MENU_ENTRY_EVENT_INPUT) == MENU_INPUT_STOP) {
                return index;
            }
            if (DispatchMenuEntryButtonBits(entries,
                                            index,
                                            &controller->repeatedButtons,
                                            &controller->pressedButtons,
                                            &controller->heldButtons,
                                            MENU_ENTRY_EVENT_REPEAT_INPUT) == MENU_INPUT_STOP) {
                return index;
            }
            if (DispatchMenuEntryButtonBits(entries,
                                            index,
                                            &controller->heldButtons,
                                            &controller->pressedButtons,
                                            &controller->repeatedButtons,
                                            MENU_ENTRY_EVENT_HELD_INPUT) == MENU_INPUT_STOP) {
                return index;
            }
        }
        if (entry->callback(entries, index, MENU_ENTRY_EVENT_UPDATE, 0, 0) == MENU_INPUT_STOP) {
            return index;
        }
        entry++;
        index++;
    }
    if (active) {
        MoveMenuSelectionByDirection(entries, controller->repeatedButtons);
    }
    return MENU_ENTRY_NOT_FOUND;
}
