#include "n64/frontend/menufade.h"
#include "n64/pak/pakfilemanager.h"
#include "n64/race/raceinterface.h"

enum { PAK_STATUS_POLL_INITIAL_RESULT = 1 };

void BeginControllerPakStatusPoll(void *context, void (*completed)(void *context, s32 result)) {
    ControllerPakOperationState *state;

    if (IsMenuScreenPresent(g_apfnPakOperationCallbacks)) {
        return;
    }
    state = &g_adControllerPakOperationState;
    state->completion = completed;
    state->previousFocus = GetFocusedMenuScreen();
    state->operationSucceeded = PAK_STATUS_POLL_INITIAL_RESULT;
    state->sessionComplete = 0;
    state->requests[0].operation = PAK_OPERATION_POLL;
    state->stackIndex = 0;
    InsertMenuScreen((MenuScreenDescriptor *)g_apfnPakOperationCallbacks,
                     MENU_FADE_AFTER_CURRENT,
                     MENU_FADE_FOCUS);
}
