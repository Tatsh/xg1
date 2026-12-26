#include "n64/libultra/include/cseqnext.h"

static u8 ReadCompressedSequenceTrackByte(ALCSeq *sequence, s32 track) {
    u8 value;
    u32 distanceHigh;
    u32 distanceLow;
    s32 distance;
    u32 count;
    const u32 marker = AL_CSEQ_BACK_REFERENCE;

    if (sequence->backReferenceBytesRemaining[track]) {
        value = *sequence->backReferenceCursors[track]++;
        sequence->backReferenceBytesRemaining[track]--;
    } else {
        value = *sequence->trackCursors[track]++;
        if (marker == value) {
            distanceHigh = *sequence->trackCursors[track]++;
            if (marker != distanceHigh) {
                distanceLow = *sequence->trackCursors[track]++;
                count = *sequence->trackCursors[track]++;
                distance = (distanceHigh << 8) + distanceLow;
                sequence->backReferenceCursors[track] =
                    sequence->trackCursors[track] - distance - AL_CSEQ_BACK_REFERENCE_BYTES;
                sequence->backReferenceBytesRemaining[track] = count;
                value = *sequence->backReferenceCursors[track]++;
                sequence->backReferenceBytesRemaining[track]--;
            }
        }
    }
    return value;
}

static u32 ReadCompressedSequenceVariableLengthValue(ALCSeq *sequence, s32 track) {
    u32 value;
    u32 byte;

    byte = ReadCompressedSequenceTrackByte(sequence, track);
    value = byte;
    if (byte & AL_CSEQ_CONTINUATION) {
        value &= AL_CSEQ_VALUE_MASK;
        do {
            byte = ReadCompressedSequenceTrackByte(sequence, track);
            value = (value << AL_CSEQ_VALUE_BITS) + (byte & AL_CSEQ_VALUE_MASK);
        } while (byte & AL_CSEQ_CONTINUATION);
    }
    return value;
}

void alCSeqNew(ALCSeq *sequence, u8 *data) {
    s32 track;
    u32 offset;

    sequence->data = (ALCSeqData *)data;
    sequence->activeTrackMask = 0;
    sequence->lastDeltaTicks = 0;
    sequence->ticks = 0;
    sequence->subtractPreviousDelta = 1;
    for (track = 0; track < AL_CSEQ_TRACK_COUNT; track++) {
        sequence->runningStatus[track] = 0;
        sequence->backReferenceCursors[track] = 0;
        sequence->backReferenceBytesRemaining[track] = 0;
        offset = sequence->data->trackOffsets[track];
        if (offset != 0) {
            sequence->activeTrackMask |= 1U << track;
            sequence->trackCursors[track] = data + offset;
            sequence->trackDeltaTicks[track] =
                ReadCompressedSequenceVariableLengthValue(sequence, track);
        } else {
            sequence->trackCursors[track] = 0;
        }
    }
    sequence->quarterNotesPerTick = (f32)(1.0 / (f64)(f32)sequence->data->ticksPerQuarterNote);
}

