#include "io.h"
#include "os.h"

void __osSiCreateAccessQueue(void) {
    g_nSiAccessQueueInitialized = 1;
    osCreateMesgQueue(&g_siAccessQueue, &g_pSiAccessTokenMessage, 1);
    osSendMesg(&g_siAccessQueue, 0, OS_MESG_NOBLOCK);
}
