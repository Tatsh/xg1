#ifndef XG1_N64_WINDCALLBACK_H
#define XG1_N64_WINDCALLBACK_H

/**
 * @file
 * Response controls and constants of the racer wind sound callback.
 */

#include "n64/audio/continuoussound.h"
#include "n64/race/followcamera.h"
#include "n64/track/trackcollisiongeometry.h"

/** Wind response controls verified from the callback and its snapshot writer. */
enum {
    WIND_SOUND_MINIMUM_CONTACT_FRAMES = 6,  /*!< First contact count enabling a new wind target. */
    WIND_SOUND_NORMAL_RESPONSE_CONTACT = 0, /*!< Contact kind with pitch saturation at speed 256. */
    WIND_SOUND_EARLY_SATURATION_CONTACT = 1, /*!< Contact kind with pitch saturation at speed 96. */
    WIND_SOUND_CENTER_PAN = 64,              /*!< Pan origin before the signed viewport offset. */
    WIND_SOUND_PRIORITY = 127,               /*!< Initial sound priority. */
    WIND_SOUND_HISTORY_WEIGHT = 7,   /*!< Previous control weight in each eight-part average. */
    WIND_SOUND_RESPONSE_DIVISOR = 8, /*!< Signed integer volume smoothing divisor. */
    WIND_SOUND_FIRST_PERSON_NUMERATOR = 4,  /*!< First-person target volume numerator. */
    WIND_SOUND_FIRST_PERSON_DENOMINATOR = 3 /*!< First-person target volume divisor. */
};

/** Initial pitch multiplier, 2.0. @ghidraAddress USA: 0x8004be14 */
extern const f32 g_flWindSoundInitialPitch;
/** Normal contact pitch response per movement unit, 1/256. @ghidraAddress USA: 0x8004be18 */
extern const f64 g_dWindSoundNormalPitchScale;
/** Normal contact pitch-response ceiling, 1.0. @ghidraAddress USA: 0x8004be20 */
extern const f64 g_dWindSoundNormalPitchMaximum;
/** Normal contact pitch stored at the lower clamp, 0.5. @ghidraAddress USA: 0x8004be28 */
extern const f32 g_flWindSoundNormalPitchMinimum;
/** Normal contact pitch offset after the response clamp, 0.5.
 * @ghidraAddress USA: 0x8004be30
 */
extern const f64 g_dWindSoundNormalPitchOffset;
/** Normal contact target volume per movement unit, 640. @ghidraAddress USA: 0x8004be38 */
extern const f64 g_dWindSoundNormalVolumeScale;
/** Early-saturating contact pitch response per movement unit, 1/96.
 * @ghidraAddress USA: 0x8004be40
 */
extern const f64 g_dWindSoundEarlyPitchScale;
/** Early-saturating contact pitch-response ceiling, 1.0. @ghidraAddress USA: 0x8004be48 */
extern const f64 g_dWindSoundEarlyPitchMaximum;
/** Early-saturating contact pitch stored at the lower clamp, 0.5.
 * @ghidraAddress USA: 0x8004be50
 */
extern const f32 g_flWindSoundEarlyPitchMinimum;
/** Early-saturating contact pitch offset after the response clamp, 0.5.
 * @ghidraAddress USA: 0x8004be58
 */
extern const f64 g_dWindSoundEarlyPitchOffset;
/** Early-saturating contact target volume per movement unit, 768.
 * @ghidraAddress USA: 0x8004be60
 */
extern const f64 g_dWindSoundEarlyVolumeScale;
/** Target volume ceiling before first-person scaling, 65536 in 16.16 units.
 * @ghidraAddress USA: 0x8004be68
 */
extern const f64 g_dWindSoundVolumeMaximum;
/** Previous pitch weight in the smoothed sum, 7.0. @ghidraAddress USA: 0x8004be70 */
extern const f32 g_flWindSoundPitchHistoryWeight;
/** Pitch smoothing factor applied after addition, 1/8. @ghidraAddress USA: 0x8004be74 */
extern const f32 g_flWindSoundPitchResponseScale;

#endif
