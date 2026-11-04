#include "bootstrap.h"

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
