#include "n64/frontend/menufade.h"
#include "n64/pak/controllerpak.h"
#include "n64/pak/pakfilemanager.h"
#include "n64/save/postracesave.h"

enum { PAK_SAVE_LOAD_INITIAL_RESULT = 1 };

void BeginControllerPakSaveLoad(void *context,
                                void (*completion)(void *, s32),
                                s32 port,
                                s32 (*load)(const u8 *, s32)) {
    ControllerPakOperationState *state;
    ControllerPakOperation *request;

    if (IsMenuScreenPresent(g_apfnPakOperationCallbacks)) {
        return;
    }
    state = &g_adControllerPakOperationState;
    request = &state->requests[0];
    request->port = port;
    request->callback.load = load;
    state->completion = completion;
    state->previousFocus = GetFocusedMenuScreen();
    state->operationSucceeded = PAK_SAVE_LOAD_INITIAL_RESULT;
    state->sessionComplete = 0;
    request->operation = PAK_OPERATION_LOAD;
    state->stackIndex = 0;
    InsertMenuScreen((MenuScreenDescriptor *)g_apfnPakOperationCallbacks,
                     MENU_FADE_AFTER_CURRENT,
                     MENU_FADE_FOCUS);
}
