#include "io.h"

void osSpTaskStartGo(OSSpTask *task) {
    (void)task;
    while (__osSpDeviceBusy()) {
    }
    __osSpSetStatus(SP_SET_INTR_BREAK | SP_CLR_SSTEP | SP_CLR_BROKE | SP_CLR_HALT);
}
