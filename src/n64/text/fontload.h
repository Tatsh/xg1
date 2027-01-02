#ifndef XG1_N64_FONTLOAD_H
#define XG1_N64_FONTLOAD_H

/**
 * @file
 * Loading and relocation of the font database from the cartridge.
 */

#include "common/libultra/include/ultratypes.h"

/** Font resource PI address, captured before allocation. @ghidraAddress USA: 0x8004b648 */
extern u32 g_dwFontDatabaseRomAddress;
/** Font resource allocation and DMA byte count. @ghidraAddress USA: 0x8004b64c */
extern u32 g_dwFontDatabaseRomSize;

/**
 * Load the font resource, relocate its nested offsets in place, and reset initial text state.
 * Capture ROM address and byte count before allocating. Publish the returned pointer before
 * blocking DMA, then reread the database pointer after DMA. Add the database base to its range
 * pointer, every range's strike pointer, every strike's glyph pointer, and every glyph's bitmap
 * pointer. Zero counts skip child traversal but do not skip relocation of their parent pointer.
 * Null offsets therefore relocate to the database base. Shared descriptor arrays are processed
 * repeatedly; resources must provide independent relocatable pointer fields.
 * Select family zero, eight-pixel height, opaque black, and batching. Reset the text region to
 * 320 by 240 pixels at the origin, cursor to the origin, left alignment, shadows off, rectangle
 * rendering, zero depth, and empty deferred batches with record zero reserved. Reset colour
 * caches to the secondary-colour sentinel and invalidate the cached deferred palette index.
 * Allocation failure and DMA status are not checked. Repeated calls allocate another database.
 * @pre Allocation succeeds with sufficient aligned writable storage. DMA supplies a complete
 * valid resource even when reporting an error. All nested offsets and counts address readable
 * writable records within that resource. Resource storage does not overlap font globals.
 * Font state is accessed serially, and font selection services are available.
 * @ghidraAddress USA: 0x800619e8
 */
void LoadAndRelocateFontDatabase(void);

#endif
