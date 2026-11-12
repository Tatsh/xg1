#ifndef XG1_RACERAI_DRAFT_H
#define XG1_RACERAI_DRAFT_H

#include "levelresources.h"
#include "n64/savedpathframe.h"
#include "weaponrender_types.h"

/** Race difficulty selector consumed by AI decisions.
 * @ghidraAddress USA: 0x80167c18
 */
extern s32 g_nRaceDifficulty;
/** Multiplier of the speed-dependent AI path look-ahead contribution.
 * @ghidraAddress USA: 0x8009bf4c
 */
extern const f32 g_flAiLookAheadSpeedScale;
/** Additive initial AI path look-ahead distance in world units.
 * @ghidraAddress USA: 0x8009bf50
 */
extern const f32 g_flAiLookAheadInitialDistance;

/** First diagnostic path score, written when comparing paths for racer zero.
 * @ghidraAddress USA: 0x800956a8
 */
extern f32 g_flFirstPathAttributeScore;
/** Second diagnostic path score, written when comparing paths for racer zero.
 * @ghidraAddress USA: 0x800956ac
 */
extern f32 g_flSecondPathAttributeScore;

/**
 * Compare two path attribute records using their relative weights and the racer's health.
 * For the first racer, also publish both computed weights to the original diagnostic globals.
 * @param first Readable node with a valid level attribute index.
 * @param second Readable alternative node with a valid level attribute index.
 * @param racer Readable racer whose health participates in the comparison.
 * @return Second computed weight minus the first; a negative result favours the alternative.
 * @pre Level runtime and attribute records exist, integer sums fit signed 32 bits, and all
 * floating-point denominators permit finite arithmetic. Broader attribute semantics are unfinished.
 * @ghidraAddress USA: 0x800acb98
 */
f32 CompareTrackPathAttributeWeights(const TrackPathNodeCandidate *first,
                                     const TrackPathNodeCandidate *second,
                                     RacerPhysicsStateCandidate *racer);
/**
 * Generate AI controller input from path look-ahead, racer state, and mapped actions.
 * @param input Writable controller input output.
 * @param racer Writable racer with initialised path, vehicle, and weapon state.
 * @param mapping Readable action-to-controller mapping.
 * @pre Level and race dependencies are initialised, path links resolve to valid nodes, and racer
 * indices and allocations are valid. Arithmetic and reconstruction assumptions require
 * verification.
 * @stub Exact instruction matching remains unfinished.
 * @ghidraAddress USA: 0x800acca4
 */
void GenerateRacerAiInput(RacerPhysicsInput *input,
                          RacerPhysicsStateCandidate *racer,
                          const RacerPhysicsInputMapping *mapping);

/** Exact terminal link value; the same high bit also marks encoded next-node links. */
#define PATH_LINK_END 0x8000
/** Low bits selecting a node from an encoded link. */
#define PATH_LINK_INDEX_MASK 0x7fff
/**
 * Select the following path node, including encoded links and terminal records.
 * @param nodes Readable node array; the argument expression must not modify state.
 * @param index Valid current node index; the argument expression must not modify state.
 * @return Negative one for an exact terminal current link, the following index when its link is
 * terminal, an encoded following-node index when its high bit is set, or the following index.
 * @pre A nonterminal current node has a readable following record. Arguments may be evaluated
 * repeatedly.
 */
#define PATH_NEXT(nodes, index)                                                                    \
    ((nodes)[index].branchLink == PATH_LINK_END        ? -1 :                                      \
     (nodes)[(index) + 1].branchLink == PATH_LINK_END  ? (index) + 1 :                             \
     ((nodes)[(index) + 1].branchLink & PATH_LINK_END) ? (nodes)[(index) + 1].branchLink &         \
                                                             PATH_LINK_INDEX_MASK :                \
                                                         (index) + 1)

#endif
