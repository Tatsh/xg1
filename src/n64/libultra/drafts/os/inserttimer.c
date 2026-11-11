#include "os.h"

OSTime __osInsertTimer(OSTimer *timer) {
    OSTimer *next;
    OSTime remaining;
    u32 interruptMask;

    interruptMask = __osDisableInt_8007EFB0();
    next = g_pTimerListSentinel->next;
    remaining = timer->value;
    while (next != g_pTimerListSentinel && remaining > next->value) {
        remaining -= next->value;
        next = next->next;
    }

    timer->value = remaining;
    if (next != g_pTimerListSentinel) {
        next->value -= remaining;
    }
    timer->next = next;
    timer->prev = next->prev;
    next->prev->next = timer;
    next->prev = timer;
    __osRestoreInt_8007EFD0(interruptMask);
    return remaining;
}
