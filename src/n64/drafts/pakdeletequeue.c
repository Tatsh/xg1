#include "n64/drafts/pakfilemanager.h"
#include "n64/pakdelete.h"

void QueueControllerPakFileDeletion(MenuControllerInput *inputs,
                                    s32 port,
                                    s32 fileIndex,
                                    s32 confirm) {
    /* The original reloads the shared stack index before each request field. */
    volatile s32 *stackIndex = (volatile s32 *)&g_nPakOperationRequestStackIndex;

    g_adControllerPakOperations[*stackIndex + 1].operation = PAK_OPERATION_DELETE;
    g_adControllerPakOperations[*stackIndex + 1].port = port;
    g_adControllerPakOperations[*stackIndex + 1].argument.fileIndex = fileIndex;
    g_adControllerPakOperations[*stackIndex + 1].prompt.confirmDeletion = confirm;
    g_adControllerPakOperations[*stackIndex + 1].dialogResult = PAK_FILE_MANAGER_NO_RESPONSE;
    *stackIndex = *stackIndex + 1;
}
