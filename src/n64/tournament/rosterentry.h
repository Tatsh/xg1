#ifndef XG1_N64_ROSTERENTRY_H
#define XG1_N64_ROSTERENTRY_H

/**
 * @file
 * Event handler and text format of one tournament roster row.
 */

#include "n64/frontend/menuentry.h"

/**
 * Zero-terminated shadow, centred layout, font height, region, RGB, and byte-name commands.
 * @ghidraAddress USA: 0x8009e9c4
 */
extern const char g_szTournamentRosterEntrantFormat[7];

/**
 * Update availability, draw a roster row, or accept A/Start input.
 * Update event two changes only the disabled flag according to an unsigned comparison of
 * index and active entrant count. Geometry always draws a shaded, untextured background,
 * with opacity 64 for active rows and 32 for inactive rows. Coordinates and dimensions narrow
 * to signed 16 bits for geometry. Rectangle text event six draws only active names using full
 * 32-bit coordinates, a baseline 13 pixels below the row top, and selected or default text RGB.
 * Input event eight accepts A or Start independently of availability and flags.
 * @param entries Readable descriptor array; update requires writable selected flags.
 * @param index Valid row index within the descriptor array and, for text, the profile array.
 * @param event Widget event identifier; other events preserve state and return zero.
 * @param buttons Input button bits; only A and Start affect the input event.
 * @param context Unused callback context, permitted to be null.
 * @return One for an A/Start input event, otherwise zero.
 * @pre Active count is initialised. Rendering requires graphics, quad, and font services with
 * sufficient capacity. Active profile names are terminated byte strings. Text baseline addition
 * fits signed 32 bits. Descriptor, profile, and graphics storage are disjoint.
 * @ghidraAddress USA: 0x800f338c
 */
s32 HandleTournamentRosterEntryEvent(
    MenuEntry *entries, s32 index, s32 event, u32 buttons, void *context);

#endif
