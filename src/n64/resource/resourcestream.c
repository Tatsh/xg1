#include "n64/resource/resource.h"

void DrainResourceStreamTransfers(void) {
    OSMesg message;

    while (g_nPendingResourceStreamDmaTransfers > 0) {
        osRecvMesg(&g_adPiDmaCompletionQueue, &message, OS_MESG_BLOCK);
        --g_nPendingResourceStreamDmaTransfers;
    }
}
