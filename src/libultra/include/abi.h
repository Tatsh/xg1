#ifndef XG1_ABI_H
#define XG1_ABI_H

#include "ultratypes.h"

typedef struct {
    u32 w0;
    u32 w1;
} Awords;

typedef union Acmd {
    Awords words;
    s64 forceUnionAlignment;
} Acmd;

#define A_CLEARBUFF 2
#define A_SAVEBUFF 6
#define A_SETBUFF 8
#define A_LOADADPCM 11
#define A_POLEF 14
#define A_INTERLEAVE 13
#define A_MAIN 0
#define A_INIT 0x01
#define A_CONTINUE 0x00

#define aClearBuffer(packet, destination, count)                                                   \
    {                                                                                              \
        Acmd *_a = (packet);                                                                       \
        _a->words.w0 = ((u32)A_CLEARBUFF << 24) | ((u32)(destination) & 0xffffff);                 \
        _a->words.w1 = (u32)(count);                                                               \
    }

#define aSetBuffer(packet, flags, input, output, count)                                            \
    {                                                                                              \
        Acmd *_a = (packet);                                                                       \
        _a->words.w0 =                                                                             \
            ((u32)A_SETBUFF << 24) | (((u32)(flags) & 255) << 16) | ((u32)(input) & 65535);        \
        _a->words.w1 = (((u32)(output) & 65535) << 16) | ((u32)(count) & 65535);                   \
    }

#define aLoadADPCM(packet, count, address)                                                         \
    {                                                                                              \
        Acmd *_a = (packet);                                                                       \
        _a->words.w0 = ((u32)A_LOADADPCM << 24) | ((u32)(count) & 0xffffff);                       \
        _a->words.w1 = (u32)(address);                                                             \
    }

#define aPoleFilter(packet, flags, gain, state)                                                    \
    {                                                                                              \
        Acmd *_a = (packet);                                                                       \
        _a->words.w0 =                                                                             \
            ((u32)A_POLEF << 24) | (((u32)(flags) & 255) << 16) | ((u32)(gain) & 65535);           \
        _a->words.w1 = (u32)(state);                                                               \
    }

#define aInterleave(packet, left, right)                                                           \
    {                                                                                              \
        Acmd *_a = (packet);                                                                       \
        _a->words.w0 = (u32)A_INTERLEAVE << 24;                                                    \
        _a->words.w1 = (((u32)(left) & 65535) << 16) | ((u32)(right) & 65535);                     \
    }

#define aSaveBuffer(packet, address)                                                               \
    {                                                                                              \
        Acmd *_a = (packet);                                                                       \
        _a->words.w0 = (u32)A_SAVEBUFF << 24;                                                      \
        _a->words.w1 = (u32)(address);                                                             \
    }

#endif
