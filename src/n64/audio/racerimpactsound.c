#include "n64/audio/spatialsound.h"
#include "n64/effect/racerimpact.h"

s32 HandleRacerImpactSoundEvent(s32 event, SoundEffectSlot *slot, u32 userData1, u32 userData2) {
    RacerImpactEffectCandidate *effect = (RacerImpactEffectCandidate *)userData1;
    s32 volume;
    s32 pan;

    (void)userData2;
    switch ((u32)event) {
    case SOUND_EFFECT_CALLBACK_START:
        slot->volumeFixed16 = RACER_IMPACT_SOUND_INITIAL_VOLUME;
        slot->pitchMultiplier = g_flRacerImpactSoundInitialPitch;
        pan = g_abAudioListenerPanOffsets[g_nSplitScreenLayout][effect->racer->soundRacerIndex] +
              RACER_IMPACT_SOUND_CENTER_PAN;
        slot->effectsMix = 0;
        slot->pan = pan;
        break;
    case SOUND_EFFECT_CALLBACK_RELEASE:
        if (effect) {
            effect->soundEffectHandle = -1;
        }
        break;
    case SOUND_EFFECT_CALLBACK_UPDATE:
        if (effect) {
            if (effect->phase == RACER_IMPACT_HOLD) {
                return 0;
            }
            volume = slot->volumeFixed16 < RACER_IMPACT_SOUND_ATTACHED_FADE_STEP ?
                         0 :
                         slot->volumeFixed16 - RACER_IMPACT_SOUND_ATTACHED_FADE_STEP;
            slot->volumeFixed16 = volume;
            if (volume <= RACER_IMPACT_SOUND_DETACH_VOLUME) {
                effect->soundEffectHandle = -1;
                slot->userData1 = 0;
            }
            break;
        }
        slot->pitchMultiplier = slot->pitchMultiplier + g_dRacerImpactSoundFreePitchStep;
        volume = slot->volumeFixed16 < RACER_IMPACT_SOUND_FREE_FADE_STEP ?
                     0 :
                     slot->volumeFixed16 - RACER_IMPACT_SOUND_FREE_FADE_STEP;
        slot->volumeFixed16 = volume;
        if (volume > 0) {
            break;
        }
        return -1;
    }
    return 0;
}
