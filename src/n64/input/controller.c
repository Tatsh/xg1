#include "n64/input/controller.h"

s32 InitializeControllersAndFindConnectedPort(void) {
    OSMesgQueue queue;
    OSMesg message;
    u8 presentMask;
    s32 port;
    OSContStatus *status;

    osCreateMesgQueue(&queue, &message, 1);
    osSetEventMesg(OS_EVENT_SI, &queue, (OSMesg)CONTROLLER_SI_COMPLETION_MESSAGE);
    osContInit(&queue, &presentMask, g_adControllerStatus);
    status = g_adControllerStatus;
    for (port = 0; port < MAXCONTROLLERS; port++, status++) {
        if (((presentMask >> port) & 1) && !(status->error & CONT_NO_RESPONSE_ERROR)) {
            return port;
        }
        g_adControllerPadState[port].button = 0;
        g_adControllerPadState[port].stickX = 0;
        g_adControllerPadState[port].stickY = 0;
        g_adControllerPadState[port].error = 0;
    }
    return CONTROLLER_PORT_NONE;
}
