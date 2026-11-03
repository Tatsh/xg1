#include "io.h"
#include "os.h"

void __osPiRelAccess(void) {
    osSendMesg(&g_piAccessQueue, 0, OS_MESG_NOBLOCK);
}
