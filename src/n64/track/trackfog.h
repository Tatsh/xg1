#ifndef XG1_N64_TRACKFOG_H
#define XG1_N64_TRACKFOG_H

/**
 * @file
 * Interpolation of fog and clipping at the camera from cyclic fog planes.
 */

#include "n64/graphics/raceviewportcamera.h"

/** Fallback camera parameters and cyclic plane range. */
enum {
    TRACK_FOG_DEFAULT_FAR_CLIP = 20000, /*!< Far clipping distance when fog metadata is absent. */
    TRACK_FOG_DEFAULT_START = 950,      /*!< Fog onset when fog metadata is absent. */
    TRACK_FOG_DEFAULT_BLUE = 30,        /*!< Blue component of the default dark fog colour. */
    TRACK_FOG_FIRST_PLANE = 1 /*!< First cyclic index and the destination of forward wrapping. */
};

/** Bracket the camera eye with cyclic fog planes and interpolate clipping, onset, and RGB.
 * Eye coordinates are captured before the first dot-product call. Forward traversal stores the
 * last nonnegative plane index; reverse traversal stores each predecessor before testing it.
 * The signed last index and table pointer are read again during traversal. The distance ratio
 * selects the first sample when the denominator is exactly zero. Clipping and onset truncate
 * signed interpolation results; colours convert to unsigned words before narrowing to bytes.
 * An absent table supplies clipping distance 20000, fog onset 950, and RGB (0,0,30), preserving
 * the existing plane cursor. Other camera fields, including byte 0xbf, are unchanged.
 * @param camera Writable complete camera record with a valid initial fog-plane cursor.
 * @pre Level and plane storage are readable and do not overlap the camera. Present cyclic
 * samples eventually bracket the eye. Arithmetic is finite and integer conversions are valid.
 * @ghidraAddress USA: 0x800a2244
 */
void InterpolateTrackFogAtCamera(RaceViewportCameraCandidate *camera);

#endif
