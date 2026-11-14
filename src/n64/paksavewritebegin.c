#include "n64/drafts/menufade.h"
#include "n64/drafts/pakfilemanager.h"
#include "n64/drafts/postracesave.h"

enum { PAK_SAVE_WRITE_INITIAL_RESULT = 1 };

void BeginControllerPakSaveWrite(
    void *context, void (*complete)(void), s32 port, u32 size, s32 (*exporter)(u8 *destination)) {
    ControllerPakOperationState *state;
    ControllerPakOperation *request;

    if (IsMenuScreenPresent(g_apfnPakOperationCallbacks)) {
        return;
    }
    state = &g_adControllerPakOperationState;
    request = &state->requests[0];
    request->port = port;
    request->argument.payloadBytes = size;
    request->callback.save = (void (*)(void *))exporter;
    state->completion = (void (*)(void *, s32))complete;
    state->previousFocus = GetFocusedMenuScreen();
    state->operationSucceeded = PAK_SAVE_WRITE_INITIAL_RESULT;
    state->sessionComplete = 0;
    request->operation = PAK_OPERATION_WRITE;
    state->stackIndex = 0;
    InsertMenuScreen((MenuScreenDescriptor *)g_apfnPakOperationCallbacks,
                     MENU_FADE_AFTER_CURRENT,
                     MENU_FADE_FOCUS);
}
