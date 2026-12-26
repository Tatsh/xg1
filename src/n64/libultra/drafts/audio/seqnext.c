#include "n64/libultra/include/audio.h"

enum {
    AL_SEQ_META_STATUS = 0xff,
    AL_SEQ_TEMPO_META = 0x51,
    AL_SEQ_END_META = 0x2f,
    AL_SEQ_STATUS_BIT = 0x80,
    AL_SEQ_DELTA_MASK = 0x7f,
    AL_SEQ_DELTA_BITS = 7
};

static u32 ReadMidiVariableLengthValue(ALSeq *sequence) {
    u32 byte;
    u32 value;

    byte = *sequence->location++;
    value = byte;
    if (byte & AL_SEQ_STATUS_BIT) {
        value = byte & AL_SEQ_DELTA_MASK;
        do {
            byte = *sequence->location++;
            value = (value << AL_SEQ_DELTA_BITS) + (byte & AL_SEQ_DELTA_MASK);
        } while (byte & AL_SEQ_STATUS_BIT);
    }
    return value;
}

void alSeqNextEvent(ALSeq *sequence, ALAudioEvent *event) {
    u32 delta;
    u8 status;
    u8 type;
    u8 midiStatus;
    u8 byte;

    delta = ReadMidiVariableLengthValue(sequence);
    sequence->ticks += delta;
    status = *sequence->location++;
    if (status == AL_SEQ_META_STATUS) {
        type = *sequence->location++;
        if (type == AL_SEQ_TEMPO_META) {
            event->type = AL_TEMPO_EVT;
            event->payload.tempoEvent.deltaTicks = delta;
            event->payload.tempoEvent.status = status;
            event->payload.tempoEvent.type = type;
            byte = *sequence->location++;
            event->payload.tempoEvent.length = byte;
            byte = *sequence->location++;
            event->payload.tempoEvent.tempoHigh = byte;
            byte = *sequence->location++;
            event->payload.tempoEvent.tempoMiddle = byte;
            byte = *sequence->location++;
            event->payload.tempoEvent.tempoLow = byte;
        } else if (type == AL_SEQ_END_META) {
            event->type = AL_SEQ_END_EVT;
            event->payload.tempoEvent.deltaTicks = delta;
            event->payload.tempoEvent.status = status;
            event->payload.tempoEvent.type = type;
            byte = *sequence->location++;
            event->payload.tempoEvent.length = byte;
        }
        sequence->lastStatus = 0;
    } else {
        event->type = AL_SEQ_MIDI_EVT;
        event->payload.midiEvent.deltaTicks = delta;
        if (status & AL_SEQ_STATUS_BIT) {
            event->payload.midiEvent.status = status;
            byte = *sequence->location++;
            event->payload.midiEvent.data1 = byte;
            sequence->lastStatus = status;
        } else {
            event->payload.midiEvent.status = sequence->lastStatus;
            event->payload.midiEvent.data1 = status;
        }
        midiStatus = event->payload.midiEvent.status & AL_MIDI_StatusMask;
        if (midiStatus != AL_MIDI_ProgramChange) {
            if (midiStatus == AL_MIDI_ChannelPressure) {
                event->payload.midiEvent.data2 = 0;
                return;
            }
            byte = *sequence->location++;
            event->payload.midiEvent.data2 = byte;
            return;
        }
        event->payload.midiEvent.data2 = 0;
    }
}

s32 alSeqNextDelta(ALSeq *sequence, s32 *deltaTicks) {
    u8 *location;

    if (sequence->location >= sequence->base + sequence->byteLength) {
        return 0;
    }
    location = sequence->location;
    *deltaTicks = ReadMidiVariableLengthValue(sequence);
    sequence->location = location;
    return 1;
}
