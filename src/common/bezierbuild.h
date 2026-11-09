#ifndef XG1_BEZIERBUILD_H
#define XG1_BEZIERBUILD_H

#include "ultratypes.h"

/** Evaluate a cubic Bezier curve using three levels of double-precision interpolation.
 * @param controlPoints Readable four-by-three array of XYZ control points.
 * @param parameter Curve parameter, normally zero through one; extrapolation is not clamped.
 * @param result Writable XYZ output vector.
 * @pre Inputs and intermediate arithmetic are finite. Output does not overlap control points.
 * @ghidraAddress USA: 0x800f75ac
 */
void EvaluateCubicBezierPosition(f64 controlPoints[4][3], f64 parameter, f64 result[3]);

/** Construct a control point by blending normalised incoming and outgoing tangents.
 * Incoming is current minus previous; outgoing is next minus current. Blend weights are
 * blend and one minus blend respectively. Normalise the blend, scale it by the current-to-next
 * distance and tangentScale, then add current. Every norm evaluates its squared sum in
 * double precision, narrows to float for square root, and promotes the root back to double.
 * Normalisation lengths not strictly above 0.001 use the forward vector (0,0,1).
 * A null previous pointer copies current directly without accessing next or using weights.
 * @param result Writable three-element XYZ vector, written one component at a time.
 * @param previous Previous XYZ point, or null to copy current unchanged.
 * @param current Readable current XYZ point.
 * @param next Readable next XYZ point when previous is nonnull; otherwise unused.
 * @param tangentScale Signed tangent length multiplier; not clamped.
 * @param blend Incoming-direction weight; normally zero through one, but not clamped.
 * @pre When previous is nonnull, points, weights, arithmetic, and float square-root arguments
 * remain finite and representable.
 * Input vectors may coincide. Output may overlap an input; XYZ store order applies, and
 * overlap with current can affect the subsequent current-component loads.
 * @ghidraAddress USA: 0x800f7784
 */
void CalculateBezierControlPointFromBlendedTangents(
    f64 result[3], f64 previous[3], f64 current[3], f64 next[3], f64 tangentScale, f64 blend);

/** Build four cubic control points from a segment and its optional neighbours.
 * Copy start and end to the outer controls. Construct the first inner control from
 * (previous,start,end) and the second from (next,end,start), complementing endBlend.
 * @param previous Previous XYZ point, or null to keep the first inner control at start.
 * @param start Readable segment start XYZ point.
 * @param end Readable segment end XYZ point.
 * @param next Following XYZ point, or null to keep the second inner control at end.
 * @param startScale Signed tangent scale for the first inner control.
 * @param startBlend Incoming-direction weight for the first inner control.
 * @param endScale Signed tangent scale for the second inner control.
 * @param endBlend Segment-direction blend complemented before constructing the second control.
 * @param result Writable four-by-three control-point array, ordered from start to end.
 * @pre Inputs and output do not overlap. Nonnull neighbours and weights satisfy
 * CalculateBezierControlPointFromBlendedTangents's arithmetic bounds.
 * @ghidraAddress USA: 0x800f7a88
 */
void BuildCubicBezierControlPointsFromNeighbors(f64 previous[3],
                                                f64 start[3],
                                                f64 end[3],
                                                f64 next[3],
                                                f64 startScale,
                                                f64 startBlend,
                                                f64 endScale,
                                                f64 endBlend,
                                                f64 result[4][3]);

/** Unit from which endBlend is subtracted when building the second inner control.
 * @ghidraAddress USA: 0x8009ec88
 */
extern const f64 g_dBezierBlendUnit;

/** Strict incoming-vector normalisation threshold, 0.001 world units.
 * @ghidraAddress USA: 0x8009ec48
 */
extern const f64 g_dBezierIncomingMinimumLength;
/** Incoming-vector reciprocal numerator, one. @ghidraAddress USA: 0x8009ec50 */
extern const f64 g_dBezierIncomingUnitLength;
/** Incoming-vector fallback Z component, one. @ghidraAddress USA: 0x8009ec58 */
extern const f64 g_dBezierIncomingFallbackZ;
/** Strict outgoing-vector normalisation threshold, 0.001 world units.
 * @ghidraAddress USA: 0x8009ec60
 */
extern const f64 g_dBezierOutgoingMinimumLength;
/** Outgoing-vector reciprocal numerator, one. @ghidraAddress USA: 0x8009ec68 */
extern const f64 g_dBezierOutgoingUnitLength;
/** Outgoing-vector fallback Z component, one. @ghidraAddress USA: 0x8009ec70 */
extern const f64 g_dBezierOutgoingFallbackZ;
/** Unit used to complement blend, normalise the blend, and set its fallback Z component.
 * @ghidraAddress USA: 0x8009ec78
 */
extern const f64 g_dBezierTangentBlendUnit;
/** Strict blended-vector normalisation threshold, 0.001 in blended direction units.
 * @ghidraAddress USA: 0x8009ec80
 */
extern const f64 g_dBezierBlendedMinimumLength;

#endif
