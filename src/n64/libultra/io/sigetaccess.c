#include "io.h"
#include "os.h"

void __osSiGetAccess(void) {
    OSMesg message;

    if (!g_nSiAccessQueueInitialized) {
        __osSiCreateAccessQueue();
    }
    osRecvMesg(&g_siAccessQueue, &message, OS_MESG_BLOCK);
}
