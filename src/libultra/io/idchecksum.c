#include "io.h"

s32 __osIdCheckSum(u16 *data, u16 *sum, u16 *inverseSum) {
    u16 word = 0;
    u32 offset;

    *sum = *inverseSum = 0;
    for (offset = 0; offset < PFS_ID_CHECKSUM_DATA_BYTES; offset += sizeof(u16)) {
        word = *(u16 *)((u8 *)data + offset);
        *sum += word;
        *inverseSum += ~word;
    }
    return 0;
}
