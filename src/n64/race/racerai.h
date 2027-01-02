#ifndef XG1_N64_RACERAI_H
#define XG1_N64_RACERAI_H

/**
 * @file
 * AI input generation and path choice of computer-controlled racers.
 */

#include "n64/resource/levelresources.h"
#include "n64/track/savedpathframe.h"
#include "n64/track/trackpath.h"
#include "n64/weapon/weaponrender_types.h"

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
 * @ghidraAddress USA: 0x800acca4
 */
void GenerateRacerAiInput(RacerPhysicsInput *input,
                          RacerPhysicsStateCandidate *racer,
                          const RacerPhysicsInputMapping *mapping);

#endif
