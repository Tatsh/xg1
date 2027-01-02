#ifndef XG1_AUDIO_H
#define XG1_AUDIO_H

/**
 * @file
 * Types, constants, and routines of the libultra audio library: sequence and bank data, event
 * queues, MIDI and sound players, filters, effects, and the synthesiser driver.
 */

#include "abi.h"

/** Cartridge location of one sequence in a sequence file. */
typedef struct {
    u32 romAddress; /*!< Sequence offset in the file, made absolute by alSeqFileNew. */
    u32 length;     /*!< Sequence length in bytes. */
} ALSeqData;

/* The trailing array requires four header bytes plus eight bytes per sequence on N64. */
/** Sequence-file header followed by one ALSeqData record per sequence. */
typedef struct {
    u16 revision;           /*!< Format revision from the file, at 0x0; no routine reads it. */
    s16 sequenceCount;      /*!< Number of trailing sequence records. */
    ALSeqData sequences[1]; /*!< Variable-length sequence table, beginning at 0x4. */
} ALSeqFile;

/** Add a cartridge base address to the offset of every sequence in a sequence file.
 * @param file Writable sequence file with sequenceCount readable records.
 * @param romBase Cartridge address of the start of the file.
 * @ghidraAddress USA: 0x80080218
 */
void alSeqFileNew(ALSeqFile *file, u32 romBase);

/** Node of a doubly linked list; a list head is a node whose next member is the first entry. */
typedef struct ALLink {
    struct ALLink *next;     /*!< Following node, or null at the end of the list. */
    struct ALLink *previous; /*!< Preceding node, or null for a list head. */
} ALLink;

/** Insert a node directly after another node.
 * @param link Node to insert; its previous links are overwritten.
 * @param after Node or list head after which link is inserted.
 * @ghidraAddress USA: 0x80080290
 */
void alLink(ALLink *link, ALLink *after);

/** Remove a node from its list by joining its neighbours. The node's links are unchanged.
 * @param link Node to remove.
 * @ghidraAddress USA: 0x80080260
 */
void alUnlink(ALLink *link);

/** Track limit of the compressed sequence format. */
enum {
    AL_CSEQ_TRACK_COUNT = 16 /*!< Tracks in a compressed sequence, one per MIDI channel. */
};

/** Microseconds-per-second factor that alSeqSecToTicks applies to seconds.
 * @ghidraAddress USA: 0x8004ce48
 */
extern const f64 g_dMidiMicrosecondsPerSecondToTicks;

/** Double-precision microseconds in a second for standard MIDI timing.
 * @ghidraAddress USA: 0x8004ce50
 */
extern const f64 g_dMidiMicrosecondsPerSecondToSeconds;

/** Microseconds-per-second factor that alCSeqSecToTicks applies to seconds.
 * @ghidraAddress USA: 0x8004c9b8
 */
extern const f64 g_dCompressedSequenceMicrosecondsPerSecondToTicks;

/** Double-precision microseconds in a second for compressed-sequence timing.
 * @ghidraAddress USA: 0x8004c9c0
 */
extern const f64 g_dCompressedSequenceMicrosecondsPerSecondToSeconds;

/** Header of compressed sequence data. */
typedef struct {
    u32 trackOffsets[AL_CSEQ_TRACK_COUNT]; /*!< Track offsets from the header; zero is unused. */
    u32 ticksPerQuarterNote;               /*!< Tick division of the sequence. */
} ALCSeqData;

/** Playback position and decoder state of a compressed sequence. */
typedef struct {
    ALCSeqData *data;          /*!< Header of the sequence data. */
    u32 activeTrackMask;       /*!< Bit per track that has not decoded its end event. */
    f32 quarterNotesPerTick;   /*!< Reciprocal of the tick division. */
    u32 ticks;                 /*!< Total ticks consumed by decoded events. */
    u32 lastDeltaTicks;        /*!< Delta of the last decoded event. */
    s32 subtractPreviousDelta; /*!< Non-zero when lastDeltaTicks is still to be subtracted. */
    u8 *trackCursors[AL_CSEQ_TRACK_COUNT];         /*!< Next encoded byte of each track. */
    u8 *backReferenceCursors[AL_CSEQ_TRACK_COUNT]; /*!< Next byte of each active back reference. */
    u8 backReferenceBytesRemaining[AL_CSEQ_TRACK_COUNT]; /*!< Bytes remaining in each back
                                                            reference. */
    u8 runningStatus[AL_CSEQ_TRACK_COUNT];               /*!< Running MIDI status of each track. */
    u32 trackDeltaTicks[AL_CSEQ_TRACK_COUNT]; /*!< Ticks until the next event of each track. */
} ALCSeq;

/** Convert seconds to compressed-sequence ticks at a tempo.
 * @param sequence Sequence supplying the tick division of its data.
 * @param seconds Time in seconds.
 * @param tempo Microseconds per quarter note; must be nonzero.
 * @return Seconds times one million times the tick division divided by the tempo, truncated.
 * @ghidraAddress USA: 0x80080b44
 */
u32 alCSeqSecToTicks(ALCSeq *sequence, f32 seconds, u32 tempo);

/** Convert compressed-sequence ticks and tempo to seconds.
 * @param sequence Readable sequence data with nonzero ticks per quarter note.
 * @param ticks Signed sequence tick count.
 * @param tempo Unsigned microseconds per quarter note.
 * @return Elapsed seconds rounded to a single-precision result.
 * @pre sequence and sequence->data are valid; ticks per quarter note is nonzero.
 * @ghidraAddress USA: 0x80080c40
 */
f32 alCSeqTicksToSec(ALCSeq *sequence, s32 ticks, u32 tempo);

/** Saved playback position of a compressed sequence. */
typedef struct {
    u32 activeTrackMask;                                 /*!< Saved ALCSeq::activeTrackMask. */
    s32 ticks;                                           /*!< Saved ALCSeq::ticks. */
    u32 lastDeltaTicks;                                  /*!< Saved ALCSeq::lastDeltaTicks. */
    u8 *trackCursors[AL_CSEQ_TRACK_COUNT];               /*!< Saved ALCSeq::trackCursors. */
    u8 *backReferenceCursors[AL_CSEQ_TRACK_COUNT];       /*!< Saved ALCSeq::backReferenceCursors. */
    u8 backReferenceBytesRemaining[AL_CSEQ_TRACK_COUNT]; /*!< Saved back-reference counts. */
    u8 runningStatus[AL_CSEQ_TRACK_COUNT];               /*!< Saved ALCSeq::runningStatus. */
    u32 trackDeltaTicks[AL_CSEQ_TRACK_COUNT];            /*!< Saved ALCSeq::trackDeltaTicks. */
} ALCSeqMarker;

/** Copy the playback position of a compressed sequence into a marker.
 * @param sequence Sequence to read.
 * @param marker Receives the track mask, ticks, last delta, and every per-track field.
 * @ghidraAddress USA: 0x80080360
 */
void alCSeqGetLoc(ALCSeq *sequence, ALCSeqMarker *marker);

/** Restore the playback position of a compressed sequence from a marker.
 * @param sequence Sequence to update.
 * @param marker Position previously filled by alCSeqGetLoc or alCSeqNewMarker.
 * @ghidraAddress USA: 0x80080400
 */
void alCSeqSetLoc(ALCSeq *sequence, ALCSeqMarker *marker);

/** Find a compressed-sequence marker at or immediately before a target tick.
 * Reinitialise a temporary sequence from the input's data, then copy its current
 * playback position before each decoded event. Stop after the sequence-end event
 * or when the temporary sequence arrives at the target tick. The input sequence's
 * playback position is not changed.
 * @param sequence Sequence whose compressed data starts the temporary scan.
 * @param marker Receives the last position before a decoded event.
 * @param targetTicks Unsigned target tick count.
 * @pre The data and every decoded track event remain readable for the scan.
 * The marker does not overlap the temporary sequence or event storage.
 * @ghidraAddress USA: 0x800809d0
 */
void alCSeqNewMarker(ALCSeq *sequence, ALCSeqMarker *marker, u32 targetTicks);

/** Standard MIDI sequence cursor and timing state. */
typedef struct {
    u8 *base;                /*!< Start of the standard MIDI sequence data. */
    u8 *trackStart;          /*!< First event after the sequence header. */
    u8 *location;            /*!< Cursor for the next event in the track. */
    s32 ticks;               /*!< Total ticks consumed from the track. */
    s32 byteLength;          /*!< Sequence data length in bytes. */
    f32 quarterNotesPerTick; /*!< Quarter-note fraction represented by one tick. */
    s16 division;            /*!< MIDI ticks per quarter note. */
    s16 lastStatus;          /*!< Running MIDI status for the next event. */
} ALSeq;

/** Initialise a standard MIDI sequence from one format-zero track.
 * Unsupported headers, formats, track counts, and SMPTE division values stop the
 * cursor at the first rejected field. No error code is returned.
 * @param sequence Writable sequence state.
 * @param data Readable MIDI bytes with at least the header and track chunks.
 * @param byteLength Available byte count stored in the sequence state.
 * @ghidraAddress USA: 0x80084478
 */
void alSeqNew(ALSeq *sequence, u8 *data, s32 byteLength);

/** Convert seconds to standard MIDI ticks at a tempo.
 * @param sequence Sequence supplying its tick division.
 * @param seconds Time in seconds.
 * @param tempo Microseconds per quarter note; must be nonzero.
 * @return Seconds times one million times the division divided by the tempo, truncated.
 * @ghidraAddress USA: 0x80084268
 */
u32 alSeqSecToTicks(ALSeq *sequence, f32 seconds, u32 tempo);

/** Convert standard MIDI ticks to elapsed seconds at a given tempo.
 * @param sequence Readable sequence with a nonzero tick division.
 * @param ticks Signed number of sequence ticks.
 * @param tempo Unsigned microseconds per quarter note.
 * @return Elapsed seconds rounded to single precision.
 * @pre sequence is valid and its division is nonzero.
 * @ghidraAddress USA: 0x8008434c
 */
f32 alSeqTicksToSec(ALSeq *sequence, s32 ticks, u32 tempo);

/** Playback location captured at a standard-sequence event boundary. */
typedef struct {
    u8 *location;       /*!< Saved track cursor at the selected event boundary. */
    s32 ticks;          /*!< Ticks elapsed before the selected event. */
    s32 nextEventTicks; /*!< Tick count after decoding the selected event. */
    s16 lastStatus;     /*!< Running MIDI status at the saved cursor. */
} ALSeqMarker;

/** Find the standard-sequence event boundary at or before a target tick.
 * Scan from the first track event, then restore the input sequence's cursor,
 * tick count, and running status. A zero target selects the track start.
 * @param sequence Readable standard sequence, temporarily advanced during the scan.
 * @param marker Receives the selected cursor and tick state.
 * @param targetTicks Unsigned target tick count.
 * @pre The sequence stream includes all events consumed by the scan.
 * @ghidraAddress USA: 0x80084148
 */
void alSeqNewMarker(ALSeq *sequence, ALSeqMarker *marker, u32 targetTicks);

/** Bank of instruments. */
typedef struct ALBank ALBank;
/** Virtual voice that a player allocates from the synthesiser. */
typedef struct ALVoice ALVoice;
/** Voice of a MIDI sequence player. */
typedef struct ALSequenceVoice ALSequenceVoice;
/** Synthesiser voice with its load, resample, and envelope-mix filters. */
typedef struct ALPhysicalVoice ALPhysicalVoice;
/** Wave descriptor, defined in wavetable.h. */
typedef struct ALWaveTable ALWaveTable;
/** Sound of an instrument. */
typedef struct ALSound ALSound;
/** Playback state of one sound-player slot. */
typedef struct ALSoundState ALSoundState;
/** Synthesiser driver. */
typedef struct ALSynth ALSynth;
/** Volume envelope of a sound. */
typedef struct ALEnvelope ALEnvelope;
/** Key and velocity range of a sound. */
typedef struct ALKeyMap ALKeyMap;

/** Attack, decay, and release envelope of a sound. */
struct ALEnvelope {
    s32 attackTime;  /*!< Attack ramp in microseconds. */
    s32 decayTime;   /*!< Decay ramp in microseconds; -1 suppresses decay in the sound player. */
    s32 releaseTime; /*!< Release ramp in microseconds. */
    u8 attackVolume; /*!< Volume at the end of the attack, 0 through 127. */
    u8 decayVolume;  /*!< Volume at the end of the decay, 0 through 127. */
};

/** Range of keys and velocities that selects a sound, and its pitch reference. */
struct ALKeyMap {
    u8 velocityMin; /*!< Lowest velocity of the range. */
    u8 velocityMax; /*!< Highest velocity of the range. */
    u8 keyMin;      /*!< Lowest key of the range. */
    u8 keyMax;      /*!< Highest key of the range. */
    u8 keyBase;     /*!< Key played at the wave's recorded pitch. */
    s8 detune;      /*!< Pitch offset in cents added to the key offset. */
};

