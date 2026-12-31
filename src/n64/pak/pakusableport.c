#include "n64/pak/controllerpak.h"

s32 FindUsableControllerPakPort(void) {
    s32 port;

    for (port = 0; port < CONTROLLER_PORT_COUNT; port++) {
        if (g_anControllerAccessoryTypes[port] == CONTROLLER_PAK_READY ||
            g_anControllerAccessoryTypes[port] == CONTROLLER_PAK_SAVE_CAPACITY_REJECTED) {
            return port;
        }
    }
    return -1;
}
