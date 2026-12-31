#include "n64/effect/racerimpact.h"
#include "n64/scene/scene.h"

enum {
    IMPACT_RUMBLE_FRAMES = 32,
    IMPACT_RUMBLE_PERIOD = 0,
    IMPACT_DAMAGE_EVENT_FLAG = 8,
    IMPACT_SCORE_RACE_MODE = 4,
    IMPACT_PENDING = 1
};

extern const f64 g_dImpactDirectionBias;
extern const f64 g_dRacerScoreDropHealthThreshold;
extern const f64 g_dImpactDamageReducedScale;

void ApplyRacerImpactDamage(RacerPhysicsStateCandidate *racer, f32 *direction, f32 damage) {
    f32 health;

    if ((f64)direction[0] == 0.0 && (f64)direction[1] == 0.0 && (f64)direction[2] == 0.0) {
        direction[0] = (f32)((f64)direction[0] + g_dImpactDirectionBias);
        direction[1] = (f32)((f64)direction[1] + g_dImpactDirectionBias);
        direction[2] = (f32)((f64)direction[2] + g_dImpactDirectionBias);
    }
    racer->impactDirection[0] = direction[0];
    racer->impactDirection[1] = direction[1];
    racer->impactDirection[2] = direction[2];
    if (racer->activeFieldMode == RACER_FIELD_PROTECTIVE) {
        return;
    }
    if (racer->activeFieldMode == RACER_FIELD_AREA_DAMAGE) {
        return;
    }
    if (damage > 0.0f) {
        RequestRacerControllerRumble(racer, IMPACT_RUMBLE_FRAMES, IMPACT_RUMBLE_PERIOD);
        racer->raceEventFlags |= IMPACT_DAMAGE_EVENT_FLAG;
        if (g_sPhysicsRaceConfiguration.mode == IMPACT_SCORE_RACE_MODE &&
            (f64)racer->health < g_dRacerScoreDropHealthThreshold) {
            DropRacerScoreItemOnDamage(racer);
        }
        racer->lastHitTick = g_nSimulationTick;
    } else {
        damage = -damage;
    }
    if (g_nFinishDetectionDisabled) {
        damage = (f32)((f64)damage * g_dImpactDamageReducedScale);
    }
    health = racer->health - damage * racer->damageScale;
    racer->impactPending = IMPACT_PENDING;
    racer->health = health;
    if ((f64)health < 0.0) {
        racer->health = 0.0f;
    }
}