/** Sound of an instrument or of the sound player. */
struct ALSound {
    ALEnvelope *envelope;   /*!< Volume envelope, relocated by alBnkfNew. */
    ALKeyMap *keyMap;       /*!< Key and velocity range, relocated by alBnkfNew. */
    ALWaveTable *waveTable; /*!< Wave to play, relocated by alBnkfNew. */
    u8 pan;                 /*!< Pan offset, with 64 as centre. */
    u8 volume;              /*!< Sound volume, 0 through 127. */
    u8 flags;               /*!< AL_BANK_POINTERS_PATCHED once relocated. */
};

/* The trailing sound array requires sixteen header bytes plus four bytes per sound on N64. */
/** Instrument with its default channel settings, oscillators, and sounds. */
typedef struct {
    u8 volume;          /*!< Channel volume applied by a program change, 0 through 127. */
    u8 pan;             /*!< Channel pan applied by a program change. */
    u8 priority;        /*!< Channel voice priority applied by a program change. */
    u8 flags;           /*!< AL_BANK_POINTERS_PATCHED once relocated. */
    u8 tremoloType;     /*!< Tremolo oscillator type; zero disables tremolo. */
    u8 tremoloRate;     /*!< Tremolo rate passed to the oscillator initialiser. */
    u8 tremoloDepth;    /*!< Tremolo depth passed to the oscillator initialiser. */
    u8 tremoloDelay;    /*!< Tremolo delay passed to the oscillator initialiser. */
    u8 vibratoType;     /*!< Vibrato oscillator type; zero disables vibrato. */
    u8 vibratoRate;     /*!< Vibrato rate passed to the oscillator initialiser. */
    u8 vibratoDepth;    /*!< Vibrato depth passed to the oscillator initialiser. */
    u8 vibratoDelay;    /*!< Vibrato delay passed to the oscillator initialiser. */
    s16 pitchBendRange; /*!< Full pitch-bend range in cents. */
    s16 soundCount;     /*!< Number of trailing sound pointers. */
    ALSound *sounds[1]; /*!< Sounds ordered by key map for the binary search of a note. */
} ALInstrument;

/* The trailing instrument array requires twelve header bytes plus four bytes per program on N64. */
/** Bank of instruments indexed by MIDI program, with an optional percussion instrument. */
struct ALBank {
    s16 instrumentCount;          /*!< Number of trailing instrument pointers. */
    u8 flags;                     /*!< AL_BANK_POINTERS_PATCHED once relocated. */
    s32 sampleRate;               /*!< Sample rate from the bank, at 0x4; no routine reads it. */
    ALInstrument *percussion;     /*!< Instrument of the percussion channel, or null. */
    ALInstrument *instruments[1]; /*!< Instruments by program; an entry may be null. */
};

/** MIDI channel assignment of the sequence players. */
enum {
    AL_MIDI_PERCUSSION_CHANNEL = 9 /*!< Channel that receives the bank's percussion instrument. */
};

/** Settings of one MIDI channel of a sequence player. */
typedef struct {
    ALInstrument *instrument; /*!< Instrument selected by the last program change. */
    s16 pitchBendRange;       /*!< Full pitch-bend range in cents. */
    u8 effectId;   /*!< Set to AL_FX_NONE by __resetPerfChanState, at 0x6; no routine reads it. */
    u8 pan;        /*!< Channel pan, 0 through 127. */
    u8 priority;   /*!< Voice priority for new notes. */
    u8 volume;     /*!< Channel volume, 0 through 127. */
    u8 effectMix;  /*!< Effect mix for new notes, 0 through 127. */
    u8 sustain;    /*!< Last sustain controller value. */
    f32 pitchBend; /*!< Pitch ratio of the current pitch bend. */
} ALChanState;

/** MIDI channel message with its delta time. */
typedef struct {
    u32 deltaTicks;    /*!< Ticks since the previous event. */
    u8 status;         /*!< MIDI status byte, after running status is applied. */
    u8 data1;          /*!< First data byte. */
    u8 data2;          /*!< Second data byte, or zero for a one-byte message. */
    u32 durationTicks; /*!< Note duration of a compressed-sequence note-on, in ticks. */
} ALSequenceMidiPayload;

/** MIDI meta-event with the three tempo bytes. */
typedef struct {
    u32 deltaTicks; /*!< Ticks since the previous event. */
    u8 status;      /*!< Meta-event status byte, 0xff. */
    u8 type;        /*!< Meta-event type. */
    u8 length;      /*!< Meta-event length byte, read from standard sequences only. */
    u8 tempoHigh;   /*!< High byte of the tempo in microseconds per quarter note. */
    u8 tempoMiddle; /*!< Middle byte of the tempo. */
    u8 tempoLow;    /*!< Low byte of the tempo. */
} ALSequenceTempoPayload;

/** Envelope ramp of a sequence voice. */
typedef struct {
    ALVoice *voice;       /*!< Voice to ramp. */
    s32 rampMicroseconds; /*!< Ramp duration in microseconds. */
    u8 volume;            /*!< Envelope volume at the end of the ramp. */
} ALSequenceVoiceRampPayload;

/** Tremolo or vibrato oscillator update of a sequence voice. */
typedef struct {
    ALSequenceVoice *voice; /*!< Voice that the oscillator modulates. */
    void *state;            /*!< Oscillator state returned by the initialiser callback. */
    u8 channel;             /*!< MIDI channel of a vibrato voice. */
} ALSequenceOscillatorPayload;

/** Channel priority change of a sequence player. */
typedef struct {
    u8 channel;  /*!< MIDI channel. */
    u8 priority; /*!< New voice priority of the channel. */
} ALSequenceChannelPriorityPayload;

/** Loop interval of a standard sequence player. */
typedef struct {
    ALSeqMarker *start; /*!< Position restored at each loop. */
    ALSeqMarker *end;   /*!< Position whose next event triggers the loop. */
    s32 count;          /*!< Loops remaining, or AL_LOOP_FOREVER. */
} ALSequenceLoopPayload;

/** Value of a sound-player event. */
typedef union {
    f32 pitch;    /*!< Pitch ratio of AL_SOUND_PITCH_EVT. */
    s16 volume;   /*!< Volume of AL_SOUND_VOLUME_EVT. */
    u8 pan;       /*!< Pan of AL_SOUND_PAN_EVT. */
    u8 effectMix; /*!< Effect mix of AL_SOUND_EFFECT_MIX_EVT. */
} ALSoundEventValue;

/** Sound-player event target and value. */
typedef struct {
    ALSoundState *state;     /*!< Sound slot that the event changes. */
    ALSoundEventValue value; /*!< Value for the event type. */
} ALSoundEventPayload;

/** Payload of an audio event, selected by ALAudioEvent::type. */
typedef union {
    ALSequenceMidiPayload midiEvent;                  /*!< MIDI channel message. */
    ALSequenceTempoPayload tempoEvent;                /*!< Tempo or end-of-track meta-event. */
    ALSequenceVoiceRampPayload voiceRamp;             /*!< Envelope ramp. */
    ALSequenceOscillatorPayload oscillator;           /*!< Oscillator update. */
    ALSequenceChannelPriorityPayload channelPriority; /*!< Channel priority change. */
    ALSequenceLoopPayload loop;                       /*!< Standard-sequence loop. */
    ALBank *bank;                                     /*!< Bank of AL_SEQP_BANK_EVT. */
    ALCSeq *sequence;          /*!< Compressed sequence of AL_SEQP_SEQ_EVT. */
    ALSeq *standardSequence;   /*!< Standard sequence of AL_SEQP_SEQ_EVT. */
    ALVoice *noteEndVoice;     /*!< Voice of AL_NOTE_END_EVT. */
    s16 volume;                /*!< Player volume of AL_SEQP_VOL_EVT. */
    ALSoundEventPayload sound; /*!< Sound-player event. */
} ALAudioEventPayload;

/** Event of a player event queue. */
typedef struct {
    s16 type;                    /*!< Event type from the AL_*_EVT enumerations. */
    ALAudioEventPayload payload; /*!< Data for the event type. */
} ALAudioEvent;

/** Queue node of an audio event. */
typedef struct {
    ALLink node;        /*!< Link in the free or allocated list. */
    s32 delta;          /*!< Microseconds after the preceding allocated event. */
    ALAudioEvent event; /*!< Copied event. */
} ALEventListItem;

/** Audio event queue sentinel values. */
enum {
    AL_EVENT_QUEUE_EMPTY = -1,             /*!< No queued event was available. */
    AL_EVENT_QUEUE_TAIL_DELAY = 0x7fffffff /*!< Append after all queued events. */
};

/** Event types of the sequence players and sequence decoders. */
enum {
    AL_SEQ_REF_EVT = 0,        /*!< Decode and dispatch the next event of the bound sequence. */
    AL_SEQ_MIDI_EVT = 1,       /*!< MIDI channel message decoded from a sequence. */
    AL_SEQP_MIDI_EVT = 2,      /*!< MIDI channel message posted to a player. */
    AL_TEMPO_EVT = 3,          /*!< Tempo meta-event decoded from a sequence. */
    AL_SEQ_END_EVT = 4,        /*!< End of a sequence. */
    AL_NOTE_END_EVT = 5,       /*!< Stop and free a voice after its release. */
    AL_SEQP_ENV_EVT = 6,       /*!< Start the decay ramp of a voice. */
    AL_SEQP_META_EVT = 7,      /*!< Meta-event posted to a player. */
    AL_SEQP_API_EVT = 9,       /*!< Player heartbeat, reposted every frameMicroseconds. */
    AL_SEQP_VOL_EVT = 10,      /*!< Set the player volume. */
    AL_SEQP_LOOP_EVT = 11,     /*!< Set the loop of a standard sequence player. */
    AL_SEQP_PRIORITY_EVT = 12, /*!< Set the voice priority of a channel. */
    AL_SEQP_SEQ_EVT = 13,      /*!< Bind a sequence to the player. */
    AL_SEQP_BANK_EVT = 14,     /*!< Bind a bank to the player. */
    AL_SEQP_PLAY_EVT = 15,     /*!< Start playback. */
    AL_SEQP_STOP_EVT = 16,     /*!< Free every voice of a stopping player. */
    AL_SEQP_STOPPING_EVT = 17, /*!< Release every voice and schedule the stop event. */
    AL_TRACK_END = 18,         /*!< End of one compressed-sequence track. */
    AL_CSP_LOOPSTART = 19,     /*!< Loop-start marker of a compressed sequence. */
    AL_CSP_LOOPEND = 20,       /*!< Loop-end marker of a compressed sequence. */
    AL_CSP_NOTEOFF_EVT = 21,   /*!< Note-off scheduled from a compressed note duration. */
    AL_TREM_OSC_EVT = 22,      /*!< Tremolo oscillator update. */
    AL_VIB_OSC_EVT = 23        /*!< Vibrato oscillator update. */
};

/** MIDI status masks, commands, and controller numbers. */
enum {
    AL_MIDI_ChannelMask = 0x0f,     /*!< Channel bits of a status byte. */
    AL_MIDI_StatusMask = 0xf0,      /*!< Command bits of a status byte. */
    AL_MIDI_NoteOff = 0x80,         /*!< Note-off command. */
    AL_MIDI_NoteOn = 0x90,          /*!< Note-on command; zero velocity acts as note-off. */
    AL_MIDI_PolyKeyPressure = 0xa0, /*!< Polyphonic key-pressure command. */
    AL_MIDI_ControlChange = 0xb0,   /*!< Control-change command. */
    AL_MIDI_ProgramChange = 0xc0,   /*!< Program-change command, with one data byte. */
    AL_MIDI_ChannelPressure = 0xd0, /*!< Channel-pressure command, with one data byte. */
    AL_MIDI_PitchBendChange = 0xe0, /*!< Pitch-bend command. */
    AL_MIDI_VOLUME_CTRL = 7,        /*!< Channel-volume controller. */
    AL_MIDI_PAN_CTRL = 10,          /*!< Channel-pan controller. */
    AL_MIDI_PRIORITY_CTRL = 16,     /*!< Channel-priority controller. */
    AL_MIDI_FX_CTRL_0 = 20,         /*!< Effect controller 0, ignored by the players. */
    AL_MIDI_FX_CTRL_1 = 21,         /*!< Effect controller 1, ignored by the players. */
    AL_MIDI_FX_CTRL_2 = 22,         /*!< Effect controller 2, ignored by the players. */
    AL_MIDI_FX_CTRL_3 = 23,         /*!< Effect controller 3, ignored by the players. */
    AL_MIDI_FX_CTRL_4 = 24,         /*!< Effect controller 4, ignored by the players. */
    AL_MIDI_FX_CTRL_5 = 25,         /*!< Effect controller 5, ignored by the players. */
    AL_MIDI_FX_CTRL_6 = 26,         /*!< Effect controller 6, ignored by the players. */
    AL_MIDI_FX_CTRL_7 = 27,         /*!< Effect controller 7, ignored by the players. */
    AL_MIDI_SUSTAIN_CTRL = 64,      /*!< Sustain-pedal controller. */
    AL_MIDI_FX1_CTRL = 91,          /*!< Effect-mix controller. */
    AL_MIDI_FX3_CTRL = 93           /*!< Effect controller 93, ignored by the players. */
};

