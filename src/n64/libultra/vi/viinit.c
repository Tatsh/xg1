#include "common/libultra/include/memory.h"
#include "n64/libultra/include/io.h"
#include "n64/libultra/include/vi.h"
#include "n64/libultra/include/viregs.h"

enum { VI_INIT_SAFE_SCANLINE = 10 };

void __osViInit(void) {
    bzero(g_adViContexts, sizeof(g_adViContexts));
    g_pCurrentVideoContext = &g_adViContexts[0];
    g_pViNextContext = &g_adViContexts[1];
    g_pViNextContext->retraceCount = 1;
    g_pCurrentVideoContext->retraceCount = 1;
    g_pViNextContext->frameBuffer = (void *)K0BASE;
    g_pCurrentVideoContext->frameBuffer = (void *)K0BASE;
    if (g_dwTvSystem == OS_TV_PAL) {
        g_pViNextContext->mode = &g_adViPalLan1Mode;
    } else if (g_dwTvSystem == OS_TV_MPAL) {
        g_pViNextContext->mode = &g_adViMpalLan1Mode;
    } else {
        g_pViNextContext->mode = &g_adViNtscLan1Mode;
    }
    g_pViNextContext->state = VI_STATE_BLACK;
    g_pViNextContext->control = g_pViNextContext->mode->comRegs.ctrl;
    while (IO_READ(VI_V_CURRENT_LINE_REG) > VI_INIT_SAFE_SCANLINE) {
    }
    IO_WRITE(VI_CONTROL_REG, 0);
    __osViSwapContext();
}
