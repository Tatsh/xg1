#include "n64/libultra/include/io.h"
#include "n64/monitor/cartridgemonitor.h"
#include "n64/monitor/mfs.h"
#include "n64/runtime/interrupt.h"

void ProcessCartridgeMonitorCommands(void) {
    u32 command;
    s32 keepRunning;

    do {
        keepRunning = 1;
        while ((command = ReadMfsCmdReg(CARTRIDGE_MONITOR_COMMAND_REGISTER)) ==
               CARTRIDGE_MONITOR_COMMAND_IDLE) {
            BusyWaitIterations(CARTRIDGE_MONITOR_IDLE_DELAY);
        }
        if (command == CARTRIDGE_MONITOR_COMMAND_CANCEL) {
            WriteMfsCmdReg(CARTRIDGE_MONITOR_RESPONSE_REGISTER,
                           CARTRIDGE_MONITOR_RESPONSE_COMPLETE);
            BusyWaitIterations(CARTRIDGE_MONITOR_IDLE_DELAY);
        } else {
            WriteMfsCmdReg(CARTRIDGE_MONITOR_RESPONSE_REGISTER,
                           CARTRIDGE_MONITOR_RESPONSE_COMMAND_ACCEPTED);
            while (ReadMfsCmdReg(CARTRIDGE_MONITOR_COMMAND_REGISTER) == command) {
                BusyWaitIterations(CARTRIDGE_MONITOR_HANDSHAKE_DELAY);
            }
            if (ReadMfsCmdReg(CARTRIDGE_MONITOR_COMMAND_REGISTER) ==
                CARTRIDGE_MONITOR_COMMAND_CANCEL) {
                WriteMfsCmdReg(CARTRIDGE_MONITOR_RESPONSE_REGISTER,
                               CARTRIDGE_MONITOR_RESPONSE_COMPLETE);
            } else {
                switch (command) {
                case CARTRIDGE_MONITOR_COMMAND_NOP:
                    break;
                case CARTRIDGE_MONITOR_COMMAND_RESUME:
                    keepRunning = 0;
                    break;
                case CARTRIDGE_MONITOR_COMMAND_DISABLE_INTERRUPTS:
                    g_bCartridgeMonitorExceptionCode = 0;
                    g_bCartridgeMonitorResumeEnabled = 0;
                    g_dwCartridgeMonitorSavedStatusHighWord &= ~SR_IE;
                    __osSetSR(__osGetSR() & ~SR_IE);
                    break;
                case CARTRIDGE_MONITOR_COMMAND_CLEAR_EXCEPTION:
                    g_bCartridgeMonitorResumeEnabled = 0;
                    g_bCartridgeMonitorExceptionCode = 0;
                    break;
                case CARTRIDGE_MONITOR_COMMAND_ALLOW_RESUME:
                    g_bCartridgeMonitorResumeEnabled = CARTRIDGE_MONITOR_RESUME_ENABLED;
                    break;
                case CARTRIDGE_MONITOR_COMMAND_PREVENT_RESUME:
                    g_bCartridgeMonitorResumeEnabled = 0;
                    break;
                case CARTRIDGE_MONITOR_COMMAND_READ_EXCEPTION:
                    WriteMfsCmdReg(CARTRIDGE_MONITOR_DATA_WINDOW,
                                   ((u32)g_bCartridgeMonitorResumeEnabled
                                    << CARTRIDGE_MONITOR_RESUME_STATE_SHIFT) |
                                       ((u32)g_bCartridgeMonitorExceptionCode
                                        << CARTRIDGE_MONITOR_EXCEPTION_STATE_SHIFT));
                    break;
                case CARTRIDGE_MONITOR_COMMAND_READ_MEMORY:
                    TransferCartridgeMonitorMemory(CARTRIDGE_MONITOR_TRANSFER_HOST_TO_TARGET);
                    break;
                case CARTRIDGE_MONITOR_COMMAND_WRITE_MEMORY:
                    TransferCartridgeMonitorMemory(CARTRIDGE_MONITOR_TRANSFER_TARGET_TO_HOST);
                    break;
                case CARTRIDGE_MONITOR_COMMAND_INITIALIZE_TRANSFER:
                    WriteMfsCmdReg(CARTRIDGE_MONITOR_RESPONSE_REGISTER,
                                   CARTRIDGE_MONITOR_RESPONSE_COMPLETE);
                    InitializeCartridgeTransferHandshake();
                    break;
                }
                WriteMfsCmdReg(CARTRIDGE_MONITOR_RESPONSE_REGISTER,
                               CARTRIDGE_MONITOR_RESPONSE_COMPLETE);
                while (ReadMfsCmdReg(CARTRIDGE_MONITOR_COMMAND_REGISTER) ==
                       CARTRIDGE_MONITOR_COMMAND_ACKNOWLEDGE) {
                    BusyWaitIterations(CARTRIDGE_MONITOR_HANDSHAKE_DELAY);
                }
            }
        }
    } while (keepRunning || !g_bCartridgeMonitorResumeEnabled);
}
