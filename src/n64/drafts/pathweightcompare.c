#include "n64/drafts/levelrelocate.h"
#include "n64/drafts/racerai.h"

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
    const TrackPathAttributeWeightsCandidate *firstWeights;
    const TrackPathAttributeWeightsCandidate *secondWeights;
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
    f32 thirdTotal;
    f32 firstThird;
    f32 secondThird;

    firstIndex = first->attributeIndex;
    secondIndex = second->attributeIndex;
    root = (const LevelRelocationRootPrefix *)g_pLevelRuntime->dataRoot;
    weights = root->pathAttributeWeights;
    firstWeights = &weights[firstIndex];
    secondWeights = &weights[secondIndex];

    firstValue = firstWeights->preferenceWeights[PATH_WEIGHT_PRIMARY];
    secondValue = secondWeights->preferenceWeights[PATH_WEIGHT_PRIMARY];
    firstScore = (f32)firstValue / (f32)(firstValue + secondValue);
    secondScore = (f32)secondValue / (f32)(firstValue + secondValue);

    firstValue = firstWeights->preferenceWeights[PATH_WEIGHT_SECONDARY];
    secondValue = secondWeights->preferenceWeights[PATH_WEIGHT_SECONDARY];
    firstSecondary = (f32)firstValue / (f32)(firstValue + secondValue);
    secondSecondary = (f32)secondValue / (f32)(firstValue + secondValue);

    healthFactor = PATH_WEIGHT_HEALTH_SCALE / (racer->health + PATH_WEIGHT_HEALTH_BIAS);
    firstThirdValue = firstWeights->preferenceWeights[PATH_WEIGHT_HEALTH_SCALED];
    secondThirdValue = secondWeights->preferenceWeights[PATH_WEIGHT_HEALTH_SCALED];
    thirdTotal = (f32)(firstThirdValue + secondThirdValue) / healthFactor;
    firstThird = (f32)(PATH_WEIGHT_MAXIMUM - firstThirdValue) / thirdTotal;
    secondThird = (f32)(PATH_WEIGHT_MAXIMUM - secondThirdValue) / thirdTotal;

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
