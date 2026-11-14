#include "n64/drafts/pakfilemanager.h"

void QueueControllerPakFileListing(void *inputs, s32 port) {
    volatile s32 *stackIndex = (volatile s32 *)&g_nPakOperationRequestStackIndex;

    g_adControllerPakOperations[*stackIndex + 1].operation = PAK_OPERATION_LIST;
    g_adControllerPakOperations[*stackIndex + 1].port = port;
    g_adControllerPakOperations[*stackIndex + 1].dialogResult = PAK_FILE_MANAGER_NO_RESPONSE;
    *stackIndex = *stackIndex + 1;
}
