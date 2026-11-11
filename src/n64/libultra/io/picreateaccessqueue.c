#include "io.h"
#include "os.h"

void __osPiCreateAccessQueue(void) {
    g_nPiAccessQueueInitialized = 1;
    osCreateMesgQueue(&g_adPiAccessQueue, &g_pPiAccessTokenMessage, 1);
    osSendMesg(&g_adPiAccessQueue, 0, OS_MESG_NOBLOCK);
}