/** Event types posted to the sound player. */
enum {
    AL_SOUND_PLAY_EVT = 0,      /*!< Start a stopped sound. */
    AL_SOUND_STOP_EVT = 1,      /*!< Release a playing sound. */
    AL_SOUND_PAN_EVT = 2,       /*!< Set the pan of a sound. */
    AL_SOUND_VOLUME_EVT = 3,    /*!< Set the volume of a sound. */
    AL_SOUND_PITCH_EVT = 4,     /*!< Set the pitch ratio of a sound. */
    AL_SOUND_EFFECT_MIX_EVT = 8 /*!< Set the effect mix of a sound. */
};

/** Event queue ordered by delay, with a fixed pool of nodes. */
typedef struct {
    ALLink freeList;  /*!< Head of the unused nodes. */
    ALLink allocList; /*!< Head of the queued nodes, in time order. */
    s32 eventCount;   /*!< Cleared by alEvtqNew, at 0x10; no other routine reads or writes it. */
} ALEventQueue;

/** Initialise an empty event queue and link every supplied node into its free list.
 * @param queue Writable queue.
 * @param items Array of itemCount nodes.
 * @param itemCount Number of nodes.
 * @ghidraAddress USA: 0x8008112c
 */
void alEvtqNew(ALEventQueue *queue, ALEventListItem *items, s32 itemCount);

/** Remove the first queued event while interrupts are masked.
 * @param queue Queue to read.
 * @param event Receives the event, or type AL_EVENT_QUEUE_EMPTY when the queue is empty.
 * @return Delay of the event in microseconds after the preceding event, or zero when empty.
 * @ghidraAddress USA: 0x800810a0
 */
s32 alEvtqNextEvent(ALEventQueue *queue, ALAudioEvent *event);

/** Copy bytes in ascending order.
 * @param source First byte to read.
 * @param destination First byte to write.
 * @param length Number of bytes; a count of zero or less does not copy.
 * @ghidraAddress USA: 0x800811a0
 */
void alCopy(void *source, void *destination, s32 length);

/** Player callback that the synthesiser invokes at the player's sample time.
 * @param player Client data of the player.
 * @return Microseconds until the next invocation.
 */
typedef s32 ALPlayerVoiceHandler(void *player);

/** Client of the synthesiser, linked into ALSynth::head. */
typedef struct ALPlayer {
    struct ALPlayer *next;         /*!< Following player. */
    void *clientData;              /*!< Argument of handler. */
    ALPlayerVoiceHandler *handler; /*!< Callback invoked at sampleTime. */
    s32 callbackMicroseconds; /*!< Signed word at 0xc; no recovered routine reads or writes it. */
    s32 sampleTime;           /*!< Synthesiser sample count at which handler is next invoked. */
} ALPlayer;

/** Start a tremolo or vibrato oscillator for a sequence voice.
 * @param state Receives the oscillator state passed to the update and stop callbacks.
 * @param initialValue Writable initial value, 127 for a tremolo volume or 1 for a vibrato ratio.
 * @param type Oscillator type from the instrument.
 * @param rate Oscillator rate from the instrument.
 * @param depth Oscillator depth from the instrument.
 * @param delay Oscillator delay from the instrument.
 * @return Microseconds until the first update, or zero to run without an oscillator.
 */
typedef s32
ALSequenceOscillatorInit(void **state, f32 *initialValue, u8 type, u8 rate, u8 depth, u8 delay);
/** Advance an oscillator.
 * @param state Oscillator state from the initialiser.
 * @param value Receives the new tremolo volume or vibrato ratio.
 * @return Microseconds until the next update.
 */
typedef s32 ALSequenceOscillatorUpdate(void *state, f32 *value);
/** Release an oscillator when its voice ends.
 * @param state Oscillator state from the initialiser.
 */
typedef void ALSequenceOscillatorStop(void *state);

/** Standard MIDI sequence player. */
typedef struct {
    ALPlayer player;           /*!< Synthesiser client record. */
    ALSynth *synthesizer;      /*!< Synthesiser that provides the voices. */
    ALSeq *sequence;           /*!< Bound sequence, or null. */
    s32 currentMicroseconds;   /*!< Player time, advanced by every handled delay. */
    ALBank *bank;              /*!< Bound bank, or null. */
    s32 microsecondsPerTick;   /*!< Tick length from the current tempo. */
    s32 nextDeltaMicroseconds; /*!< Delay of nextEvent. */
    s32 state;                 /*!< AL_STOPPED, AL_PLAYING, or AL_STOPPING. */
    u16 channelMask; /*!< Set to 0xff by alSeqpNew, at 0x30; no recovered routine reads it. */
    s16 volume;      /*!< Player volume, initially 0x7fff. */
    u8 channelCount; /*!< Number of entries in channels. */
    u8 debugFlags;   /*!< Copied from the configuration, at 0x35; no routine reads it. */
    ALAudioEvent nextEvent;                       /*!< Event to handle at the next callback. */
    ALEventQueue eventQueue;                      /*!< Pending events. */
    s32 frameMicroseconds;                        /*!< Heartbeat period, 16000 microseconds. */
    ALChanState *channels;                        /*!< Settings of each MIDI channel. */
    ALSequenceVoice *activeVoiceHead;             /*!< First sounding voice. */
    ALSequenceVoice *activeVoiceTail;             /*!< Last sounding voice. */
    ALSequenceVoice *freeVoices;                  /*!< Unused voices. */
    ALSequenceOscillatorInit *initOscillator;     /*!< Oscillator initialiser, or null. */
    ALSequenceOscillatorUpdate *updateOscillator; /*!< Oscillator update callback. */
    ALSequenceOscillatorStop *stopOscillator;     /*!< Oscillator release callback. */
    ALSeqMarker *loopStart;                       /*!< Position restored at each loop. */
    ALSeqMarker *loopEnd; /*!< Position whose next event triggers the loop. */
    s32 loopCount;        /*!< Loops remaining, AL_LOOP_FOREVER, or zero for no loop. */
} ALSeqPlayer;

/** Compressed MIDI sequence player, with the same prefix as ALSeqPlayer. */
typedef struct {
    ALPlayer player;           /*!< Synthesiser client record. */
    ALSynth *synthesizer;      /*!< Synthesiser that provides the voices. */
    ALCSeq *sequence;          /*!< Bound sequence, or null. */
    s32 currentMicroseconds;   /*!< Player time, advanced by every handled delay. */
    ALBank *bank;              /*!< Bound bank, or null. */
    s32 microsecondsPerTick;   /*!< Tick length from the current tempo. */
    s32 nextDeltaMicroseconds; /*!< Delay of nextEvent. */
    s32 state;                 /*!< AL_STOPPED, AL_PLAYING, or AL_STOPPING. */
    u16 channelMask;        /*!< Set to 0xff by alCSPNew, at 0x30; no recovered routine reads it. */
    s16 volume;             /*!< Player volume, initially 0x7fff. */
    u8 channelCount;        /*!< Number of entries in channels. */
    u8 debugFlags;          /*!< Byte at 0x35; no recovered routine reads or writes it. */
    ALAudioEvent nextEvent; /*!< Event to handle at the next callback. */
    ALEventQueue eventQueue;                      /*!< Pending events. */
    s32 frameMicroseconds;                        /*!< Heartbeat period, 16000 microseconds. */
    ALChanState *channels;                        /*!< Settings of each MIDI channel. */
    ALSequenceVoice *activeVoiceHead;             /*!< First sounding voice. */
    ALSequenceVoice *activeVoiceTail;             /*!< Last sounding voice. */
    ALSequenceVoice *freeVoices;                  /*!< Unused voices. */
    ALSequenceOscillatorInit *initOscillator;     /*!< Oscillator initialiser, or null. */
    ALSequenceOscillatorUpdate *updateOscillator; /*!< Oscillator update callback. */
    ALSequenceOscillatorStop *stopOscillator;     /*!< Oscillator release callback. */
} ALCSPlayer;

/** Insert an audio event into the delta-time queue while interrupts are masked.
 * Takes one node from the free list, copies the complete event, and adjusts the following
 * node's delta when inserting before it. The tail sentinel appends with zero delta.
 * If the free list is empty, the event is silently dropped.
 * @param queue Writable queue with linked free and allocated lists.
 * @param event Readable complete event to copy into a free node.
 * @param delayMicroseconds Signed insertion delay, or the queue-tail sentinel.
 * @pre Queue links and their delta times are valid; another thread does not mutate the
 * queue outside the interrupt mask.
 * @ghidraAddress USA: 0x80080f7c
 */
void alEvtqPostEvent(ALEventQueue *queue, ALAudioEvent *event, s32 delayMicroseconds);

/** Return every queued event to the free list while interrupts are masked.
 * @param queue Queue to empty.
 * @ghidraAddress USA: 0x80080f0c
 */
void alEvtqFlush(ALEventQueue *queue);

/** Remove every queued event of one type while interrupts are masked.
 * The delay of each removed event is added to the following event.
 * @param queue Queue to filter.
 * @param type Event type to remove.
 * @ghidraAddress USA: 0x80080e60
 */
void alEvtqFlushType(ALEventQueue *queue, s16 type);

/** Post AL_SEQP_PLAY_EVT to a compressed sequence player with no delay.
 * @param player Player to start.
 * @ghidraAddress USA: 0x80080e30
 */
void alCSPPlay(ALCSPlayer *player);

/** Post AL_SEQP_STOPPING_EVT to a compressed sequence player with no delay.
 * @param player Player to stop.
 * @ghidraAddress USA: 0x80081330
 */
void alCSPStop(ALCSPlayer *player);

/** Schedule the next sequence event of a playing compressed sequence player.
 * Post AL_SEQ_REF_EVT after the earliest track delta times microsecondsPerTick.
 * The routine does not post an event when the player is not playing or no track is active.
 * @param player Player to schedule.
 * @ghidraAddress USA: 0x80081360
 */
void __CSPPostNextSeqEvent(ALCSPlayer *player);

/** Select unlimited repeats for waveform and sequence loops. */
enum {
    AL_LOOP_FOREVER = -1 /*!< All bits set when stored in a thirty-two-bit loop count. */
};

/** Schedule the next sequence event of a playing standard sequence player.
 * Post AL_SEQ_REF_EVT after the next delta times microsecondsPerTick. With a loop count,
 * restore loopStart once the next event would arrive at loopEnd's next-event tick, and
 * decrement a finite count.
 * @param player Player to schedule.
 * @ghidraAddress USA: 0x80082a70
 */
void __postNextSeqEvent(ALSeqPlayer *player);

/**
 * Peek the next standard MIDI delta without consuming it.
 * @param sequence Sequence with a readable track cursor and byte length.
 * @param deltaTicks Writable decoded delta when another event is available.
 * @return One when a delta is available, zero at or beyond the track end.
 * @pre The sequence base and cursor refer to the same readable track allocation.
 * @ghidraAddress USA: 0x800843a0
 */
s32 alSeqNextDelta(ALSeq *sequence, s32 *deltaTicks);

/** Decode the next event from a standard MIDI sequence.
 * The sequence location and elapsed ticks advance. Tempo and end-of-track meta
 * events clear running status; other meta events preserve the output event.
 * @param[in,out] sequence Writable sequence with an available encoded event.
 * @param[in,out] event Writable event; fields unused by the decoded event are preserved.
 * @pre The sequence stream includes every byte consumed by the event.
 * @ghidraAddress USA: 0x80083fc4
 */
void alSeqNextEvent(ALSeq *sequence, ALAudioEvent *event);

/**
 * Find the earliest delta among active compressed-sequence tracks.
 * Optionally subtract the last event delta from each active track, then clear that flag.
 * @param sequence Writable compressed-sequence playback state.
 * @param deltaTicks Receives the least unsigned track delta when a track is active.
 * @return One when at least one track is active; zero preserves deltaTicks.
 * @ghidraAddress USA: 0x80080cac
 */
char __alCSeqNextDelta(ALCSeq *sequence, s32 *deltaTicks);

/** Post AL_SEQP_BANK_EVT to a compressed sequence player with no delay.
 * @param player Player to update.
 * @param bank Bank to bind.
 * @ghidraAddress USA: 0x80081220
 */
void alCSPSetBank(ALCSPlayer *player, ALBank *bank);

/** Post AL_SEQP_PRIORITY_EVT to a compressed sequence player with no delay.
 * @param player Player to update.
 * @param channel MIDI channel.
 * @param priority New voice priority of the channel.
 * @ghidraAddress USA: 0x80081260
 */
void alCSPSetChlPriority(ALCSPlayer *player, u8 channel, u8 priority);

