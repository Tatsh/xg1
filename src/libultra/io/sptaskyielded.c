#include "io.h"

OSYieldResult osSpTaskYielded(OSTask *task) {
    u32 status;
    OSYieldResult yielded;

    status = __osSpGetStatus();
    if (status & SP_STATUS_YIELDED) {
        yielded = OS_TASK_YIELDED;
    } else {
        yielded = 0;
    }
    if (status & SP_STATUS_YIELD) {
        task->t.flags |= yielded;
        task->t.flags &= ~OS_TASK_DP_WAIT;
    }
    return yielded;
}
