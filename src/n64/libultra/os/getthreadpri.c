#include "os.h"

s32 osGetThreadPri(OSThread *thread) {
    if (thread == 0) {
        thread = g_pOsRunningThread;
    }
    return thread->priority;
}
