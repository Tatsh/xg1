#include "os.h"

OSMesgQueue *osPiGetCmdQueue(void) {
    if (!g_piDeviceManager.active) {
        return 0;
    }
    return g_piDeviceManager.commandQueue;
}
