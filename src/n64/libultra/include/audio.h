#ifndef XG1_AUDIO_H
#define XG1_AUDIO_H

#include "abi.h"

typedef struct {
    u32 romAddress;
    u32 length;
} ALSeqData;

/* The trailing array requires four header bytes plus eight bytes per sequence on N64. */
typedef struct {
    u16 revision;
    s16 sequenceCount;
    ALSeqData sequences[1];
} ALSeqFile;

/** @ghidraAddress USA: 0x80080218 */
void alSeqFileNew(ALSeqFile *file, u32 romBase);

typedef struct ALLink {
    struct ALLink *next;
    struct ALLink *previous;
} ALLink;

/** @ghidraAddress USA: 0x80080290 */
void alLink(ALLink *link, ALLink *after);

/** @ghidraAddress USA: 0x80080260 */
void alUnlink(ALLink *link);

enum { AL_CSEQ_TRACK_COUNT = 16 };

/** @ghidraAddress USA: 0x8004ce48 */
extern const f64 g_dMidiMicrosecondsPerSecondToTicks;

/** Double-precision microseconds in a second for standard MIDI timing.
 * @ghidraAddress USA: 0x8004ce50
 */
extern const f64 g_dMidiMicrosecondsPerSecondToSeconds;

/** @ghidraAddress USA: 0x8004c9b8 */
extern const f64 g_dCompressedSequenceMicrosecondsPerSecondToTicks;

/** Double-precision microseconds in a second for compressed-sequence timing.
 * @ghidraAddress USA: 0x8004c9c0
 */
extern const f64 g_dCompressedSequenceMicrosecondsPerSecondToSeconds;

typedef struct {
    u32 trackOffsets[AL_CSEQ_TRACK_COUNT];
    u32 ticksPerQuarterNote;
} ALCSeqData;

typedef struct {
    ALCSeqData *data;
    u32 activeTrackMask;
    f32 quarterNotesPerTick;
    u32 ticks;
    u32 lastDeltaTicks;
    s32 subtractPreviousDelta;
    u8 *trackCursors[AL_CSEQ_TRACK_COUNT];
    u8 *backReferenceCursors[AL_CSEQ_TRACK_COUNT];
    u8 backReferenceBytesRemaining[AL_CSEQ_TRACK_COUNT];
    u8 runningStatus[AL_CSEQ_TRACK_COUNT];
    u32 trackDeltaTicks[AL_CSEQ_TRACK_COUNT];
} ALCSeq;

/** @ghidraAddress USA: 0x80080b44 */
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

typedef struct {
    u32 activeTrackMask;
    s32 ticks;
    u32 lastDeltaTicks;
    u8 *trackCursors[AL_CSEQ_TRACK_COUNT];
    u8 *backReferenceCursors[AL_CSEQ_TRACK_COUNT];
    u8 backReferenceBytesRemaining[AL_CSEQ_TRACK_COUNT];
    u8 runningStatus[AL_CSEQ_TRACK_COUNT];
    u32 trackDeltaTicks[AL_CSEQ_TRACK_COUNT];
} ALCSeqMarker;

/** @ghidraAddress USA: 0x80080360 */
void alCSeqGetLoc(ALCSeq *sequence, ALCSeqMarker *marker);

/** @ghidraAddress USA: 0x80080400 */
void alCSeqSetLoc(ALCSeq *sequence, ALCSeqMarker *marker);

/** Find a compressed-sequence marker at or immediately before a target tick.
 * Reinitialize a temporary sequence from the input's data, then copy its current
 * playback position before each decoded event. Stop after the sequence-end event
 * or when the temporary sequence reaches the target tick. The input sequence's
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

/** Initialize a standard MIDI sequence from one format-zero track.
 * Unsupported headers, formats, track counts, and SMPTE division values leave
 * the cursor at the first rejected field. No error code is returned.
 * @param sequence Writable sequence state.
 * @param data Readable MIDI bytes with at least the header and track chunks.
 * @param byteLength Available byte count stored in the sequence state.
 * @ghidraAddress USA: 0x80084478
 */
void alSeqNew(ALSeq *sequence, u8 *data, s32 byteLength);

/** @ghidraAddress USA: 0x80084268 */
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
    s32 nextEventTicks; /*!< Tick count after decoding that event. */
    s16 lastStatus;     /*!< Running MIDI status at the saved cursor. */
} ALSeqMarker;

