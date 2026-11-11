#include "os.h"

void __osTimerInterrupt(void) {
    OSTimer *timer;
    u32 count;
    u32 elapsedCycles;

    if (g_pTimerListSentinel->next == g_pTimerListSentinel) {
        return;
    }
    for (;;) {
        timer = g_pTimerListSentinel->next;
        if (timer == g_pTimerListSentinel) {
            __osSetCompare(0);
            g_dwOsTimerCounter = 0;
            break;
        }
        count = osGetCount();
        elapsedCycles = count - g_dwOsTimerCounter;
        g_dwOsTimerCounter = count;
        if (elapsedCycles < timer->value) {
            timer->value -= elapsedCycles;
            __osSetTimerIntr(timer->value);
            return;
        }
        timer->prev->next = timer->next;
        timer->next->prev = timer->prev;
        timer->next = 0;
        timer->prev = 0;
        if (timer->mq != 0) {
            osSendMesg(timer->mq, timer->msg, OS_MESG_NOBLOCK);
        }
        if (timer->interval != 0) {
            timer->value = timer->interval;
            __osInsertTimer(timer);
        }
    }
}
