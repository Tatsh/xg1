#include "os.h"

OSMesgQueue *osPiGetCmdQueue(void) {
    if (!g_adPiDeviceManager.active) {
        return 0;
    }
    return g_adPiDeviceManager.commandQueue;
}
