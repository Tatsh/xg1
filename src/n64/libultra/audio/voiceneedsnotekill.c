#include "audio.h"

char __voiceNeedsNoteKill(ALSeqPlayer *player, ALVoice *voice, s32 killTime) {
    ALEventListItem *item;
    ALEventListItem *next;
    s32 elapsed;
    s32 delta;
    char needsKill;

    item = (ALEventListItem *)player->eventQueue.allocList.next;
    elapsed = 0;
    needsKill = 1;
    while (item) {
        next = (ALEventListItem *)item->node.next;
        delta = item->delta;
        elapsed += delta;
        if (item->event.type == AL_NOTE_END_EVT && item->event.payload.noteEndVoice == voice) {
            if (elapsed > killTime) {
                if (next) {
                    next->delta += delta;
                }
                alUnlink(&item->node);
                alLink(&item->node, &player->eventQueue.freeList);
            } else {
                needsKill = 0;
            }
            break;
        }
        item = next;
    }
    return needsKill;
}
