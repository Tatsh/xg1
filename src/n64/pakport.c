#include "n64/pakport.h"

void InitializeControllerPakPortWithRecovery(MenuControllerInput *inputs,
                                             s32 port,
                                             s32 recoveryMode) {
    s32 finished;
    s32 result;
    s32 i;

    g_adControllerRumbleEffects.motorRunning[port] = 0;
    g_adControllerRumbleEffects.needsInitialization[port] = 0;
    g_adControllerRumbleEffects.framesRemaining[port] = 0;
    g_adControllerRumbleEffects.randomActivationPeriod[port] = 0;
    g_adControllerRumbleEffects.decayFrameThreshold[port] = 0;
    __asm__ volatile("" : : "r"(&g_adControllerRumbleEffects) : "memory");
    finished = 1;
    do {
        if (!finished) {
            register s32 request __asm__("$3");
            unsigned long flag =
                (unsigned long)&g_abPakFileManagerRequests[CONTROLLER_PORT_COUNT - 1];
            for (request = CONTROLLER_PORT_COUNT - 1; request >= 0; request--) {
                *(u8 *)flag-- = 0;
            }
        }
        finished = 1;
        switch (osPfsInitPak(&g_adPakSerialEventQueue, &g_adControllerAccessoryPfs[port], port)) {
        case 0:
            if (!VerifyControllerPakFileReadWrite(port)) {
                g_anControllerAccessoryTypes[port] = PAK_PORT_ACCESS_ERROR;
                if (!RunNestedControllerPakDialog(PAK_PORT_ABNORMAL_TEXT,
                                                  port,
                                                  PAK_PORT_RETRY_TEXT,
                                                  PAK_PORT_IGNORE_TEXT,
                                                  0,
                                                  0,
                                                  0)) {
                    finished = 0;
                    break;
                }
                if (recoveryMode != PAK_RECOVERY_REQUIRE_STORAGE) {
                    RunNestedControllerPakDialog(PAK_SAVE_WARNING_TEXT, port, 0, 0, 0, 0, 0);
                }
                break;
            }
            if (g_anControllerAccessoryTypes[port] != PAK_PORT_UNIDENTIFIED &&
                g_anControllerAccessoryTypes[port] != CONTROLLER_PAK_SAVE_CAPACITY_REJECTED) {
                for (i = 0; i < port; i++) {
                    if (g_anControllerAccessoryTypes[i] == CONTROLLER_PAK_READY ||
                        g_anControllerAccessoryTypes[i] == CONTROLLER_PAK_SAVE_CAPACITY_REJECTED) {
                        goto identified;
                    }
                }
                RunNestedControllerPakDialog(PAK_PORT_INSERTED_TEXT, port, 0, 0, 0, 0, 0);
            }
        identified:
            g_anControllerAccessoryTypes[port] = CONTROLLER_PAK_READY;
            g_nControllerPakFoundThisScan = 1;
            break;
        case PFS_ERR_NOPACK:
            g_anControllerAccessoryTypes[port] = PAK_PORT_MISSING;
            if (!RunNestedControllerPakDialog(PAK_PORT_MISSING_TEXT,
                                              port,
                                              PAK_PORT_RETRY_TEXT,
                                              PAK_PORT_CANCEL_TEXT,
                                              0,
                                              0,
                                              0)) {
                finished = 0;
            }
            break;
        case PFS_ERR_NEW_PACK:
            g_anControllerAccessoryTypes[port] = PAK_PORT_CHANGED;
            finished = 0;
            break;
        default:
            g_anControllerAccessoryTypes[port] = PAK_PORT_ACCESS_ERROR;
            RunNestedControllerPakDialog(PAK_PORT_ACCESS_ERROR_TEXT, port, 0, 0, 0, 0, 0);
            finished = 0;
            break;
        case PFS_ERR_DEVICE:
            g_anControllerAccessoryTypes[port] = PAK_PORT_ACCESS_ERROR;
            RunNestedControllerPakDialog(PAK_PORT_OTHER_DEVICE_TEXT, port, 0, 0, 0, 0, 0);
            finished = 0;
            break;
        case PFS_ERR_ID_FATAL:
            if (!osMotorInit(&g_adPakSerialEventQueue, &g_adControllerAccessoryPfs[port], port)) {
                if (recoveryMode == PAK_RECOVERY_REQUIRE_STORAGE &&
                    !RunNestedControllerPakDialog(PAK_PORT_OTHER_DEVICE_TEXT,
                                                  port,
                                                  PAK_PORT_RETRY_TEXT,
                                                  PAK_PORT_CANCEL_TEXT,
                                                  0,
                                                  0,
                                                  0)) {
                    finished = 0;
                    break;
                }
                g_anControllerAccessoryTypes[port] = CONTROLLER_RUMBLE_PAK_READY;
                return;
            }
            g_anControllerAccessoryTypes[port] = PAK_PORT_ACCESS_ERROR;
            result = RunNestedControllerPakDialog(PAK_PORT_ABNORMAL_TEXT,
                                                  port,
                                                  PAK_PORT_RETRY_TEXT,
                                                  PAK_PORT_REPAIR_TEXT,
                                                  PAK_PORT_IGNORE_TEXT,
                                                  0,
                                                  0);
            if (result == PAK_PORT_RETRY_RESPONSE) {
                finished = 0;
                break;
            }
            if (result == PAK_PORT_REPAIR_RESPONSE) {
                osPfsRepairId(&g_adControllerAccessoryPfs[port]);
                finished = 0;
                break;
            }
        warning:
            if (recoveryMode != PAK_RECOVERY_REQUIRE_STORAGE) {
                RunNestedControllerPakDialog(PAK_SAVE_WARNING_TEXT, port, 0, 0, 0, 0, 0);
            }
            break;
        }
    } while (!finished);
}
