#include "audio.h"

void alUnlink(ALLink *link) {
    if (link->next) {
        link->next->previous = link->previous;
    }
    if (link->previous) {
        link->previous->next = link->next;
    }
}
