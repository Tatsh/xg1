#ifndef XG1_SOUNDEFFECTUPDATE_H
#define XG1_SOUNDEFFECTUPDATE_H

/**
 * @file
 * Sound player state, change flags, and control limits of the sound effect slot update.
 */

#include "audio.h"
#include "n64/audio/sound.h"

/** Sample count, per-slot change flags, and control limits of the slot update. */
enum {
    SOUND_EFFECT_SAMPLE_COUNT = 49,    /*!< Number of entries in the sample rate table. */
    SOUND_EFFECT_CHANGE_PLAY = 1,      /*!< Start the sound with alSndpPlay. */
    SOUND_EFFECT_CHANGE_PITCH = 2,     /*!< Send the pitch with alSndpSetPitch. */
    SOUND_EFFECT_CHANGE_VOLUME = 4,    /*!< Send the volume with alSndpSetVol. */
    SOUND_EFFECT_CHANGE_PAN = 8,       /*!< Send the pan with alSndpSetPan. */
    SOUND_EFFECT_CHANGE_MIX = 16,      /*!< Send the effects mix with alSndpSetFXMix. */
    SOUND_EFFECT_CHANGE_PRIORITY = 32, /*!< Send the priority with alSndpSetPriority. */
    /** Every change flag, set for a request that has moved to an active slot. */
    SOUND_EFFECT_CHANGE_ALL = SOUND_EFFECT_CHANGE_PLAY | SOUND_EFFECT_CHANGE_PITCH |
        SOUND_EFFECT_CHANGE_VOLUME | SOUND_EFFECT_CHANGE_PAN | SOUND_EFFECT_CHANGE_MIX |
        SOUND_EFFECT_CHANGE_PRIORITY,
    SOUND_EFFECT_VOLUME_STEP = 4096,   /*!< Largest 16.16 volume change of a slot per update. */
    SOUND_EFFECT_CONTROL_MAXIMUM = 127 /*!< Upper clamp of the pan, effects mix, and priority. */
};

/** Sound player of the sound effect slots.
 * @ghidraAddress USA: 0x80095d18 */
extern ALSndPlayer *g_pSoundEffectsPlayer;
/** First instrument of the sound effect bank, indexed by the sample of a slot.
 * @ghidraAddress USA: 0x8015b4fc */
extern ALInstrument *g_pSoundEffectInstrument;
/** Sample rate of each sample in hertz, divided by 22050 to form the base pitch.
 * @ghidraAddress USA: 0x80095d86 */
extern u16 g_awSoundEffectSampleRates[SOUND_EFFECT_SAMPLE_COUNT];

/** Largest pitch multiplier change of a slot per update.
 * @ghidraAddress USA: 0x8004bd28 */
#define SOUND_EFFECT_PITCH_STEP 0.1
/** Smallest pitch multiplier change that the update sends to the player.
 * @ghidraAddress USA: 0x8004bd30 */
#define SOUND_EFFECT_PITCH_CHANGE_THRESHOLD 0.0001
/** Upper clamp of the pitch sent to the player.
 * @ghidraAddress USA: 0x8004bd38 */
#define SOUND_EFFECT_PITCH_MAXIMUM 2.0
/** Gain applied to the master volume of the sound effects.
 * @ghidraAddress USA: 0x8004bd40 */
#define SOUND_EFFECT_VOLUME_GAIN 0.75
/** Factor converting the product of two 16.16 volumes to a player volume of 0 through
 * 32767.
 * @ghidraAddress USA: 0x8004bd48 */
#define SOUND_EFFECT_VOLUME_CONVERSION (32767.0 / (65536.0 * 65536.0))
/** Upper clamp of the volume sent to the player.
 * @ghidraAddress USA: 0x8004bd50 */
#define SOUND_EFFECT_VOLUME_MAXIMUM 32767.0
/** Reciprocal of the 22050 Hz output rate, applied to the sample rate of a slot.
 * @ghidraAddress USA: 0x8004bd58 */
#define SOUND_EFFECT_SAMPLE_RATE_SCALE (1.0f / 22050.0f)
/** Lower clamp of the pitch sent to the player.
 * @ghidraAddress USA: 0x8004bd60 */
#define SOUND_EFFECT_PITCH_MINIMUM 0.001

#endif
