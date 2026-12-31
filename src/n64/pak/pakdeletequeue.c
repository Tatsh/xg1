#include "n64/pak/pakdelete.h"
#include "n64/pak/pakfilemanager.h"

void QueueControllerPakFileDeletion(MenuControllerInput *inputs,
                                    s32 port,
                                    s32 fileIndex,
                                    s32 confirm) {
    g_adControllerPakOperationState.requests[g_adControllerPakOperationState.stackIndex + 1]
        .operation = PAK_OPERATION_DELETE;
    g_adControllerPakOperationState.requests[g_adControllerPakOperationState.stackIndex + 1].port =
        port;
    g_adControllerPakOperationState.requests[g_adControllerPakOperationState.stackIndex + 1]
        .argument.fileIndex = fileIndex;
    g_adControllerPakOperationState.requests[g_adControllerPakOperationState.stackIndex + 1]
        .prompt.confirmDeletion = confirm;
    g_adControllerPakOperationState.requests[g_adControllerPakOperationState.stackIndex + 1]
        .dialogResult = PAK_FILE_MANAGER_NO_RESPONSE;
    g_adControllerPakOperationState.stackIndex++;
}
