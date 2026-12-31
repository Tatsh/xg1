#include "n64/effect/racerimpact.h"

#include "n64/effect/racerimpactframe.h"

static __inline__ void SetInitialScale(RacerImpactEffectCandidate *effect, f32 scale) {
    effect->animatedScale[0] = scale;
    effect->animatedScale[1] = scale;
    effect->animatedScale[2] = scale;
}

void UpdateRacerImpactAndAreaField(RacerImpactEffectCandidate *effect, SceneObject *previous) {
    RacerPhysicsStateCandidate *racer;
    RacerPhysicsStateCandidate *other;
    f32 direction[3];
    f32 radius;
    f32 damage;
    f32 velocityScale;
    f32 distance;
    f32 initialScale;
    s32 index;

    (void)previous;
    racer = effect->racer;
    effect->renderable.position[0] = racer->secondaryChassisPoints[1][0];
    effect->renderable.position[1] = racer->secondaryChassisPoints[1][1];
    effect->renderable.position[2] = racer->secondaryChassisPoints[1][2];
    if (racer->impactFlashFrames) {
        racer->impactFlashFrames = (s32)((u32)racer->impactFlashFrames - 1);
    }
    switch (effect->phase) {
    case RACER_IMPACT_IDLE:
        switch (racer->activeFieldMode) {
        case RACER_FIELD_PROTECTIVE:
            initialScale = RACER_PROTECTIVE_FIELD_INITIAL_SCALE;
            effect->upVector = *(RacerImpactVectorCandidate *)racer->upVector;
            effect->facingDirection = *(RacerImpactVectorCandidate *)racer->lateralDirection;
            effect->phase = RACER_FIELD_GROW;
            effect->remainingFrames = RACER_FIELD_HOLD_FRAMES;
            effect->textureOffsetS = effect->textureOffsetT = 0;
            effect->primitiveOpacity = 0;
            effect->environmentOpacity = 0;
            effect->fieldSetup = g_adProtectiveRacerFieldSetup;
            effect->weight = 0;
            SetInitialScale(effect, initialScale);
            break;
        case RACER_FIELD_AREA_DAMAGE:
            initialScale = RACER_AREA_FIELD_INITIAL_SCALE;
            effect->upVector = *(RacerImpactVectorCandidate *)racer->upVector;
            effect->facingDirection = *(RacerImpactVectorCandidate *)racer->lateralDirection;
            effect->phase = RACER_FIELD_PULSE;
            effect->remainingFrames = RACER_FIELD_PULSES;
            effect->environmentOpacity = RACER_FIELD_OPACITY;
            effect->primitiveOpacity = RACER_FIELD_OPACITY;
            effect->textureOffsetT = 0;
            effect->textureOffsetS = 0;
            effect->fieldSetup = g_adAreaDamageRacerFieldSetup;
            effect->weight = 0;
            SetInitialScale(effect, initialScale);
            break;
        default:
            if (InitializeRacerImpactFrame(racer, effect)) {
                initialScale = RACER_IMPACT_INITIAL_SCALE;
                SetInitialScale(effect, initialScale);
                effect->primitiveOpacity = RACER_IMPACT_OPAQUE;
                effect->textureOffsetT = RACER_IMPACT_INITIAL_TEXTURE_OFFSET;
                effect->phase = RACER_IMPACT_HOLD;
                effect->textureOffsetS = 0;
                effect->weight = RACER_FIELD_WEIGHT_MAXIMUM;
            } else {
                goto updateDone;
            }
            break;
        }
        break;
    case RACER_IMPACT_HOLD:
        if (racer->activeFieldMode == RACER_FIELD_PROTECTIVE ||
            racer->activeFieldMode == RACER_FIELD_AREA_DAMAGE) {
            effect->phase = RACER_IMPACT_IDLE;
            break;
        }
        effect->textureOffsetS = GenerateBoundedGameRandom(RACER_IMPACT_RANDOM_TEXTURE_BOUND);
        if (InitializeRacerImpactFrame(racer, effect)) {
            effect->textureOffsetT = RACER_IMPACT_INITIAL_TEXTURE_OFFSET;
            racer->impactPending = 0;
        } else {
            effect->textureOffsetT += RACER_IMPACT_TEXTURE_STEP;
            if ((u16)effect->textureOffsetT >= RACER_IMPACT_HOLD_TEXTURE_LIMIT) {
                effect->phase = RACER_IMPACT_FAST_FADE;
            }
        }
        if (effect->soundEffectHandle < 0 && racer->soundRacerIndex < g_nActiveRaceViewportCount) {
            effect->soundEffectHandle = QueueCallbackSoundEffect(
                RACER_IMPACT_SOUND, HandleRacerImpactSoundEvent, (u32)effect, 0);
        }
        break;
    case RACER_IMPACT_FAST_FADE:
        if (racer->activeFieldMode == RACER_FIELD_PROTECTIVE ||
            racer->activeFieldMode == RACER_FIELD_AREA_DAMAGE) {
            effect->phase = RACER_IMPACT_IDLE;
            break;
        }
        if (!InitializeRacerImpactFrame(racer, effect)) {
            effect->primitiveOpacity =
                InterpolateIntegersFixed12(0, RACER_IMPACT_OPAQUE, effect->weight);
            effect->weight -= RACER_IMPACT_FAST_FADE_STEP;
            effect->textureOffsetT += RACER_IMPACT_TEXTURE_STEP;
            effect->textureOffsetS = GenerateBoundedGameRandom(RACER_IMPACT_RANDOM_TEXTURE_BOUND);
            if ((u16)effect->textureOffsetT >= RACER_IMPACT_FAST_FADE_TEXTURE_LIMIT) {
                effect->phase = RACER_IMPACT_SLOW_FADE;
            }
            break;
        }
        racer->impactPending = 0;
        effect->textureOffsetT = RACER_IMPACT_INITIAL_TEXTURE_OFFSET;
        effect->phase = RACER_IMPACT_HOLD;
        effect->weight = RACER_FIELD_WEIGHT_MAXIMUM;
        effect->primitiveOpacity = RACER_IMPACT_OPAQUE;
        break;
    case RACER_IMPACT_SLOW_FADE:
        if (racer->activeFieldMode == RACER_FIELD_PROTECTIVE ||
            racer->activeFieldMode == RACER_FIELD_AREA_DAMAGE) {
            effect->phase = RACER_IMPACT_IDLE;
            break;
        }
        if (InitializeRacerImpactFrame(racer, effect)) {
            racer->impactPending = 0;
            effect->textureOffsetT = RACER_IMPACT_INITIAL_TEXTURE_OFFSET;
            effect->phase = RACER_IMPACT_HOLD;
            effect->weight = RACER_FIELD_WEIGHT_MAXIMUM;
            effect->primitiveOpacity = RACER_IMPACT_OPAQUE;
        } else {
            effect->primitiveOpacity =
                InterpolateIntegersFixed12(0, RACER_IMPACT_OPAQUE, effect->weight);
            effect->weight -= RACER_IMPACT_SLOW_FADE_STEP;
            effect->textureOffsetT += RACER_IMPACT_TEXTURE_STEP;
            effect->textureOffsetS = GenerateBoundedGameRandom(RACER_IMPACT_RANDOM_TEXTURE_BOUND);
            if ((u16)effect->textureOffsetT >= RACER_IMPACT_SLOW_FADE_TEXTURE_LIMIT) {
                effect->phase = RACER_IMPACT_IDLE;
                racer->activeFieldMode = RACER_FIELD_NONE;
                effect->remainingFrames = 0;
                effect->primitiveOpacity = 0;
            }
        }
        break;
    case RACER_FIELD_GROW:
        effect->upVector = *(RacerImpactVectorCandidate *)racer->upVector;
        effect->facingDirection.values[0] = -racer->lateralDirection[0];
        effect->facingDirection.values[1] = -racer->lateralDirection[1];
        effect->facingDirection.values[2] = -racer->lateralDirection[2];
        effect->textureOffsetT++;
        effect->textureOffsetS -= RACER_FIELD_TEXTURE_STEP;
        effect->weight += RACER_FIELD_GROW_STEP;
        if (effect->weight >= RACER_FIELD_WEIGHT_MAXIMUM) {
            effect->weight = RACER_FIELD_WEIGHT_MAXIMUM;
            effect->phase = RACER_FIELD_HOLD;
        }
        effect->environmentOpacity =
            InterpolateIntegersFixed12(0, RACER_FIELD_OPACITY, effect->weight);
        break;
    case RACER_FIELD_HOLD:
        effect->upVector = *(RacerImpactVectorCandidate *)racer->upVector;
        effect->facingDirection.values[0] = -racer->lateralDirection[0];
        effect->facingDirection.values[1] = -racer->lateralDirection[1];
        effect->facingDirection.values[2] = -racer->lateralDirection[2];
        effect->textureOffsetT++;
        effect->textureOffsetS -= RACER_FIELD_TEXTURE_STEP;
        if (effect->remainingFrames) {
            effect->remainingFrames--;
        } else {
            effect->phase = RACER_FIELD_SHRINK;
        }
        break;
    case RACER_FIELD_SHRINK:
        effect->upVector = *(RacerImpactVectorCandidate *)racer->upVector;
        effect->facingDirection.values[0] = -racer->lateralDirection[0];
        effect->facingDirection.values[1] = -racer->lateralDirection[1];
        effect->facingDirection.values[2] = -racer->lateralDirection[2];
        effect->textureOffsetT++;
        effect->textureOffsetS -= RACER_FIELD_TEXTURE_STEP;
        effect->weight -= RACER_FIELD_SHRINK_STEP;
        if (effect->weight <= 0) {
            effect->phase = RACER_IMPACT_IDLE;
            racer->activeFieldMode = RACER_FIELD_NONE;
            effect->remainingFrames = 0;
        }
        effect->environmentOpacity =
            InterpolateIntegersFixed12(0, RACER_FIELD_OPACITY, effect->weight);
        break;
    case RACER_FIELD_PULSE:
        effect->upVector = *(RacerImpactVectorCandidate *)racer->upVector;
        effect->facingDirection.values[0] = -racer->lateralDirection[0];
        effect->facingDirection.values[1] = -racer->lateralDirection[1];
        effect->facingDirection.values[2] = -racer->lateralDirection[2];
        effect->textureOffsetT--;
        effect->textureOffsetS -= RACER_FIELD_TEXTURE_STEP;
        effect->weight += RACER_FIELD_PULSE_STEP;
        if (effect->weight > RACER_FIELD_WEIGHT_MAXIMUM) {
            if (effect->remainingFrames) {
                effect->remainingFrames--;
                effect->weight = 0;
            } else {
                effect->weight = RACER_FIELD_WEIGHT_MAXIMUM;
                effect->phase = RACER_IMPACT_IDLE;
                racer->activeFieldMode = RACER_FIELD_NONE;
            }
        }
        effect->animatedScale[0] = InterpolateFloatWith4096Weight(
            RACER_FIELD_SCALE_START, RACER_FIELD_SCALE_X_END, effect->weight);
        effect->animatedScale[2] = InterpolateFloatWith4096Weight(
            RACER_FIELD_SCALE_START, RACER_FIELD_SCALE_Z_END, effect->weight);
        effect->primitiveOpacity =
            InterpolateIntegersFixed12(RACER_FIELD_OPACITY, 0, effect->weight);
        if (!effect->remainingFrames) {
            effect->environmentOpacity = InterpolateIntegersFixed12(
                RACER_FIELD_OPACITY, RACER_FIELD_MINIMUM_ENVIRONMENT_OPACITY, effect->weight);
        }
        radius = (f32)((f64)(effect->baseScale[0] * effect->animatedScale[0]) *
                       RACER_FIELD_RADIUS_SCALE);
        damage = InterpolateFloatWith4096Weight(RACER_FIELD_DAMAGE_START, 0, effect->weight);
        for (index = 0; index < g_nCollisionRacerLimit; index++) {
            other = &g_adRacerPhysicsStates[index];
            if (other != racer) {
                direction[0] = racer->position[0] - other->position[0];
                direction[1] = racer->position[1] - other->position[1];
                direction[2] = racer->position[2] - other->position[2];
                distance =
                    __builtin_sqrtf(direction[0] * direction[0] + direction[1] * direction[1] +
                                    direction[2] * direction[2]);
                if ((distance <= radius) & (distance > 0.0f)) {
                    ApplyRacerImpactDamage(other, direction, damage);
                    velocityScale = (f32)((f64)other->health * RACER_FIELD_VELOCITY_HEALTH_SCALE);
                    other->velocity[0] *= velocityScale;
                    other->velocity[1] *= velocityScale;
                    other->velocity[2] *= velocityScale;
                    other->previousVelocity[0] *= velocityScale;
                    other->previousVelocity[1] *= velocityScale;
                    other->previousVelocity[2] *= velocityScale;
                    NormalizeVectorComponentsUnchecked(&direction[0], &direction[1], &direction[2]);
                    direction[0] *= RACER_FIELD_PUSH_SPEED;
                    direction[1] *= RACER_FIELD_PUSH_SPEED;
                    direction[2] *= RACER_FIELD_PUSH_SPEED;
                    other->velocity[0] -= direction[0];
                    other->velocity[1] -= direction[1];
                    other->velocity[2] -= direction[2];
                    other->previousVelocity[0] -= direction[0];
                    other->previousVelocity[1] -= direction[1];
                    other->previousVelocity[2] -= direction[2];
                    other->inputEffectFrames = RACER_FIELD_INPUT_EFFECT_FRAMES;
                }
            }
        }
        break;
    }
updateDone:
    racer->impactPending = 0;
    effect->cycleTick--;
    if (effect->cycleTick < 0) {
        effect->cycleTick = RACER_IMPACT_CYCLE_LAST;
    }
}
