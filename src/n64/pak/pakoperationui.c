#include "n64/pak/pakoperationui.h"

#include "n64/frontend/menufade.h"
#include "n64/pak/nestedpakdialog.h"
#include "n64/pak/pakfilemanager.h"
#include "n64/results/resultsupdate.h"
#include "n64/runtime/gamescheduler.h"

void UpdateControllerPakOperationUi(void *context) {
    void *focused;

    if (g_adControllerPakOperationState.stackIndex < 0 ||
        g_adControllerPakOperationState.sessionComplete) {
        RequestMenuScreenClose(GetCurrentMenuScreen());
        if (g_adControllerPakOperationState.previousFocus) {
            FocusMenuScreen(g_adControllerPakOperationState.previousFocus);
        }
        if (g_adControllerPakOperationState.completion) {
            g_adControllerPakOperationState.completion(
                context, g_adControllerPakOperationState.operationSucceeded);
        }
        g_adControllerPakOperationState.sessionComplete = 1;
    } else if ((u32)g_adControllerPakOperationState
                       .requests[g_adControllerPakOperationState.stackIndex]
                       .operation >= PAK_OPERATION_FIRST_IO &&
               (u32)g_adControllerPakOperationState
                       .requests[g_adControllerPakOperationState.stackIndex]
                       .operation < PAK_OPERATION_IO_LIMIT) {
        if (g_bControllerPakWorkerWaitingForOperation &&
            g_bControllerPakWorkerWaitingForNotification) {
            osSendMesg(&g_adControllerPakNotificationQueue, &g_nUpdateMessage, OS_MESG_NOBLOCK);
        }
    } else {
        focused = GetFocusedMenuScreen();
        if (focused == (void *)g_apfnPakOperationCallbacks ||
            focused == &g_adControllerPakDialogScreen ||
            focused == &g_sControllerPakFileManagerScreen) {
            switch (
                g_adControllerPakOperationState.requests[g_adControllerPakOperationState.stackIndex]
                    .operation) {
            case PAK_OPERATION_DIALOG:
                if (!IsMenuScreenPresent(&g_adControllerPakDialogScreen)) {
                    InsertMenuScreen(
                        &g_adControllerPakDialogScreen, MENU_FADE_CURRENT, MENU_FADE_FOCUS);
                } else {
                    FocusMenuScreen(&g_adControllerPakDialogScreen);
                }
                break;
            case PAK_OPERATION_FILE_MANAGER:
                if (!IsMenuScreenPresent(&g_sControllerPakFileManagerScreen)) {
                    InsertMenuScreen(
                        &g_sControllerPakFileManagerScreen, MENU_FADE_CURRENT, MENU_FADE_FOCUS);
                } else {
                    FocusMenuScreen(&g_sControllerPakFileManagerScreen);
                }
                break;
            }
        }
    }
}