/** Post AL_SEQP_SEQ_EVT to a compressed sequence player with no delay.
 * @param player Player to update.
 * @param sequence Sequence to bind.
 * @ghidraAddress USA: 0x800812b0
 */
void alCSPSetSeq(ALCSPlayer *player, ALCSeq *sequence);

/** Post AL_SEQP_VOL_EVT to a compressed sequence player with no delay.
 * @param player Player to update.
 * @param volume New player volume.
 * @ghidraAddress USA: 0x800812f0
 */
void alCSPSetVol(ALCSPlayer *player, s16 volume);

/** Apply an instrument and its pan, volume, priority, and bend range to a channel.
 * @param player Player that provides the channels.
 * @param instrument Instrument to select.
 * @param channel Channel index.
 * @ghidraAddress USA: 0x800825f0
 */
void __setInstChanState(ALSeqPlayer *player, ALInstrument *instrument, s32 channel);

/** Reset every channel and select the bank's first non-null instrument on each.
 * With a percussion instrument, also reset the channel at index channelCount, then select the
 * percussion instrument on AL_MIDI_PERCUSSION_CHANNEL.
 * @param player Player that provides the channels.
 * @param bank Bank with at least one non-null instrument.
 * @ghidraAddress USA: 0x800826c4
 */
void __initFromBank(ALSeqPlayer *player, ALBank *bank);

/** Clear the instrument and reset the settings of every channel of a player.
 * @param player Player that provides the channels.
 * @ghidraAddress USA: 0x80083d34
 */
void __initChanState(ALSeqPlayer *player);

/** Reset a channel's effect, mix, pan, volume, priority, sustain, and bend to defaults.
 * The defaults are AL_FX_NONE, AL_DEFAULT_FXMIX, AL_PAN_CENTER, AL_VOL_FULL,
 * AL_DEFAULT_PRIORITY, zero sustain, a 200-cent bend range, and a bend ratio of one.
 * @param player Player that provides the channels.
 * @param channel Channel index.
 * @ghidraAddress USA: 0x80082644
 */
void __resetPerfChanState(ALSeqPlayer *player, s32 channel);

/** Virtual voice of a player, attached to a physical voice while it sounds. */
struct ALVoice {
    ALLink link;                    /*!< List link of the voice. */
    ALPhysicalVoice *physicalVoice; /*!< Attached physical voice, or null. */
    ALWaveTable *waveTable;         /*!< Cleared by alSynAllocVoice. */
    void *clientData; /*!< Sequence voice that embeds the voice, for a sequence player. */
    s16 state;        /*!< Cleared by alSynAllocVoice, at 0x14; no recovered routine reads it. */
    s16 priority;     /*!< Priority compared when a physical voice is stolen. */
    s16 effectBus;    /*!< Effect bus from the voice configuration; no routine reads it. */
    s16 unityPitch;   /*!< Non-zero to play the wave without resampling. */
};

/** Settings applied to a voice by alSynAllocVoice. */
typedef struct {
    s16 priority;  /*!< Voice priority. */
    s16 effectBus; /*!< Effect bus; the players pass zero. */
    u8 unityPitch; /*!< Non-zero to play the wave without resampling. */
} ALVoiceConfig;

/** Allocate and attach a physical voice, stealing a lower-priority voice if needed.
 * A stolen voice receives a volume ramp and, when an update slot remains, a stop event.
 * The outgoing virtual voice loses its physical-voice link before the new one is attached.
 * @param synthesizer Synthesiser with initialised voice lists and update storage.
 * @param voice Virtual voice to link when a physical voice is found.
 * @param configuration Priority, effect bus, and unity-pitch settings for the new voice.
 * @return One when a physical voice was attached, otherwise zero.
 * @pre The update free list has at least two entries for allocation to proceed. Filter
 * handlers and a stolen voice's existing virtual-voice link are valid.
 * @ghidraAddress USA: 0x80093d50
 */
s32 alSynAllocVoice(ALSynth *synthesizer, ALVoice *voice, ALVoiceConfig *configuration);

/** Float multiplier for a positive pitch-cent step.
 * @ghidraAddress USA: 0x8004cf98
 */
extern const f32 g_flPositiveCentPitchRatio;

/** Float multiplier for a negative pitch-cent step.
 * @ghidraAddress USA: 0x8004cf9c
 */
extern const f32 g_flNegativeCentPitchRatio;

/** Convert signed cents to a pitch ratio by exponentiation by squaring.
 * @param cents Signed pitch difference in hundredths of a semitone.
 * @return Frequency multiplier for the given pitch difference.
 * @ghidraAddress USA: 0x80088ee0
 */
f32 alCents2Ratio(s32 cents);

/** Note of a sequence player with its virtual voice and modulation state. */
struct ALSequenceVoice {
    ALSequenceVoice *next;       /*!< Following voice in the active or free list. */
    ALVoice voice;               /*!< Virtual voice; its clientData points back here. */
    ALSound *sound;              /*!< Sound selected for the key and velocity. */
    s32 envelopeEndMicroseconds; /*!< Player time at the end of the current envelope ramp. */
    f32 basePitch;               /*!< Pitch ratio of the key relative to the key map. */
    f32 vibratoRatio;            /*!< Latest vibrato pitch ratio. */
    u8 envelopeGain;             /*!< Envelope volume at the end of the current ramp. */
    u8 channel;                  /*!< MIDI channel. */
    u8 key;                      /*!< MIDI key. */
    u8 velocity;                 /*!< Note velocity or key pressure; zero after release. */
    u8 envelopePhase;            /*!< SEQP_PHASE_ATTACK, SEQP_PHASE_DECAY, or AL_PHASE_RELEASE. */
    u8 phase;           /*!< Note phase, from SEQP_PHASE_NOTE_ON through sustain release. */
    u8 tremoloVolume;   /*!< Latest tremolo volume, initially 127. */
    u8 oscillatorFlags; /*!< AL_OSC_TREMOLO and AL_OSC_VIBRATO bits of running oscillators. */
};

/** Compute the synthesiser volume of a sequence voice.
 * @param voice Voice supplying tremolo volume, velocity, envelope gain, channel, and sound.
 * @param player Player supplying the channel volume and player volume.
 * @return Tremolo times velocity times envelope gain shifted right by six, multiplied by the
 * channel, sound, and player volumes shifted right by fourteen, then shifted right by fifteen.
 * @ghidraAddress USA: 0x800827a4
 */
s16 __vsVol(ALSequenceVoice *voice, ALSeqPlayer *player);

/** Move a voice's sequence voice from the active list to the free list.
 * @param player Player that provides the lists.
 * @param voice Virtual voice embedded in an ALSequenceVoice; an unlisted voice is ignored.
 * @ghidraAddress USA: 0x80082a00
 */
void __unmapVoice(ALSeqPlayer *player, ALVoice *voice);

/** Take a free sequence voice, append it to the active list, and record its note.
 * @param player Player that provides the lists.
 * @param key MIDI key.
 * @param velocity Note velocity.
 * @param channel MIDI channel.
 * @return Mapped voice, or null when no free voice remains.
 * @ghidraAddress USA: 0x80082c80
 */
ALSequenceVoice *__mapVoice(ALSeqPlayer *player, u8 key, u8 velocity, u8 channel);

/** Note phase of a voice that is releasing. */
#define AL_PHASE_RELEASE 3
/** Note phase of a voice whose key was released while sustain was down. */
#define AL_PHASE_SUSTREL 4

/** Find the first active voice of a key and channel that is not releasing.
 * @param player Player that provides the active list.
 * @param key MIDI key.
 * @param channel MIDI channel.
 * @return Matching voice, or null.
 * @ghidraAddress USA: 0x80082c0c
 */
ALSequenceVoice *__lookupVoice(ALSeqPlayer *player, u8 key, u8 channel);

/** Binary-search a channel instrument's sounds for a key map that includes a key and velocity.
 * @param player Player that provides the channel instrument.
 * @param key MIDI key.
 * @param velocity Note velocity.
 * @param channel MIDI channel with a selected instrument.
 * @return Matching sound, or null.
 * @ghidraAddress USA: 0x80082cf0
 */
ALSound *__lookupSoundQuick(ALSeqPlayer *player, u8 key, u8 velocity, u8 channel);

/** Check whether a voice must be released when a player stops.
 * The first queued AL_NOTE_END_EVT of the voice is removed when it falls after killTime.
 * @param player Player that provides the event queue.
 * @param voice Voice to check.
 * @param killTime Microseconds from now within which an existing note end is retained.
 * @return Zero when the voice already ends within killTime, otherwise one.
 * @ghidraAddress USA: 0x80082958
 */
char __voiceNeedsNoteKill(ALSeqPlayer *player, ALVoice *voice, s32 killTime);

/** Compute the remaining time of a sequence voice's envelope ramp.
 * @param voice Voice supplying its envelope end time.
 * @param currentMicroseconds Current player time.
 * @return Microseconds until the envelope end, or 1000 once the end has passed.
 * @ghidraAddress USA: 0x80082780
 */
s32 __vsDelta(ALSequenceVoice *voice, s32 currentMicroseconds);

/** Begin releasing a sequence voice and schedule its note-end event.
 * Removes pending envelope events for the voice before starting its release ramp.
 * @param player Sequence player whose event queue and clock are updated.
 * @param voice Voice to release, with an attached sequence voice in client data.
 * @param microseconds Duration of the volume ramp and delay until note end.
 * @pre The player, synthesiser, voice, and voice client data are valid.
 * @ghidraAddress USA: 0x8008282c
 */
void __seqpReleaseVoice(ALSeqPlayer *player, ALVoice *voice, s32 microseconds);

/** Oscillator flags of ALSequenceVoice::oscillatorFlags. */
enum {
    AL_OSC_TREMOLO = 1, /*!< A tremolo update event is queued. */
    AL_OSC_VIBRATO = 2  /*!< A vibrato update event is queued. */
};

/** Remove a voice's queued oscillator events and release their oscillators.
 * Each removed event's state is passed to stopOscillator, and its flag is cleared. The scan
 * ends once no flag remains.
 * @param player Player that provides the queue and stop callback.
 * @param voice Voice whose oscillators stop.
 * @ghidraAddress USA: 0x80083c30
 */
void __seqpStopOsc(ALSeqPlayer *player, ALSequenceVoice *voice);

/** Pan of the left extreme. */
#define AL_PAN_LEFT 0
/** Pan of the centre. */
#define AL_PAN_CENTER 64
/** Pan of the right extreme. */
#define AL_PAN_RIGHT 127
/** Full MIDI volume. */
#define AL_VOL_FULL 127
/** Effect mix of a new channel or sound. */
#define AL_DEFAULT_FXMIX 0
/** Voice priority of a new channel or sound. */
#define AL_DEFAULT_PRIORITY 5
/** Bypass the effect filter when the synthesiser is constructed. */
#define AL_FX_NONE 0

/** SDK effect selectors read by the effect constructor. */
enum {
    AL_FX_SMALLROOM = 1, /*!< Three-section short room preset. */
    AL_FX_BIGROOM = 2,   /*!< Four-section room preset. */
    AL_FX_CHORUS = 3,    /*!< Single modulated-delay chorus preset. */
    AL_FX_FLANGE = 4,    /*!< Single modulated-delay flange preset. */
    AL_FX_ECHO = 5,      /*!< Single feedback-delay echo preset. */
    AL_FX_CUSTOM = 6     /*!< Read the parameter stream supplied in ALSynConfig::params. */
};

/** Compute the pan of a sequence voice.
 * @param voice Voice supplying its channel and sound.
 * @param player Player supplying the channel pan.
 * @return Channel pan plus sound pan minus 64, limited to 0 through 127.
 * @ghidraAddress USA: 0x80082bc4
 */
u8 __vsPan(ALSequenceVoice *voice, ALSeqPlayer *player);

/** Volume ramp of a voice update. */
typedef struct {
    s32 volume;      /*!< Target volume. */
    s32 rampSamples; /*!< Ramp length in samples. */
} ALVoiceVolumeRamp;

/** Start settings of an AL_FILTER_START_VOICE_ALT update. */
typedef struct {
    f32 pitch;              /*!< Pitch ratio. */
    s16 volume;             /*!< Target volume. */
    u8 pan;                 /*!< Pan, 0 through 127. */
    u8 effectMix;           /*!< Effect mix, 0 through 127. */
    s32 rampSamples;        /*!< Ramp length to the target volume, in samples. */
    ALWaveTable *waveTable; /*!< Wave to play. */
} ALVoiceStartParameters;

/** Payload of a voice update, selected by ALVoiceUpdate::type. */
typedef union {
    f32 pitch;                      /*!< Pitch ratio of AL_FILTER_SET_PITCH. */
    s32 pan;                        /*!< Pan of AL_FILTER_SET_PAN. */
    s32 effectMix;                  /*!< Effect mix of AL_FILTER_SET_FXAMT. */
    ALPhysicalVoice *physicalVoice; /*!< Voice of AL_FILTER_FREE_VOICE. */
    ALWaveTable *waveTable;         /*!< Wave of AL_FILTER_START_VOICE. */
    ALVoiceVolumeRamp volumeRamp;   /*!< Ramp of AL_FILTER_SET_VOLUME. */
    ALVoiceStartParameters start;   /*!< Settings of AL_FILTER_START_VOICE_ALT. */
} ALVoiceUpdatePayload;

