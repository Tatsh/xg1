#ifndef XG1_N64_TRACKCOLLISIONGEOMETRY_H
#define XG1_N64_TRACKCOLLISIONGEOMETRY_H

/**
 * @file
 * Track collision nodes, triangles, and traversal context.
 */

#include "n64/race/racerphysics.h"
#include "n64/resource/levelgeometry.h"

/** Incomplete relocated level-root prefix providing spatial grid configuration. */
struct LevelDataRootPrefixCandidate;

/** Three floating-point components copied together by collision traversal. */
typedef struct {
    f32 values[3]; /*!< XYZ components in world or node-local coordinates. */
} TrackCollisionVectorCandidate;

/** Axis-aligned node bounds in world coordinates. */
typedef struct {
    TrackCollisionVectorCandidate origin; /*!< Minimum XYZ corner. */
    TrackCollisionVectorCandidate extent; /*!< Node width, height, and depth. */
} TrackCollisionBoundsCandidate;

/** Bounded collision command stream used by recursive traversal. */
typedef struct {
    TrackCollisionBoundsCandidate bounds; /*!< Bounds used to cull split children. */
    s32 wordCount;                        /*!< Number of encoded halfwords in the stream. */
    u16 *stream;                          /*!< Readable relocated halfword stream. */
} TrackCollisionNodeCandidate;

/** Eight-byte triangle descriptor with an unfinished attribute byte. */
typedef struct {
    u16 vertexIndices;        /*!< Three packed five-bit indices into a vertex batch. */
    u8 unrecoveredAttributes; /*!< Unresolved byte at 0x02; no semantic access is established. */
    u8 projectionAndKind;     /*!< Projection-axis bits and the six-bit contact kind. */
    u16 groupIndex;           /*!< Relocated vertex-batch index. */
    u16 normalIndex;          /*!< Relocated three-float normal index. */
} TrackCollisionTriangleCandidate;

/** Partial 44-byte context view; bytes 0x10..0x13 remain unfinished, not proven padding. */
typedef struct {
    f32 *position; /*!< Writable current position, corrected during traversal. */
    f32 *previous; /*!< Readable previous position. */
    s32 radius;    /*!< Collision radius in world units. */
    RacerMovementContactCandidate *contact; /*!< Writable correction and contact-kind output. */
    u8 unrecovered10[4]; /*!< Unresolved context word, preserved by swept-query setup. */
    f32 minimum[3];      /*!< Padded integer sweep minimum converted to floats. */
    f32 maximum[3];      /*!< Padded integer sweep maximum converted to floats. */
} TrackCollisionContextCandidate;

/** Three-float normal generated from relocated triangle geometry. */
typedef f32 TrackCollisionNormalCandidate[3];

/** Collision stream encodings, projection selectors, and contact-kind values. */
enum {
    TRACK_COLLISION_NO_CONTACT = -1,    /*!< Initial contact kind before any triangle succeeds. */
    TRACK_COLLISION_SPLIT = 0x8000,     /*!< Stream word introduces a recursive split node. */
    TRACK_COLLISION_AXIS_MASK = 0x6000, /*!< Split-axis field in an encoded stream word. */
    TRACK_COLLISION_AXIS_SHIFT = 13,    /*!< Shift of the split-axis selector. */
    TRACK_COLLISION_WORD_COUNT_MASK = 0x1fff,   /*!< Halfword count in a split header. */
    TRACK_COLLISION_SPLIT_X = 1,                /*!< Split child bounds along X. */
    TRACK_COLLISION_SPLIT_Y = 2,                /*!< Split child bounds along Y. */
    TRACK_COLLISION_SPLIT_Z = 3,                /*!< Split child bounds along Z. */
    TRACK_COLLISION_VERTEX_INDEX_MASK = 0x1f,   /*!< Mask of one packed triangle index. */
    TRACK_COLLISION_VERTEX_INDEX_BITS = 5,      /*!< Bits per packed triangle index. */
    TRACK_COLLISION_SECOND_VERTEX_MASK = 0x3e0, /*!< Packed middle-index field. */
    TRACK_COLLISION_THIRD_VERTEX_MASK = 0x7c00, /*!< Packed final-index field. */
    TRACK_COLLISION_PROJECT_FIRST_Y = 0x80,  /*!< Use Y rather than X for first projected axis. */
    TRACK_COLLISION_PROJECT_SECOND_Y = 0x40, /*!< Use Y rather than Z for second projected axis. */
    TRACK_COLLISION_KIND_MASK = 0x3f,     /*!< Contact kind within the projection-and-kind byte. */
    TRACK_COLLISION_NORMAL_RANGE_MIN = 0, /*!< Kind zero contributes to two-sided normal sums. */
    TRACK_COLLISION_NORMAL_RANGE_MAX = 1, /*!< Kind one contributes to two-sided normal sums. */
    TRACK_COLLISION_VELOCITY_CONTACT = 3, /*!< Add correction to the velocity component. */
    TRACK_COLLISION_FLAGS_ONLY = 4,       /*!< Report the kind without correcting the position. */
    TRACK_COLLISION_VERTEX_BYTES = 16     /*!< Stride of full graphics vertices. */
};
/** Vertex-batch address bit selecting packed three-halfword positions. */
#define TRACK_COLLISION_COMPACT_VERTICES 0x80000000u
/** Fraction of each parent extent assigned to a split child. */
#define TRACK_COLLISION_SPLIT_SCALE 0.5f

