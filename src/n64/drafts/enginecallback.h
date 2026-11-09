#ifndef XG1_N64_DRAFTS_ENGINECALLBACK_H
#define XG1_N64_DRAFTS_ENGINECALLBACK_H

#include "n64/drafts/continuoussound.h"

/** Engine control limits and first-person response verified from the callback. */
enum {
    ENGINE_SOUND_CENTER_PAN = 64,    /*!< Initial pan and centre before spatialisation. */
    ENGINE_SOUND_PRIORITY = 127,     /*!< Initial sound priority. */
    ENGINE_SOUND_VOLUME_STEP = 2048, /*!< Maximum volume increase and disabled-engine fade step. */
    ENGINE_SOUND_FIRST_PERSON_NUMERATOR = 3,  /*!< Local first-person volume numerator. */
    ENGINE_SOUND_FIRST_PERSON_DENOMINATOR = 4 /*!< Local first-person volume divisor. */
};

/** Initial engine pitch multiplier, 1.0. @ghidraAddress USA: 0x8004bde8 */
extern const f32 g_flEngineSoundInitialPitch;
/** Forward-speed volume response, 16384 in 16.16 units per speed unit.
 * @ghidraAddress USA: 0x8004bdec
 */
extern const f32 g_flEngineSoundVolumeScale;
/** Volume ceiling before first-person scaling, 65536 in 16.16 units.
 * @ghidraAddress USA: 0x8004bdf0
 */
extern const f32 g_flEngineSoundVolumeMaximum;
/** Double-precision pitch response per forward-speed unit, 1/128.
 * @ghidraAddress USA: 0x8004bdf8
 */
extern const f64 g_dEngineSoundPitchScale;
/** Pitch response ceiling before the offset, 2.0. @ghidraAddress USA: 0x8004be00 */
extern const f64 g_dEngineSoundPitchMaximum;
/** Pitch lower comparison bound and offset after the upper clamp, 0.1.
 * @ghidraAddress USA: 0x8004be08
 */
extern const f64 g_dEngineSoundPitchOffset;
/** Pitch stored when the clamped response is at most 0.1, rounded float 0.2.
 * @ghidraAddress USA: 0x8004be10
 */
extern const f32 g_flEngineSoundPitchMinimum;

#endif
