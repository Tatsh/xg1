#ifndef XG1_N64_AUDIOSUBMIT_H
#define XG1_N64_AUDIOSUBMIT_H

/**
 * @file
 * Sample DMA cache of the audio voices and the submission of each audio frame.
 */

#include "n64/libultra/include/audio.h"

/** Complete twenty-byte sample cache entry with an intrusive SDK list prefix.
 * Cache misses assign an even ROM start and transfer 1024 bytes into data. Cache hits
 * and misses record the unsigned DMA frame counter. The constructor links 48 entries
 * but assigns data buffers only to the first 47, without initialising the final data pointer.
 * @ghidraAddress USA: 0x8016a640
 */
typedef struct AudioDmaCacheBlock {
    ALLink node;       /*!< Next and previous cache-list links at offset zero. */
    u32 romStart;      /*!< Even ROM byte address of the cached 1024-byte interval. */
    u32 lastUsedFrame; /*!< DMA frame counter captured by the last hit or miss. */
    u8 *data;          /*!< Sample buffer; the constructor does not assign the final entry. */
} AudioDmaCacheBlock;

/** Cache allocation limits observed in the ROM initializer. */
enum {
    AUDIO_SAMPLE_DMA_CACHE_BLOCK_COUNT = 48 /*!< Linked entries, including one without a buffer. */
};

/** Cache entries linked during the first audio DMA factory call. The final entry
 * is linked but does not receive a sample buffer.
 * @ghidraAddress USA: 0x8016a640
 */
extern AudioDmaCacheBlock g_adAudioDmaCacheBlocks[AUDIO_SAMPLE_DMA_CACHE_BLOCK_COUNT];

/** Nonzero after the shared audio sample DMA cache has been initialized.
 * @ghidraAddress USA: 0x8016ea60
 */
extern u8 g_bAudioDmaCacheInitialized;

/** Head of the active sample cache list, or null when no entries are active.
 * @ghidraAddress USA: 0x8016ea64
 */
extern AudioDmaCacheBlock *g_pActiveAudioDmaBlocks;

/** Head of the free sample cache list, or null when no free entries remain.
 * @ghidraAddress USA: 0x8016ea68
 */
extern AudioDmaCacheBlock *g_pFreeAudioDmaBlocks;

/** Adjacent cache-list head slots used by the recycler's shared-base traversal. */
enum {
    AUDIO_DMA_ACTIVE_LIST = 0,    /*!< Head of blocks used by the current audio frames. */
    AUDIO_DMA_FREE_LIST = 1,      /*!< Head of reusable blocks. */
    AUDIO_DMA_LIST_HEAD_COUNT = 2 /*!< Number of adjacent list heads. */
};

/** Array view of the adjacent active and free head pointers at 0x8016ea64 and 0x8016ea68.
 * This linker alias names the same storage as the two individual pointer globals above.
 * @ghidraAddress USA: 0x8016ea64
 */
extern AudioDmaCacheBlock *g_apAudioDmaCacheListHeads[AUDIO_DMA_LIST_HEAD_COUNT];

/** Recycle active sample DMA cache entries older than two DMA frames.
 * Each expired entry moves to the free list; its successor is captured before unlinking.
 * @pre Cache lists are finite and valid, and no other thread mutates them during traversal.
 * @ghidraAddress USA: 0x800587e8
 */
void RecycleExpiredAudioSampleDmaBlocks(void);

/** Unsigned cache age counter, incremented after each pending frame submission.
 * Expiry compares lastUsedFrame plus two against this value with unsigned arithmetic.
 * @ghidraAddress USA: 0x8016a550
 */
extern u32 g_dwAudioDmaFrameCounter;

/** Signed number of sample DMA requests issued since the previous submission.
 * Submission polls this many completion messages, reloading the count after each poll,
 * and resets the count after task launch and cache recycling. Poll errors are ignored.
 * @ghidraAddress USA: 0x80095d00
 */
extern s32 g_nOutstandingAudioSampleDmaCount;

/** Return a physical sample address from the cache, starting a PI DMA on a miss.
 * A hit must cover the entire requested byte range inside a 1024-byte block.
 * Misses insert a recycled block into the ROM-address-sorted active list and
 * transfer one aligned block. The state argument is unused.
 * @param romAddress ROM byte address of the requested sample data.
 * @param byteCount Number of sample bytes required by the caller.
 * @param state Ignored callback state supplied by the audio driver.
 * @return Physical address of the cached sample bytes.
 * @pre Cache lists are initialised and a free block exists on every miss.
 * The DMA request array has capacity for the outstanding request count.
 * @ghidraAddress USA: 0x800585b8
 */
s32 GetCachedAudioSampleDmaAddress(s32 romAddress, s32 byteCount, void *state);

/** Submit a prepared audio frame and recycle sample DMA cache entries.
 * When no task frame is pending, return without side effects. Otherwise select output
 * (frameIndex - 1) % 3, capture AI byte length as stereo frames, and queue the selected
 * buffer using its signed sixteen-bit sample count times four as an unsigned byte size.
 * Poll DMA completions without blocking, write back the data cache, load the current
 * RSP task, and reload the current task pointer before starting it. Recycle each entry
 * whose unsigned lastUsedFrame + 2 is strictly less than the current DMA frame counter.
 * Insert recycled entries after the free-list head, creating a sole head when empty.
 * Preserve wrapping expiry arithmetic and the successor captured before unlinking.
 * Clear the DMA count, increment the unsigned age counter, toggle the task index low
 * bit, and increment the signed frame index. The pending flag is never cleared here.
 * @param unused Ignored scheduler argument.
 * @return Zero, including when a buffer submission or completion poll reports failure.
 * @pre Audio services, tasks, output buffers, and linked cache entries are initialised.
 * Selected output index is zero, one, or two. Signed frame arithmetic is representable.
 * Lists are finite, writable, and mutually disjoint. Calls are serial with cache requests
 * and other submissions. Completion polling terminates under the current request count.
 * @ghidraAddress USA: 0x80058d7c
 */
s32 SubmitAudioFrameAndRecycleDma(s32 unused);

#endif
