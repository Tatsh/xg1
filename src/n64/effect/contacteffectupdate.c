#include "n64/effect/contacteffect.h"
#include "n64/race/racerphysics.h"
#include "n64/track/contactorientation.h"
#include "n64/weapon/weaponupdate.h"

enum {
    CONTACT_EFFECT_MAX_LOCAL_PLAYERS = 2,
    CONTACT_EFFECT_INITIAL_SCALE_WEIGHT = 1,
    CONTACT_EFFECT_FADE_STEP = 0x200,
    CONTACT_EFFECT_FULL_WEIGHT = 0x1000,
    CONTACT_EFFECT_RISING_SCALE_START = 0x1000,
    CONTACT_EFFECT_FALLING_SCALE_START = 0x800,
    CONTACT_EFFECT_SCALE_END = 0xc00,
    CONTACT_EFFECT_OPACITY_MAXIMUM = 0xff,
    CONTACT_EFFECT_OPACITY_MIDPOINT = 0x80
};

void UpdateRacerContactEffect(RacerContactEffectCandidate *object) {
    /* The original routine reserves 32 bytes of unused stack space. */
    u32 unused[8];
    RacerPhysicsStateCandidate *racer = (RacerPhysicsStateCandidate *)object->racer;

    switch (object->phase) {
    case CONTACT_EFFECT_IDLE:
        if (g_nRaceLocalPlayerCount <= CONTACT_EFFECT_MAX_LOCAL_PLAYERS &&
            OrientEffectFromRacerContact(object, racer)) {
            object->phase = CONTACT_EFFECT_CONTACT;
            object->scaleWeight = CONTACT_EFFECT_INITIAL_SCALE_WEIGHT;
            object->opacity.value = CONTACT_EFFECT_OPACITY_MAXIMUM;
            object->fadeWeight = 0;
        }
        break;

    case CONTACT_EFFECT_CONTACT:
        if (OrientEffectFromRacerContact(object, racer)) {
            object->opacity.value = CONTACT_EFFECT_OPACITY_MAXIMUM;
            object->fadeWeight = 0;
        }
        object->fadeWeight += CONTACT_EFFECT_FADE_STEP;
        if (object->fadeWeight >= CONTACT_EFFECT_FULL_WEIGHT) {
            object->phase = CONTACT_EFFECT_FADING;
            object->fadeWeight = CONTACT_EFFECT_FULL_WEIGHT;
        }
        object->scaleWeight = InterpolateIntegersFixed12(
            CONTACT_EFFECT_RISING_SCALE_START, CONTACT_EFFECT_SCALE_END, object->fadeWeight);
        object->opacity.value = InterpolateIntegersFixed12(
            CONTACT_EFFECT_OPACITY_MAXIMUM, CONTACT_EFFECT_OPACITY_MIDPOINT, object->fadeWeight);
        break;

    case CONTACT_EFFECT_FADING:
        if (OrientEffectFromRacerContact(object, racer)) {
            /* The following decrement returns a refreshed contact to idle. */
            object->phase = CONTACT_EFFECT_CONTACT;
            object->opacity.value = CONTACT_EFFECT_OPACITY_MAXIMUM;
            object->fadeWeight = 0;
        }
        object->fadeWeight -= CONTACT_EFFECT_FADE_STEP;
        if (object->fadeWeight < 0) {
            object->phase = CONTACT_EFFECT_IDLE;
            object->fadeWeight = 0;
        }
        object->scaleWeight = InterpolateIntegersFixed12(
            CONTACT_EFFECT_FALLING_SCALE_START, CONTACT_EFFECT_SCALE_END, object->fadeWeight);
        object->opacity.value =
            InterpolateIntegersFixed12(0, CONTACT_EFFECT_OPACITY_MIDPOINT, object->fadeWeight);
        break;
    }
}