/** Current triangle table. @ghidraAddress USA: 0x8017ecf8 */
extern TrackCollisionTriangleCandidate *g_pTrackCollisionTriangles;
/** Current vertex-batch table. @ghidraAddress USA: 0x8017f150 */
extern LevelVertexBatchCandidate *g_pTrackCollisionVertexBatches;
/** Current generated normal table. @ghidraAddress USA: 0x801806f0 */
extern TrackCollisionNormalCandidate *g_pTrackCollisionNormals;
/** Initial current-minus-previous displacement. @ghidraAddress USA: 0x8017ed00 */
extern f32 g_aflTrackCollisionDisplacement[3];
/** Shared nonreentrant sweep context. @ghidraAddress USA: 0x8017ed10 */
extern TrackCollisionContextCandidate g_sTrackCollisionContext;
/** Count of culled split-stream halfwords. @ghidraAddress USA: 0x80106ee4 */
extern s32 g_nTrackCollisionCulledWords;
/** Count of projected triangle tests. @ghidraAddress USA: 0x80106ee8 */
extern s32 g_nTrackCollisionProjectedTriangles;
/** Count of traversal invocations. @ghidraAddress USA: 0x80106ef0 */
extern s32 g_nTrackCollisionTraversalCalls;
/**
 * Traverse a bounded collision stream, correcting position and accumulating contact information.
 * @param context Initialised writable sweep context with valid position and contact pointers.
 * @param node Readable node with a complete encoded halfword stream and world bounds.
 * @pre Global triangle, vertex-batch, and normal tables are relocated. Stream indices and split
 * counts are valid. Recursive stack storage is sufficient for the stream depth.
 * @ghidraAddress USA: 0x800ae828
 */
void TraverseTrackCollisionGeometry(TrackCollisionContextCandidate *context,
                                    TrackCollisionNodeCandidate *node);
/**
 * Query padded sweep bounds against grid collision streams and combine contact corrections.
 * Geometry tables come from the active level; grid configuration comes from dataRoot.
 * Position coordinates are truncated before radius expansion. Only X and Z cell bounds clamp.
 * Point-light payloads are excluded. The context word at 0x10 remains unchanged.
 * @param dataRoot Readable relocated LevelDataRootPrefixCandidate providing grid configuration.
 * @param previous Readable previous world position.
 * @param position Writable current world position. The context receives its component array.
 * @param radius Nonnegative integer padding and collision radius in world units.
 * @param contact Writable complete 32-byte correction and contact output, reset by this call.
 * @pre Cell size is positive. Coordinate truncations and padded integer arithmetic fit s32.
 * Cell tables and null-terminated payload lists are valid. Collision geometry is relocated.
 * Inputs, contact, shared globals, and geometry storage do not overlap. No concurrent query runs.
 * @ghidraAddress USA: 0x800af5a4
 */
void QuerySweptTrackCollision(struct LevelDataRootPrefixCandidate *dataRoot,
                              TrackCollisionVectorCandidate *previous,
                              TrackCollisionVectorCandidate *position,
                              s32 radius,
                              RacerMovementContactCandidate *contact);

#endif
