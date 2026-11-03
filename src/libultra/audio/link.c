#include "audio.h"

void alLink(ALLink *link, ALLink *after) {
    link->next = after->next;
    link->previous = after;
    if (after->next) {
        after->next->previous = link;
    }
    after->next = link;
}
