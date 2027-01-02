#ifndef XG1_N64_SPATIALFIELD_H
#define XG1_N64_SPATIALFIELD_H

/**
 * @file
 * Cyclic vector fields sampled by position along the track.
 */

#include "common/libultra/include/ultratypes.h"

/** First cyclic field record; index zero is outside the wrapped traversal range. */
enum { TRACK_VECTOR_FIELD_FIRST_INDEX = 1 /*!< First index in the wrapped traversal range. */ };

/** Plane expressed by an integer point and a floating-point normal. */
typedef struct {
    s32 origin[3]; /*!< World-space point on the plane. */
    f32 normal[3]; /*!< Normal used by the signed point-to-plane dot product. */
} TrackVectorFieldPlane;

/** Complete 44-byte field record after level pointer relocation. */
typedef struct {
    TrackVectorFieldPlane plane; /*!< Plane separating this sample from its neighbour. */
    f32 vector[3]; /*!< Fixed output when magnitude is zero; otherwise a radial target point. */
    f32 magnitude; /*!< Signed radial scale; zero selects the stored fixed vector. */
    TrackVectorFieldPlane *boundary; /*!< Optional plane excluding nonnegative boundary dots. */
} TrackVectorFieldRecord;

/** Persistent sampling cursor followed by the interpolated output vector. */
typedef struct {
    s32 index;     /*!< Starting record index, updated to the bracketing record during traversal. */
    f32 vector[3]; /*!< Interpolated fixed or scaled radial field vector. */
} TrackVectorFieldSample;

/** Advance cyclically to the next field whose optional boundary permits a position.
 * A missing boundary accepts the field. A present plane rejects a field while the
 * point-to-plane dot product is nonnegative.
 * @param x World-space X coordinate.
 * @param y World-space Y coordinate.
 * @param z World-space Z coordinate.
 * @param currentIndex Starting field index.
 * @return First accepted index, wrapping from the final index to one.
 * @pre A positive final field index and readable relocated records and planes exist.
 * Traversal reaches an accepted field.
 * @ghidraAddress USA: 0x800a2688
 */
s32 FindNextTrackVectorFieldBoundary(f32 x, f32 y, f32 z, s32 currentIndex);

/** Move cyclically to the previous field whose optional boundary permits a position.
 * A missing boundary accepts the field. A present plane rejects a field while the
 * point-to-plane dot product is nonnegative.
 * @param x World-space X coordinate.
 * @param y World-space Y coordinate.
 * @param z World-space Z coordinate.
 * @param currentIndex Starting field index.
 * @return First accepted index, wrapping from zero to the final field index.
 * @pre A positive final field index and readable relocated records and planes exist.
 * Traversal reaches an accepted field.
 * @ghidraAddress USA: 0x800a27a0
 */
s32 FindPreviousTrackVectorFieldBoundary(f32 x, f32 y, f32 z, s32 currentIndex);

/**
 * Bracket a position using cyclic field planes and interpolate the resulting vectors.
 * Forward traversal preserves the last nonnegative record index; reverse traversal records each
 * candidate before testing its main plane. Boundary planes can skip records in either direction.
 * @param sample Writable cursor and output. Index initially addresses a valid field record.
 * @param x World-space X coordinate.
 * @param y World-space Y coordinate.
 * @param z World-space Z coordinate.
 * @pre The current level provides a relocated field table and a positive final cyclic index.
 * Records and boundary planes are readable. Traversal eventually brackets the position.
 * Arithmetic is finite. Radial target points differ from the query position.
 * The sample record does not overlap the field table or level metadata.
 * @ghidraAddress USA: 0x800a28b4
 */
void SampleTrackSpatialVectorField(TrackVectorFieldSample *sample, f32 x, f32 y, f32 z);

#endif