/* IDO inlines the decoder and emits a return stub at the provisional hook address. */
static void SkipCompressedSequenceDecodeHook(ALCSeq *sequence, ALAudioEvent *event, s32 nextTrack) {
    u32 value;
    u8 status;
    u8 type;
    u8 *cursor;
    u8 currentCount;
    u8 repeatCount;

    status = ReadCompressedSequenceTrackByte(sequence, nextTrack);
    if (status == AL_CSEQ_META) {
        type = ReadCompressedSequenceTrackByte(sequence, nextTrack);
        if (type == AL_CSEQ_TEMPO) {
            event->type = AL_TEMPO_EVT;
            event->payload.tempoEvent.status = status;
            event->payload.tempoEvent.type = type;
            event->payload.tempoEvent.tempoHigh =
                ReadCompressedSequenceTrackByte(sequence, nextTrack);
            event->payload.tempoEvent.tempoMiddle =
                ReadCompressedSequenceTrackByte(sequence, nextTrack);
            event->payload.tempoEvent.tempoLow =
                ReadCompressedSequenceTrackByte(sequence, nextTrack);
            sequence->runningStatus[nextTrack] = 0;
        } else if (type == AL_CSEQ_TRACK_END) {
            sequence->activeTrackMask ^= 1 << nextTrack;
            if (sequence->activeTrackMask) {
                event->type = AL_TRACK_END;
            } else {
                event->type = AL_SEQ_END_EVT;
            }
        } else if (type == AL_CSEQ_LOOP_START) {
            ReadCompressedSequenceTrackByte(sequence, nextTrack);
            ReadCompressedSequenceTrackByte(sequence, nextTrack);
            sequence->runningStatus[nextTrack] = 0;
            event->type = AL_CSP_LOOPSTART;
        } else if (type == AL_CSEQ_LOOP_END) {
            cursor = sequence->trackCursors[nextTrack];
            currentCount = cursor[1];
            repeatCount = *cursor++;
            if (currentCount == 0) {
                *cursor = repeatCount;
                sequence->trackCursors[nextTrack] = cursor + AL_CSEQ_LOOP_TAIL_BYTES;
            } else {
                if (currentCount != AL_CSEQ_LOOP_FOREVER) {
                    *cursor = currentCount - 1;
                }
                value = (u32)cursor[1] << 24;
                value += cursor[2] << 16;
                value += cursor[3] << 8;
                value += cursor[4];
                cursor += AL_CSEQ_LOOP_TAIL_BYTES;
                sequence->trackCursors[nextTrack] = cursor - value;
            }
            sequence->runningStatus[nextTrack] = 0;
            event->type = AL_CSP_LOOPEND;
        }
    } else {
        event->type = AL_SEQ_MIDI_EVT;
        if (status & AL_CSEQ_CONTINUATION) {
            event->payload.midiEvent.status = status;
            event->payload.midiEvent.data1 = ReadCompressedSequenceTrackByte(sequence, nextTrack);
            sequence->runningStatus[nextTrack] = status;
        } else {
            event->payload.midiEvent.status = sequence->runningStatus[nextTrack];
            event->payload.midiEvent.data1 = status;
        }
        value = event->payload.midiEvent.status;
        type = value & AL_MIDI_StatusMask;
        if (type != AL_MIDI_ProgramChange && type != AL_MIDI_ChannelPressure) {
            event->payload.midiEvent.data2 = ReadCompressedSequenceTrackByte(sequence, nextTrack);
            if ((event->payload.midiEvent.status & AL_MIDI_StatusMask) == AL_MIDI_NoteOn) {
                event->payload.midiEvent.durationTicks =
                    ReadCompressedSequenceVariableLengthValue(sequence, nextTrack);
            }
        } else {
            event->payload.midiEvent.data2 = 0;
        }
    }
}

void alCSeqNextEvent(ALCSeq *sequence, ALAudioEvent *event) {
    s32 track;
    u32 delta;
    s32 nextTrack;
    u32 previousDelta;

    delta = (u32)-1;
    previousDelta = sequence->lastDeltaTicks;
    for (track = 0; track < AL_CSEQ_TRACK_COUNT; track++) {
        if ((sequence->activeTrackMask >> track) & 1) {
            if (sequence->subtractPreviousDelta) {
                sequence->trackDeltaTicks[track] -= previousDelta;
            }
            if (sequence->trackDeltaTicks[track] < delta) {
                delta = sequence->trackDeltaTicks[track];
                nextTrack = track;
            }
        }
    }
    SkipCompressedSequenceDecodeHook(sequence, event, nextTrack);
    event->payload.midiEvent.deltaTicks = delta;
    sequence->lastDeltaTicks = delta;
    sequence->ticks += delta;
    if (event->type != AL_TRACK_END) {
        sequence->trackDeltaTicks[nextTrack] +=
            ReadCompressedSequenceVariableLengthValue(sequence, nextTrack);
    }
    sequence->subtractPreviousDelta = 1;
}
