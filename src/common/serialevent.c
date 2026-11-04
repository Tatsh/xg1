#include "gameevent.h"
#include "io.h"

void RunSerialEventRelayThread(void *argument) {
    OSMesg message;

    for (;;) {
        osRecvMesg(&g_adSerialEventQueue, &message, OS_MESG_BLOCK);
        if (((GameEventMessageHeader *)message)->type == GAME_EVENT_CONTROLLER_READ_REQUEST) {
            osContStartReadData(&g_adSerialEventQueue);
        } else {
            osSendMesg(&g_adGameEventQueue, message, OS_MESG_NOBLOCK);
        }
    }
}
