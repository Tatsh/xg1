#ifndef XG1_GBI_H
#define XG1_GBI_H

#include "ultratypes.h"

typedef union Gfx {
    struct {
        u32 w0;
        u32 w1;
    } words;
    u64 forceStructureAlignment;
} Gfx;

#define G_DL 0x06
#define G_RDPPIPESYNC 0xE7
#define G_SETOTHERMODE_H 0xBA
#define G_MDSFT_TEXTPERSP 19
#define G_TP_NONE 0
#define G_TP_PERSP (1U << G_MDSFT_TEXTPERSP)

#define gSPDisplayList(packet, list)                                                               \
    do {                                                                                           \
        Gfx *_g = (packet);                                                                        \
        _g->words.w0 = (u32)G_DL << 24;                                                            \
        _g->words.w1 = (u32)(unsigned long)(list);                                                 \
    } while (0)

#define gDPPipeSync(packet)                                                                        \
    do {                                                                                           \
        Gfx *_g = (packet);                                                                        \
        _g->words.w0 = (u32)G_RDPPIPESYNC << 24;                                                   \
        _g->words.w1 = 0;                                                                          \
    } while (0)

#define gDPSetTexturePersp(packet, mode)                                                           \
    do {                                                                                           \
        Gfx *_g = (packet);                                                                        \
        _g->words.w0 = ((u32)G_SETOTHERMODE_H << 24) | (G_MDSFT_TEXTPERSP << 8) | 1;               \
        _g->words.w1 = (mode);                                                                     \
    } while (0)

#endif