/** Timed parameter change of a physical voice, queued on its envelope mixer. */
typedef struct ALVoiceUpdate {
    struct ALVoiceUpdate *next;   /*!< Following update in a free or control list. */
    s32 sampleTime;               /*!< Synthesiser sample count at which the update applies. */
    s16 type;                     /*!< AL_FILTER_* selector of the change. */
    s16 unityPitch;               /*!< Voice unity-pitch flag of a start update. */
    ALVoiceUpdatePayload payload; /*!< Data for the selector. */
} ALVoiceUpdate;

/** Take an update from the audio driver's free update list.
 * @return Update with a cleared next link, or null when the list is empty.
 * @ghidraAddress USA: 0x80085110
 */
ALVoiceUpdate *__allocParam(void);

/** Filter callback that appends audio commands for a block of samples.
 * @param filter Filter to pull.
 * @param output Writable DMEM byte offset of the output samples.
 * @param count Number of samples.
 * @param sampleOffset Synthesiser sample count at the start of the block.
 * @param commands Command cursor.
 * @return Command cursor after the appended commands.
 */
typedef Acmd *
ALFilterPullHandler(void *filter, s16 *output, s32 count, s32 sampleOffset, Acmd *commands);
/** Filter callback that changes a parameter.
 * @param filter Filter to change.
 * @param parameter AL_FILTER_* selector.
 * @param value Selector-dependent value.
 * @return Zero from every recovered handler.
 */
typedef s32 ALFilterParameterHandler(void *filter, s32 parameter, void *value);

/** Common prefix of every audio filter. */
typedef struct ALFilter {
    struct ALFilter *source;                    /*!< Input filter, or null. */
    ALFilterPullHandler *pullHandler;           /*!< Command generator. */
    ALFilterParameterHandler *parameterHandler; /*!< Parameter handler. */
    s16 inputDmem;                              /*!< Input DMEM offset, cleared by alFilterNew. */
    s16 outputDmem;                             /*!< Output DMEM offset, cleared by alFilterNew. */
    u32 type;                                   /*!< Filter type tag. */
} ALFilter;

/** Bus filter with a bounded array of input filters. */
typedef struct {
    ALFilter filter;    /*!< Base filter and callable pull/parameter handlers. */
    s32 sourceCount;    /*!< Number of active input filters. */
    s32 sourceCapacity; /*!< Allocated input-filter pointer capacity. */
    ALFilter **sources; /*!< Input filters mixed in array order. */
} ALBusFilter;

/** Filter type tags assigned by the corresponding SDK constructors. */
enum {
    AL_ADPCM = 0,          /*!< Sample loader for ADPCM or raw sixteen-bit waves. */
    AL_RESAMPLE = 1,       /*!< Sample-rate converter. */
    AL_SAVE = 3,           /*!< Final output saver. */
    AL_ENVMIX = 4,         /*!< Per-voice envelope mixer. */
    AL_FX = 5,             /*!< Auxiliary delay-line effect. */
    AL_FILTER_AUX_BUS = 6, /*!< Auxiliary voice bus. */
    AL_FILTER_MAIN_BUS = 7 /*!< Main output bus. */
};
/** Parameter selector that appends a source to a bus. */
#define AL_FILTER_ADD_SOURCE 2
/** Update selector that returns a physical voice to the synthesiser. */
#define AL_FILTER_FREE_VOICE 0
/** Parameter selector that sets a filter's source. */
#define AL_FILTER_SET_SOURCE 1
/** Parameter selector that resets a filter chain to its stopped state. */
#define AL_FILTER_RESET 4
/** Parameter selector that marks a filter chain as playing. */
#define AL_FILTER_START 9
/** Parameter selector that sets the RDRAM output address of the save filter. */
#define AL_FILTER_SET_DRAM 6
/** Parameter selector that appends a voice update to an envelope mixer. */
#define AL_FILTER_ADD_UPDATE 3
/** Update selector that stops and resets a voice. */
#define AL_FILTER_STOP_VOICE 15
/** Update selector that installs a wave and starts a voice. */
#define AL_FILTER_START_VOICE 14
/** Update selector that starts a voice with pitch, volume, pan, mix, and ramp. */
#define AL_FILTER_START_VOICE_ALT 13
/** Selector that sets a resampler's pitch ratio. */
#define AL_FILTER_SET_PITCH 7
/** Selector that makes a resampler copy samples without rate conversion. */
#define AL_FILTER_SET_UNITY_PITCH 8
/** Update selector that ramps a voice to a volume. */
#define AL_FILTER_SET_VOLUME 11
/** Update selector that sets a voice's pan. */
#define AL_FILTER_SET_PAN 12
/** Update selector that sets a voice's effect mix. */
#define AL_FILTER_SET_FXAMT 16
/** DMEM byte offset of the main left output buffer. */
#define AL_MAIN_L_OUT 1088
/** DMEM byte offset of the main right output buffer. */
#define AL_MAIN_R_OUT 1408
/** DMEM byte offset of the auxiliary left output buffer. */
#define AL_AUX_L_OUT 1728
/** DMEM byte offset of the auxiliary right output buffer. */
#define AL_AUX_R_OUT 2048

/** Initialise a main bus with an empty source array.
 * @param bus Writable bus.
 * @param sources Array for up to capacity source pointers.
 * @param capacity Recorded source capacity.
 * @ghidraAddress USA: 0x80085724
 */
void alMainBusNew(ALBusFilter *bus, ALFilter **sources, s32 capacity);

/** Initialise an auxiliary bus with an empty source array.
 * @param bus Writable bus.
 * @param sources Array for up to capacity source pointers.
 * @param capacity Recorded source capacity.
 * @ghidraAddress USA: 0x80085778
 */
void alAuxBusNew(ALBusFilter *bus, ALFilter **sources, s32 capacity);

/** Clear both main output buffers, pull each source, and mix both auxiliary channels.
 * @param bus Main bus with readable sources through sourceCount.
 * @param output Sample output pointer forwarded unchanged to source filters.
 * @param count Sample count, converted to bytes for audio commands.
 * @param sampleOffset Sample offset forwarded unchanged to source filters.
 * @param commands Writable audio-command cursor with room for initial clears and each source.
 * @return Audio-command cursor after the last mix, or after the clears for an empty bus.
 * @pre Source pull handlers return writable command space for three further commands.
 * @ghidraAddress USA: 0x80087790
 */
Acmd *alMainBusPull(ALBusFilter *bus, s16 *output, s32 count, s32 sampleOffset, Acmd *commands);

/** Clear both auxiliary output buffers and pull each source of an auxiliary bus.
 * @param state ALBusFilter to pull.
 * @param output Output offset forwarded to each source.
 * @param count Number of samples.
 * @param sampleOffset Sample count forwarded to each source.
 * @param commands Command cursor.
 * @return Command cursor after the last source.
 * @ghidraAddress USA: 0x80086a00
 */
Acmd *alAuxBusPull(void *state, s16 *output, s32 count, s32 sampleOffset, Acmd *commands);

/** Final filter that interleaves the main outputs and saves them to RDRAM. */
typedef struct {
    ALFilter filter;   /*!< Base filter with AL_SAVE. */
    s32 outputAddress; /*!< RDRAM address set by AL_FILTER_SET_DRAM. */
    s32 firstFrame;    /*!< Set to one by alSaveNew, at 0x18; no recovered routine reads it. */
} ALSaveFilter;

/** Initialise a save filter with a zero output address.
 * @param filter Writable save filter.
 * @ghidraAddress USA: 0x800856e0
 */
void alSaveNew(ALSaveFilter *filter);

/** Pull the source, interleave the main left and right outputs, and save them.
 * @param filter ALSaveFilter with a source.
 * @param output Output offset forwarded to the source.
 * @param count Number of samples per channel; count times four bytes are saved.
 * @param sampleOffset Sample count forwarded to the source.
 * @param commands Command cursor.
 * @return Command cursor after the four appended commands.
 * @ghidraAddress USA: 0x80088834
 */
Acmd *alSavePull(void *filter, s16 *output, s32 count, s32 sampleOffset, Acmd *commands);

/** Set the source or the RDRAM output address of a save filter. Other selectors are ignored.
 * @param filter ALSaveFilter to change.
 * @param parameter AL_FILTER_SET_SOURCE or AL_FILTER_SET_DRAM.
 * @param value Source filter or output address.
 * @return Zero.
 * @ghidraAddress USA: 0x80088800
 */
s32 alSaveParam(void *filter, s32 parameter, void *value);

/** Append a source to an auxiliary bus without a capacity check. Other selectors are ignored.
 * @param bus Bus to change.
 * @param parameter AL_FILTER_ADD_SOURCE.
 * @param source Filter to append.
 * @return Zero.
 * @ghidraAddress USA: 0x800869d0
 */
s32 alAuxBusParam(ALBusFilter *bus, s32 parameter, ALFilter *source);

/** Append a source to a main bus without a capacity check. Other selectors are ignored.
 * @param bus Bus to change.
 * @param parameter AL_FILTER_ADD_SOURCE.
 * @param source Filter to append.
 * @return Zero.
 * @ghidraAddress USA: 0x80087760
 */
s32 alMainBusParam(ALBusFilter *bus, s32 parameter, ALFilter *source);

/** Sound-player slot with its virtual voice and playback settings. */
struct ALSoundState {
    ALVoice voice;  /*!< Virtual voice of the slot. */
    ALSound *sound; /*!< Allocated sound, or null for a free slot. */
    s16 priority;   /*!< Voice priority. */
    f32 pitch;      /*!< Pitch ratio. */
    s32 state;      /*!< AL_STOPPED, AL_PLAYING, or AL_STOPPING. */
    s16 volume;     /*!< Volume, 0 through 32767. */
    u8 pan;         /*!< Pan, with 64 as centre. */
    u8 effectMix;   /*!< Effect mix, 0 through 127. */
};

/** Sound player with its event queue and sound slots. */
typedef struct {
    ALPlayer player;           /*!< Synthesiser client record. */
    ALEventQueue eventQueue;   /*!< Pending events. */
    ALAudioEvent nextEvent;    /*!< Event to handle at the next callback. */
    ALSynth *synthesizer;      /*!< Synthesiser that provides the voices. */
    s32 currentSound;          /*!< Slot selected by alSndpSetSound, or AL_SNDP_INVALID_ID. */
    ALSoundState *states;      /*!< Array of soundCount slots. */
    s32 soundCount;            /*!< Number of slots. */
    s32 frameMicroseconds;     /*!< Heartbeat period in microseconds. */
    s32 nextDeltaMicroseconds; /*!< Delay of nextEvent. */
    s32 currentMicroseconds;   /*!< Player time, advanced by every handled delay. */
} ALSndPlayer;

/** Playback state of a stopped player or sound. */
#define AL_STOPPED 0
/** Playback state of a player or sound that is releasing before it stops. */
#define AL_STOPPING 2
/** Playback state of a playing player or sound. */
#define AL_PLAYING 1
/** Sound identifier returned when no slot is free. */
#define AL_SNDP_INVALID_ID (-1)

/** Byte alignment of audio heap allocations. */
#define AL_HEAP_ALIGNMENT 16U

/** Bump allocator for audio resources. */
typedef struct {
    u8 *base;            /*!< First byte, aligned to AL_HEAP_ALIGNMENT. */
    u8 *current;         /*!< Next free byte. */
    u32 length;          /*!< Byte length from base, not reduced by the alignment adjustment. */
    u32 allocationCount; /*!< Cleared by alHeapInit, at 0xc; alHeapDBAlloc does not update it. */
} ALHeap;

/**
 * Supply an RDRAM range for an encoded sample transfer.
 * The loader aligns the returned address down to eight bytes and extends the transfer
 * through the next eight-byte boundary. The provider permits the resulting prefix and
 * suffix reads and preserves the buffer until the load commands have executed.
 * @param romAddress Encoded sample source byte address supplied by the wave loader.
 * @param byteCount Positive requested byte count before alignment and load rounding.
 * @param state Provider context supplied through ALLoadFilter::dmaState.
 * @return Address word for the requested bytes in the encoding required by the audio path.
 * The loader does not interpret an error sentinel; the returned range must be usable.
 */
typedef s32 ALDmaProcedure(s32 romAddress, s32 byteCount, void *state);

/**
 * Construct a sample-transfer callback and its provider context.
 * The argument addresses the filter's dmaState pointer slot. Providers initialise the slot
 * when their callbacks require a context. The callback and context remain valid for later pulls.
 * @param state Writable pointer-sized output slot for the provider context.
 * @return Callable DMA procedure; alLoadNew requires a non-null result.
 */
