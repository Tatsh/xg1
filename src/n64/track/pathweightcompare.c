#include "n64/race/racerai.h"
#include "n64/resource/levelrelocate.h"

/** Path-weight slots used by this comparison. */
enum {
    PATH_WEIGHT_PRIMARY = 0,       /*!< First normalized preference weight. */
    PATH_WEIGHT_SECONDARY = 1,     /*!< Second normalized preference weight. */
    PATH_WEIGHT_HEALTH_SCALED = 3, /*!< Third score term scaled by racer health. */
    PATH_WEIGHT_MAXIMUM = 100      /*!< Complement base for the health-scaled term. */
};

#define PATH_WEIGHT_HEALTH_BIAS 1.0f
#define PATH_WEIGHT_HEALTH_SCALE 30.0f

f32 CompareTrackPathAttributeWeights(const TrackPathNodeCandidate *first,
                                     const TrackPathNodeCandidate *second,
                                     RacerPhysicsStateCandidate *racer) {
    const LevelRelocationRootPrefix *root;
    const TrackPathAttributeWeightsCandidate *weights;
    u16 firstIndex;
    u16 secondIndex;
    s32 firstValue;
    s32 secondValue;
    s32 firstThirdValue;
    s32 secondThirdValue;
    f32 firstScore;
    f32 secondScore;
    f32 firstSecondary;
    f32 secondSecondary;
    f32 healthFactor;
    f32 total;
    f32 firstThird;
    f32 secondThird;

    firstIndex = first->attributeIndex;
    secondIndex = second->attributeIndex;
    root = (const LevelRelocationRootPrefix *)g_pLevelRuntime->dataRoot;
    weights = root->pathAttributeWeights;

    total = (f32)(weights[firstIndex].preferenceWeights[PATH_WEIGHT_PRIMARY] +
                  weights[secondIndex].preferenceWeights[PATH_WEIGHT_PRIMARY]);
    firstScore = (f32)weights[firstIndex].preferenceWeights[PATH_WEIGHT_PRIMARY] / total;
    secondScore = (f32)weights[secondIndex].preferenceWeights[PATH_WEIGHT_PRIMARY] / total;

    firstValue = weights[firstIndex].preferenceWeights[PATH_WEIGHT_SECONDARY];
    secondValue = weights[secondIndex].preferenceWeights[PATH_WEIGHT_SECONDARY];
    total = (f32)(firstValue + secondValue);
    firstSecondary = (f32)firstValue / total;
    secondSecondary = (f32)secondValue / total;

    healthFactor = PATH_WEIGHT_HEALTH_SCALE / (racer->health + PATH_WEIGHT_HEALTH_BIAS);
    firstThirdValue = weights[firstIndex].preferenceWeights[PATH_WEIGHT_HEALTH_SCALED];
    secondThirdValue = weights[secondIndex].preferenceWeights[PATH_WEIGHT_HEALTH_SCALED];
    total = (f32)(firstThirdValue + secondThirdValue) / healthFactor;
    firstThird = (f32)(PATH_WEIGHT_MAXIMUM - firstThirdValue) / total;
    secondThird = (f32)(PATH_WEIGHT_MAXIMUM - secondThirdValue) / total;

    firstScore += firstSecondary;
    secondScore += secondSecondary;
    firstScore += firstThird;
    secondScore += secondThird;

    if (racer == g_adRacerPhysicsStates) {
        g_flFirstPathAttributeScore = firstScore;
        g_flSecondPathAttributeScore = secondScore;
    }
    return secondScore - firstScore;
}
