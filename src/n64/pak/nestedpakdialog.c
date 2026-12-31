#include "n64/pak/nestedpakdialog.h"

#include "n64/pak/pakfilemanager.h"

enum { PAK_DIALOG_NO_RESPONSE = -1 };

s32 RunNestedControllerPakDialog(u32 textId,
                                 s32 port,
                                 u32 firstButtonTextId,
                                 u32 secondButtonTextId,
                                 u32 thirdButtonTextId,
                                 const u16 *secondTextArgument,
                                 const u16 *thirdTextArgument) {
    g_adControllerPakOperationState.requests[g_adControllerPakOperationState.stackIndex + 1]
        .operation = PAK_OPERATION_DIALOG;
    g_adControllerPakOperationState.requests[g_adControllerPakOperationState.stackIndex + 1].port =
        port;
    g_adControllerPakOperationState.requests[g_adControllerPakOperationState.stackIndex + 1]
        .argument.textId = textId;
    g_adControllerPakOperationState.requests[g_adControllerPakOperationState.stackIndex + 1]
        .prompt.buttonTextId = firstButtonTextId;
    g_adControllerPakOperationState.requests[g_adControllerPakOperationState.stackIndex + 1]
        .secondButtonTextId = secondButtonTextId;
    g_adControllerPakOperationState.requests[g_adControllerPakOperationState.stackIndex + 1]
        .thirdButtonTextId = thirdButtonTextId;
    g_adControllerPakOperationState.requests[g_adControllerPakOperationState.stackIndex + 1]
        .callback.text = secondTextArgument;
    g_adControllerPakOperationState.requests[g_adControllerPakOperationState.stackIndex + 1]
        .thirdTextArgument = thirdTextArgument;
    g_adControllerPakOperationState.requests[g_adControllerPakOperationState.stackIndex + 1]
        .dialogResult = PAK_DIALOG_NO_RESPONSE;
    g_adControllerPakOperationState.stackIndex++;
    ProcessControllerPakOperations(&g_adControllerPakDialogScreen);
    return g_adControllerPakOperationState.requests[g_adControllerPakOperationState.stackIndex + 1]
        .dialogResult;
}
