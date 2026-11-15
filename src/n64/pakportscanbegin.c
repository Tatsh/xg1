#include "n64/controllerpak.h"
#include "n64/drafts/menufade.h"
#include "n64/drafts/pakfilemanager.h"
#include "n64/drafts/raceinterface.h"

enum { PAK_PORT_SCAN_INITIAL_RESULT = 1 };

void BeginControllerPakPortScan(void *context, void (*completion)(void *, s32)) {
    ControllerPakOperationState *state;

    if (IsMenuScreenPresent(g_apfnPakOperationCallbacks)) {
        return;
    }
    state = &g_adControllerPakOperationState;
    state->completion = completion;
    state->previousFocus = GetFocusedMenuScreen();
    state->operationSucceeded = PAK_PORT_SCAN_INITIAL_RESULT;
    state->sessionComplete = 0;
    state->requests[0].operation = PAK_OPERATION_SCAN;
    state->stackIndex = 0;
    InsertMenuScreen((MenuScreenDescriptor *)g_apfnPakOperationCallbacks,
                     MENU_FADE_AFTER_CURRENT,
                     MENU_FADE_FOCUS);
    (void)context;
}
