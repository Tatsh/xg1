#include "n64/drafts/weaponcontrols.h"

enum {
    SUSTAINED_SOUND_START_VOLUME = 0xc000,
    SUSTAINED_SOUND_CENTER_PAN = 64,
    SUSTAINED_SOUND_FADE_VOLUME_STEP = 0x800,
    SUSTAINED_SOUND_STOP_VOLUME = 0x400
};

s32 HandleSustainedRacerWeaponSound(s32 event,
                                    SoundEffectSlot *slot,
                                    u32 userData1,
                                    u32 userData2) {
    RacerPhysicsStateCandidate *racer = (RacerPhysicsStateCandidate *)userData1;

    switch ((u32)event) {
    case SOUND_EFFECT_CALLBACK_START:
        slot->volumeFixed16 = SUSTAINED_SOUND_START_VOLUME;
        slot->pan = SUSTAINED_SOUND_CENTER_PAN;
        slot->effectsMix = 0;
        slot->pitchMultiplier = g_flSustainedWeaponSoundInitialPitch;
        if (CalculateRacerSpatialSoundParameters(racer,
                                                 &slot->pitchMultiplier,
                                                 &slot->volumeFixed16,
                                                 &slot->pan,
                                                 &slot->effectsMix)) {
            return 0;
        }
        racer->sustainedWeaponSoundCode = RACER_WEAPON_SOUND_INACTIVE;
        slot->userData1 = 0;
        return 0;

    case SOUND_EFFECT_CALLBACK_UPDATE:
        if (racer == 0) {
            slot->volumeFixed16 -= SUSTAINED_SOUND_FADE_VOLUME_STEP;
            slot->pitchMultiplier =
                (f32)((f64)slot->pitchMultiplier - g_dSustainedWeaponSoundFadePitchStep);
            if (slot->volumeFixed16 <= SUSTAINED_SOUND_STOP_VOLUME) {
                return -1;
            }
        } else if (racer->requestedWeaponSoundCode != RACER_WEAPON_SOUND_BEAM) {
            racer->sustainedWeaponSoundCode = RACER_WEAPON_SOUND_INACTIVE;
            slot->userData1 = 0;
        } else if ((f64)slot->pitchMultiplier > g_dSustainedWeaponSoundActivePitchFloor) {
            slot->pitchMultiplier =
                (f32)((f64)slot->pitchMultiplier - g_dSustainedWeaponSoundActivePitchStep);
        }
        return 0;

    case SOUND_EFFECT_CALLBACK_RELEASE:
        if (racer != 0) {
            racer->sustainedWeaponSoundCode = RACER_WEAPON_SOUND_INACTIVE;
        }
        return 0;
    }
    return 0;
}
