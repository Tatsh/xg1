#ifndef XG1_N64_LIBULTRA_AUDIO_SNDPLAYER_H
#define XG1_N64_LIBULTRA_AUDIO_SNDPLAYER_H

/**
 * @file
 * Event handler of the sound player, with its internal event types and timing limits.
 */

#include "n64/libultra/include/audio.h"

/** Internal sound-player event types and envelope scheduling limits. */
enum {
    SNDP_FRAME_EVENT = 5,       /*!< Repost a scheduler heartbeat after frameMicroseconds. */
    SNDP_DECAY_EVENT = 6,       /*!< Apply decay volume unless the decay time is indefinite. */
    SNDP_END_EVENT = 7,         /*!< Stop and free the voice, removing its queued events. */
    SNDP_INDEFINITE_DECAY = -1, /*!< Envelope decay time that suppresses the decay transition. */
    SNDP_VOLUME_RAMP_MICROSECONDS = 1000, /*!< Ramp time for an explicit volume update. */
    SNDP_MAXIMUM_EVENT_TIME = 0x7fffffff  /*!< Maximum signed delay, in microseconds. */
};

/** Minimum requested pitch, compared in double precision. @ghidraAddress USA: 0x8004ce88 */
#define SNDP_MINIMUM_PITCH 0.0001
/** Single-precision replacement for a pitch below the minimum. @ghidraAddress USA: 0x8004ce90 */
#define SNDP_MINIMUM_PITCH_FLOAT 0.0001f

/**
 * Process zero-delay sound events until the next event has a nonzero microsecond delay.
 * Heartbeats repost themselves. Other events operate on their sound-state pointer, with synth
 * changes conditional on playback state. Play starts attack and schedules decay; stop ramps to
 * silence and schedules final release, or frees immediately for a zero release time. End events
 * stop and free the voice and remove all queued events for its state under interrupt exclusion.
 * Attack gain ramps use unscaled attack time; their scheduled decay delay is pitch-scaled.
 * Play ignores the allocation result and still marks the state as playing. Pan combines state
 * and sound pan around centre 64, clamped to 0..127. Volume changes use decayVolume with the
 * fixed volume ramp. Pitch changes clamp below the minimum without rescheduling pending events;
 * effect-mix changes store the incoming byte. Unknown event types perform no synth operation.
 * @param clientData Writable complete ALSndPlayer with an initialised event queue and next event.
 * @return Next event delay in microseconds, also added to currentMicroseconds.
 * @pre Non-heartbeat events have a valid sound-state pointer. Decay events require a sound and
 * envelope. Play and stop require a valid envelope when the sound pointer is nonnull. Envelope
 * times and pitches permit finite conversions after the upper delay clamp. The queue eventually
 * supplies a nonzero delay. Synthesiser and voice interfaces are initialised. Time accumulation
 * fits signed 32 bits.
 * @ghidraAddress USA: 0x800845dc
 */
s32 ProcessSoundPlayerEvents(void *clientData);

#endif
