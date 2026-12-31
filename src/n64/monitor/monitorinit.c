#include "n64/monitor/cartridgemonitor.h"
#include "n64/monitor/mfs.h"

void InitializeCartridgeHostMonitor(void) {
    u32 interruptState;

    interruptState = __osDisableInt_800750D0();
    InstallCartridgeMonitorExceptionVectors();
    WriteMfsCmdReg(CARTRIDGE_MONITOR_COMMAND_REGISTER, CARTRIDGE_MONITOR_COMMAND_IDLE);
    WriteMfsCmdReg(CARTRIDGE_MONITOR_RESPONSE_REGISTER, CARTRIDGE_MONITOR_RESPONSE_COMPLETE);
    g_bCartridgeMonitorExceptionCode = CARTRIDGE_MONITOR_INITIAL_EXCEPTION_CODE;
    g_bCartridgeMonitorResumeEnabled = CARTRIDGE_MONITOR_RESUME_ENABLED;
    __osRestoreInt_80075108(interruptState);
}
