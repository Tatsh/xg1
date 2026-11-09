#include "n64/libultra/include/initialize.h"

#include "common/libultra/include/memory.h"

#define SR_CU1 0x20000000U
#define FPCSR_FS 0x01000000U
#define FPCSR_EV 0x00000800U
#define PIF_RAM_CONTROL (PIF_RAM_START + 60)
#define PIF_CONTROL_GAME_STARTED 8
#define UT_VEC 0x80000000U
#define XUT_VEC 0x80000080U
#define ECC_VEC 0x80000100U
#define E_VEC 0x80000180U
#define CARTRIDGE_CLOCK_OFFSET 4
#define CARTRIDGE_CLOCK_FLAGS 15U
#define VI_PAL_CLOCK 49656530
#define VI_MPAL_CLOCK 48628316
#define VI_NTSC_CLOCK 48681812
#define OS_CLOCK_RATE 62500000
#define OS_IM_ALL 0x003fff01U

u64 g_qwSystemClockRate = OS_CLOCK_RATE;
u32 g_dwVideoClockHz = VI_NTSC_CLOCK;
u32 g_dwOsPreNmiInterruptHandled = 0;
u32 g_dwOsGlobalInterruptMask = OS_IM_ALL;

typedef struct {
    u32 loadAddressHigh;
    u32 addAddressLow;
    u32 jumpToHandler;
    u32 delaySlot;
} ExceptionVector;

void osInitialize(void) {
    u32 pifdata;
    u32 clock = 0;

    g_nOsFinalRomInitialized = 1;
    __osSetSR(__osGetSR() | SR_CU1);
    __osSetFpcCsr(FPCSR_FS | FPCSR_EV);

    while (__osSiRawReadIo(PIF_RAM_CONTROL, &pifdata)) {
    }
    while (__osSiRawWriteIo(PIF_RAM_CONTROL, pifdata | PIF_CONTROL_GAME_STARTED)) {
    }

    *(ExceptionVector *)UT_VEC = *(ExceptionVector *)__osExceptionPreamble;
    *(ExceptionVector *)XUT_VEC = *(ExceptionVector *)__osExceptionPreamble;
    *(ExceptionVector *)ECC_VEC = *(ExceptionVector *)__osExceptionPreamble;
    *(ExceptionVector *)E_VEC = *(ExceptionVector *)__osExceptionPreamble;
    osWritebackDCache((void *)UT_VEC, E_VEC - UT_VEC + sizeof(ExceptionVector));
    osInvalICache((void *)UT_VEC, E_VEC - UT_VEC + sizeof(ExceptionVector));
    osMapTLBRdb();

    osPiRawReadIo(CARTRIDGE_CLOCK_OFFSET, &clock);
    clock &= ~CARTRIDGE_CLOCK_FLAGS;
    if (clock != 0) {
        g_qwSystemClockRate = clock;
    }
    g_qwSystemClockRate = g_qwSystemClockRate * 3 / 4;

    if (g_dwOsResetType == 0) {
        bzero(g_abOsAppNmiBuffer, sizeof(g_abOsAppNmiBuffer));
    }
    if (g_dwTvSystem == OS_TV_PAL) {
        g_dwVideoClockHz = VI_PAL_CLOCK;
    } else if (g_dwTvSystem == OS_TV_MPAL) {
        g_dwVideoClockHz = VI_MPAL_CLOCK;
    } else {
        g_dwVideoClockHz = VI_NTSC_CLOCK;
    }
}
