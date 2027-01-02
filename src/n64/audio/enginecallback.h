#ifndef XG1_N64_ENGINECALLBACK_H
#define XG1_N64_ENGINECALLBACK_H

/**
 * @file
 * Control limits and constants of the racer engine sound callback.
 */

#include "n64/audio/continuoussound.h"

/** Engine control limits and first-person response verified from the callback. */
enum {
    ENGINE_SOUND_CENTER_PAN = 64,    /*!< Initial pan and centre before spatialisation. */
    ENGINE_SOUND_PRIORITY = 127,     /*!< Initial sound priority. */
    ENGINE_SOUND_VOLUME_STEP = 2048, /*!< Maximum volume increase and disabled-engine fade step. */
    ENGINE_SOUND_FIRST_PERSON_NUMERATOR = 3,  /*!< Local first-person volume numerator. */
    ENGINE_SOUND_FIRST_PERSON_DENOMINATOR = 4 /*!< Local first-person volume divisor. */
};

/** Initial engine pitch multiplier. */
#define ENGINE_SOUND_INITIAL_PITCH 1.0f
/** Forward-speed volume response, 16384 in 16.16 units per speed unit. */
#define ENGINE_SOUND_VOLUME_SCALE 16384.0f
/** Volume ceiling before first-person scaling, 65536 in 16.16 units. */
#define ENGINE_SOUND_VOLUME_MAXIMUM 65536.0f
/** Double-precision pitch response per forward-speed unit, 1/128. */
#define ENGINE_SOUND_PITCH_SCALE 0.0078125
/** Pitch response ceiling before the offset. */
#define ENGINE_SOUND_PITCH_MAXIMUM 2.0
/** Pitch lower comparison bound and offset after the upper clamp. */
#define ENGINE_SOUND_PITCH_OFFSET 0.1
/** Pitch stored when the clamped response is at most the offset. */
#define ENGINE_SOUND_PITCH_MINIMUM 0.2f

#endif
