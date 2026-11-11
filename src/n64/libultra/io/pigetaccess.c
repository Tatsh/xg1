#include "io.h"
#include "os.h"

void __osPiGetAccess(void) {
    OSMesg message;

    if (!g_nPiAccessQueueInitialized) {
        __osPiCreateAccessQueue();
    }
    osRecvMesg(&g_adPiAccessQueue, &message, OS_MESG_BLOCK);
}
