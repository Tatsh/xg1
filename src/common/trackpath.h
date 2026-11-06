#ifndef XG1_TRACKPATH_H
#define XG1_TRACKPATH_H

#include "ultratypes.h"

typedef struct {
    s32 position[3];
    s16 upVector[3];
    u16 progress;
    u16 attributeIndex;
    u16 branchAttributes;
    u16 branchLink;
    u8 negativeSideWidth;
    u8 positiveSideWidth;
} TrackPathNodeCandidate;

typedef struct {
    s32 activeSample;
    s32 nodeIndices[2];
    f32 samplePositions[2][3];          /* +0xc */
    f32 sampleSideOffsets[2];           /* +0x24 */
    f32 sampleSegmentFractions[2];      /* +0x2c */
    f32 sampleAbsoluteSideDistances[2]; /* +0x34; projection onto averaged segment sides. */
    f32 sampleUpVectors[2][3];          /* +0x3c */
    f32 initialPosition[3];             /* +0x54 */
    f32 sampleLateralDirections[2][3];
    f32 sideWidths[2]; /* +0x78 */
    f32 sampleDirections[2][3];
    s32 progress;
    s32 transitionNodeIndex; /* +0x9c */
    u16 branchAttributes[2]; /* +0xa0 */
} TrackPathProbeCandidate;

#endif
