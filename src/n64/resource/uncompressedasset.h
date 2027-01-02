#ifndef XG1_N64_UNCOMPRESSEDASSET_H
#define XG1_N64_UNCOMPRESSEDASSET_H

/**
 * @file
 * Loading of an uncompressed asset with relocated pointers.
 */

#include "n64/resource/lzss.h"

/** Low 24 bits of packed asset offsets; high-byte tags do not contribute to addresses. */
#define ASSET_RELOCATION_OFFSET_MASK 0x00ffffffU

/** Offset/mask pair in the zero-location-terminated asset pointer relocation table. */
typedef struct {
    u32 location; /*!< Tagged low-24-bit byte offset of the word to rewrite; zero terminates. */
    u32 mask;     /*!< Bits receiving the relocated address; other word bits are preserved. */
} AssetPointerRelocation;

/**
 * DMA-copy an asset, relocate its packed pointers, and regenerate RSP segment commands.
 * Check the initial heap cursor plus ROM byte count against the work-arena limit. Overflow
 * invokes the platform breakpoint and returns null if execution resumes. Cache invalidation,
 * DMA submission, and blocking completion precede a fresh heap-cursor and header-offset read.
 * Optional tables are tested before masking their tagged offsets; each terminates at zero.
 * Segment selectors are sampled per command and packed into a 16-bit segment-table offset.
 * Relocate root against the final current heap cursor, advance by the current descriptor size,
 * then write back all data-cache lines. DMA and message return values are ignored.
 * @param descriptor Readable sixteen-byte descriptor, retained across service calls.
 * @return Relocated header in the copied asset, or null after a resumed arena-overflow breakpoint.
 * @pre Work arena, PI DMA, and completion queue are initialised and exclusively owned.
 * Asset tables terminate and all referenced locations are aligned and writable. Masked pointer
 * arithmetic and ROM DMA ranges describe accessible storage. Service-side cursor or descriptor
 * changes satisfy the same layout requirements; no second capacity check occurs after DMA.
 * @ghidraAddress USA: 0x8004da70
 */
RelocatedAssetHeader *LoadUncompressedRelocatedAsset(RomAssetDescriptor *descriptor);

#endif
