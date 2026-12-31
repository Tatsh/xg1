#include "n64/input/rumbleupdate.h"

void UpdateControllerRumbleMotors(s32 blackout) {
    s32 queried = 0;
    s32 port;

    osSetEventMesg(OS_EVENT_SI, &g_adPakSerialEventQueue, &g_dwSerialInterruptMessage);
    if (blackout) {
        g_nRumbleSuppressed = RUMBLE_SUPPRESSED;
    }
    for (port = 0; port < CONTROLLER_PORT_COUNT; ++port) {
        s32 active;

        if (g_sControllerPorts.accessoryTypes[port] != CONTROLLER_RUMBLE_PAK_READY) {
            continue;
        }
        if (g_nRumbleSuppressed) {
            s32 attempt;

            if (g_nRumblePreviousSuppression == 0) {
                if (osMotorInit(
                        &g_adPakSerialEventQueue, &g_adControllerAccessoryPfs[port], port) == 0) {
                    g_sControllerPorts.effects.needsInitialization[port] = 0;
                } else {
                    g_sControllerPorts.effects.needsInitialization[port] =
                        RUMBLE_NEEDS_INITIALIZATION;
                }
                g_sControllerPorts.effects.motorRunning[port] = RUMBLE_ACTIVE;
            }
            for (attempt = 0; attempt < RUMBLE_STOP_REPETITIONS; ++attempt) {
                osMotorStop(&g_adControllerAccessoryPfs[port]);
            }
            continue;
        }
        if (((g_sControllerPorts.effects.framesRemaining[port] > 0) & (blackout == 0)) &&
            g_nRacePaused == 0) {
            if (g_sControllerPorts.effects.randomActivationPeriod[port] > 0) {
                active = NextMixed64RandomValue() %
                             (u32)g_sControllerPorts.effects.randomActivationPeriod[port] ==
                         0;
            } else if (g_sControllerPorts.effects.framesRemaining[port] <
                       g_sControllerPorts.effects.decayFrameThreshold[port]) {
                active = NextMixed64RandomValue() %
                             (u32)(g_sControllerPorts.effects.decayFrameThreshold[port] -
                                   g_sControllerPorts.effects.framesRemaining[port]) ==
                         0;
            } else {
                active = RUMBLE_ACTIVE;
            }
            --g_sControllerPorts.effects.framesRemaining[port];
        } else {
            active = 0;
        }
        if (g_sControllerPorts.effects.needsInitialization[port]) {
            if (g_nRumbleControllerStatusPollCounter >= RUMBLE_STATUS_POLL_LIMIT) {
                if (!queried) {
                    osWritebackDCache(g_adRumbleControllerQueryStatus,
                                      sizeof(g_adRumbleControllerQueryStatus));
                    osContStartQuery(&g_adPakSerialEventQueue);
                    osRecvMesg(&g_adPakSerialEventQueue, 0, OS_MESG_BLOCK);
                    osContGetQuery(g_adRumbleControllerQueryStatus);
                    osInvalDCache(g_adRumbleControllerQueryStatus,
                                  sizeof(g_adRumbleControllerQueryStatus));
                    queried = 1;
                }
                if (g_adRumbleControllerQueryStatus[port].status & CONT_CARD_ON) {
                    if (osMotorInit(&g_adPakSerialEventQueue,
                                    &g_adControllerAccessoryPfs[port],
                                    port) == 0) {
                        g_sControllerPorts.effects.needsInitialization[port] = 0;
                        g_sControllerPorts.effects.motorRunning[port] = RUMBLE_ACTIVE;
                    }
                }
            }
        } else if (active) {
            if (g_sControllerPorts.effects.motorRunning[port] == 0) {
                if (osMotorStart(&g_adControllerAccessoryPfs[port]) != 0) {
                    g_sControllerPorts.effects.needsInitialization[port] =
                        RUMBLE_NEEDS_INITIALIZATION;
                }
                g_sControllerPorts.effects.motorRunning[port] = RUMBLE_ACTIVE;
            }
        } else if (g_sControllerPorts.effects.motorRunning[port]) {
            if (osMotorStop(&g_adControllerAccessoryPfs[port]) == 0) {
                g_sControllerPorts.effects.motorRunning[port] = 0;
            } else {
                g_sControllerPorts.effects.needsInitialization[port] = RUMBLE_NEEDS_INITIALIZATION;
            }
        }
    }
    if (++g_nRumbleControllerStatusPollCounter > RUMBLE_STATUS_POLL_LIMIT) {
        g_nRumbleControllerStatusPollCounter = 0;
    }
    g_nRumblePreviousSuppression = g_nRumbleSuppressed;
    osSetEventMesg(OS_EVENT_SI, g_pPakPreviousSerialEventQueue, &g_dwSerialInterruptMessage);
}
