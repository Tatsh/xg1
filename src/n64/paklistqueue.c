#include "n64/drafts/pakfilemanager.h"

void QueueControllerPakFileListing(void *inputs, s32 port) {
    g_adControllerPakOperationState.requests[g_adControllerPakOperationState.stackIndex + 1]
        .operation = PAK_OPERATION_LIST;
    g_adControllerPakOperationState.requests[g_adControllerPakOperationState.stackIndex + 1].port =
        port;
    g_adControllerPakOperationState.requests[g_adControllerPakOperationState.stackIndex + 1]
        .dialogResult = PAK_FILE_MANAGER_NO_RESPONSE;
    g_adControllerPakOperationState.stackIndex++;
}
