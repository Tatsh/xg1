#ifndef XG1_PAUSEMENU_H
#define XG1_PAUSEMENU_H

#include "ultratypes.h"

/** @ghidraAddress USA: 0x8009c9ac */
extern const char g_szPauseFourRowFormat[];
/** @ghidraAddress USA: 0x8009c9c0 */
extern const char g_szPauseThreeRowFormat[];
/** @ghidraAddress USA: 0x8016a0f0 */
extern u16 g_awPauseHeading[];
/** @ghidraAddress USA: 0x8016aa10 */
extern u16 g_awPauseQuitQuestion[];
/** @ghidraAddress USA: 0x80168a40 */
extern u16 g_awPauseRestartQuestion[];
/** @ghidraAddress USA: 0x8016a1c0 */
extern u16 g_awPauseResumeLabel[];
/** @ghidraAddress USA: 0x80162ed0 */
extern u16 g_awPauseQuitLabel[];
/** @ghidraAddress USA: 0x8016f2a8 */
extern u16 g_awPauseRestartLabel[];
/** @ghidraAddress USA: 0x80175d20 */
extern u16 g_awPauseYesLabel[];
/** @ghidraAddress USA: 0x8016a578 */
extern u16 g_awPauseNoLabel[];

/** @ghidraAddress USA: 0x800bd038 */
void DrawFadingRaceStatusPanel(s32 x, s32 y, s32 inRace, s32 allowRestart);

#endif
