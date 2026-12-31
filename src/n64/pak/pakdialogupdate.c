#include "n64/frontend/menu.h"
#include "n64/frontend/menufade.h"
#include "n64/pak/controllerpak.h"
#include "n64/pak/pakdialogrender.h"
#include "n64/pak/pakdispatcher.h"
#include "n64/pak/paklist.h"
#include "n64/pak/pakscan.h"

enum {
    PAK_DIALOG_CLOSE_STEP = -32,
    PAK_DIALOG_MAX_OPACITY = 255,
    PAK_DIALOG_AUTO_DISMISS_UPDATES = 901,
    PAK_DIALOG_AUTO_DISMISS_RESPONSE = 1
};

void UpdateControllerPakDialogScreen(MenuControllerInput *inputs, s32 active) {
    ControllerPakOperation *request =
        &g_adControllerPakOperations[g_adControllerPakDirectoryRuntime.operations.stackIndex];
    s32 opacity;
    MenuControllerInput *selectedInput = inputs + g_nFrontendActiveControllerPort;

    if (selectedInput->heldButtons != 0) {
        g_nPakDialogElapsedFrames = 0;
    }
    if (g_nPakDialogOpacityStep >= 0 &&
        request->argument.textId != PAK_SCAN_CONTROLLER_DISCONNECTED_TEXT) {
        request->dialogResult =
            UpdateMenuEntryInput(g_adPakDialogButtonDescriptors, inputs, active);
        if (request->dialogResult < 0 && active != 0 &&
            g_nPakDialogElapsedFrames >= PAK_DIALOG_AUTO_DISMISS_UPDATES &&
            request->argument.textId == PAK_SCAN_NO_STORAGE_TEXT) {
            request->dialogResult = PAK_DIALOG_AUTO_DISMISS_RESPONSE;
        }
        if (request->dialogResult >= 0) {
            g_nPakDialogOpacityStep = PAK_DIALOG_CLOSE_STEP;
        }
    }
    opacity = g_nPakDialogOpacity + g_nPakDialogOpacityStep;
    g_nPakDialogOpacity = opacity;
    g_nPakDialogElapsedFrames++;
    if (opacity >= PAK_DIALOG_MAX_OPACITY) {
        g_nPakDialogOpacity = PAK_DIALOG_MAX_OPACITY;
        g_nPakDialogOpacityStep = 0;
    } else if (opacity <= 0) {
        g_nPakDialogOpacity = 0;
        g_nPakDialogOpacityStep = 0;
        g_adControllerPakDirectoryRuntime.operations.stackIndex--;
        RequestMenuScreenClose(GetCurrentMenuScreen());
        FocusMenuScreen(g_apfnPakOperationCallbacks);
    }
}
