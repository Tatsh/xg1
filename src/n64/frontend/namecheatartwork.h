#ifndef XG1_N64_NAMECHEATARTWORK_H
#define XG1_N64_NAMECHEATARTWORK_H

/**
 * @file
 * Name-cheat table, the racer billboard texture and palette, and the artwork loader.
 */

#include "n64/libultra/include/gbi.h"
#include "ultratypes.h"

/** Name-cheat artwork format, selection flags, and absent-owner value. */
enum {
    NAME_CHEAT_BILLBOARD_NAMES = 17,           /*!< Names and corresponding artwork frames. */
    NAME_CHEAT_BILLBOARD_FRAME_BYTES = 960,    /*!< Eight-bit texel bytes in each artwork frame. */
    NAME_CHEAT_BILLBOARD_PALETTE_COLORS = 256, /*!< RGBA16 colours shared by all frames. */
    NAME_CHEAT_BILLBOARD_RESOURCE = 47,        /*!< Frames followed by the shared palette. */
    NAME_CHEAT_BILLBOARD_MATCH_NAMES = 0x2000, /*!< Search configured local entrant names. */
    NAME_CHEAT_BILLBOARD_DEFAULT_FRAME = 0x1000, /*!< Load frame zero if no name matched. */
    NAME_CHEAT_BILLBOARD_NO_RACER = -1           /*!< No local entrant selected by a name match. */
};

/** Local entrant index selected by a name match, or minus one without a match.
 * A default-frame fallback preserves minus one. Reset on every loader invocation.
 * @ghidraAddress USA: 0x8009605c
 */
extern s32 g_nNameCheatBillboardRacerIndex;

/** RSP setup and textured quad drawn by the racer cheat billboard.
 * @ghidraAddress USA: 0x800960a0
 */
extern const Gfx g_adNameCheatBillboardDisplayList[];

/** Seventeen readable zero-terminated names, searched in ascending table order.
 * @ghidraAddress USA: 0x80096140
 */
extern const u8 *g_apNameCheatBillboardNames[NAME_CHEAT_BILLBOARD_NAMES];

/** Writable eight-bit texture copied from the selected resource frame.
 * Preserved when neither a matching name nor the default-frame flag selects artwork.
 * @ghidraAddress USA: 0x8015c268
 */
extern u8 g_abNameCheatBillboardTexture[NAME_CHEAT_BILLBOARD_FRAME_BYTES];

/** Writable RGBA16 palette copied after the selected frame.
 * @ghidraAddress USA: 0x8015c628
 */
extern u16 g_awNameCheatBillboardPalette[NAME_CHEAT_BILLBOARD_PALETTE_COLORS];

/**
 * Select name-cheat artwork, copy its frame and shared palette, and release its resource.
 * Search local entrants before names; the first case-insensitive match is used and bypasses the
 * default-frame flag. Without a match, the current default-frame flag selects frame zero.
 * With no selection, the texture and palette are preserved. Both transfers support overlap,
 * execute in frame-then-palette order, and tolerate unaligned byte source addresses.
 * Allocation and resource resolution failures are not checked.
 *
 * @pre The live configured local-player count indexes readable entrant profile pointers. Searched
 * profiles and table entries provide terminated names. Resource services return a readable
 * 17-frame block followed by 256 RGBA16 colours, and destinations are writable. Address endpoints
 * fit the N64 flat address space. Resource services and the shared memory mover are available.
 * @ghidraAddress USA: 0x8005e21c
 */
void LoadNameCheatBillboardArtwork(void);

#endif
