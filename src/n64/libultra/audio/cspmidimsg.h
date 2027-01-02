#ifndef XG1_CSPMIDIMSG_H
#define XG1_CSPMIDIMSG_H

/**
 * @file
 * Event handler of the compressed MIDI sequence player and the constants of its MIDI decoding.
 */

#include "audio.h"

/** Tempo in microseconds per quarter note applied when a sequence is bound to the player. */
#define CSP_DEFAULT_MICROSECONDS_PER_QUARTER_NOTE 500000.0f

/** Timing, MIDI message, envelope-phase, and event-type constants of the compressed player. */
enum {
    CSP_DEFAULT_MICROSECONDS_PER_TICK = 488, /*!< Tick length without a bound sequence. */
    CSP_STOP_RELEASE_MICROSECONDS = 50000,   /*!< Release ramp of each voice when play stops. */
    CSP_STOP_EVENT_DELAY = 0x7fffffff, /*!< Stop-event delay that appends after every event. */
    CSP_META_STATUS = 0xff,            /*!< Status byte of a MIDI meta-event. */
    CSP_TEMPO_META_TYPE = 0x51,        /*!< Meta-event type of a tempo change. */
    CSP_TEMPO_HIGH_SHIFT = 16,         /*!< Shift of the high tempo byte. */
    CSP_TEMPO_MIDDLE_SHIFT = 8,        /*!< Shift of the middle tempo byte. */
    CSP_PHASE_DECAY = 1,               /*!< Envelope phase after the decay event. */
    CSP_MIDI_COMMAND_MASK = 0xf0,      /*!< Command bits of a MIDI status byte. */
    CSP_MIDI_CHANNEL_MASK = 0x0f,      /*!< Channel bits of a MIDI status byte. */
    CSP_MIDI_NOTE_OFF = 0x80,          /*!< MIDI note-off command. */
    CSP_MIDI_NOTE_ON = 0x90,           /*!< MIDI note-on command. */
    CSP_MIDI_KEY_PRESSURE = 0xa0,      /*!< MIDI polyphonic key-pressure command. */
    CSP_MIDI_CONTROL_CHANGE = 0xb0,    /*!< MIDI control-change command. */
    CSP_MIDI_PROGRAM_CHANGE = 0xc0,    /*!< MIDI program-change command. */
    CSP_MIDI_CHANNEL_PRESSURE = 0xd0,  /*!< MIDI channel-pressure command. */
    CSP_MIDI_PITCH_BEND = 0xe0,        /*!< MIDI pitch-bend command. */
    CSP_MIDI_VOLUME = 7,               /*!< Channel-volume controller. */
    CSP_MIDI_PAN = 10,                 /*!< Channel-pan controller. */
    CSP_MIDI_PRIORITY = 16,            /*!< Controller that sets the channel priority. */
    CSP_MIDI_SUSTAIN = 64,             /*!< Sustain-pedal controller. */
    CSP_MIDI_EFFECT_MIX = 91,          /*!< Controller that sets the channel effect mix. */
    CSP_SUSTAIN_THRESHOLD = 64,        /*!< Sustain value at which the pedal is down. */
    CSP_PITCH_BEND_CENTER = 8192,      /*!< Fourteen-bit pitch-bend value of no bend. */
    CSP_PITCH_BEND_MSB_SHIFT = 7,      /*!< Shift of the pitch-bend high data byte. */
    CSP_CENTS_PER_SEMITONE = 100,      /*!< Cents per key step in the note pitch. */
    CSP_TREMOLO_ACTIVE = 1,            /*!< Voice oscillator flag of a running tremolo. */
    CSP_VIBRATO_ACTIVE = 2,            /*!< Voice oscillator flag of a running vibrato. */
    CSP_PHASE_ATTACK = 0,              /*!< Envelope phase from note-on to decay. */
    CSP_PHASE_NOTE_ON = 0,             /*!< Note phase of a pressed key without sustain. */
    CSP_PHASE_SUSTAIN = 2,             /*!< Note phase of a key sustained by the pedal. */
    CSP_PHASE_RELEASE = 3,             /*!< Note or envelope phase of a releasing voice. */
    CSP_PHASE_SUSTAIN_RELEASE = 4,     /*!< Note phase of a key released while sustain is down. */
    CSP_ENVELOPE_EVENT = 6,            /*!< Event that starts the decay ramp of a voice. */
    CSP_DURATION_NOTE_OFF_EVENT = 21,  /*!< Note-off event scheduled from a note duration. */
    CSP_TREMOLO_EVENT = 22,            /*!< Tremolo oscillator update event. */
    CSP_VIBRATO_EVENT = 23             /*!< Vibrato oscillator update event. */
};

/**
 * Process compressed sequence events until the next event has a nonzero delay.
 * @param clientData Compressed sequence player registered with the synthesiser.
 * @return Microseconds until the next event.
 * @ghidraAddress USA: 0x80081e0c
 */
s32 HandleCompressedSequencePlayerEvents(void *clientData);

#endif