typedef ALDmaProcedure *ALDmaFactory(void *state);
/** Delay section of an effect. */
typedef struct ALDelay ALDelay;
/** Synthesiser configuration, defined in audioinit.h. */
typedef struct ALSynConfig ALSynConfig;

/** Complete effect filter with a sample ring and independently configured delay sections. */
typedef struct {
    ALFilter filter; /*!< Source link, pull and parameter handlers, and filter tag. */
    s16 *base;       /*!< First sixteen-bit sample of the allocated delay ring. */
    s16 *input; /*!< Current write cursor; alFxPull preserves equality with the ring endpoint. */
    u32 length; /*!< Ring length in sixteen-bit samples. */
    ALDelay *delay;  /*!< Contiguous writable array of sectionCount delay sections. */
    u8 sectionCount; /*!< Number of configured delay sections, zero through 255. */
    ALFilterParameterHandler
        *sectionParameterHandler; /*!< Handler for section parameter changes. */
} ALFx;

/** Number of effects embedded after each auxiliary-bus filter. */
#define AL_MAX_AUX_BUS_FX 1

/** Auxiliary bus and its embedded effect; 76 bytes in the N64 ABI. */
typedef struct {
    ALBusFilter bus;                /*!< Input mixer and effect source at offset zero. */
    ALFx effect[AL_MAX_AUX_BUS_FX]; /*!< Effect beginning 32 bytes into the bus. */
} ALAuxBus;

/** Opaque reference returned for an allocated auxiliary effect. */
typedef void *ALFxRef;

/**
 * Construct an auxiliary effect from a built-in preset or a custom integer parameter stream.
 * The stream begins with a section count and a shared delay-buffer length, followed by eight
 * words per section: input offset, output offset, feedback, feed-forward, gain, modulation rate,
 * modulation depth, and low-pass coefficient. Section count narrows to a byte; coefficients
 * narrow to signed halfwords. A zero modulation rate skips both modulation words. Nonzero
 * modulation allocates a resampler and state; a nonzero low-pass coefficient allocates a filter
 * and state. The shared sample buffer is cleared. Other allocated bytes are unchanged except
 * for the fields initialised by the constructor and low-pass coefficient helper.
 * @param effect Writable complete effect record, valid until synthesiser release.
 * @param configuration Readable selector, output rate, and optional custom stream.
 * @param heap Initialised heap with sufficient storage; allocation failure is not handled.
 * @pre Storage does not overlap. Custom streams supply at least two plus eight times the
 * narrowed section count readable words. Buffer length is at most 65535 samples; positive
 * output rate and finite modulation arithmetic are required when modulation is enabled.
 * @ghidraAddress USA: 0x80085a40
 */
void alFxNew(ALFx *effect, ALSynConfig *configuration, ALHeap *heap);

/** Construct and connect an effect embedded in an auxiliary audio bus.
 * @param synthesizer Writable synthesiser with the selected auxiliary bus.
 * @param bus Signed auxiliary-bus index in the allocated bus array.
 * @param configuration Readable effect configuration.
 * @param heap Initialised heap from which the effect may allocate its delay buffers.
 * @return Reference to the effect embedded in the selected auxiliary bus.
 * @pre The bus index is valid, the selected bus and main bus are initialised, and
 * effect allocation succeeds. The effect remains valid while its bus is allocated.
 * @ghidraAddress USA: 0x80088e40
 */
ALFxRef alSynAllocFX(ALSynth *synthesizer, s16 bus, ALSynConfig *configuration, ALHeap *heap);

/** N64 ADPCM decoder state occupies thirty-two bytes in sixteen signed halfwords. */
typedef s16 ADPCM_STATE[16];
/** Persistent N64 resampler history occupies thirty-two bytes in sixteen signed halfwords. */
typedef s16 RESAMPLE_STATE[16];
/** Persistent envelope-mixer microcode state of eighty bytes in forty signed halfwords. */
typedef s16 ENVMIX_STATE[40];
/** Persistent pole-filter microcode state of eight bytes in four signed halfwords. */
typedef s16 POLEF_STATE[4];

/** Coefficient-vector length consumed by the N64 pole-filter command. */
enum {
    AL_LOWPASS_COEFFICIENT_COUNT = 16 /*!< Signed halfword coefficients in one low-pass record. */
};

/** Complete low-pass coefficient and microcode-state record, naturally aligned to eight bytes. */
typedef struct {
    s16 fc;    /*!< Signed cutoff coefficient halved by init_lpfilter. */
    s16 fgain; /*!< Signed gain computed as 16384 minus the signed half-cutoff. */
    union {
        s16 fccoef[AL_LOWPASS_COEFFICIENT_COUNT]; /*!< Eight zeros, then scaled cutoff powers. */
        s64 force_aligned; /*!< Supplies eight-byte alignment for the coefficient vector. */
    } fcvec;               /*!< Coefficients loaded by the microcode ADPCM-table command. */
    POLEF_STATE *fstate;   /*!< Writable persistent pole-filter microcode state. */
    s32 first; /*!< A_INIT after coefficient setup; the first pull changes this to A_CONTINUE. */
} ALLowPass;

/**
 * Initialise low-pass gain, sixteen coefficients, and the first-use flag.
 * The signed cutoff is shifted right by one into a signed halfword. Gain is 16384 minus the result.
 * The first eight coefficients are zero, the ninth is the half-cutoff, and later coefficients use
 * its successive powers relative to 16384. The state pointer and unrelated storage are unchanged.
 * @param filter Writable low-pass record with an initialised signed cutoff coefficient.
 * @ghidraAddress USA: 0x800859a0
 */
void init_lpfilter(ALLowPass *filter);

/** Append buffer, coefficient-load, and pole-filter commands, then clear first-use flags.
 * @param filter Writable low-pass record with coefficient and state storage.
 * @param buffer Input/output DMEM byte offset.
 * @param sampleCount Number of sixteen-bit samples to filter.
 * @param commands Writable cursor with room for three packets.
 * @return Cursor following the three appended commands.
 * @pre State and coefficient addresses are valid for address translation and microcode access.
 * @ghidraAddress USA: 0x80087c58
 */
Acmd *_filterBuffer(ALLowPass *filter, s32 buffer, s32 sampleCount, Acmd *commands);

/**
 * Describe a decoded-sample loop interval and its remaining restart budget.
 * The N64 record occupies twelve bytes with four-byte alignment.
 * An enabled interval has start less than end. Zero count prevents a new pull from entering
 * its looping path. A pull already in progress can continue after its finite count becomes zero.
 */
typedef struct {
    u32 start; /*!< Inclusive loop start in decoded samples. */
    u32 end;   /*!< Exclusive loop end in decoded samples. */
    u32 count; /*!< Restart budget; AL_LOOP_FOREVER requests unlimited restarts. */
} ALRawLoop;

/**
 * Maintain one wave's encoded-byte cursor and decoded-sample position.
 * The complete N64 record occupies seventy-two bytes, beginning with the twenty-byte filter base.
 * ADPCM uses two ADPCM_STATE objects and a predictor-book byte count. Raw sixteen-bit pulls
 * use the same cursor and loop metadata. Installing a raw wave preserves the AL_ADPCM filter tag.
 * lastSample is in 0..15 for ADPCM; zero marks an empty sample cache.
 * Reset selects A_INIT, and appended ADPCM decode commands change first to A_CONTINUE.
 * Install a valid wave through alLoadParam before requesting a nonzero pull.
 */
typedef struct {
    ALFilter filter;              /*!< Base links, handlers, DMEM offsets, and loader tag. */
    ADPCM_STATE *state;           /*!< Persistent thirty-two-byte ADPCM decoder state. */
    ADPCM_STATE *loopState;       /*!< ADPCM restart state copied from the wave's loop record. */
    ALRawLoop loop;               /*!< Cached decoded-sample interval and restart budget. */
    ALWaveTable *waveTable;       /*!< Active writable wave installed by alLoadParam. */
    s32 bookSize;                 /*!< ADPCM coefficient byte count, excluding the book header. */
    ALDmaProcedure *dmaProcedure; /*!< Provider callback for encoded sample byte ranges. */
    void *dmaState;               /*!< Provider context passed as the third DMA argument. */
    s32 sample;                   /*!< Decoded sample position used for loop-boundary checks. */
    s32 lastSample;               /*!< Offset in the cached ADPCM frame, in decoded samples. */
    s32 first;                    /*!< ADPCM decoder flags; reset selects A_INIT. */
    s32 inputMemory;              /*!< Next encoded source byte address passed to DMA. */
} ALLoadFilter;

/**
 * Construct an ADPCM-capable sample loader and initialise its DMA provider.
 * Initialise the base filter with alAdpcmPull, alLoadParam, and AL_ADPCM. Allocate two
 * ADPCM_STATE objects, invoke the factory with the dmaState pointer slot, clear lastSample
 * and inputMemory, and select A_INIT. The heap allocator does not clear state storage.
 * Callers install the active wave and loop metadata with alLoadParam before pulling samples.
 * @param filter Writable complete load-filter record.
 * @param dmaFactory Callable provider factory receiving the address of dmaState.
 * @param heap Initialised synthesis heap with room for both ADPCM_STATE objects.
 * @pre Heap allocation and provider construction succeed; failures are not handled.
 * Filter storage and both allocated state blocks do not overlap.
 * @ghidraAddress USA: 0x80085854
 */
void alLoadNew(ALLoadFilter *filter, ALDmaFactory *dmaFactory, ALHeap *heap);

/** Install a wave in a load filter or reset its playback position; see loadparam.h.
 * @param filter ALLoadFilter to change.
 * @param parameter AL_FILTER_SET_WAVETABLE, AL_FILTER_RESET, or an ignored selector.
 * @param value ALWaveTable for installation.
 * @return Unspecified; callers discard it.
 * @ghidraAddress USA: 0x80085e80
 */
s32 alLoadParam(void *filter, s32 parameter, void *value);

/** Complete 52-byte N64 resampler record, also used by modulated effect sections. */
typedef struct {
    ALFilter filter;       /*!< Source link and resampling filter callbacks. */
    RESAMPLE_STATE *state; /*!< Allocated persistent microcode resampling history. */
    f32 ratio;             /*!< Pitch ratio, capped and quantised to Q15 by non-unity pulls. */
    s32 unityPitch;        /*!< Unity-pitch selection flag, cleared on construction/reset. */
    f32 delta;             /*!< Input demand remaining after truncation towards zero. */
    s32 first; /*!< A_INIT after reset; CPU pull helpers clear flags after command emission. */
    ALVoiceUpdate *controlList; /*!< Control-update chain head, initially null. */
    ALVoiceUpdate *controlTail; /*!< Control-update chain tail, initially null. */
    s32 motion;                 /*!< Playback motion state, AL_STOPPED after construction/reset. */
} ALResampler;

/** Complete forty-byte delay section with optional low-pass and resampling state. */
struct ALDelay {
    u32 input;     /*!< Input delay in sixteen-bit samples relative to the effect write cursor. */
    u32 output;    /*!< Output delay in sixteen-bit samples relative to the effect write cursor. */
    s16 ffcoef;    /*!< Signed Q15 feedforward gain from input scratch to output scratch. */
    s16 fbcoef;    /*!< Signed Q15 feedback gain from output scratch to input scratch. */
    s16 gain;      /*!< Signed Q15 contribution from output scratch to the auxiliary output. */
    f32 rsinc;     /*!< Triangle modulation phase increment per synthesis sample. */
    f32 rsval;     /*!< Persistent triangle modulation phase advanced by each modulated pull. */
    s32 rsdelta;   /*!< Cumulative difference between consumed and requested delay samples. */
    f32 rsgain;    /*!< Triangle modulation depth measured in delay samples. */
    ALLowPass *lp; /*!< Optional writable low-pass state; null bypasses filtering. */
    ALResampler
        *rs; /*!< Optional writable resampler state; null loads the output delay directly. */
};

/** Advance the delay's triangle phase and return depth-scaled bipolar modulation.
 * @param delay Writable delay section with finite phase, rate, and gain.
 * @param sampleCount Number of synthesis samples used to advance phase.
 * @return Triangle value after absolute-value folding and subtraction of one, scaled by gain.
 * @pre The phase increment permits the original single subtraction of four above phase two.
 * @ghidraAddress USA: 0x80087bb0
 */
f32 _doModFunc(ALDelay *delay, s32 sampleCount);

/** Construct a resampler at unit ratio and allocate its history.
 * @param resampler Writable resampler.
 * @param heap Heap for the RESAMPLE_STATE allocation.
 * @ghidraAddress USA: 0x800857cc
 */
void alResampleNew(ALResampler *resampler, ALHeap *heap);

