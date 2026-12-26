#include "n64/drafts/pakdispatcher.h"
#include "n64/drafts/pakport.h"
#include "n64/libultra/include/io.h"
#include "n64/libultra/include/pfsisplug.h"

void PollControllerPakPortStatus(MenuControllerInput *inputs) {
    OSContStatus *status;
    MenuControllerInput *input;
    s32 *accessoryTypes;
    u8 plugged;
    s32 port;

    osWritebackDCache(g_adRumbleControllerQueryStatus, sizeof(g_adRumbleControllerQueryStatus));
    osContStartQuery(&g_adPakSerialEventQueue);
    osRecvMesg(&g_adPakSerialEventQueue, 0, OS_MESG_BLOCK);
    osContGetQuery(g_adRumbleControllerQueryStatus);
    osInvalDCache(g_adRumbleControllerQueryStatus, sizeof(g_adRumbleControllerQueryStatus));
    if (osPfsIsPlug(&g_adPakSerialEventQueue, &plugged) == 0) {
        port = 0;
        accessoryTypes = g_anControllerAccessoryTypes;
        status = g_adRumbleControllerQueryStatus;
        input = inputs;
        for (; port < CONTROLLER_PORT_COUNT; status++, port++, input++) {
            if (((plugged >> port) & PAK_POLL_PORT_PRESENT_BIT) && input->connected) {
                u32 byteOffset = port * sizeof(*accessoryTypes);

                if ((status->status & PAK_POLL_STATUS_CHANGED) ||
                    (u32) * (s32 *)(byteOffset + (u32)accessoryTypes) < CONTROLLER_PAK_READY) {
                    InitializeControllerPakPortWithRecovery(inputs, port, PAK_POLL_WARN_ON_FAILURE);
                }
            }
        }
    }
    g_nPakOperationRequestStackIndex--;
}
