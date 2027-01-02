#ifndef XG1_TRACKPATH_H
#define XG1_TRACKPATH_H

/**
 * @file
 * Track-path nodes, links, and the probe that follows the path.
 */

#include "ultratypes.h"

/** Path-link encoding and sentinel values. */
enum {
    PATH_NODE_MISSING = -1,       /*!< No predecessor or successor node. */
    PATH_LINK_END = 0x8000,       /*!< Exact terminal link or encoded-link marker bit. */
    PATH_LINK_INDEX_MASK = 0x7fff /*!< Node index encoded below the marker bit. */
};

/**
 * N64 path node of 28 bytes used by frame interpolation and branch traversal.
 * Natural N64 alignment is four bytes.
 * Consecutive nodes define forward segments. Branch links can select alternate nodes or
 * terminate traversal. Width bytes are scaled when an interpolated frame is calculated.
 */
typedef struct {
    s32 position[3];      /*!< Integer world coordinates of the node. */
    s16 upVector[3];      /*!< Packed orientation components scaled during frame interpolation. */
    u16 progress;         /*!< Within-lap progress; zero identifies the lap boundary. */
    u16 attributeIndex;   /*!< Index of a sixteen-byte path-attribute weight record. */
    u16 branchAttributes; /*!< Transition flags and branch discriminator above bit ten. */
    u16 branchLink;       /*!< Alternate node or marked link; exact 0x8000 terminates traversal. */
    u8 negativeSideWidth; /*!< Packed width decoded into the negative-side corridor bound. */
    u8 positiveSideWidth; /*!< Packed width decoded into the positive-side corridor bound. */
} TrackPathNodeCandidate;

/** Resolve the preceding node from the previous record's link.
 * @param nodes Readable node table containing a record before the current index.
 * @param node Current valid node index.
 * @return Previous index, encoded alternate index, or PATH_NODE_MISSING.
 * @ghidraAddress USA: 0x800a5440
 */
s32 GetPreviousTrackPathNode(TrackPathNodeCandidate *nodes, s32 node);

/** Resolve the next node from the current and following records' links.
 * @param nodes Readable node table containing a following record for nonterminal links.
 * @param node Current valid node index.
 * @return Next index, encoded alternate index, or PATH_NODE_MISSING.
 * @ghidraAddress USA: 0x800a5484
 */
s32 GetNextTrackPathNode(TrackPathNodeCandidate *nodes, s32 node);

/**
 * Complete N64 path frame probe of 164 bytes with two alternative branch samples.
 * activeSample selects index zero or one in the paired sample arrays. A node index of
 * negative one marks an absent alternative. Frame producers update positions, projections,
 * axes, and fractions per sample; sideWidths and progress are shared across both samples.
 * This record forms the first 164 bytes of the racer's path tracking region at 0x548.
 */
typedef struct {
    s32 activeSample;   /*!< Selected branch sample, zero or one. */
    s32 nodeIndices[2]; /*!< Current node for each alternative, or negative one when absent. */
    f32 samplePositions[2][3]; /*!< World positions interpolated along each alternative segment. */
    f32 sampleSideOffsets[2];  /*!< Signed lateral projections onto each normalised side axis. */
    f32 sampleSegmentFractions[2];      /*!< Segment interpolation fractions, without clamping. */
    f32 sampleAbsoluteSideDistances[2]; /*!< Absolute projections onto averaged side axes. */
    f32 sampleUpVectors[2][3];          /*!< Interpolated scaled node orientation components. */
    f32 initialPosition[3]; /*!< Initial world position copied during object construction. */
    f32 sampleLateralDirections[2][3]; /*!< Interpolated lateral axes for the two branch samples. */
    f32 sideWidths[2]; /*!< Corridor widths, positive side at zero and negative side at one. */
    f32 sampleDirections[2][3]; /*!< Forward vectors used for movement along each branch sample. */
    s32 progress; /*!< Lap count in the upper half and within-lap progress in the lower half. */
    s32 transitionNodeIndex; /*!< Last transition-start node, or negative one after exit. */
    u16 branchAttributes[2]; /*!< Node branch discriminators after shifting right eleven. */
} TrackPathProbeCandidate;

/** Unit forward-Z component used when a path probe is initialised. */
extern const f32 g_flInitialTrackProbeForwardZ;

/** Negative lateral-X component used when a path probe is initialised. */
extern const f32 g_flInitialTrackProbeLateralX;

/** Initialise paired path tracking from a world position.
 * @param position Readable world position, copied into the probe's initial position.
 * @param probe Writable complete probe; nodeIndices[0] must be valid when recomputation is
 * disabled.
 * @param recomputeClosest Nonzero selects the closest node, zero preserves nodeIndices[0].
 * @pre Path metadata is initialised when closest-node search is enabled.
 * @ghidraAddress USA: 0x8004ebf4
 */
void InitializeTrackPathProbe(f32 position[3],
                              TrackPathProbeCandidate *probe,
                              s32 recomputeClosest);

#endif
