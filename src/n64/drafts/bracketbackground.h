#ifndef XG1_N64_DRAFTS_BRACKETBACKGROUND_H
#define XG1_N64_DRAFTS_BRACKETBACKGROUND_H

#include "n64/graphicsmemory.h"

/** Shared 160-unit literal for near clipping, eye/target X, and model translation X.
 * @ghidraAddress USA: 0x8009ea14
 */
extern const f32 g_flTournamentBracketCenterX;
/** Far clipping distance, 2000 scene units.
 * @ghidraAddress USA: 0x8009ea18
 */
extern const f32 g_flTournamentBracketFarPlane;
/** Unit perspective scale.
 * @ghidraAddress USA: 0x8009ea1c
 */
extern const f32 g_flTournamentBracketProjectionScale;
/** Eye and target Y for the display camera, 120 scene units.
 * @ghidraAddress USA: 0x8009ea20
 */
extern const f32 g_flTournamentBracketCenterY;
/** Eye Z for both display and reflection cameras, minus 406 scene units.
 * @ghidraAddress USA: 0x8009ea24
 */
extern const f32 g_flTournamentBracketEyeZ;
/** Negative unit Y component of both camera up vectors.
 * @ghidraAddress USA: 0x8009ea28
 */
extern const f32 g_flTournamentBracketUpY;
/** Sine phase increment, one radian per 96 menu worker frames.
 * @ghidraAddress USA: 0x8009ea30
 */
extern const f64 g_dTournamentBracketSwayRate;
/** Pitch increment, half a degree per menu worker frame.
 * @ghidraAddress USA: 0x8009ea38
 */
extern const f64 g_dTournamentBracketSpinRate;
/** Sine-driven yaw amplitude, sixteen degrees.
 * @ghidraAddress USA: 0x8009ea40
 */
extern const f64 g_dTournamentBracketSwayAmplitude;
/** Uniform model scale, 0.08 in single precision.
 * @ghidraAddress USA: 0x8009ea48
 */
extern const f32 g_flTournamentBracketModelScale;
/** Model Y translation, 127 scene units.
 * @ghidraAddress USA: 0x8009ea4c
 */
extern const f32 g_flTournamentBracketModelY;
/** Zero ambient and two white directional lights in a packed forty-byte RSP block.
 * @ghidraAddress USA: 0x8010d8a8
 */
extern const Lights2 g_adTournamentBracketBackgroundLights;

/** Render the rotating tournament backdrop through depth and lit decal passes.
 * Two consecutive menu matrices receive modelview and view-projection transforms. Frame time
 * first converts to single precision, then uses double-precision animation multipliers before
 * narrowing angles for guPosition. The menu worker counter is reread after sinf. The renderer
 * writes the first shared viewport reflection record and emits twenty-three graphics commands.
 * Final state enables texture with full scales, clears lighting, and loads menu projection and
 * identity modelview matrices. The configured decal mode, primitive alpha, and culling persist.
 * @pre The menu frame has two free matrix slots, command storage has room for twenty-three
 * commands, and the relocated model display list is loaded.
 * The first shared reflection record is writable.
 * @ghidraAddress USA: 0x800f42e4
 */
void RenderTournamentBracketBackgroundModel(void);

#endif
