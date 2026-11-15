#include "n64/drafts/bootunpack.h"

#include "n64/libultra/include/io.h"

enum {
    BOOT_SI_BUSY_MASK = 3,
    BOOT_PIF_CONTROL_OFFSET = 60,
    BOOT_PIF_GAME_STARTED = 8,
    BOOT_HEADER_OFFSET = 8,
    BOOT_HEADER_PACKED_OFFSET_WORD = 0,
    BOOT_HEADER_UNPACKED_SIZE_WORD = 2,
    BOOT_COPY_WORD_BYTES = 4,
    BOOT_HISTORY_SIZE = 4096,
    BOOT_HISTORY_LOOKAHEAD = 18,
    BOOT_HISTORY_STORAGE_BYTES = BOOT_HISTORY_SIZE + BOOT_HISTORY_LOOKAHEAD - 1,
    BOOT_HISTORY_MASK = BOOT_HISTORY_SIZE - 1,
    BOOT_FLAG_RELOAD_BIT = 0x100,
    BOOT_FLAG_LITERAL_BIT = 1,
    BOOT_FLAG_RELOAD_HIGH = 0xff00,
    BOOT_OFFSET_HIGH_MASK = 0xf0,
    BOOT_OFFSET_HIGH_SHIFT = 4,
    BOOT_LENGTH_MASK = 0xf,
    BOOT_LENGTH_BIAS = 2
};

void UnpackBootPayloadAndExecute(void) {
    u8 history[BOOT_HISTORY_STORAGE_BYTES];
    volatile u32 *status = &SI_STATUS_REG;
    volatile u32 *pifControl = (volatile u32 *)(K1BASE | (PIF_RAM_START + BOOT_PIF_CONTROL_OFFSET));
    u32 *staging;
    u32 *runtime;
    u32 *header;
    u32 pifValue;
    u8 *packed;
    u8 *output;
    u8 *clearCursor;
    s32 remaining;
    s32 historyPosition;
    s32 flags;
    s32 i;
    s32 copied;
    s32 length;
    s32 offset;
    s32 clearCount;
    u8 value;

    do {
    } while (*status & BOOT_SI_BUSY_MASK);
    pifValue = *pifControl;
    do {
    } while (*status & BOOT_SI_BUSY_MASK);
    *pifControl = pifValue | BOOT_PIF_GAME_STARTED;

    i = 0;
    staging = (u32 *)g_abBootPackedImageStage;
    runtime = (u32 *)StartGameRuntime;
    while (i < (s32)&g_nBootImageCopyBytes / BOOT_COPY_WORD_BYTES) {
        i++;
        *staging++ = *runtime++;
    }
    output = (u8 *)StartGameRuntime;
    header = (u32 *)(g_abBootPackedImageStage + BOOT_HEADER_OFFSET);
    packed = (u8 *)header + (header[BOOT_HEADER_PACKED_OFFSET_WORD] - BOOT_HEADER_OFFSET);
    clearCursor = &history[BOOT_HISTORY_SIZE - BOOT_HISTORY_LOOKAHEAD - 1];
    for (clearCount = BOOT_HISTORY_SIZE - BOOT_HISTORY_LOOKAHEAD - 1; clearCount >= 0;
         clearCount--) {
        *clearCursor-- = 0;
    }
    remaining = header[BOOT_HEADER_UNPACKED_SIZE_WORD];
    flags = 0;
    historyPosition = BOOT_HISTORY_SIZE - BOOT_HISTORY_LOOKAHEAD;
    while (remaining > 0) {
        flags >>= 1;
        if (!(flags & BOOT_FLAG_RELOAD_BIT)) {
            value = *packed++;
            flags = value | BOOT_FLAG_RELOAD_HIGH;
        }
        if (flags & BOOT_FLAG_LITERAL_BIT) {
            value = *packed++;
            history[historyPosition++] = value;
            historyPosition &= BOOT_HISTORY_MASK;
            remaining--;
            *output++ = value;
        } else {
            offset = *packed++;
            length = *packed++;
            offset |= (length & BOOT_OFFSET_HIGH_MASK) << BOOT_OFFSET_HIGH_SHIFT;
            length = (length & BOOT_LENGTH_MASK) + BOOT_LENGTH_BIAS;
            for (copied = 0; copied <= length; copied++) {
                value = history[(offset + copied) & BOOT_HISTORY_MASK];
                history[historyPosition++] = value;
                historyPosition &= BOOT_HISTORY_MASK;
                remaining--;
                *output++ = value;
            }
        }
    }
    osWritebackDCacheAll_8004B464();
    StartGameRuntime();
}
