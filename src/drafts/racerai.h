#ifndef XG1_RACERAI_DRAFT_H
#define XG1_RACERAI_DRAFT_H

#include "levelresources.h"
#include "weaponrender_types.h"

/** @ghidraAddress USA: 0x80167c18 */
extern s32 g_nRaceDifficulty;
/** @ghidraAddress USA: 0x8009bf4c */
extern const f32 g_flAiLookAheadSpeedScale;
/** @ghidraAddress USA: 0x8009bf50 */
extern const f32 g_flAiLookAheadInitialDistance;

/** @ghidraAddress USA: 0x800acb98 */
f32 CompareTrackPathAttributeWeights(const TrackPathNodeCandidate *first,
                                     const TrackPathNodeCandidate *second,
                                     RacerPhysicsStateCandidate *racer);
/** @ghidraAddress USA: 0x800a5e60 */
void RefreshTrackProbeFrameAtSavedFraction(TrackPathProbeCandidate *probe,
                                           const TrackPathNodeCandidate *first,
                                           const TrackPathNodeCandidate *second,
                                           const TrackPathNodeCandidate *third,
                                           s32 sample);

/**
 * @stub
 * @ghidraAddress USA: 0x800acca4
 */
void GenerateRacerAiInput(RacerPhysicsInput *input,
                          RacerPhysicsStateCandidate *racer,
                          const RacerPhysicsInputMapping *mapping);

#define PATH_LINK_END 0x8000
#define PATH_LINK_INDEX_MASK 0x7fff
#define PATH_NEXT(nodes, index)                                                                    \
    ((nodes)[index].branchLink == PATH_LINK_END        ? -1 :                                      \
     (nodes)[(index) + 1].branchLink == PATH_LINK_END  ? (index) + 1 :                             \
     ((nodes)[(index) + 1].branchLink & PATH_LINK_END) ? (nodes)[(index) + 1].branchLink &         \
                                                             PATH_LINK_INDEX_MASK :                \
                                                         (index) + 1)

#endif
