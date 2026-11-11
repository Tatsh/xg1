#include "n64/drafts/pakfilemanager.h"

s32 RunNestedControllerPakFileManager(s32 port, u32 requiredBytes) {
    g_adControllerPakOperationState.requests[g_adControllerPakOperationState.stackIndex + 1]
        .operation = PAK_OPERATION_FILE_MANAGER;
    g_adControllerPakOperationState.requests[g_adControllerPakOperationState.stackIndex + 1].port =
        port;
    g_adControllerPakOperationState.requests[g_adControllerPakOperationState.stackIndex + 1]
        .argument.payloadBytes = requiredBytes;
    g_adControllerPakOperationState.requests[g_adControllerPakOperationState.stackIndex + 1]
        .dialogResult = PAK_FILE_MANAGER_NO_RESPONSE;
    g_adControllerPakOperationState.stackIndex++;
    ProcessControllerPakOperations(&g_sControllerPakFileManagerScreen);
    return g_adControllerPakOperationState.requests[g_adControllerPakOperationState.stackIndex + 1]
        .dialogResult;
}