/**
 * Pull source samples and append a unity-pitch move or a sample-rate conversion.
 * Zero output count returns the command cursor after reading only the source link. Unity pitch
 * bypasses ratio and fractional-demand updates. Otherwise cap the ratio at 1.99996, quantise
 * through signed Q15 truncation, and retain the fractional input demand after requesting whole
 * samples. The source callback can replace the input DMEM offset and command cursor. Resampling
 * rereads ratio, history address, and first-use flags after the source callback, then clears
 * the first-use flags.
 * The output DMEM halfword is sampled after the callback in both nonempty paths.
 * @param filter Readable resampler record, writable when non-unity resampling is selected.
 * @param output Signed halfword selecting destination DMEM; encoded in sixteen bits.
 * Unused when count is zero. This wrapper does not write the halfword.
 * @param count Requested output sample count, normally nonnegative.
 * Zero does not invoke the source or emit commands.
 * @param sampleOffset Synthesiser sample offset forwarded unchanged to the source callback.
 * @param commands Audio command cursor supplied to the source callback.
 * @return Unchanged cursor for zero count; otherwise the source cursor plus one move packet or
 * two resampling packets. Source callback commands precede the appended packets.
 * @pre Nonzero count requires a callable source pull handler, accessible output, and sufficient
 * command storage. Non-unity ratios and input demands permit signed 32-bit float conversions;
 * the upper cap does not reject negative ratios. Source callbacks preserve valid current storage.
 * Persistent state is valid for the RSP, and virtual-address translation is initialised.
 * DMEM byte counts wrap to sixteen bits. This wrapper does not execute RSP sample processing.
 * @ghidraAddress USA: 0x8008799c
 */
Acmd *alResamplePull(void *filter, s16 *output, s32 count, s32 sampleOffset, Acmd *commands);

/**
 * Handle the source, reset, start, pitch, and unity-pitch selectors of a resampler.
 * Reset and start are also forwarded to the source, and other selectors are forwarded unchanged.
 * Pitch uses the bits of the value argument.
 * @param filter ALResampler to change.
 * @param parameter AL_FILTER_* selector.
 * @param value Selector-dependent value; the float bits of the ratio for AL_FILTER_SET_PITCH.
 * @return Zero.
 * @ghidraAddress USA: 0x800878b0
 */
s32 alResampleParam(void *filter, s32 parameter, void *value);

/** Per-voice envelope mixer that ramps the left and right gains of its source. */
typedef struct {
    ALFilter filter;            /*!< Base filter with AL_ENVMIX. */
    ENVMIX_STATE *state;        /*!< Persistent microcode state. */
    s16 pan;                    /*!< Pan index, 0 through 127. */
    s16 volume;                 /*!< Squared Q15 volume of the voice. */
    s16 currentVolumeLeft;      /*!< Left gain at the start of the next mix. */
    s16 currentVolumeRight;     /*!< Right gain at the start of the next mix. */
    s16 dryAmount;              /*!< Equal-power gain indexed by the effect mix. */
    s16 wetAmount;              /*!< Equal-power gain indexed by 127 minus the effect mix. */
    u16 leftRateLow;            /*!< Fraction of the left ramp rate. */
    s16 leftRateHigh;           /*!< Integral part of the left ramp rate. */
    s16 leftTarget;             /*!< Left gain at the end of the ramp. */
    u16 rightRateLow;           /*!< Fraction of the right ramp rate. */
    s16 rightRateHigh;          /*!< Integral part of the right ramp rate. */
    s16 rightTarget;            /*!< Right gain at the end of the ramp. */
    s32 delta;                  /*!< Samples mixed since the ramp started. */
    s32 segmentEnd;             /*!< Ramp length in samples. */
    s32 first;                  /*!< A_INIT when the next mix recomputes the ramp. */
    ALVoiceUpdate *controlList; /*!< First pending voice update, in time order. */
    ALVoiceUpdate *controlTail; /*!< Last pending voice update. */
    ALFilter **sources; /*!< Cleared by alEnvmixerNew, at 0x44; no recovered routine reads it. */
    s32 motion;         /*!< AL_STOPPED or AL_PLAYING; a stopped mixer does not mix. */
} ALEnvMixer;

/** Construct an envelope mixer at minimum gain and allocate its microcode state.
 * @param mixer Writable envelope mixer.
 * @param heap Heap for the ENVMIX_STATE allocation.
 * @ghidraAddress USA: 0x800858fc
 */
void alEnvmixerNew(ALEnvMixer *mixer, ALHeap *heap);

/** Mix a sample interval, applying queued voice updates; see envmixer.h.
 * @param filter ALEnvMixer to pull.
 * @param output Required by the filter interface.
 * @param count Number of samples.
 * @param sampleOffset Sample count at the start of the interval.
 * @param commands Command cursor.
 * @return First unused command entry.
 * @ghidraAddress USA: 0x800871ec
 */
Acmd *alEnvmixerPull(void *filter, s16 *output, s32 count, s32 sampleOffset, Acmd *commands);

/** Queue a voice update or handle the reset, start, and source selectors of an envelope mixer.
 * Reset and start are also forwarded to the source, and other selectors are forwarded unchanged.
 * @param filter ALEnvMixer to change.
 * @param parameter AL_FILTER_* selector.
 * @param value ALVoiceUpdate for AL_FILTER_ADD_UPDATE, or the selector's value.
 * @return Zero.
 * @ghidraAddress USA: 0x80086bf4
 */
s32 alEnvmixerParam(void *filter, s32 parameter, void *value);

/** Synthesiser voice with its decoder, resampler, and envelope mixer. */
struct ALPhysicalVoice {
    ALLink link;              /*!< Link in the free, allocated, or pending list. */
    ALVoice *virtualVoice;    /*!< Attached virtual voice. */
    ALFilter *channelFilter;  /*!< Envelope mixer that receives voice updates. */
    ALLoadFilter decoder;     /*!< Sample loader. */
    ALResampler resampler;    /*!< Resampler fed by the decoder. */
    ALEnvMixer envelopeMixer; /*!< Envelope mixer fed by the resampler. */
    s32 sampleOffset;         /*!< Update delay in samples; 0x200 after a steal, zero when free. */
};

/** Synthesiser driver with its players, voices, updates, and output chain. */
struct ALSynth {
    ALPlayer *head;             /*!< First registered player. */
    ALLink freeVoices;          /*!< Head of the unused physical voices. */
    ALLink allocatedVoices;     /*!< Head of the physical voices in use. */
    ALLink pendingVoices;       /*!< Head of the voices freed during the current frame. */
    s32 parameterSamples;       /*!< Sample time of the current player callback. */
    s32 currentSamples;         /*!< Samples generated since construction. */
    ALDmaFactory *dmaFactory;   /*!< Sample DMA factory of every decoder. */
    ALHeap *heap;               /*!< Heap used by the constructor. */
    ALVoiceUpdate *freeUpdates; /*!< Unused voice updates. */
    ALBusFilter *mainBus;       /*!< Main output bus. */
    ALAuxBus *auxiliaryBus;     /*!< Auxiliary bus with its effect. */
    ALSaveFilter *outputFilter; /*!< Save filter at the end of the chain. */
    s32 maxPhysicalVoices;      /*!< Number of physical voices. */
    s32 auxiliaryBusCount;      /*!< Number of auxiliary buses, always one. */
    s32 outputRate;             /*!< Output rate in samples per second. */
    s32 maxOutputSamples;       /*!< Samples per synthesis block, 160. */
};

/** Move a physical voice to the pending list; the next frame returns it to the free list.
 * @param synthesizer Synthesiser that provides the lists.
 * @param voice Voice to release.
 * @ghidraAddress USA: 0x80085060
 */
void _freePVoice(ALSynth *synthesizer, ALPhysicalVoice *voice);

/** Select a physical voice for a new note of a priority.
 * A pending voice is taken first, then a free voice; either moves to the allocated list.
 * Otherwise the allocated voice with the lowest priority not above the request and a zero
 * sampleOffset is chosen, the later voice winning a tie, without changing its list.
 * @param synthesizer Synthesiser that provides the lists.
 * @param output Receives the selected voice; unchanged when no voice qualifies.
 * @param priority Priority of the new note.
 * @return One when an allocated voice was selected for stealing, otherwise zero.
 * @ghidraAddress USA: 0x80093ea0
 */
s32 SelectPhysicalSynthVoiceForPriority(ALSynth *synthesizer,
                                        ALPhysicalVoice **output,
                                        s16 priority);

/** Return every pending physical voice to the free list.
 * @param synthesizer Synthesiser that provides the lists.
 * @ghidraAddress USA: 0x80085098
 */
void _collectPVoices(ALSynth *synthesizer);

/** Queue AL_FILTER_STOP_VOICE on a voice with a physical voice and a free update.
 * @param synthesizer Synthesiser that provides the update time.
 * @param voice Voice to stop.
 * @ghidraAddress USA: 0x800889d0
 */
void alSynStopVoice(ALSynth *synthesizer, ALVoice *voice);

/** Detach and release a voice's physical voice.
 * A nonzero sampleOffset queues AL_FILTER_FREE_VOICE and returns without detaching when no update
 * is free. A zero sampleOffset releases the physical voice at once.
 * @param synthesizer Synthesiser that provides the lists and update time.
 * @param voice Voice to free.
 * @ghidraAddress USA: 0x80088920
 */
void alSynFreeVoice(ALSynth *synthesizer, ALVoice *voice);

/** Queue AL_FILTER_START_VOICE with a wave and the voice's unity-pitch flag.
 * @param synthesizer Synthesiser that provides the update time.
 * @param voice Voice with a physical voice; ignored without one or without a free update.
 * @param waveTable Wave to play.
 * @ghidraAddress USA: 0x80088a50
 */
void alSynStartVoice(ALSynth *synthesizer, ALVoice *voice, ALWaveTable *waveTable);

/** Queue AL_FILTER_START_VOICE_ALT with a wave and the initial voice settings.
 * @param synthesizer Synthesiser that provides the update time and output rate.
 * @param voice Voice with a physical voice; ignored without one or without a free update.
 * @param waveTable Wave to play.
 * @param pitch Pitch ratio.
 * @param volume Target volume.
 * @param pan Pan, 0 through 127.
 * @param effectMix Effect mix, 0 through 127.
 * @param microseconds Ramp to the target volume, converted by _timeToSamples.
 * @ghidraAddress USA: 0x80088ae0
 */
void alSynStartVoiceParams(ALSynth *synthesizer,
                           ALVoice *voice,
                           ALWaveTable *waveTable,
                           f32 pitch,
                           s16 volume,
                           u8 pan,
                           u8 effectMix,
                           s32 microseconds);

/** Queue AL_FILTER_SET_PITCH on a voice with a physical voice and a free update.
 * @param synthesizer Synthesiser that provides the update time.
 * @param voice Voice to change.
 * @param pitchMultiplier Pitch ratio.
 * @ghidraAddress USA: 0x80088bd0
 */
void alSynSetPitch(ALSynth *synthesizer, ALVoice *voice, f32 pitchMultiplier);

/** Queue AL_FILTER_SET_VOLUME on a voice with a physical voice and a free update.
 * @param synthesizer Synthesiser that provides the update time and output rate.
 * @param voice Voice to change.
 * @param volume Target volume.
 * @param rampMicroseconds Ramp duration, converted by _timeToSamples.
 * @ghidraAddress USA: 0x80088c60
 */
void alSynSetVol(ALSynth *synthesizer, ALVoice *voice, s16 volume, s32 rampMicroseconds);

/**
 * Convert a microsecond interval to the nearest aligned synthesis sample count.
 * Multiply in float precision, divide by one million in double precision, add a
 * half-sample bias, truncate, and round down to a multiple of sixteen.
 * @param synthesizer Synthesiser supplying its output sample rate.
 * @param microseconds Signed interval in microseconds.
 * @return Truncated sample count with the low four bits cleared.
 * @pre The intermediate result is finite and representable as a signed 32-bit integer.
 * @ghidraAddress USA: 0x80085008
 */
s32 _timeToSamples(ALSynth *synthesizer, s32 microseconds);

/** Queue AL_FILTER_SET_PAN on a voice with a physical voice and a free update.
 * @param synthesizer Synthesiser that provides the update time.
 * @param voice Voice to change.
 * @param pan Pan, 0 through 127.
 * @ghidraAddress USA: 0x80088da0
 */
void alSynSetPan(ALSynth *synthesizer, ALVoice *voice, u8 pan);

/** Queue AL_FILTER_SET_FXAMT on a voice with a physical voice and a free update.
 * @param synthesizer Synthesiser that provides the update time.
 * @param voice Voice to change.
 * @param effectMix Effect mix, 0 through 127.
 * @ghidraAddress USA: 0x80088d00
 */
void alSynSetFXMix(ALSynth *synthesizer, ALVoice *voice, u8 effectMix);

/** Record a synthesiser as the audio driver and construct it, unless a driver is already set.
 * @param synthesizer Synthesiser storage.
 * @param configuration Configuration passed to alSynNew.
 * @ghidraAddress USA: 0x800802ec
 */
void alInit(ALSynth *synthesizer, ALSynConfig *configuration);

