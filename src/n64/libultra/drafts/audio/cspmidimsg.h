#ifndef XG1_CSPMIDIMSG_DRAFT_H
#define XG1_CSPMIDIMSG_DRAFT_H

#include "audio.h"

#define CSP_DEFAULT_MICROSECONDS_PER_QUARTER_NOTE 500000.0f

enum {
    CSP_DEFAULT_MICROSECONDS_PER_TICK = 488,
    CSP_STOP_RELEASE_MICROSECONDS = 50000,
    CSP_STOP_EVENT_DELAY = 0x7fffffff,
    CSP_META_STATUS = 0xff,
    CSP_TEMPO_META_TYPE = 0x51,
    CSP_TEMPO_HIGH_SHIFT = 16,
    CSP_TEMPO_MIDDLE_SHIFT = 8,
    CSP_PHASE_DECAY = 1,
    CSP_MIDI_COMMAND_MASK = 0xf0,
    CSP_MIDI_CHANNEL_MASK = 0x0f,
    CSP_MIDI_NOTE_OFF = 0x80,
    CSP_MIDI_NOTE_ON = 0x90,
    CSP_MIDI_KEY_PRESSURE = 0xa0,
    CSP_MIDI_CONTROL_CHANGE = 0xb0,
    CSP_MIDI_PROGRAM_CHANGE = 0xc0,
    CSP_MIDI_CHANNEL_PRESSURE = 0xd0,
    CSP_MIDI_PITCH_BEND = 0xe0,
    CSP_MIDI_VOLUME = 7,
    CSP_MIDI_PAN = 10,
    CSP_MIDI_PRIORITY = 16,
    CSP_MIDI_SUSTAIN = 64,
    CSP_MIDI_EFFECT_MIX = 91,
    CSP_SUSTAIN_THRESHOLD = 64,
    CSP_PITCH_BEND_CENTER = 8192,
    CSP_PITCH_BEND_MSB_SHIFT = 7,
    CSP_CENTS_PER_SEMITONE = 100,
    CSP_TREMOLO_ACTIVE = 1,
    CSP_VIBRATO_ACTIVE = 2,
    CSP_PHASE_ATTACK = 0,
    CSP_PHASE_NOTE_ON = 0,
    CSP_PHASE_SUSTAIN = 2,
    CSP_PHASE_RELEASE = 3,
    CSP_PHASE_SUSTAIN_RELEASE = 4,
    CSP_ENVELOPE_EVENT = 6,
    CSP_DURATION_NOTE_OFF_EVENT = 21,
    CSP_TREMOLO_EVENT = 22,
    CSP_VIBRATO_EVENT = 23
};

/**
 * Process compressed sequence events until the next event has a nonzero delay.
 * @param clientData Compressed sequence player registered with the synthesizer.
 * @return Microseconds until the next event.
 * @ghidraAddress USA: 0x80081e0c
 */
s32 HandleCompressedSequencePlayerEvents(void *clientData);

#endif
