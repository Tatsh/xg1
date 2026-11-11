#include "io.h"
#include "os.h"

void __osPiRelAccess(void) {
    osSendMesg(&g_adPiAccessQueue, 0, OS_MESG_NOBLOCK);
}
