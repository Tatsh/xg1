#include "os.h"

void __osDequeueThread(OSThread **queue, OSThread *thread) {
    register OSThread **previous;
    register OSThread *current;

    previous = queue;
    current = *previous;
    while (current != 0) {
        if (current == thread) {
            *previous = thread->next;
            break;
        }
        previous = &current->next;
        current = *previous;
    }
}
