#include "n64/libultra/include/audio.h"

enum {
    AL_SEQ_META_STATUS = 0xff,
    AL_SEQ_TEMPO_META = 0x51,
    AL_SEQ_END_META = 0x2f,
    AL_SEQ_STATUS_BIT = 0x80,
    AL_SEQ_DELTA_MASK = 0x7f,
    AL_SEQ_DELTA_BITS = 7
};

/* IDO inlines the byte reader and emits a return stub at the provisional hook address. */
static u8 SkipMidiByteReaderHook(ALSeq *sequence) {
    return *sequence->location++;
}

static u32 ReadMidiVariableLengthValue(ALSeq *sequence) {
    u32 byte;
    u32 value;

    byte = SkipMidiByteReaderHook(sequence);
    value = byte;
    if (byte & AL_SEQ_STATUS_BIT) {
        value = byte & AL_SEQ_DELTA_MASK;
        do {
            byte = SkipMidiByteReaderHook(sequence);
            value = (value << AL_SEQ_DELTA_BITS) + (byte & AL_SEQ_DELTA_MASK);
        } while (byte & AL_SEQ_STATUS_BIT);
    }
    return value;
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

f32 alSeqTicksToSec(ALSeq *sequence, s32 ticks, u32 tempo) {
    return (f32)((f64)((f32)ticks * (f32)tempo) /
                 ((f64)(f32)sequence->division * g_dMidiMicrosecondsPerSecondToSeconds));
}

u32 alSeqSecToTicks(ALSeq *sequence, register f32 seconds, u32 tempo) {
    return seconds * g_dMidiMicrosecondsPerSecondToTicks * sequence->division / tempo;
}

void alSeqNextEvent(ALSeq *sequence, ALAudioEvent *event) {
    u32 delta;
    u8 status;
    u8 type;
    u8 midiStatus;

    delta = ReadMidiVariableLengthValue(sequence);
    sequence->ticks += delta;
    status = SkipMidiByteReaderHook(sequence);
    if (status == AL_SEQ_META_STATUS) {
        type = SkipMidiByteReaderHook(sequence);
        if (type == AL_SEQ_TEMPO_META) {
            event->type = AL_TEMPO_EVT;
            event->payload.tempoEvent.deltaTicks = delta;
            event->payload.tempoEvent.status = status;
            event->payload.tempoEvent.type = type;
            event->payload.tempoEvent.length = SkipMidiByteReaderHook(sequence);
            event->payload.tempoEvent.tempoHigh = SkipMidiByteReaderHook(sequence);
            event->payload.tempoEvent.tempoMiddle = SkipMidiByteReaderHook(sequence);
            event->payload.tempoEvent.tempoLow = SkipMidiByteReaderHook(sequence);
        } else if (type == AL_SEQ_END_META) {
            event->type = AL_SEQ_END_EVT;
            event->payload.tempoEvent.deltaTicks = delta;
            event->payload.tempoEvent.status = status;
            event->payload.tempoEvent.type = type;
            event->payload.tempoEvent.length = SkipMidiByteReaderHook(sequence);
        }
        sequence->lastStatus = 0;
    } else {
        event->type = AL_SEQ_MIDI_EVT;
        event->payload.midiEvent.deltaTicks = delta;
        if (status & AL_SEQ_STATUS_BIT) {
            event->payload.midiEvent.status = status;
            event->payload.midiEvent.data1 = SkipMidiByteReaderHook(sequence);
            sequence->lastStatus = status;
        } else {
            event->payload.midiEvent.status = sequence->lastStatus;
            event->payload.midiEvent.data1 = status;
        }
        status = event->payload.midiEvent.status;
        midiStatus = status & AL_MIDI_StatusMask;
        if (midiStatus != AL_MIDI_ProgramChange && midiStatus != AL_MIDI_ChannelPressure) {
            event->payload.midiEvent.data2 = SkipMidiByteReaderHook(sequence);
            return;
        }
        event->payload.midiEvent.data2 = 0;
    }
}

void alSeqNewMarker(ALSeq *sequence, ALSeqMarker *marker, u32 targetTicks) {
    ALAudioEvent event;
    u8 *savedLocation;
    u8 *markerLocation;
    s32 savedTicks;
    s32 markerTicks;
    s16 savedStatus;
    s16 markerStatus;
    u32 currentTicks;

    if (targetTicks == 0) {
        marker->location = sequence->trackStart;
        marker->lastStatus = 0;
        marker->ticks = 0;
        marker->nextEventTicks = 0;
        return;
    }

    savedLocation = sequence->location;
    savedStatus = sequence->lastStatus;
    savedTicks = sequence->ticks;
    sequence->lastStatus = 0;
    sequence->ticks = 0;
    sequence->location = sequence->trackStart;
    currentTicks = 0;
    do {
        markerLocation = sequence->location;
        markerStatus = sequence->lastStatus;
        markerTicks = currentTicks;
        alSeqNextEvent(sequence, &event);
        if (event.type == AL_SEQ_END_EVT) {
            markerLocation = sequence->location;
            markerStatus = sequence->lastStatus;
            markerTicks = sequence->ticks;
            break;
        }
        currentTicks = sequence->ticks;
    } while (currentTicks < targetTicks);

    marker->location = markerLocation;
    marker->lastStatus = markerStatus;
    marker->ticks = markerTicks;
    marker->nextEventTicks = sequence->ticks;
    sequence->location = savedLocation;
    sequence->lastStatus = savedStatus;
    sequence->ticks = savedTicks;
}
