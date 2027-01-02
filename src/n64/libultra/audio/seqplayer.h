#ifndef XG1_N64_LIBULTRA_AUDIO_SEQPLAYER_H
#define XG1_N64_LIBULTRA_AUDIO_SEQPLAYER_H

/**
 * @file
 * Event handler of the standard MIDI sequence player and the constants of its note timing.
 */

#include "audio.h"

/** Tempo in microseconds per quarter note applied when a sequence is bound to the player. */
#define SEQP_DEFAULT_MICROSECONDS_PER_QUARTER_NOTE 500000.0f

/** Timing, envelope-phase, and MIDI-scaling constants of the standard sequence player. */
enum {
    SEQP_DEFAULT_MICROSECONDS_PER_TICK = 488, /*!< Tick length without a bound sequence. */
    SEQP_MINIMUM_ENVELOPE_RAMP_MICROSECONDS =
        1000, /*!< Ramp used by __vsDelta once the envelope end time has passed. */
    SEQP_STOP_RELEASE_MICROSECONDS = 50000, /*!< Release ramp of each voice when play stops. */
    SEQP_STOP_EVENT_DELAY = 0x7fffffff,     /*!< Stop-event delay that appends after every event. */
    SEQP_PHASE_ATTACK = 0,                  /*!< Envelope phase from note-on to the decay event. */
    SEQP_PHASE_DECAY = 1,                   /*!< Envelope phase after the decay event. */
    SEQP_PHASE_NOTE_ON = 0,                 /*!< Note phase of a pressed key without sustain. */
    SEQP_PHASE_SUSTAIN = 2,                 /*!< Note phase of a key sustained by the pedal. */
    SEQP_PHASE_RELEASE = 3,                 /*!< Note or envelope phase of a releasing voice. */
    SEQP_PHASE_SUSTAIN_RELEASE = 4, /*!< Note phase of a key released while sustain is down. */
    SEQP_SUSTAIN_THRESHOLD = 64,    /*!< Sustain controller value at which the pedal is down. */
    SEQP_PITCH_BEND_CENTER = 8192,  /*!< Fourteen-bit pitch-bend value of no bend. */
    SEQP_PITCH_BEND_MSB_SHIFT = 7,  /*!< Shift of the pitch-bend high data byte. */
    SEQP_CENTS_PER_SEMITONE = 100   /*!< Cents per key step in the note pitch. */
};

/** Dispatch the sequence player's queued events until the next event is due.
 * @param clientData The ALSeqPlayer registered with the synthesiser by alSeqpNew.
 * @return Microseconds until the next queued event, also added to currentMicroseconds.
 * @ghidraAddress USA: 0x8008360c
 */
s32 HandleStandardSequencePlayerEvents(void *clientData);

#endif