/** Clear a synthesiser's players and the audio driver pointer when a driver is set.
 * @param synthesizer Synthesiser whose player list is cleared.
 * @ghidraAddress USA: 0x800802b4
 */
void alClose(ALSynth *synthesizer);

/** Construct the SDK synthesiser, output chain, physical voices, and free update list.
 * Clear the player list and sample counters; copy physical-voice capacity, output rate, and
 * DMA factory. Allocate one save filter, one auxiliary bus with embedded effect storage, one
 * main bus, two physical-voice source-pointer arrays, physical voices, and parameter updates.
 * A nonzero effect selector invokes alSynAllocFX; zero connects the auxiliary bus directly to
 * the main bus. Each voice links into the free list and connects loader, resampler, and envelope
 * mixer to the auxiliary bus. Clear virtual-voice pointers, but preserve each sampleOffset and
 * other bytes not written by the constructor or its helpers. Prepend updates without clearing
 * their payloads. Always create one auxiliary bus and select a 160-sample output block.
 * @param synthesizer Writable complete synthesiser storage, valid until audio shutdown.
 * @param configuration Readable resource limits, DMA factory, heap, output rate, and effects.
 * @pre Resource counts are nonnegative and fit the initialised heap. Allocation and DMA-factory
 * construction succeed; failures are not handled. Configuration, synthesiser, and allocated
 * resources do not overlap. Configuration and resource capacities remain stable through helpers.
 * The main bus receives one unchecked source even at zero capacity; heap storage must cover
 * that write. Zero counts preserve the original zero-size allocation and aliasing behaviour.
 * maxVVoices and maxFXBusses are not used; custom effects require their documented parameter
 * stream.
 * @ghidraAddress USA: 0x800853e0
 */
void alSynNew(ALSynth *synthesizer, ALSynConfig *configuration);

/** Initialise a heap at a base rounded up to AL_HEAP_ALIGNMENT.
 * @param heap Writable heap.
 * @param base Start of the heap memory.
 * @param length Byte length recorded unchanged after the alignment adjustment.
 * @ghidraAddress USA: 0x80080320
 */
void alHeapInit(ALHeap *heap, u8 *base, u32 length);

/** Allocate count times size bytes, rounded up to AL_HEAP_ALIGNMENT, from a heap.
 * The memory is not cleared.
 * @param file Unused source-file argument of the SDK debug allocator.
 * @param line Unused source-line argument of the SDK debug allocator.
 * @param heap Heap to allocate from.
 * @param count Number of elements.
 * @param size Element size in bytes.
 * @return Allocated memory, or null when the rounded size exceeds the remaining length.
 * @ghidraAddress USA: 0x80082590
 */
void *alHeapDBAlloc(char *file, s32 line, ALHeap *heap, s32 count, s32 size);

/** Synthesiser registered by alInit, or null before initialisation and after alClose.
 * @ghidraAddress USA: 0x8009a628
 */
extern ALSynth *g_pAudioDriver;

/** Read the tick count of a compressed sequence.
 * @param sequence Sequence to read.
 * @return Total ticks consumed by decoded events.
 * @ghidraAddress USA: 0x80080b3c
 */
s32 alCSeqGetTicks(ALCSeq *sequence);

/** Read the compressed-sequence player's current playback state without posting an event.
 * @param player Readable initialised compressed-sequence player.
 * @return Current state, normally AL_STOPPED, AL_PLAYING, or AL_STOPPING.
 * @ghidraAddress USA: 0x80080e20
 */
s32 alCSPGetState(ALCSPlayer *player);

/** Initialise compressed-sequence state from a sequence-data buffer.
 * Reset track cursors, back-reference state, running status, and tick counters from its header.
 * Read the first variable-length delta of each active track; inactive delta slots retain their
 * previous contents. Convert the unsigned ticks-per-quarter-note field to float, take its
 * double-precision reciprocal, and narrow the result to the state's float timing scale.
 * @param sequence Writable complete compressed-sequence state.
 * @param data Readable complete compressed-sequence header and referenced track streams.
 * @pre Header division is positive. Enabled tracks have valid, terminated initial deltas. Buffer
 * addresses remain valid for every enabled track. State and sequence data do not overlap.
 * @ghidraAddress USA: 0x800808bc
 */
void alCSeqNew(ALCSeq *sequence, u8 *data);

/** Read the tick count of a standard sequence.
 * @param sequence Sequence to read.
 * @return Total ticks consumed from the track.
 * @ghidraAddress USA: 0x80083f68
 */
s32 alSeqGetTicks(ALSeq *sequence);

/** Clear the player list of a synthesiser.
 * @param synthesizer Synthesiser to change.
 * @ghidraAddress USA: 0x800888c0
 */
void ClearAudioSynthPlayers(ALSynth *synthesizer);

/** Prepend a player to a synthesiser with its sample time set to the current sample count.
 * Interrupts are masked during the update.
 * @param synthesizer Synthesiser to change.
 * @param player Player to register.
 * @ghidraAddress USA: 0x800888d0
 */
void alSynAddPlayer(ALSynth *synthesizer, ALPlayer *player);

/** Free a stopped sound slot, clearing the current selection when it selects the slot.
 * A slot that is not stopped is not changed.
 * @param player Sound player.
 * @param sound Slot index.
 * @ghidraAddress USA: 0x80084d00
 */
void alSndpDeallocate(ALSndPlayer *player, s16 sound);

/** Allocate the first free sound slot with default settings.
 * The slot receives AL_DEFAULT_PRIORITY, AL_STOPPED, AL_PAN_CENTER, AL_DEFAULT_FXMIX, a pitch
 * ratio of one, and the sound volume scaled from 0 through 127 to 0 through 32767.
 * @param player Sound player.
 * @param sound Sound to assign.
 * @return Slot index, or AL_SNDP_INVALID_ID when every slot is in use.
 * @ghidraAddress USA: 0x80084c60
 */
s16 alSndpAllocate(ALSndPlayer *player, ALSound *sound);

/** Post AL_SOUND_STOP_EVT for the current sound slot with no delay.
 * @param player Sound player with a valid current slot.
 * @ghidraAddress USA: 0x80084de0
 */
void alSndpStop(ALSndPlayer *player);

/** Post AL_SOUND_PLAY_EVT for the current sound slot when the slot is stopped.
 * @param player Sound player with a valid current slot.
 * @ghidraAddress USA: 0x80084d70
 */
void alSndpPlay(ALSndPlayer *player);

/** Post AL_SOUND_PITCH_EVT for the current sound slot with no delay.
 * @param player Sound player with a valid current slot.
 * @param pitch Pitch ratio.
 * @ghidraAddress USA: 0x80084e50
 */
void alSndpSetPitch(ALSndPlayer *player, f32 pitch);

/** Post AL_SOUND_VOLUME_EVT for the current sound slot with no delay.
 * @param player Sound player with a valid current slot.
 * @param volume Volume, 0 through 32767.
 * @ghidraAddress USA: 0x80084ee0
 */
void alSndpSetVol(ALSndPlayer *player, s16 volume);

/** Post AL_SOUND_PAN_EVT for the current sound slot with no delay.
 * @param player Sound player with a valid current slot.
 * @param pan Pan, with 64 as centre.
 * @ghidraAddress USA: 0x80084f40
 */
void alSndpSetPan(ALSndPlayer *player, u8 pan);

/** Post AL_SOUND_EFFECT_MIX_EVT for the current sound slot with no delay.
 * @param player Sound player with a valid current slot.
 * @param effectMix Effect mix, 0 through 127.
 * @ghidraAddress USA: 0x80084fa0
 */
void alSndpSetFXMix(ALSndPlayer *player, u8 effectMix);

/** Set the priority of a virtual voice.
 * @param synthesizer Unused synthesiser argument.
 * @param voice Voice to change.
 * @param priority New priority.
 * @ghidraAddress USA: 0x80088e30
 */
void alSynSetPriority(ALSynth *synthesizer, ALVoice *voice, s16 priority);

/** Select the sound slot that later sound-player calls change.
 * @param player Sound player.
 * @param sound Slot index.
 * @ghidraAddress USA: 0x80084d50
 */
void alSndpSetSound(ALSndPlayer *player, s16 sound);

/** Set the priority of a sound slot directly, without an event.
 * @param player Sound player.
 * @param sound Slot index.
 * @param priority Voice priority.
 * @ghidraAddress USA: 0x80084eb0
 */
void alSndpSetPriority(ALSndPlayer *player, s16 sound, u8 priority);

/** Read the playback state of the current sound slot.
 * @param player Sound player with a valid current slot.
 * @return AL_STOPPED, AL_PLAYING, or AL_STOPPING.
 * @ghidraAddress USA: 0x80084e30
 */
s32 alSndpGetState(ALSndPlayer *player);

/** Prepend an update to the audio driver's free update list.
 * @param update Update to release.
 * @ghidraAddress USA: 0x800850f8
 */
void __freeParam(ALVoiceUpdate *update);

/** Set the source of an effect. Other selectors are ignored.
 * @param state ALFilter of the effect.
 * @param parameter AL_FILTER_SET_SOURCE.
 * @param value Source filter.
 * @return Zero.
 * @ghidraAddress USA: 0x800884a4
 */
s32 alFxParam(void *state, s32 parameter, void *value);

/** Pull the source bus, downmix auxiliary input, and append delay-section effect commands.
 * Accumulate feedforward, feedback, optional low-pass filtering, and section output gains.
 * Reuse the preceding scratch output only when the next input delay pointer equals the
 * cached input cursor plus the preceding output delay. Advance the ring cursor by count;
 * wrap once only when the cursor is strictly greater than the ring endpoint. Equality
 * preserves the endpoint. Copy accumulated auxiliary-right output to auxiliary-left.
 * @param filter Writable ALFx with a valid source filter and section array.
 * @param output Output slot forwarded to the source callback under its contract.
 * @param count Number of samples, zero through 160, fitting each 320-byte scratch buffer.
 * @param sampleOffset Synthesis sample offset forwarded unchanged to the source callback.
 * @param commands Writable command arena satisfying all source and section helper needs.
 * @return Cursor immediately following all source and effect commands.
 * @pre Ring storage and delay positions satisfy the delay loaders' single-wrap bounds.
 * Optional resampler and low-pass state are valid. The arena does not overlap filter state.
 * @ghidraAddress USA: 0x800884bc
 */
Acmd *alFxPull(void *filter, s16 *output, s32 count, s32 sampleOffset, Acmd *commands);

/** Set one of eight controls in an effect delay section.
 * Subtract two from parameter, select a control with its low three bits, and select a delay
 * with signed division by eight towards zero. Read the signed word at value before dispatch.
 * Align input/output delays down to eight samples. Coefficients and cutoff use their low
 * signed halfword. Rate divides a rounded float by 1000, doubles in double precision, and
 * divides by the current audio-driver output rate. Depth converts a rounded float using
 * the original hundredths-of-a-cent divisor and unsigned wrapped output-minus-input span.
 * Cutoff changes rebuild an existing low-pass filter; a null filter is ignored.
 * @param filter Writable complete ALFx with the selected delay section allocated.
 * @param parameter Encoded section/control; normal values begin at two plus eight times
 * the section index. Controls and encoding constants are declared in fxparamhdl.h.
 * @param value Readable aligned pointer to a signed 32-bit control value, even for null cutoff.
 * @return Zero after every control, including a cutoff with no low-pass filter.
 * @pre Parameter is at least two and selects an allocated section; neither the bounds nor
 * sectionCount are checked. Rate controls require an initialised audio
 * driver with nonzero outputRate. Existing low-pass state satisfies init_lpfilter. Calls are
 * serialised with effect processing. Reload the selected section's low-pass pointer after
 * writing its cutoff and before initialising its coefficients.
 * @ghidraAddress USA: 0x80088248
 */
s32 alFxParamHdl(void *filter, s32 parameter, void *value);

/** Copy the cursor, running status, and tick count of a standard sequence into a marker.
 * @param sequence Sequence to read.
 * @param marker Receives the position; nextEventTicks is not written.
 * @ghidraAddress USA: 0x80083f30
 */
void alSeqGetLoc(ALSeq *sequence, ALSeqMarker *marker);

/** Restore the cursor, running status, and tick count of a standard sequence from a marker.
 * @param sequence Sequence to update.
 * @param marker Position to restore.
 * @ghidraAddress USA: 0x80083f4c
 */
void alSeqSetLoc(ALSeq *sequence, ALSeqMarker *marker);

/** Initialise a filter with handlers and a type, clearing its source and DMEM offsets.
 * @param filter Writable filter.
 * @param pullHandler Command generator.
 * @param parameterHandler Parameter handler.
 * @param type Filter type tag.
 * @ghidraAddress USA: 0x80087740
 */
void alFilterNew(ALFilter *filter,
                 ALFilterPullHandler *pullHandler,
                 ALFilterParameterHandler *parameterHandler,
                 u32 type);

#endif
