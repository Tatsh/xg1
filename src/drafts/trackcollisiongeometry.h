#ifndef XG1_TRACKCOLLISIONGEOMETRY_DRAFT_H
#define XG1_TRACKCOLLISIONGEOMETRY_DRAFT_H

#include "levelgeometry.h"
#include "racerphysics.h"

typedef struct {
    f32 values[3];
} TrackCollisionVectorCandidate;

typedef struct {
    TrackCollisionVectorCandidate origin;
    TrackCollisionVectorCandidate extent;
} TrackCollisionBoundsCandidate;

typedef struct {
    TrackCollisionBoundsCandidate bounds;
    s32 wordCount;
    u16 *stream;
} TrackCollisionNodeCandidate;

typedef struct {
    u16 vertexIndices;
    u8 unrecoveredAttributes; /* +0x02. No reader or writer has been established. */
    u8 projectionAndKind;
    u16 groupIndex;
    u16 normalIndex;
} TrackCollisionTriangleCandidate;

/* Partial context view; the unused word at 0x10 is not proven padding. */
typedef struct {
    f32 *position;
    f32 *previous;
    s32 radius;
    RacerMovementContactCandidate *contact;
    u8 unrecovered10[4];
    f32 minimum[3];
    f32 maximum[3];
} TrackCollisionContextCandidate;

typedef f32 TrackCollisionNormalCandidate[3];

enum {
    TRACK_COLLISION_SPLIT = 0x8000,
    TRACK_COLLISION_AXIS_MASK = 0x6000,
    TRACK_COLLISION_AXIS_SHIFT = 13,
    TRACK_COLLISION_WORD_COUNT_MASK = 0x1fff,
    TRACK_COLLISION_SPLIT_X = 1,
    TRACK_COLLISION_SPLIT_Y = 2,
    TRACK_COLLISION_SPLIT_Z = 3,
    TRACK_COLLISION_VERTEX_INDEX_MASK = 0x1f,
    TRACK_COLLISION_VERTEX_INDEX_BITS = 5,
    TRACK_COLLISION_SECOND_VERTEX_MASK = 0x3e0,
    TRACK_COLLISION_THIRD_VERTEX_MASK = 0x7c00,
    TRACK_COLLISION_PROJECT_FIRST_Y = 0x80,
    TRACK_COLLISION_PROJECT_SECOND_Y = 0x40,
    TRACK_COLLISION_KIND_MASK = 0x3f,
    TRACK_COLLISION_NORMAL_RANGE_MIN = 0,
    TRACK_COLLISION_NORMAL_RANGE_MAX = 1,
    TRACK_COLLISION_VELOCITY_CONTACT = 3,
    TRACK_COLLISION_FLAGS_ONLY = 4,
    TRACK_COLLISION_VERTEX_BYTES = 16,
    TRACK_COLLISION_CONTACT_BIT_MASK = 31
};
#define TRACK_COLLISION_COMPACT_VERTICES 0x80000000u
#define TRACK_COLLISION_SPLIT_SCALE 0.5f

/** @ghidraAddress USA: 0x8017ecf8 */
extern TrackCollisionTriangleCandidate *g_pTrackCollisionTriangles;
/** @ghidraAddress USA: 0x8017f150 */
extern LevelVertexBatchCandidate *g_pTrackCollisionVertexBatches;
/** @ghidraAddress USA: 0x801806f0 */
extern TrackCollisionNormalCandidate *g_pTrackCollisionNormals;
/** @ghidraAddress USA: 0x8017ed00 */
extern f32 g_aflTrackCollisionDisplacement[3];
/** @ghidraAddress USA: 0x8017ed10 */
extern TrackCollisionContextCandidate g_sTrackCollisionContext;
/** @ghidraAddress USA: 0x80106ee4 */
extern s32 g_nTrackCollisionCulledWords;
/** @ghidraAddress USA: 0x80106ee8 */
extern s32 g_nTrackCollisionProjectedTriangles;
/** @ghidraAddress USA: 0x80106ef0 */
extern s32 g_nTrackCollisionTraversalCalls;
/** @ghidraAddress USA: 0x800ae828 */
void TraverseTrackCollisionGeometry(TrackCollisionContextCandidate *context,
                                    TrackCollisionNodeCandidate *node);
/** @ghidraAddress USA: 0x800af5a4 */
void QuerySweptTrackCollision(void *dataRoot,
                              f32 *previous,
                              f32 *position,
                              s32 radius,
                              RacerMovementContactCandidate *contact);

#endif