/** Find the standard-sequence event boundary at or before a target tick.
 * Scan from the first track event, then restore the input sequence's cursor,
 * tick count, and running status. A zero target selects the track start.
 * @param sequence Readable standard sequence, temporarily advanced during the scan.
 * @param marker Receives the selected cursor and tick state.
 * @param targetTicks Unsigned target tick count.
 * @pre The sequence stream contains all events consumed by the scan.
 * @ghidraAddress USA: 0x80084148
 */
void alSeqNewMarker(ALSeq *sequence, ALSeqMarker *marker, u32 targetTicks);

typedef struct ALBank ALBank;
typedef struct ALVoice ALVoice;
typedef struct ALSequenceVoice ALSequenceVoice;
typedef struct ALPhysicalVoice ALPhysicalVoice;
typedef struct ALWaveTable ALWaveTable;
typedef struct ALSound ALSound;
typedef struct ALSoundState ALSoundState;
typedef struct ALSynth ALSynth;
typedef struct ALEnvelope ALEnvelope;
typedef struct ALKeyMap ALKeyMap;

struct ALEnvelope {
    s32 attackTime;
    s32 decayTime;
    s32 releaseTime;
    u8 attackVolume;
    u8 decayVolume;
};

struct ALKeyMap {
    u8 velocityMin;
    u8 velocityMax;
    u8 keyMin;
    u8 keyMax;
    u8 keyBase;
    s8 detune;
};

struct ALSound {
    ALEnvelope *envelope;
    ALKeyMap *keyMap;
    ALWaveTable *waveTable;
    u8 pan;
    u8 volume;
    u8 flags;
};

/* The trailing sound array requires sixteen header bytes plus four bytes per sound on N64. */
typedef struct {
    u8 volume;
    u8 pan;
    u8 priority;
    u8 flags;
    u8 tremoloType;
    u8 tremoloRate;
    u8 tremoloDepth;
    u8 tremoloDelay;
    u8 vibratoType;
    u8 vibratoRate;
    u8 vibratoDepth;
    u8 vibratoDelay;
    s16 pitchBendRange;
    s16 soundCount;
    ALSound *sounds[1];
} ALInstrument;

/* The trailing instrument array requires twelve header bytes plus four bytes per program on N64. */
struct ALBank {
    s16 instrumentCount;
    u8 flags;
    s32 sampleRate;
    ALInstrument *percussion;
    ALInstrument *instruments[1];
};

enum { AL_MIDI_PERCUSSION_CHANNEL = 9 };

typedef struct {
    ALInstrument *instrument;
    s16 pitchBendRange;
    u8 effectId;
    u8 pan;
    u8 priority;
    u8 volume;
    u8 effectMix;
    u8 sustain;
    f32 pitchBend;
} ALChanState;

typedef struct {
    u32 deltaTicks;
    u8 status;
    u8 data1;
    u8 data2;
    u32 durationTicks;
} ALSequenceMidiPayload;

typedef struct {
    u32 deltaTicks;
    u8 status;
    u8 type;
    u8 length;
    u8 tempoHigh;
    u8 tempoMiddle;
    u8 tempoLow;
} ALSequenceTempoPayload;

typedef struct {
    ALVoice *voice;
    s32 rampMicroseconds;
    u8 volume;
} ALSequenceVoiceRampPayload;

typedef struct {
    ALSequenceVoice *voice;
    void *state;
    u8 channel;
} ALSequenceOscillatorPayload;

typedef struct {
    u8 channel;
    u8 priority;
} ALSequenceChannelPriorityPayload;

typedef struct {
    ALSeqMarker *start;
    ALSeqMarker *end;
    s32 count;
} ALSequenceLoopPayload;

typedef union {
    f32 pitch;
    s16 volume;
    u8 pan;
    u8 effectMix;
} ALSoundEventValue;

typedef struct {
    ALSoundState *state;
    ALSoundEventValue value;
} ALSoundEventPayload;

typedef union {
    ALSequenceMidiPayload midiEvent;
    ALSequenceTempoPayload tempoEvent;
    ALSequenceVoiceRampPayload voiceRamp;
    ALSequenceOscillatorPayload oscillator;
    ALSequenceChannelPriorityPayload channelPriority;
    ALSequenceLoopPayload loop;
    ALBank *bank;
    ALCSeq *sequence;
    ALSeq *standardSequence;
    ALVoice *noteEndVoice;
    s16 volume;
    ALSoundEventPayload sound;
} ALAudioEventPayload;

