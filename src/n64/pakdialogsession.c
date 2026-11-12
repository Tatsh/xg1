#include "n64/drafts/menufade.h"
#include "n64/drafts/pakfilemanager.h"
#include "n64/drafts/postracesave.h"

enum { PAK_DIALOG_SESSION_INITIAL_RESULT = 1 };

void BeginControllerPakDialogSession(void *context,
                                     void (*complete)(void),
                                     s32 port,
                                     s32 text,
                                     s32 firstChoice,
                                     s32 secondChoice,
                                     s32 thirdChoice) {
    ControllerPakOperationState *state;
    ControllerPakOperation *request;

    if (IsMenuScreenPresent(g_apfnPakOperationCallbacks)) {
        return;
    }
    state = &g_adControllerPakOperationState;
    request = &state->requests[0];
    request->port = port;
    request->argument.textId = text;
    request->prompt.buttonTextId = firstChoice;
    request->secondButtonTextId = secondChoice;
    request->thirdButtonTextId = thirdChoice;
    request->callback.text = 0;
    request->thirdTextArgument = 0;
    state->completion = (void (*)(void *, s32))complete;
    state->previousFocus = GetFocusedMenuScreen();
    state->operationSucceeded = PAK_DIALOG_SESSION_INITIAL_RESULT;
    state->sessionComplete = 0;
    request->operation = PAK_OPERATION_DIALOG;
    state->stackIndex = 0;
    InsertMenuScreen((MenuScreenDescriptor *)g_apfnPakOperationCallbacks,
                     MENU_FADE_AFTER_CURRENT,
                     MENU_FADE_FOCUS);
}
