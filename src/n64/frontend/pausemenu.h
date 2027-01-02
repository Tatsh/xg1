#ifndef XG1_PAUSEMENU_H
#define XG1_PAUSEMENU_H

/**
 * @file
 * Localised text and layout formats of the pause panel, and the routine that draws the panel.
 */

#include "ultratypes.h"

/**
 * Styled-text format of the four-row pause panel, with heading, resume, restart, and quit rows.
 * @ghidraAddress USA: 0x8009c9ac
 */
extern const char g_szPauseFourRowFormat[];
/**
 * Styled-text format of the three-row pause panel and of both confirmation panels.
 * @ghidraAddress USA: 0x8009c9c0
 */
extern const char g_szPauseThreeRowFormat[];
/**
 * Terminated wide-character heading of the pause panel, copied from localised text before a race.
 * @ghidraAddress USA: 0x8016a0f0
 */
extern u16 g_awPauseHeading[];
/**
 * Terminated wide-character heading of the quit confirmation panel.
 * @ghidraAddress USA: 0x8016aa10
 */
extern u16 g_awPauseQuitQuestion[];
/**
 * Terminated wide-character heading of the restart confirmation panel.
 * @ghidraAddress USA: 0x80168a40
 */
extern u16 g_awPauseRestartQuestion[];
/**
 * Terminated wide-character label of the resume row.
 * @ghidraAddress USA: 0x8016a1c0
 */
extern u16 g_awPauseResumeLabel[];
/**
 * Terminated wide-character label of the quit row.
 * @ghidraAddress USA: 0x80162ed0
 */
extern u16 g_awPauseQuitLabel[];
/**
 * Terminated wide-character label of the restart row.
 * @ghidraAddress USA: 0x8016f2a8
 */
extern u16 g_awPauseRestartLabel[];
/**
 * Terminated wide-character label of the confirming row of a confirmation panel.
 * @ghidraAddress USA: 0x80175d20
 */
extern u16 g_awPauseYesLabel[];
/**
 * Terminated wide-character label of the declining row of a confirmation panel.
 * @ghidraAddress USA: 0x8016a578
 */
extern u16 g_awPauseNoLabel[];

/**
 * Draw the translucent pause panel with its border, then cross-fade the menu rows into the
 * confirmation rows by the smoothed confirmation selection. The pause transition opacity scales
 * every alpha, and the smoothed menu selection sets the colour of each row.
 * @param x Horizontal centre of the text in screen pixels.
 * @param y Vertical centre of the text in screen pixels, raised by ten for the four-row panel.
 * @param inRace Nonzero for a lighter backdrop during a race, zero after a race.
 * @param allowRestart Nonzero for the taller panel with a restart row and a restart confirmation.
 * @ghidraAddress USA: 0x800bd038
 */
void DrawFadingRaceStatusPanel(s32 x, s32 y, s32 inRace, s32 allowRestart);

#endif
