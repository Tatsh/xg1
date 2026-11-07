#include "os.h"

OSTime g_qwOsCurrentTime;
u32 g_dwOsBaseCounter;
u32 g_dwViRetraceCounter;

void __osTimerServicesInit(void) {
    g_qwOsCurrentTime = 0;
    g_dwOsBaseCounter = 0;
    g_dwViRetraceCounter = 0;
    g_pTimerListSentinel->next = g_pTimerListSentinel->prev = g_pTimerListSentinel;
    g_pTimerListSentinel->interval = g_pTimerListSentinel->value = 0;
    g_pTimerListSentinel->mq = 0;
    g_pTimerListSentinel->msg = 0;
}
