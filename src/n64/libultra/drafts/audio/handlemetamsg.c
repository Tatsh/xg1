#include "n64/libultra/drafts/audio/seqmidimsg.h"

enum {
    MIDI_META_STATUS = 0xff,
    MIDI_TEMPO_META_TYPE = 0x51,
    MIDI_TEMPO_HIGH_SHIFT = 16,
    MIDI_TEMPO_MIDDLE_SHIFT = 8
};

void __handleMetaMsg(ALAudioEvent *event, ALSeqPlayer *player) {
    ALSequenceTempoPayload *meta;
    ALSeq *sequence;
    s32 tempo;

    if (event->payload.tempoEvent.status != MIDI_META_STATUS) {
        return;
    }
    meta = &event->payload.tempoEvent;
    if (meta->type != MIDI_TEMPO_META_TYPE) {
        return;
    }

    tempo = (meta->tempoHigh << MIDI_TEMPO_HIGH_SHIFT) |
            (meta->tempoMiddle << MIDI_TEMPO_MIDDLE_SHIFT) | meta->tempoLow;
    sequence = player->sequence;
    if (sequence) {
        player->microsecondsPerTick = (s32)((f32)tempo * sequence->quarterNotesPerTick);
    } else {
        player->microsecondsPerTick = SEQP_DEFAULT_MICROSECONDS_PER_TICK;
    }
}
