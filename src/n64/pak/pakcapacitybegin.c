#include "n64/frontend/menufade.h"
#include "n64/pak/controllerpak.h"
#include "n64/pak/pakfilemanager.h"
#include "n64/save/postracesave.h"

enum {
    PAK_CAPACITY_CHECKSUM_BYTES = 4,
    PAK_CAPACITY_PAGE_BYTES = 256,
    PAK_CAPACITY_INITIAL_RESULT = 1
};

void BeginControllerPakCapacityCheck(void *context,
                                     void (*completion)(void *, s32),
                                     s32 port,
                                     u32 payloadBytes) {
    ControllerPakOperationState *state;
    ControllerPakOperation *request;

    if (IsMenuScreenPresent(g_apfnPakOperationCallbacks)) {
        return;
    }
    state = &g_adControllerPakOperationState;
    request = &state->requests[0];
    request->port = port;
    request->argument.payloadBytes =
        (payloadBytes + PAK_CAPACITY_CHECKSUM_BYTES + PAK_CAPACITY_PAGE_BYTES - 1) &
        ~(PAK_CAPACITY_PAGE_BYTES - 1);
    state->completion = completion;
    state->previousFocus = GetFocusedMenuScreen();
    state->operationSucceeded = PAK_CAPACITY_INITIAL_RESULT;
    state->sessionComplete = 0;
    request->operation = PAK_OPERATION_CAPACITY;
    state->stackIndex = 0;
    InsertMenuScreen((MenuScreenDescriptor *)g_apfnPakOperationCallbacks,
                     MENU_FADE_AFTER_CURRENT,
                     MENU_FADE_FOCUS);
}
