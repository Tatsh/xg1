#include "n64/weapon/weaponcontrols.h"

enum {
    WEAPON_SOUND_DEFAULT_VOLUME = 0x10000,
    WEAPON_SOUND_DEFAULT_PAN = 0x40,
    WEAPON_SOUND_PAN_OFFSET = 12,
    WEAPON_SOUND_PITCH_RANDOM_RANGE = 100,
    WEAPON_SOUND_VOLUME_RANDOM_RANGE = 0x2000,
    WEAPON_SOUND_REMOTE_VOLUME_NUMERATOR = 2,
    WEAPON_SOUND_REMOTE_VOLUME_DENOMINATOR = 3
};

extern const f32 g_flWeaponSoundBasePitch;
extern const f64 g_dWeaponSoundPitchRandomScale;
extern const f64 g_dWeaponSoundPitchRandomOffset;

void PlayRacerWeaponSound(RacerPhysicsStateCandidate *racer, s32 sound) {
    f32 pitch;
    s32 volume;
    s32 pan;
    s32 effectsMix;

    if (sound < 0) {
        racer->requestedWeaponSoundCode = RACER_WEAPON_SOUND_INACTIVE;
        return;
    }
    if (sound == RACER_WEAPON_SOUND_BEAM) {
        if (racer->sustainedWeaponSoundCode >= 0) {
            return;
        }
        racer->requestedWeaponSoundCode = sound;
        racer->sustainedWeaponSoundCode = sound;
        QueueCallbackSoundEffect(sound, HandleSustainedRacerWeaponSound, (u32)racer, 0);
        return;
    }

    pitch = g_flWeaponSoundBasePitch;
    volume = WEAPON_SOUND_DEFAULT_VOLUME;
    pan = WEAPON_SOUND_DEFAULT_PAN;
    effectsMix = 0;
    pitch =
        (f32)((f64)pitch + ((f64)(f32)GenerateBoundedGameRandom(WEAPON_SOUND_PITCH_RANDOM_RANGE) *
                                g_dWeaponSoundPitchRandomScale -
                            g_dWeaponSoundPitchRandomOffset));
    volume -= GenerateBoundedGameRandom(WEAPON_SOUND_VOLUME_RANDOM_RANGE);
    if (sound == RACER_WEAPON_SOUND_SMALL_SHOT) {
        if (racer->primaryWeaponBarrelSide) {
            pan -= WEAPON_SOUND_PAN_OFFSET;
        } else {
            pan += WEAPON_SOUND_PAN_OFFSET;
        }
    }
    if ((u32)(sound - RACER_WEAPON_SOUND_SMALL_SHOT) < 2 &&
        racer->soundRacerIndex >= g_nRaceLocalPlayerCount) {
        volume =
            volume * WEAPON_SOUND_REMOTE_VOLUME_NUMERATOR / WEAPON_SOUND_REMOTE_VOLUME_DENOMINATOR;
    }
    if (CalculateRacerSpatialSoundParameters(racer, &pitch, &volume, &pan, &effectsMix)) {
        QueueSoundEffectWithControls(sound, pitch, volume, pan, effectsMix);
    }
    racer->requestedWeaponSoundCode = sound;
}
