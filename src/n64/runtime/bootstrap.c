#include "n64/runtime/bootstrap.h"

#include "io.h"
#include "vi.h"

void StartBootstrapThread(void) {
    osInitialize();
    osCreateThread(&g_adBootstrapThread,
                   BOOTSTRAP_THREAD_ID,
                   BootstrapGameThreads,
                   0,
                   g_abBootstrapThreadStackEnd,
                   GAME_THREAD_PRIORITY);
    osStartThread(&g_adBootstrapThread);
}

void BootstrapGameThreads(void *argument) {
    osCreateViManager(OS_PRIORITY_VIMGR);
    switch ((s32)g_dwTvSystem) {
    case OS_TV_PAL:
        osViSetMode(&g_adViPalBootstrapMode);
        break;
    case OS_TV_NTSC:
        osViSetMode(&g_adViNtscBootstrapMode);
        break;
    case OS_TV_MPAL:
        osViSetMode(&g_adViMpalBootstrapMode);
        break;
    }
    osViSetSpecialFeatures(OS_VI_GAMMA_OFF | OS_VI_DITHER_FILTER_ON);
    osViBlack(1);
    osCreatePiManager(
        OS_PRIORITY_PIMGR, &g_adPiCommandQueue, g_apPiCommandMessages, PI_COMMAND_MESSAGE_CAPACITY);
    osCreateThread(&g_adMainGameThread,
                   MAIN_GAME_THREAD_ID,
                   RunMainGameStateThread,
                   0,
                   g_abMainGameThreadStackEnd,
                   GAME_THREAD_PRIORITY);
    osStartThread(&g_adMainGameThread);
    osSetThreadPri(0, OS_PRIORITY_IDLE);
    for (;;) {
    }
}
