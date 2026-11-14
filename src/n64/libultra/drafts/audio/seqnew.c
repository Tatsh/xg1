#include "n64/libultra/include/audio.h"

enum {
    AL_MIDI_HEADER_CHUNK = 0x4d546864,
    AL_MIDI_TRACK_CHUNK = 0x4d54726b,
    AL_MIDI_FORMAT_ZERO = 0,
    AL_MIDI_SINGLE_TRACK = 1,
    AL_MIDI_DIVISION_SMPTE_FLAG = 0x8000
};

static u32 ReadMidiBigEndianUint32(ALSeq *sequence) {
    u32 value;

    value = *sequence->location++ << 24;
    value |= *sequence->location++ << 16;
    value |= *sequence->location++ << 8;
    value |= *sequence->location++;
    return value;
}

static s16 ReadMidiBigEndianInt16(ALSeq *sequence) {
    s16 value;

    value = *sequence->location++ << 8;
    value |= *sequence->location++;
    return (s16)value;
}

void alSeqNew(ALSeq *sequence, u8 *data, s32 byteLength) {
    f64 reciprocal;
    f32 division;

    sequence->base = data;
    sequence->byteLength = byteLength;
    sequence->lastStatus = 0;
    sequence->ticks = 0;
    sequence->location = data;

    if (ReadMidiBigEndianUint32(sequence) != AL_MIDI_HEADER_CHUNK) {
        return;
    }
    ReadMidiBigEndianUint32(sequence);
    if (ReadMidiBigEndianInt16(sequence) != AL_MIDI_FORMAT_ZERO) {
        return;
    }
    if (ReadMidiBigEndianInt16(sequence) != AL_MIDI_SINGLE_TRACK) {
        return;
    }
    sequence->division = ReadMidiBigEndianInt16(sequence);
    if (sequence->division & AL_MIDI_DIVISION_SMPTE_FLAG) {
        return;
    }
    division = (f32)sequence->division;
    reciprocal = 1.0 / (f64)division;
    sequence->quarterNotesPerTick = (f32)reciprocal;
    if (ReadMidiBigEndianUint32(sequence) != AL_MIDI_TRACK_CHUNK) {
        return;
    }
    ReadMidiBigEndianUint32(sequence);
    sequence->trackStart = sequence->location;
}
