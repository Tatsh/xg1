#include "n64/monitor/hosttransfer.h"
#include "n64/monitor/mfs.h"
#include "n64/runtime/breakpoint.h"

#define MONITOR_HOST_COMMAND_REGISTER ((volatile u32 *)0xb1ffffe0UL)
#define MONITOR_HOST_ARGUMENT1_REGISTER ((volatile u32 *)0xb1ffffe4UL)
#define MONITOR_HOST_ARGUMENT2_REGISTER ((volatile u32 *)0xb1ffffe8UL)
#define MONITOR_HOST_ARGUMENT3_REGISTER ((volatile u32 *)0xb1ffffecUL)
#define MONITOR_HOST_STATUS_REGISTER ((volatile u32 *)0xb1fffff0UL)
#define MONITOR_HOST_RESULT_REGISTER ((volatile u32 *)0xb1ffffdcUL)

enum { MONITOR_HOST_POLL_DELAY = 1000 };

u32 SubmitCartridgeMonitorHostRequest(u32 command, s32 argument1, u32 argument2, u32 argument3) {
    WriteMfsCmdReg(MONITOR_HOST_ARGUMENT1_REGISTER, argument1);
    WriteMfsCmdReg(MONITOR_HOST_ARGUMENT2_REGISTER, argument2);
    WriteMfsCmdReg(MONITOR_HOST_ARGUMENT3_REGISTER, argument3);
    WriteMfsCmdReg(MONITOR_HOST_COMMAND_REGISTER, command);
    do {
        BusyWaitIterations(MONITOR_HOST_POLL_DELAY);
        if (ReadMfsCmdReg(MONITOR_HOST_STATUS_REGISTER) != 0) {
            N64_MONITOR_STATUS_BREAK();
        }
    } while (ReadMfsCmdReg(MONITOR_HOST_COMMAND_REGISTER) != 0);
    return ReadMfsCmdReg(MONITOR_HOST_RESULT_REGISTER);
}
