#include "audio.h"

void __seqpStopOsc(ALSeqPlayer *player, ALSequenceVoice *voice) {
    ALEventListItem *item = (ALEventListItem *)player->eventQueue.allocList.next;
    ALEventListItem *next;
    s16 type;

    while (item) {
        next = (ALEventListItem *)item->node.next;
        type = item->event.type;
        if ((type == AL_TREM_OSC_EVT || type == AL_VIB_OSC_EVT) &&
            item->event.payload.oscillator.voice == voice) {
            player->stopOscillator(item->event.payload.oscillator.state);
            alUnlink(&item->node);
            if (next) {
                next->delta += item->delta;
            }
            alLink(&item->node, &player->eventQueue.freeList);
            if (type == AL_TREM_OSC_EVT) {
                voice->oscillatorFlags &= (u8)~AL_OSC_TREMOLO;
            } else {
                voice->oscillatorFlags &= (u8)~AL_OSC_VIBRATO;
            }
            if (!voice->oscillatorFlags) {
                break;
            }
        }
        item = next;
    }
}