typedef struct {
    s16 type;
    ALAudioEventPayload payload;
} ALAudioEvent;

typedef struct {
    ALLink node;
    s32 delta;
    ALAudioEvent event;
} ALEventListItem;

/** Audio event queue sentinel values. */
enum {
    AL_EVENT_QUEUE_EMPTY = -1,             /*!< No queued event was available. */
    AL_EVENT_QUEUE_TAIL_DELAY = 0x7fffffff /*!< Append after all queued events. */
};

enum {
    AL_SEQ_REF_EVT = 0,
    AL_SEQ_MIDI_EVT = 1,
    AL_SEQP_MIDI_EVT = 2,
    AL_TEMPO_EVT = 3,
    AL_SEQ_END_EVT = 4,
    AL_NOTE_END_EVT = 5,
    AL_SEQP_ENV_EVT = 6,
    AL_SEQP_META_EVT = 7,
    AL_SEQP_API_EVT = 9,
    AL_SEQP_VOL_EVT = 10,
    AL_SEQP_LOOP_EVT = 11,
    AL_SEQP_PRIORITY_EVT = 12,
    AL_SEQP_SEQ_EVT = 13,
    AL_SEQP_BANK_EVT = 14,
    AL_SEQP_PLAY_EVT = 15,
    AL_SEQP_STOP_EVT = 16,
    AL_SEQP_STOPPING_EVT = 17,
    AL_TRACK_END = 18,
    AL_CSP_LOOPSTART = 19,
    AL_CSP_LOOPEND = 20,
    AL_CSP_NOTEOFF_EVT = 21,
    AL_TREM_OSC_EVT = 22,
    AL_VIB_OSC_EVT = 23
};

enum {
    AL_MIDI_ChannelMask = 0x0f,
    AL_MIDI_StatusMask = 0xf0,
    AL_MIDI_NoteOff = 0x80,
    AL_MIDI_NoteOn = 0x90,
    AL_MIDI_PolyKeyPressure = 0xa0,
    AL_MIDI_ControlChange = 0xb0,
    AL_MIDI_ProgramChange = 0xc0,
    AL_MIDI_ChannelPressure = 0xd0,
    AL_MIDI_PitchBendChange = 0xe0,
    AL_MIDI_VOLUME_CTRL = 7,
    AL_MIDI_PAN_CTRL = 10,
    AL_MIDI_PRIORITY_CTRL = 16,
    AL_MIDI_FX_CTRL_0 = 20,
    AL_MIDI_FX_CTRL_1 = 21,
    AL_MIDI_FX_CTRL_2 = 22,
    AL_MIDI_FX_CTRL_3 = 23,
    AL_MIDI_FX_CTRL_4 = 24,
    AL_MIDI_FX_CTRL_5 = 25,
    AL_MIDI_FX_CTRL_6 = 26,
    AL_MIDI_FX_CTRL_7 = 27,
    AL_MIDI_SUSTAIN_CTRL = 64,
    AL_MIDI_FX1_CTRL = 91,
    AL_MIDI_FX3_CTRL = 93
};

enum {
    AL_SOUND_PLAY_EVT = 0,
    AL_SOUND_STOP_EVT = 1,
    AL_SOUND_PAN_EVT = 2,
    AL_SOUND_VOLUME_EVT = 3,
    AL_SOUND_PITCH_EVT = 4,
    AL_SOUND_EFFECT_MIX_EVT = 8
};

typedef struct {
    ALLink freeList;
    ALLink allocList;
    s32 eventCount;
} ALEventQueue;

/** @ghidraAddress USA: 0x8008112c */
void alEvtqNew(ALEventQueue *queue, ALEventListItem *items, s32 itemCount);

/** @ghidraAddress USA: 0x800810a0 */
s32 alEvtqNextEvent(ALEventQueue *queue, ALAudioEvent *event);

/** @ghidraAddress USA: 0x800811a0 */
void alCopy(void *source, void *destination, s32 length);

typedef s32 ALPlayerVoiceHandler(void *player);

typedef struct ALPlayer {
    struct ALPlayer *next;
    void *clientData;
    ALPlayerVoiceHandler *handler;
    s32 callbackMicroseconds;
    s32 sampleTime;
} ALPlayer;

