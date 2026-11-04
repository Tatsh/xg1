#include "io.h"
#include "os.h"

void __osPiCreateAccessQueue(void) {
    g_nPiAccessQueueInitialized = 1;
    osCreateMesgQueue(&g_piAccessQueue, &g_pPiAccessTokenMessage, 1);
    osSendMesg(&g_piAccessQueue, 0, OS_MESG_NOBLOCK);
}
