#include "n64/pakscan.h"

#include "n64/drafts/gamescheduler.h"
#include "n64/drafts/pakfilemanager.h"
#include "n64/drafts/paklist.h"
#include "n64/libultra/include/pfsisplug.h"

void ScanControllerPakPorts(MenuControllerInput *inputs) {
    s32 port, candidate, usable;
    u8 plugged;
    ControllerPakDirectoryRuntime *runtime = &g_adControllerPakDirectoryRuntime;

    g_nControllerPakFoundThisScan = 0;
    if (g_nSelectedControllerPort) {
        RunNestedControllerPakDialog(PAK_SCAN_CONTROLLER_DISCONNECTED_TEXT,
                                     0,
                                     PAK_SCAN_CONTROLLER_DISCONNECTED_TEXT,
                                     0,
                                     0,
                                     0,
                                     0);
    }
    port = 0;
    {
        s32 *decay = runtime->rumble.decayFrameThreshold;
        s32 *period = runtime->rumble.randomActivationPeriod;
        s32 *frames = runtime->rumble.framesRemaining;
        s32 *initialize = runtime->rumble.needsInitialization;
        s32 *motor = runtime->rumble.motorRunning;
        s32 *accessory = runtime->accessoryTypes;

        for (; port < CONTROLLER_PORT_COUNT; port++) {
            *accessory = PAK_PORT_UNIDENTIFIED;
            *motor = 0;
            *initialize = 0;
            *frames = 0;
            *period = 0;
            *decay = 0;
            decay++;
            period++;
            frames++;
            initialize++;
            motor++;
            accessory++;
        }
    }
retry:
    if (osPfsIsPlug(&g_adPakSerialEventQueue, &plugged) == 0) {
        for (port = 0; port < CONTROLLER_PORT_COUNT; port++) {
            if (((plugged >> port) & 1) && inputs[port].connected) {
                InitializeControllerPakPortWithRecovery(inputs, port, PAK_SCAN_IDENTIFY_ACCESSORY);
                if (g_anControllerAccessoryTypes[port] == CONTROLLER_PAK_READY &&
                    g_abPakFileManagerRequests[port]) {
                    RunNestedControllerPakFileManager(port, PAK_SCAN_NO_CAPACITY_HINT);
                }
            } else {
                g_anControllerAccessoryTypes[port] = PAK_PORT_MISSING;
            }
        }
        for (candidate = 0; candidate < CONTROLLER_PORT_COUNT; candidate++) {
            if (g_anControllerAccessoryTypes[candidate] == CONTROLLER_PAK_READY ||
                g_anControllerAccessoryTypes[candidate] == CONTROLLER_PAK_SAVE_CAPACITY_REJECTED) {
                usable = candidate;
                goto storageChecked;
            }
        }
        usable = -1;
    storageChecked:
        if (usable < 0 &&
            !RunNestedControllerPakDialog(
                PAK_SCAN_NO_STORAGE_TEXT, 0, PAK_PORT_RETRY_TEXT, PAK_PORT_IGNORE_TEXT, 0, 0, 0)) {
            for (port = CONTROLLER_PORT_COUNT - 1; port >= 0; port--) {
                g_abPakFileManagerRequests[port] = 0;
            }
            goto retry;
        }
    } else {
        s32 missing = PAK_PORT_MISSING;

        for (port = CONTROLLER_PORT_COUNT - 1; port >= 0; port--) {
            g_anControllerAccessoryTypes[port] = missing;
        }
        g_adControllerPakIoState.operationSucceeded = 0;
    }
    g_adControllerPakDirectoryRuntime.operations.stackIndex--;
}
