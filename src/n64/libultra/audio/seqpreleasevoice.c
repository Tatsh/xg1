#include "audio.h"

void __seqpReleaseVoice(ALSeqPlayer *player, ALVoice *voice, s32 microseconds) {
    ALAudioEvent event;
    ALSequenceVoice *sequenceVoice;
    ALEventListItem *item;
    ALEventListItem *next;

    sequenceVoice = voice->clientData;
    if (sequenceVoice->envelopePhase == 0) {
        ALEventQueue *queue = &player->eventQueue;

        item = (ALEventListItem *)queue->allocList.next;
        while (item) {
            next = (ALEventListItem *)item->node.next;
            if (item->event.type == AL_SEQP_ENV_EVT &&
                item->event.payload.voiceRamp.voice == voice) {
                if (next) {
                    next->delta += item->delta;
                }
                alUnlink(&item->node);
                alLink(&item->node, &queue->freeList);
            }
            item = next;
        }
    }
    sequenceVoice->velocity = 0;
    sequenceVoice->envelopePhase = AL_PHASE_RELEASE;
    sequenceVoice->envelopeGain = 0;
    sequenceVoice->envelopeEndMicroseconds = player->currentMicroseconds + microseconds;
    alSynSetPriority(player->synthesizer, voice, 0);
    alSynSetVol(player->synthesizer, voice, 0, microseconds);
    event.type = AL_NOTE_END_EVT;
    event.payload.noteEndVoice = voice;
    alEvtqPostEvent(&player->eventQueue, &event, microseconds);
}
