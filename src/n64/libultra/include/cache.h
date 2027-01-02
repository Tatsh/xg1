#ifndef XG1_N64_LIBULTRA_CACHE_H
#define XG1_N64_LIBULTRA_CACHE_H

/**
 * @file
 * The SDK routine that writes back and invalidates the whole CPU data cache.
 */

/**
 * Write back and invalidate every sixteen-byte line in the eight-KiB data cache.
 * @pre Execute with kernel cache-instruction access; no completion status is returned.
 * @ghidraAddress USA: 0x8007e4f0
 */
void osWritebackDCacheAll(void);

#endif