typedef s32
ALSequenceOscillatorInit(void **state, f32 *initialValue, u8 type, u8 rate, u8 depth, u8 delay);
typedef s32 ALSequenceOscillatorUpdate(void *state, f32 *value);
typedef void ALSequenceOscillatorStop(void *state);

typedef struct {
    ALPlayer player;
    ALSynth *synthesizer;
    ALSeq *sequence;
    s32 currentMicroseconds;
    ALBank *bank;
    s32 microsecondsPerTick;
    s32 nextDeltaMicroseconds;
    s32 state;
    u16 channelMask;
    s16 volume;
    u8 channelCount;
    u8 debugFlags;
    ALAudioEvent nextEvent;
    ALEventQueue eventQueue;
    s32 frameMicroseconds;
    ALChanState *channels;
    ALSequenceVoice *activeVoiceHead;
    ALSequenceVoice *activeVoiceTail;
    ALSequenceVoice *freeVoices;
    ALSequenceOscillatorInit *initOscillator;
    ALSequenceOscillatorUpdate *updateOscillator;
    ALSequenceOscillatorStop *stopOscillator;
    ALSeqMarker *loopStart;
    ALSeqMarker *loopEnd;
    s32 loopCount;
} ALSeqPlayer;

typedef struct {
    ALPlayer player;
    ALSynth *synthesizer;
    ALCSeq *sequence;
    s32 currentMicroseconds;
    ALBank *bank;
    s32 microsecondsPerTick;
    s32 nextDeltaMicroseconds;
    s32 state;
    u16 channelMask;
    s16 volume;
    u8 channelCount;
    u8 debugFlags;
    ALAudioEvent nextEvent;
    ALEventQueue eventQueue;
    s32 frameMicroseconds;
    ALChanState *channels;
    ALSequenceVoice *activeVoiceHead;
    ALSequenceVoice *activeVoiceTail;
    ALSequenceVoice *freeVoices;
    ALSequenceOscillatorInit *initOscillator;
    ALSequenceOscillatorUpdate *updateOscillator;
    ALSequenceOscillatorStop *stopOscillator;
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

/** @ghidraAddress USA: 0x80080f0c */
void alEvtqFlush(ALEventQueue *queue);

/** @ghidraAddress USA: 0x80080e60 */
void alEvtqFlushType(ALEventQueue *queue, s16 type);

/** @ghidraAddress USA: 0x80080e30 */
void alCSPPlay(ALCSPlayer *player);

/** @ghidraAddress USA: 0x80081330 */
void alCSPStop(ALCSPlayer *player);

/** @ghidraAddress USA: 0x80081360 */
void __CSPPostNextSeqEvent(ALCSPlayer *player);

/** Select unlimited repeats for waveform and sequence loops. */
enum {
    AL_LOOP_FOREVER = -1 /*!< All bits set when stored in a thirty-two-bit loop count. */
};

/** @ghidraAddress USA: 0x80082a70 */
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

/** Read one variable-length delta from a standard MIDI sequence.
 * @param[in,out] sequence Sequence whose location advances past the delta.
 * @return Decoded delta tick count.
 * @pre The sequence and all encoded bytes read must be valid.
 * @ghidraAddress USA: 0x80083f78
 */
u32 ReadMidiVariableLengthValue(ALSeq *sequence);

/** Decode the next event from a standard MIDI sequence.
 * The sequence location and elapsed ticks advance. Tempo and end-of-track meta
 * events clear running status; other meta events preserve the output event.
 * @param[in,out] sequence Writable sequence with an available encoded event.
 * @param[in,out] event Writable event; fields unused by the decoded event are preserved.
 * @pre The sequence stream contains every byte consumed by the event.
 * @ghidraAddress USA: 0x80083fc4
 */
void alSeqNextEvent(ALSeq *sequence, ALAudioEvent *event);

/** Apply a standard MIDI tempo meta-event to the sequence player's tick duration.
 * Other events leave the player unchanged. Without a sequence, the tempo event selects
 * the SDK's default 488 microseconds per tick.
 * @param event Readable standard MIDI event.
 * @param player Writable sequence player.
 * @ghidraAddress USA: 0x80082b4c
 */
void __handleMetaMsg(ALAudioEvent *event, ALSeqPlayer *player);

/**
 * Find the earliest delta among active compressed-sequence tracks.
 * Optionally subtract the last event delta from each active track, then clear that flag.
 * @param sequence Writable compressed-sequence playback state.
 * @param deltaTicks Receives the least unsigned track delta when a track is active.
 * @return One when at least one track is active; zero leaves deltaTicks untouched.
 * @ghidraAddress USA: 0x80080cac
 */
char __alCSeqNextDelta(ALCSeq *sequence, s32 *deltaTicks);

/** @ghidraAddress USA: 0x80081220 */
void alCSPSetBank(ALCSPlayer *player, ALBank *bank);

/** @ghidraAddress USA: 0x80081260 */
void alCSPSetChlPriority(ALCSPlayer *player, u8 channel, u8 priority);

/** @ghidraAddress USA: 0x800812b0 */
void alCSPSetSeq(ALCSPlayer *player, ALCSeq *sequence);

/** @ghidraAddress USA: 0x800812f0 */
void alCSPSetVol(ALCSPlayer *player, s16 volume);

/** @ghidraAddress USA: 0x800825f0 */
void __setInstChanState(ALSeqPlayer *player, ALInstrument *instrument, s32 channel);

/** @ghidraAddress USA: 0x800826c4 */
void __initFromBank(ALSeqPlayer *player, ALBank *bank);

/** @ghidraAddress USA: 0x80083d34 */
void __initChanState(ALSeqPlayer *player);

/** @ghidraAddress USA: 0x80082644 */
void __resetPerfChanState(ALSeqPlayer *player, s32 channel);

struct ALVoice {
    ALLink link;
    ALPhysicalVoice *physicalVoice;
    ALWaveTable *waveTable;
    void *clientData;
    s16 state;
    s16 priority;
    s16 effectBus;
    s16 unityPitch;
};

typedef struct {
    s16 priority;
    s16 effectBus;
    u8 unityPitch;
} ALVoiceConfig;

/** Allocate and attach a physical voice, stealing a lower-priority voice if needed.
 * A stolen voice receives a volume ramp and, when an update slot remains, a stop event.
 * The outgoing virtual voice loses its physical-voice link before the new one is attached.
 * @param synthesizer Synthesizer with initialised voice lists and update storage.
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

struct ALSequenceVoice {
    ALSequenceVoice *next;
    ALVoice voice;
    ALSound *sound;
    s32 envelopeEndMicroseconds;
    f32 basePitch;
    f32 vibratoRatio;
    u8 envelopeGain;
    u8 channel;
    u8 key;
    u8 velocity;
    u8 envelopePhase;
    u8 phase;
    u8 tremoloVolume;
    u8 oscillatorFlags;
};

/** @ghidraAddress USA: 0x800827a4 */
s16 __vsVol(ALSequenceVoice *voice, ALSeqPlayer *player);

/** @ghidraAddress USA: 0x80082a00 */
void __unmapVoice(ALSeqPlayer *player, ALVoice *voice);

/** @ghidraAddress USA: 0x80082c80 */
ALSequenceVoice *__mapVoice(ALSeqPlayer *player, u8 key, u8 velocity, u8 channel);

#define AL_PHASE_RELEASE 3
#define AL_PHASE_SUSTREL 4

/** @ghidraAddress USA: 0x80082c0c */
ALSequenceVoice *__lookupVoice(ALSeqPlayer *player, u8 key, u8 channel);

/** @ghidraAddress USA: 0x80082cf0 */
ALSound *__lookupSoundQuick(ALSeqPlayer *player, u8 key, u8 velocity, u8 channel);

/** @ghidraAddress USA: 0x80082958 */
char __voiceNeedsNoteKill(ALSeqPlayer *player, ALVoice *voice, s32 killTime);

/** @ghidraAddress USA: 0x80082780 */
s32 __vsDelta(ALSequenceVoice *voice, s32 currentMicroseconds);

/** Begin releasing a sequence voice and schedule its note-end event.
 * Removes pending envelope events for the voice before starting its release ramp.
 * @param player Sequence player whose event queue and clock are updated.
 * @param voice Voice to release, with an attached sequence voice in client data.
 * @param microseconds Duration of the volume ramp and delay until note end.
 * @pre The player, synthesizer, voice, and voice client data are valid.
 * @ghidraAddress USA: 0x8008282c
 */
void __seqpReleaseVoice(ALSeqPlayer *player, ALVoice *voice, s32 microseconds);

enum { AL_OSC_TREMOLO = 1, AL_OSC_VIBRATO = 2 };

/** @ghidraAddress USA: 0x80083c30 */
void __seqpStopOsc(ALSeqPlayer *player, ALSequenceVoice *voice);

#define AL_PAN_LEFT 0
#define AL_PAN_CENTER 64
#define AL_PAN_RIGHT 127
#define AL_VOL_FULL 127
#define AL_DEFAULT_FXMIX 0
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

/** @ghidraAddress USA: 0x80082bc4 */
u8 __vsPan(ALSequenceVoice *voice, ALSeqPlayer *player);

typedef struct {
    s32 volume;
    s32 rampSamples;
} ALVoiceVolumeRamp;

typedef struct {
    f32 pitch;
    s16 volume;
    u8 pan;
    u8 effectMix;
    s32 rampSamples;
    ALWaveTable *waveTable;
} ALVoiceStartParameters;

typedef union {
    f32 pitch;
    s32 pan;
    s32 effectMix;
    ALPhysicalVoice *physicalVoice;
    ALWaveTable *waveTable;
    ALVoiceVolumeRamp volumeRamp;
    ALVoiceStartParameters start;
} ALVoiceUpdatePayload;

typedef struct ALVoiceUpdate {
    struct ALVoiceUpdate *next;
    s32 sampleTime;
    s16 type;
    s16 unityPitch;
    ALVoiceUpdatePayload payload;
} ALVoiceUpdate;

/** @ghidraAddress USA: 0x80085110 */
ALVoiceUpdate *__allocParam(void);

typedef Acmd *
ALFilterPullHandler(void *filter, s16 *output, s32 count, s32 sampleOffset, Acmd *commands);
typedef s32 ALFilterParameterHandler(void *filter, s32 parameter, void *value);

typedef struct ALFilter {
    struct ALFilter *source;
    ALFilterPullHandler *pullHandler;
    ALFilterParameterHandler *parameterHandler;
    s16 inputDmem;
    s16 outputDmem;
    u32 type;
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
#define AL_FILTER_ADD_SOURCE 2
#define AL_FILTER_FREE_VOICE 0
#define AL_FILTER_SET_SOURCE 1
#define AL_FILTER_RESET 4
#define AL_FILTER_START 9
#define AL_FILTER_SET_DRAM 6
#define AL_FILTER_ADD_UPDATE 3
#define AL_FILTER_STOP_VOICE 15
#define AL_FILTER_START_VOICE 14
#define AL_FILTER_START_VOICE_ALT 13
#define AL_FILTER_SET_PITCH 7
#define AL_FILTER_SET_UNITY_PITCH 8
#define AL_FILTER_SET_VOLUME 11
#define AL_FILTER_SET_PAN 12
#define AL_FILTER_SET_FXAMT 16
#define AL_MAIN_L_OUT 1088
#define AL_MAIN_R_OUT 1408
#define AL_AUX_L_OUT 1728
#define AL_AUX_R_OUT 2048

/** @ghidraAddress USA: 0x80085724 */
void alMainBusNew(ALBusFilter *bus, ALFilter **sources, s32 capacity);

/** @ghidraAddress USA: 0x80085778 */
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

/** @ghidraAddress USA: 0x80086a00 */
Acmd *alAuxBusPull(void *state, s16 *output, s32 count, s32 sampleOffset, Acmd *commands);

typedef struct {
    ALFilter filter;
    s32 outputAddress;
    s32 firstFrame;
} ALSaveFilter;

/** @ghidraAddress USA: 0x800856e0 */
void alSaveNew(ALSaveFilter *filter);

/** @ghidraAddress USA: 0x80088834 */
Acmd *alSavePull(void *filter, s16 *output, s32 count, s32 sampleOffset, Acmd *commands);

/** @ghidraAddress USA: 0x80088800 */
s32 alSaveParam(void *filter, s32 parameter, void *value);

/** @ghidraAddress USA: 0x800869d0 */
s32 alAuxBusParam(ALBusFilter *bus, s32 parameter, ALFilter *source);

/** @ghidraAddress USA: 0x80087760 */
s32 alMainBusParam(ALBusFilter *bus, s32 parameter, ALFilter *source);

struct ALSoundState {
    ALVoice voice;
    ALSound *sound;
    s16 priority;
    f32 pitch;
    s32 state;
    s16 volume;
    u8 pan;
    u8 effectMix;
};

typedef struct {
    ALPlayer player;
    ALEventQueue eventQueue;
    ALAudioEvent nextEvent;
    ALSynth *synthesizer;
    s32 currentSound;
    ALSoundState *states;
    s32 soundCount;
    s32 frameMicroseconds;
    s32 nextDeltaMicroseconds;
    s32 currentMicroseconds;
} ALSndPlayer;

#define AL_STOPPED 0
#define AL_STOPPING 2
#define AL_PLAYING 1
#define AL_SNDP_INVALID_ID (-1)

#define AL_HEAP_ALIGNMENT 16U

typedef struct {
    u8 *base;
    u8 *current;
    u32 length;
    u32 allocationCount;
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
typedef struct ALDelay ALDelay;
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
 * @param synthesizer Writable synthesizer containing the selected auxiliary bus.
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
typedef s16 ENVMIX_STATE[40];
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
 * lastSample is in 0..15 for ADPCM; zero supplies no cached decoded samples.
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

/** @ghidraAddress USA: 0x80085e80 */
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

/** @ghidraAddress USA: 0x800857cc */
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
 * Pitch uses the bits of the value argument.
 * @ghidraAddress USA: 0x800878b0
 */
s32 alResampleParam(void *filter, s32 parameter, void *value);

typedef struct {
    ALFilter filter;
    ENVMIX_STATE *state;
    s16 pan;
    s16 volume;
    s16 currentVolumeLeft;
    s16 currentVolumeRight;
    s16 dryAmount;
    s16 wetAmount;
    u16 leftRateLow;
    s16 leftRateHigh;
    s16 leftTarget;
    u16 rightRateLow;
    s16 rightRateHigh;
    s16 rightTarget;
    s32 delta;
    s32 segmentEnd;
    s32 first;
    ALVoiceUpdate *controlList;
    ALVoiceUpdate *controlTail;
    ALFilter **sources;
    s32 motion;
} ALEnvMixer;

/** @ghidraAddress USA: 0x800858fc */
void alEnvmixerNew(ALEnvMixer *mixer, ALHeap *heap);

/** @ghidraAddress USA: 0x800871ec */
Acmd *alEnvmixerPull(void *filter, s16 *output, s32 count, s32 sampleOffset, Acmd *commands);

/** @ghidraAddress USA: 0x80086bf4 */
s32 alEnvmixerParam(void *filter, s32 parameter, void *value);

struct ALPhysicalVoice {
    ALLink link;
    ALVoice *virtualVoice;
    ALFilter *channelFilter;
    ALLoadFilter decoder;
    ALResampler resampler;
    ALEnvMixer envelopeMixer;
    s32 sampleOffset;
};

struct ALSynth {
    ALPlayer *head;
    ALLink freeVoices;
    ALLink allocatedVoices;
    ALLink pendingVoices;
    s32 parameterSamples;
    s32 currentSamples;
    ALDmaFactory *dmaFactory;
    ALHeap *heap;
    ALVoiceUpdate *freeUpdates;
    ALBusFilter *mainBus;
    ALAuxBus *auxiliaryBus;
    ALSaveFilter *outputFilter;
    s32 maxPhysicalVoices;
    s32 auxiliaryBusCount;
    s32 outputRate;
    s32 maxOutputSamples;
};

/** @ghidraAddress USA: 0x80085060 */
void _freePVoice(ALSynth *synthesizer, ALPhysicalVoice *voice);

/** @ghidraAddress USA: 0x80093ea0 */
s32 SelectPhysicalSynthVoiceForPriority(ALSynth *synthesizer,
                                        ALPhysicalVoice **output,
                                        s16 priority);

/** @ghidraAddress USA: 0x80085098 */
void _collectPVoices(ALSynth *synthesizer);

/** @ghidraAddress USA: 0x800889d0 */
void alSynStopVoice(ALSynth *synthesizer, ALVoice *voice);

/** @ghidraAddress USA: 0x80088920 */
void alSynFreeVoice(ALSynth *synthesizer, ALVoice *voice);

/** @ghidraAddress USA: 0x80088a50 */
void alSynStartVoice(ALSynth *synthesizer, ALVoice *voice, ALWaveTable *waveTable);

/** @ghidraAddress USA: 0x80088ae0 */
void alSynStartVoiceParams(ALSynth *synthesizer,
                           ALVoice *voice,
                           ALWaveTable *waveTable,
                           f32 pitch,
                           s16 volume,
                           u8 pan,
                           u8 effectMix,
                           s32 microseconds);

/** @ghidraAddress USA: 0x80088bd0 */
void alSynSetPitch(ALSynth *synthesizer, ALVoice *voice, f32 pitchMultiplier);

/** @ghidraAddress USA: 0x80088c60 */
void alSynSetVol(ALSynth *synthesizer, ALVoice *voice, s16 volume, s32 rampMicroseconds);

/**
 * Convert a microsecond interval to the nearest aligned synthesis sample count.
 * Multiply in float precision, divide by one million in double precision, add a
 * half-sample bias, truncate, and round down to a multiple of sixteen.
 * @param synthesizer Synthesizer supplying its output sample rate.
 * @param microseconds Signed interval in microseconds.
 * @return Truncated sample count with the low four bits cleared.
 * @pre The intermediate result is finite and representable as a signed 32-bit integer.
 * @ghidraAddress USA: 0x80085008
 */
s32 _timeToSamples(ALSynth *synthesizer, s32 microseconds);

/** @ghidraAddress USA: 0x80088da0 */
void alSynSetPan(ALSynth *synthesizer, ALVoice *voice, u8 pan);

/** @ghidraAddress USA: 0x80088d00 */
void alSynSetFXMix(ALSynth *synthesizer, ALVoice *voice, u8 effectMix);

/** @ghidraAddress USA: 0x800802ec */
void alInit(ALSynth *synthesizer, ALSynConfig *configuration);

/** @ghidraAddress USA: 0x800802b4 */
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

/** @ghidraAddress USA: 0x80080320 */
void alHeapInit(ALHeap *heap, u8 *base, u32 length);

/** @ghidraAddress USA: 0x80082590 */
void *alHeapDBAlloc(char *file, s32 line, ALHeap *heap, s32 count, s32 size);

/** @ghidraAddress USA: 0x8009a628 */
extern ALSynth *g_pAudioDriver;

/** @ghidraAddress USA: 0x80080b3c */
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

/** @ghidraAddress USA: 0x80083f68 */
s32 alSeqGetTicks(ALSeq *sequence);

/** @ghidraAddress USA: 0x800888c0 */
void ClearAudioSynthPlayers(ALSynth *synthesizer);

/** @ghidraAddress USA: 0x800888d0 */
void alSynAddPlayer(ALSynth *synthesizer, ALPlayer *player);

/** @ghidraAddress USA: 0x80084d00 */
void alSndpDeallocate(ALSndPlayer *player, s16 sound);

/** @ghidraAddress USA: 0x80084c60 */
s16 alSndpAllocate(ALSndPlayer *player, ALSound *sound);

/** @ghidraAddress USA: 0x80084de0 */
void alSndpStop(ALSndPlayer *player);

/** @ghidraAddress USA: 0x80084d70 */
void alSndpPlay(ALSndPlayer *player);

/** @ghidraAddress USA: 0x80084e50 */
void alSndpSetPitch(ALSndPlayer *player, f32 pitch);

/** @ghidraAddress USA: 0x80084ee0 */
void alSndpSetVol(ALSndPlayer *player, s16 volume);

/** @ghidraAddress USA: 0x80084f40 */
void alSndpSetPan(ALSndPlayer *player, u8 pan);

/** @ghidraAddress USA: 0x80084fa0 */
void alSndpSetFXMix(ALSndPlayer *player, u8 effectMix);

/** @ghidraAddress USA: 0x80088e30 */
void alSynSetPriority(ALSynth *synthesizer, ALVoice *voice, s16 priority);

/** @ghidraAddress USA: 0x80084d50 */
void alSndpSetSound(ALSndPlayer *player, s16 sound);

/** @ghidraAddress USA: 0x80084eb0 */
void alSndpSetPriority(ALSndPlayer *player, s16 sound, u8 priority);

/** @ghidraAddress USA: 0x80084e30 */
s32 alSndpGetState(ALSndPlayer *player);

/** @ghidraAddress USA: 0x800850f8 */
void __freeParam(ALVoiceUpdate *update);

/** @ghidraAddress USA: 0x800884a4 */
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

/** @ghidraAddress USA: 0x80083f30 */
void alSeqGetLoc(ALSeq *sequence, ALSeqMarker *marker);

/** @ghidraAddress USA: 0x80083f4c */
void alSeqSetLoc(ALSeq *sequence, ALSeqMarker *marker);

/** @ghidraAddress USA: 0x80087740 */
void alFilterNew(ALFilter *filter,
                 ALFilterPullHandler *pullHandler,
                 ALFilterParameterHandler *parameterHandler,
                 u32 type);

#endif
