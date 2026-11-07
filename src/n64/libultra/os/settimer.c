#include "os.h"

s32 osSetTimer(
    OSTimer *timer, OSTime countdown, OSTime interval, OSMesgQueue *queue, OSMesg message) {
    OSTime value;

    timer->next = 0;
    timer->prev = 0;
    timer->interval = interval;
    timer->value = countdown != 0 ? countdown : interval;
    timer->mq = queue;
    timer->msg = message;
    value = __osInsertTimer(timer);
    if (g_pTimerListSentinel->next == timer) {
        __osSetTimerIntr(value);
    }
    return 0;
}
