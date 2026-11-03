#include "io.h"
#include "os.h"

void __osSiRelAccess(void) {
    osSendMesg(&g_siAccessQueue, 0, OS_MESG_NOBLOCK);
}
