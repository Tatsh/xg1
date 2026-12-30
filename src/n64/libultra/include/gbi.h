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

/* Integer halves precede fraction halves in the RSP memory format. */
typedef union Mtx {
    s32 m[4][4];
    u64 forceStructureAlignment;
} Mtx;

typedef union Vtx {
    struct {
        s16 ob[3];
        u16 flag;
        s16 tc[2];
        u8 cn[4];
    } v;
    u64 forceStructureAlignment;
} Vtx;

typedef struct {
    s16 vscale[4];
    s16 vtrans[4];
} Vp_t;

typedef union {
    Vp_t vp;
    u64 forceStructureAlignment[2];
} Vp;

#define NUMLIGHTS_7 7
#define G_MOVEMEM 0x03
#define G_MV_VIEWPORT 0x80
#define G_MOVEWORD 0xBC
#define G_MV_L0 0x86
#define G_MV_LOOKATX 0x84
#define G_MV_LOOKATY 0x82
#define G_MW_NUMLIGHT 0x02
#define G_MWO_NUMLIGHT 0
#define NUML(n) (((n) + 1) * 32 + 0x80000000U)

/* The RSP requires each light colour triplet in a four-byte slot. */
typedef struct {
    u8 col[3];
    u8 colorPadding;
    u8 colc[3];
    u8 colorCopyPadding;
} Ambient_t;

typedef struct {
    u8 col[3];
    u8 colorPadding;
    u8 colc[3];
    u8 colorCopyPadding;
    s8 dir[3];
    u8 directionPadding;
} Light_t;

typedef union {
    Ambient_t l;
    u64 forceStructureAlignment;
} Ambient;

typedef union {
    Light_t l;
    u64 forceStructureAlignment[2];
} Light;

typedef struct {
    Light l[2];
} LookAt;

typedef struct {
    Ambient a;
    Light l[1];
} Lights1;

/** Ambient colour and two directional lights in the RSP memory format. */
typedef struct {
    Ambient a;  /*!< Ambient RGB and its duplicate, in an eight-byte slot. */
    Light l[2]; /*!< Two directional RGB and signed normal records, sixteen bytes each. */
} Lights2;

typedef struct {
    Ambient a;
    Light l[NUMLIGHTS_7];
} Lights7;

#define G_DL 0x06
#define G_VTX 0x04
#define G_CULLDL 0xBE
#define G_TRI1 0xBF
#define G_TRI2 0xB1
#define G_MODIFYVTX 0xB2
#define G_MWO_POINT_ST 0x14
#define G_MTX 0x01
#define G_ENDDL 0xB8
#define G_TEXTURE 0xBB
#define G_CLEARGEOMETRYMODE 0xB6
#define G_ON 1
#define G_TX_RENDERTILE 0
#define G_FOG 0x00010000
#define G_LIGHTING 0x00020000
#define G_CULL_BACK 0x00002000
#define G_TEXTURE_GEN 0x00040000
#define G_TEXTURE_GEN_LINEAR 0x00080000
#define G_LOD 0x00100000
#define G_ZBUFFER 0x00000001
#define G_SHADE 0x00000004
#define G_SHADING_SMOOTH 0x00000200
#define G_POPMTX 0xBD
#define G_MTX_MODELVIEW 0
#define G_MTX_PROJECTION 1
#define G_MTX_MUL 0
#define G_MTX_LOAD 2
#define G_MTX_NOPUSH 0
#define G_MTX_PUSH 4
#define G_RDPPIPESYNC 0xE7
#define G_RDPTILESYNC 0xE8
/** RDP full-sync command opcode. */
#define G_RDPFULLSYNC 0xE9
#define G_RDPLOADSYNC 0xE6
#define G_SETTIMG 0xFD
#define G_SETTILE 0xF5
#define G_SETTILESIZE 0xF2
#define G_LOADTILE 0xF4
#define G_LOADBLOCK 0xF3
#define G_LOADTLUT 0xF0
#define G_TX_LOADTILE 7
#define G_IM_FMT_RGBA 0
#define G_IM_FMT_CI 2
#define G_SETSCISSOR 0xed
#define G_SC_NON_INTERLACE 0
#define G_IM_FMT_I 4
#define G_IM_SIZ_4b 0
#define G_IM_SIZ_8b 1
#define G_IM_SIZ_16b 2
#define G_IM_SIZ_8b_LOAD_BLOCK G_IM_SIZ_16b
#define G_IM_SIZ_8b_INCR 1
#define G_IM_SIZ_8b_SHIFT 1
#define G_IM_SIZ_8b_BYTES 1
#define G_IM_SIZ_8b_LINE_BYTES 1
#define G_IM_SIZ_16b_LOAD_BLOCK G_IM_SIZ_16b
#define G_IM_SIZ_16b_INCR 0
#define G_IM_SIZ_16b_SHIFT 0
#define G_IM_SIZ_16b_BYTES 2
#define G_IM_SIZ_16b_LINE_BYTES 2
#define G_TX_CLAMP 2
#define G_TX_WRAP 0
/** Mirror alternate repetitions along a wrapped texture axis. */
#define G_TX_MIRROR 1
#define G_TX_NOMASK 0
#define G_TX_NOLOD 0
#define G_TX_LDBLK_MAX_TXL 2047
#define G_TX_DXT_FRAC 11
#define G_TEXTURE_IMAGE_FRAC 2
#define TXL2WORDS(texels, bytesPerTexel)                                                           \
    (1 > (texels) * (bytesPerTexel) / 8 ? 1 : (texels) * (bytesPerTexel) / 8)
#define CALC_DXT(width, bytesPerTexel)                                                             \
    (((1 << G_TX_DXT_FRAC) + TXL2WORDS(width, bytesPerTexel) - 1) / TXL2WORDS(width, bytesPerTexel))

#define TXL2WORDS_4b(texels) (1 > (texels) / 16 ? 1 : (texels) / 16)
#define CALC_DXT_4b(width) (((1 << G_TX_DXT_FRAC) + TXL2WORDS_4b(width) - 1) / TXL2WORDS_4b(width))
#define G_SETCOMBINE 0xFC
#define G_SETPRIMCOLOR 0xFA
#define G_SETENVCOLOR 0xFB
#define G_FILLRECT 0xF6
#define G_SETFILLCOLOR 0xF7
#define G_CCMUX_PRIMITIVE 3
#define G_CCMUX_COMBINED 0
#define G_CCMUX_SHADE 4
#define G_CCMUX_TEXEL0 1
#define G_CCMUX_TEXEL1 2
#define G_CCMUX_ENVIRONMENT 5
#define G_CCMUX_ENV_ALPHA 12
#define G_CCMUX_PRIMITIVE_ALPHA 10
/** Colour-combiner multiplier selector for interpolated vertex alpha. */
#define G_CCMUX_SHADE_ALPHA 11
#define G_CCMUX_0 31
/** Unit colour input for the RDP combiner colour A and D selectors. */
#define G_CCMUX_1 6
#define G_ACMUX_TEXEL0 1
#define G_ACMUX_TEXEL1 2
#define G_ACMUX_COMBINED 0
#define G_ACMUX_PRIMITIVE 3
#define G_ACMUX_SHADE 4
#define G_ACMUX_ENVIRONMENT 5
#define G_ACMUX_1 6
#define G_ACMUX_0 7
#define G_CC_MODULATEIA_PRIM TEXEL0, 0, PRIMITIVE, 0, TEXEL0, 0, PRIMITIVE, 0
#define G_CC_MODULATEIA TEXEL0, 0, SHADE, 0, TEXEL0, 0, SHADE, 0
#define G_CC_SHADE 0, 0, 0, SHADE, 0, 0, 0, SHADE
/** Texture colour and alpha passed directly through each combiner cycle. */
#define G_CC_DECALRGBA 0, 0, 0, TEXEL0, 0, 0, 0, TEXEL0
#define G_SETOTHERMODE_H 0xBA
#define G_SETOTHERMODE_L 0xB9
#define G_MDSFT_RENDERMODE 3
#define G_MDSFT_TEXTPERSP 19
#define G_MDSFT_TEXTLUT 14
#define G_TT_NONE (0U << G_MDSFT_TEXTLUT)
#define G_MDSFT_CYCLETYPE 20
#define G_CYC_FILL (3U << G_MDSFT_CYCLETYPE)
#define G_CYC_1CYCLE (0U << G_MDSFT_CYCLETYPE)
#define G_CYC_2CYCLE (1U << G_MDSFT_CYCLETYPE)
#define G_TP_NONE 0
#define G_TP_PERSP (1U << G_MDSFT_TEXTPERSP)

#define AA_EN 0x8
#define Z_CMP 0x10
#define Z_UPD 0x20
#define CVG_X_ALPHA 0x1000
#define ALPHA_CVG_SEL 0x2000
#define IM_RD 0x40
#define CLR_ON_CVG 0x80
#define CVG_DST_WRAP 0x100
#define CVG_DST_CLAMP 0
#define CVG_DST_FULL 0x200
#define CVG_DST_SAVE 0x300
#define ZMODE_OPA 0
#define ZMODE_XLU 0x0800
#define FORCE_BL 0x4000
#define G_BL_CLR_IN 0
#define G_BL_CLR_MEM 1
#define G_BL_CLR_FOG 3
#define G_BL_A_IN 0
#define G_BL_A_MEM 1
#define G_BL_A_SHADE 2
#define G_BL_1MA 0
#define G_BL_1 2
#define G_BL_0 3
#define GBL_c1(a, b, c, d)                                                                         \
    (((u32)(a) << 30) | ((u32)(b) << 26) | ((u32)(c) << 22) | ((u32)(d) << 18))
#define GBL_c2(a, b, c, d)                                                                         \
    (((u32)(a) << 28) | ((u32)(b) << 24) | ((u32)(c) << 20) | ((u32)(d) << 16))
#define RM_AA_XLU_SURF(cycle)                                                                      \
    (AA_EN | IM_RD | CVG_DST_WRAP | CLR_ON_CVG | FORCE_BL | ZMODE_OPA |                            \
     GBL_c##cycle(G_BL_CLR_IN, G_BL_A_IN, G_BL_CLR_MEM, G_BL_1MA))
#define RM_CLD_SURF(cycle)                                                                         \
    (IM_RD | CVG_DST_SAVE | FORCE_BL | ZMODE_OPA |                                                 \
     GBL_c##cycle(G_BL_CLR_IN, G_BL_A_IN, G_BL_CLR_MEM, G_BL_1MA))
#define RM_XLU_SURF(cycle)                                                                         \
    (IM_RD | CVG_DST_FULL | FORCE_BL | ZMODE_OPA |                                                 \
     GBL_c##cycle(G_BL_CLR_IN, G_BL_A_IN, G_BL_CLR_MEM, G_BL_1MA))
#define G_RM_AA_XLU_SURF RM_AA_XLU_SURF(1)
#define G_RM_AA_XLU_SURF2 RM_AA_XLU_SURF(2)
#define G_RM_CLD_SURF RM_CLD_SURF(1)
#define G_RM_CLD_SURF2 RM_CLD_SURF(2)
#define G_RM_XLU_SURF RM_XLU_SURF(1)
#define G_RM_XLU_SURF2 RM_XLU_SURF(2)
#define RM_OPA_SURF(cycle)                                                                         \
    (CVG_DST_CLAMP | FORCE_BL | ZMODE_OPA | GBL_c##cycle(G_BL_CLR_IN, G_BL_0, G_BL_CLR_IN, G_BL_1))
#define G_RM_OPA_SURF RM_OPA_SURF(1)
#define G_RM_OPA_SURF2 RM_OPA_SURF(2)
#define RM_NOOP(cycle) GBL_c##cycle(0, 0, 0, 0)
#define G_RM_NOOP RM_NOOP(1)
#define G_RM_NOOP2 RM_NOOP(2)

#define G_MAXFBZ 0x3fff
#define GPACK_ZDZ(z, dz) ((z) << 2 | (dz))
#define G_SETCIMG 0xff
/** RDP opcode for the depth-image address command. */
#define G_SETZIMG 0xfe

/**
 * Set the RDP depth-image address.
 * @param packet Writable graphics command pointer, evaluated once.
 * @param image Depth-image address in the RDP address space.
 */
#define gDPSetDepthImage(packet, image)                                                            \
    {                                                                                              \
        Gfx *_g = (packet);                                                                        \
        _g->words.w0 = (u32)G_SETZIMG << 24;                                                       \
        _g->words.w1 = (u32)(unsigned long)(image);                                                \
    }

#define gDPSetColorImage(packet, format, size, width, image)                                       \
    {                                                                                              \
        Gfx *_g = (packet);                                                                        \
        _g->words.w0 = ((u32)G_SETCIMG << 24) | (((u32)(format) & 7) << 21) |                      \
                       (((u32)(size) & 3) << 19) | (((u32)(width) - 1U) & 4095);                   \
        _g->words.w1 = (u32)(unsigned long)(image);                                                \
    }

#define GPACK_RGBA5551(red, green, blue, alpha)                                                    \
    ((((u32)(red) << 8) & 0xF800) | (((u32)(green) << 3) & 0x7C0) | (((blue) >> 2) & 0x3E) |       \
     ((u32)(alpha) & 1))

#define gDPSetTextureImage(packet, format, size, width, image)                                     \
    {                                                                                              \
        Gfx *_g = (packet);                                                                        \
        _g->words.w0 = ((u32)G_SETTIMG << 24) | (((u32)(format) & 7) << 21) |                      \
                       (((u32)(size) & 3) << 19) | (((u32)(width) - 1U) & 4095);                   \
        _g->words.w1 = (u32)(unsigned long)(image);                                                \
    }

#define gDPTileSync(packet)                                                                        \
    {                                                                                              \
        Gfx *_g = (packet);                                                                        \
        _g->words.w0 = (u32)G_RDPTILESYNC << 24;                                                   \
        _g->words.w1 = 0;                                                                          \
    }

#define gDPLoadSync(packet)                                                                        \
    {                                                                                              \
        Gfx *_g = (packet);                                                                        \
        _g->words.w0 = (u32)G_RDPLOADSYNC << 24;                                                   \
        _g->words.w1 = 0;                                                                          \
    }

#define gDPSetTile(                                                                                \
    packet, format, size, line, tmem, tile, palette, cmt, maskt, shiftt, cms, masks, shifts)       \
    {                                                                                              \
        Gfx *_g = (packet);                                                                        \
        _g->words.w0 = ((u32)G_SETTILE << 24) | (((u32)(format) & 7) << 21) |                      \
                       (((u32)(size) & 3) << 19) | (((u32)(line) & 511) << 9) |                    \
                       ((u32)(tmem) & 511);                                                        \
        _g->words.w1 = (((u32)(tile) & 7) << 24) | (((u32)(palette) & 15) << 20) |                 \
                       (((u32)(cmt) & 3) << 18) | (((u32)(maskt) & 15) << 14) |                    \
                       (((u32)(shiftt) & 15) << 10) | (((u32)(cms) & 3) << 8) |                    \
                       (((u32)(masks) & 15) << 4) | ((u32)(shifts) & 15);                          \
    }

#define gDPSetTileSize(packet, tile, uls, ult, lrs, lrt)                                           \
    {                                                                                              \
        Gfx *_g = (packet);                                                                        \
        _g->words.w0 =                                                                             \
            ((u32)G_SETTILESIZE << 24) | (((u32)(uls) & 4095) << 12) | ((u32)(ult) & 4095);        \
        _g->words.w1 =                                                                             \
            (((u32)(tile) & 7) << 24) | (((u32)(lrs) & 4095) << 12) | ((u32)(lrt) & 4095);         \
    }

#define gDPLoadTile(packet, tile, uls, ult, lrs, lrt)                                              \
    {                                                                                              \
        Gfx *_g = (packet);                                                                        \
        _g->words.w0 =                                                                             \
            ((u32)G_LOADTILE << 24) | (((u32)(uls) & 4095) << 12) | ((u32)(ult) & 4095);           \
        _g->words.w1 =                                                                             \
            (((u32)(tile) & 7) << 24) | (((u32)(lrs) & 4095) << 12) | ((u32)(lrt) & 4095);         \
    }

#define gDPLoadBlock(packet, tile, uls, ult, lrs, dxt)                                             \
    {                                                                                              \
        Gfx *_g = (packet);                                                                        \
        _g->words.w0 =                                                                             \
            ((u32)G_LOADBLOCK << 24) | (((u32)(uls) & 4095) << 12) | ((u32)(ult) & 4095);          \
        _g->words.w1 =                                                                             \
            (((u32)(tile) & 7) << 24) |                                                            \
            (((u32)((lrs) < G_TX_LDBLK_MAX_TXL ? (lrs) : G_TX_LDBLK_MAX_TXL) & 4095) << 12) |      \
            ((u32)(dxt) & 4095);                                                                   \
    }

#define gDPLoadTextureBlock(                                                                       \
    packet, image, format, size, width, height, palette, cms, cmt, masks, maskt, shifts, shiftt)   \
    {                                                                                              \
        gDPSetTextureImage(packet, format, size##_LOAD_BLOCK, 1, image);                           \
        gDPSetTile(packet,                                                                         \
                   format,                                                                         \
                   size##_LOAD_BLOCK,                                                              \
                   0,                                                                              \
                   0,                                                                              \
                   G_TX_LOADTILE,                                                                  \
                   0,                                                                              \
                   cmt,                                                                            \
                   maskt,                                                                          \
                   shiftt,                                                                         \
                   cms,                                                                            \
                   masks,                                                                          \
                   shifts);                                                                        \
        gDPLoadSync(packet);                                                                       \
        gDPLoadBlock(packet,                                                                       \
                     G_TX_LOADTILE,                                                                \
                     0,                                                                            \
                     0,                                                                            \
                     (((width) * (height) + size##_INCR) >> size##_SHIFT) - 1,                     \
                     CALC_DXT(width, size##_BYTES));                                               \
        gDPPipeSync(packet);                                                                       \
        gDPSetTile(packet,                                                                         \
                   format,                                                                         \
                   size,                                                                           \
                   (((width) * size##_LINE_BYTES) + 7) >> 3,                                       \
                   0,                                                                              \
                   G_TX_RENDERTILE,                                                                \
                   palette,                                                                        \
                   cmt,                                                                            \
                   maskt,                                                                          \
                   shiftt,                                                                         \
                   cms,                                                                            \
                   masks,                                                                          \
                   shifts);                                                                        \
        gDPSetTileSize(packet,                                                                     \
                       G_TX_RENDERTILE,                                                            \
                       0,                                                                          \
                       0,                                                                          \
                       ((width) - 1) << G_TEXTURE_IMAGE_FRAC,                                      \
                       ((height) - 1) << G_TEXTURE_IMAGE_FRAC);                                    \
    }

#define gDPLoadTextureBlock_4b(                                                                    \
    packet, image, format, width, height, palette, cms, cmt, masks, maskt, shifts, shiftt)         \
    {                                                                                              \
        gDPSetTextureImage(packet, format, G_IM_SIZ_16b, 1, image);                                \
        gDPSetTile(packet,                                                                         \
                   format,                                                                         \
                   G_IM_SIZ_16b,                                                                   \
                   0,                                                                              \
                   0,                                                                              \
                   G_TX_LOADTILE,                                                                  \
                   0,                                                                              \
                   cmt,                                                                            \
                   maskt,                                                                          \
                   shiftt,                                                                         \
                   cms,                                                                            \
                   masks,                                                                          \
                   shifts);                                                                        \
        gDPLoadSync(packet);                                                                       \
        gDPLoadBlock(                                                                              \
            packet, G_TX_LOADTILE, 0, 0, (((width) * (height) + 3) >> 2) - 1, CALC_DXT_4b(width)); \
        gDPPipeSync(packet);                                                                       \
        gDPSetTile(packet,                                                                         \
                   format,                                                                         \
                   G_IM_SIZ_4b,                                                                    \
                   (((width) >> 1) + 7) >> 3,                                                      \
                   0,                                                                              \
                   G_TX_RENDERTILE,                                                                \
                   palette,                                                                        \
                   cmt,                                                                            \
                   maskt,                                                                          \
                   shiftt,                                                                         \
                   cms,                                                                            \
                   masks,                                                                          \
                   shifts);                                                                        \
        gDPSetTileSize(packet,                                                                     \
                       G_TX_RENDERTILE,                                                            \
                       0,                                                                          \
                       0,                                                                          \
                       ((width) - 1) << G_TEXTURE_IMAGE_FRAC,                                      \
                       ((height) - 1) << G_TEXTURE_IMAGE_FRAC);                                    \
    }

#define gDPLoadTextureTile_4b(packet,                                                              \
                              image,                                                               \
                              format,                                                              \
                              width,                                                               \
                              height,                                                              \
                              uls,                                                                 \
                              ult,                                                                 \
                              lrs,                                                                 \
                              lrt,                                                                 \
                              palette,                                                             \
                              cms,                                                                 \
                              cmt,                                                                 \
                              masks,                                                               \
                              maskt,                                                               \
                              shifts,                                                              \
                              shiftt)                                                              \
    {                                                                                              \
        gDPSetTextureImage(packet, format, G_IM_SIZ_8b, (width) >> 1, image);                      \
        gDPSetTile(packet,                                                                         \
                   format,                                                                         \
                   G_IM_SIZ_8b,                                                                    \
                   (((((lrs) - (uls) + 1) >> 1) + 7) >> 3),                                        \
                   0,                                                                              \
                   G_TX_LOADTILE,                                                                  \
                   0,                                                                              \
                   cmt,                                                                            \
                   maskt,                                                                          \
                   shiftt,                                                                         \
                   cms,                                                                            \
                   masks,                                                                          \
                   shifts);                                                                        \
        gDPLoadSync(packet);                                                                       \
        gDPLoadTile(packet,                                                                        \
                    G_TX_LOADTILE,                                                                 \
                    (uls) << (G_TEXTURE_IMAGE_FRAC - 1),                                           \
                    (ult) << G_TEXTURE_IMAGE_FRAC,                                                 \
                    (lrs) << (G_TEXTURE_IMAGE_FRAC - 1),                                           \
                    (lrt) << G_TEXTURE_IMAGE_FRAC);                                                \
        gDPPipeSync(packet);                                                                       \
        gDPSetTile(packet,                                                                         \
                   format,                                                                         \
                   G_IM_SIZ_4b,                                                                    \
                   (((((lrs) - (uls) + 1) >> 1) + 7) >> 3),                                        \
                   0,                                                                              \
                   G_TX_RENDERTILE,                                                                \
                   palette,                                                                        \
                   cmt,                                                                            \
                   maskt,                                                                          \
                   shiftt,                                                                         \
                   cms,                                                                            \
                   masks,                                                                          \
                   shifts);                                                                        \
        gDPSetTileSize(packet,                                                                     \
                       G_TX_RENDERTILE,                                                            \
                       (uls) << G_TEXTURE_IMAGE_FRAC,                                              \
                       (ult) << G_TEXTURE_IMAGE_FRAC,                                              \
                       (lrs) << G_TEXTURE_IMAGE_FRAC,                                              \
                       (lrt) << G_TEXTURE_IMAGE_FRAC);                                             \
    }

#define gSPLookAt(packet, lookAt)                                                                  \
    {{Gfx *_g = (packet);                                                                          \
    _g->words.w0 = ((u32)G_MOVEMEM << 24) | ((u32)G_MV_LOOKATX << 16) | sizeof(Light);             \
    _g->words.w1 = (u32)(unsigned long)(lookAt);                                                   \
    }                                                                                              \
    {                                                                                              \
        Gfx *_g = (packet);                                                                        \
        _g->words.w0 = ((u32)G_MOVEMEM << 24) | ((u32)G_MV_LOOKATY << 16) | sizeof(Light);         \
        _g->words.w1 = (u32)(unsigned long)(lookAt) + sizeof(Light);                               \
    }                                                                                              \
    }

#define gDPLoadTLUTCmd(packet, tile, count)                                                        \
    {                                                                                              \
        Gfx *_g = (packet);                                                                        \
        _g->words.w0 = (u32)G_LOADTLUT << 24;                                                      \
        _g->words.w1 = (((u32)(tile) & 7) << 24) | (((u32)(count) & 1023) << 14);                  \
    }

#define gDPLoadTLUT_pal256(packet, image)                                                          \
    {                                                                                              \
        gDPSetTextureImage(packet, G_IM_FMT_RGBA, G_IM_SIZ_16b, 1, image);                         \
        gDPTileSync(packet);                                                                       \
        gDPSetTile(packet, 0, 0, 0, 256, G_TX_LOADTILE, 0, 0, 0, 0, 0, 0, 0);                      \
        gDPLoadSync(packet);                                                                       \
        gDPLoadTLUTCmd(packet, G_TX_LOADTILE, 255);                                                \
        gDPPipeSync(packet);                                                                       \
    }

#define gDPLoadTLUT_pal16(packet, palette, image)                                                  \
    {                                                                                              \
        gDPSetTextureImage(packet, G_IM_FMT_RGBA, G_IM_SIZ_16b, 1, image);                         \
        gDPTileSync(packet);                                                                       \
        gDPSetTile(                                                                                \
            packet, 0, 0, 0, 256 + (((palette) & 15) * 16), G_TX_LOADTILE, 0, 0, 0, 0, 0, 0, 0);   \
        gDPLoadSync(packet);                                                                       \
        gDPLoadTLUTCmd(packet, G_TX_LOADTILE, 15);                                                 \
        gDPPipeSync(packet);                                                                       \
    }

#define gDPSetCycleType(packet, mode)                                                              \
    {                                                                                              \
        Gfx *_g = (packet);                                                                        \
        _g->words.w0 = ((u32)G_SETOTHERMODE_H << 24) | (G_MDSFT_CYCLETYPE << 8) | 2;               \
        _g->words.w1 = (mode);                                                                     \
    }

#define gDPSetFillColor(packet, color)                                                             \
    {                                                                                              \
        Gfx *_g = (packet);                                                                        \
        _g->words.w0 = (u32)G_SETFILLCOLOR << 24;                                                  \
        _g->words.w1 = (color);                                                                    \
    }

#define gDPFillRectangle(packet, left, top, right, bottom)                                         \
    {                                                                                              \
        Gfx *_g = (packet);                                                                        \
        _g->words.w0 = ((u32)G_FILLRECT << 24) | (((u32)(right) & 1023) << 14) |                   \
                       (((u32)(bottom) & 1023) << 2);                                              \
        _g->words.w1 = (((u32)(left) & 1023) << 14) | (((u32)(top) & 1023) << 2);                  \
    }

#define gSPTexture(packet, s, t, level, tile, on)                                                  \
    {                                                                                              \
        Gfx *_g = (packet);                                                                        \
        _g->words.w0 = ((u32)G_TEXTURE << 24) | (((u32)(level) & 7) << 11) |                       \
                       (((u32)(tile) & 7) << 8) | ((u32)(on) & 255);                               \
        _g->words.w1 = (((u32)(s) & 65535) << 16) | ((u32)(t) & 65535);                            \
    }

#define gSPClearGeometryMode(packet, mode)                                                         \
    {                                                                                              \
        Gfx *_g = (packet);                                                                        \
        _g->words.w0 = (u32)G_CLEARGEOMETRYMODE << 24;                                             \
        _g->words.w1 = (mode);                                                                     \
    }

#define gSPVertex(packet, vertices, count, first)                                                  \
    {                                                                                              \
        Gfx *_g = (packet);                                                                        \
        _g->words.w0 = ((u32)G_VTX << 24) | ((((u32)(first) * 2) & 255) << 16) |                   \
                       ((((u32)(count) << 10) | (sizeof(Vtx) * (count) - 1)) & 65535);             \
        _g->words.w1 = (u32)(unsigned long)(vertices);                                             \
    }

#define __gsSP1Triangle_w1f(v0, v1, v2, flag)                                                      \
    ((flag) == 0 ? ((((u32)(v0) * 2) & 255) << 16) | ((((u32)(v1) * 2) & 255) << 8) |              \
                       (((u32)(v2) * 2) & 255) :                                                   \
     (flag) == 1 ? ((((u32)(v1) * 2) & 255) << 16) | ((((u32)(v2) * 2) & 255) << 8) |              \
                       (((u32)(v0) * 2) & 255) :                                                   \
                   ((((u32)(v2) * 2) & 255) << 16) | ((((u32)(v0) * 2) & 255) << 8) |              \
                       (((u32)(v1) * 2) & 255))

#define gsSPVertex(vertices, count, first)                                                         \
    {                                                                                              \
        {                                                                                          \
            ((u32)G_VTX << 24) | ((((u32)(first) * 2) & 255) << 16) |                              \
                ((((u32)(count) << 10) | (sizeof(Vtx) * (count) - 1)) & 65535),                    \
                (u32)(unsigned long)(vertices)                                                     \
        }                                                                                          \
    }

#define gsSP2Triangles(v00, v01, v02, flag0, v10, v11, v12, flag1)                                 \
    {                                                                                              \
        {                                                                                          \
            ((u32)G_TRI2 << 24) | __gsSP1Triangle_w1f(v00, v01, v02, flag0),                       \
                __gsSP1Triangle_w1f(v10, v11, v12, flag1)                                          \
        }                                                                                          \
    }

#define gsSPEndDisplayList() {{(u32)G_ENDDL << 24, 0}}

#define gSPCullDisplayList(packet, first, last)                                                    \
    {                                                                                              \
        Gfx *_g = (packet);                                                                        \
        _g->words.w0 = ((u32)G_CULLDL << 24) | (((first) * 2) & 65535);                            \
        _g->words.w1 = ((last) * 2) & 65535;                                                       \
    }

#define gSP1Triangle(packet, v0, v1, v2, flag)                                                     \
    {                                                                                              \
        Gfx *_g = (packet);                                                                        \
        _g->words.w0 = (u32)G_TRI1 << 24;                                                          \
        _g->words.w1 = __gsSP1Triangle_w1f(v0, v1, v2, flag);                                      \
    }

#define gSPModifyVertex(packet, vertex, field, value)                                              \
    {                                                                                              \
        Gfx *_g = (packet);                                                                        \
        _g->words.w0 = ((u32)G_MODIFYVTX << 24) | ((field) << 16) | ((vertex) * 2);                \
        _g->words.w1 = (value);                                                                    \
    }

#define gSP2Triangles(packet, v00, v01, v02, flag0, v10, v11, v12, flag1)                          \
    {                                                                                              \
        Gfx *_g = (packet);                                                                        \
        _g->words.w0 = ((u32)G_TRI2 << 24) | __gsSP1Triangle_w1f(v00, v01, v02, flag0);            \
        _g->words.w1 = __gsSP1Triangle_w1f(v10, v11, v12, flag1);                                  \
    }

#define gSPDisplayList(packet, list)                                                               \
    {                                                                                              \
        Gfx *_g = (packet);                                                                        \
        _g->words.w0 = (u32)G_DL << 24;                                                            \
        _g->words.w1 = (u32)(unsigned long)(list);                                                 \
    }

#define gSPNumLights(packet, count)                                                                \
    {                                                                                              \
        Gfx *_g = (packet);                                                                        \
        _g->words.w0 = ((u32)G_MOVEWORD << 24) | (G_MWO_NUMLIGHT << 8) | G_MW_NUMLIGHT;            \
        _g->words.w1 = NUML(count);                                                                \
    }

#define gSPViewport(packet, viewport)                                                              \
    {                                                                                              \
        Gfx *_g = (packet);                                                                        \
        _g->words.w0 = ((u32)G_MOVEMEM << 24) | ((u32)G_MV_VIEWPORT << 16) | sizeof(Vp);           \
        _g->words.w1 = (u32)(unsigned long)(viewport);                                             \
    }

#define gSPMatrix(packet, matrix, parameters)                                                      \
    {                                                                                              \
        Gfx *_g = (packet);                                                                        \
        _g->words.w0 = ((u32)G_MTX << 24) | (((u32)(parameters) & 255) << 16) | sizeof(Mtx);       \
        _g->words.w1 = (u32)(unsigned long)(matrix);                                               \
    }

#define gSPLight(packet, light, slot)                                                              \
    {                                                                                              \
        Gfx *_g = (packet);                                                                        \
        _g->words.w0 = ((u32)G_MOVEMEM << 24) | ((((u32)(slot) - 1) * 2 + G_MV_L0) & 255) << 16 |  \
                       sizeof(Light);                                                              \
        _g->words.w1 = (u32)(unsigned long)(light);                                                \
    }

#define gSPSetLights7(packet, lights)                                                              \
    {                                                                                              \
        gSPNumLights(packet, NUMLIGHTS_7);                                                         \
        gSPLight(packet, &(lights).l[0], 1);                                                       \
        gSPLight(packet, &(lights).l[1], 2);                                                       \
        gSPLight(packet, &(lights).l[2], 3);                                                       \
        gSPLight(packet, &(lights).l[3], 4);                                                       \
        gSPLight(packet, &(lights).l[4], 5);                                                       \
        gSPLight(packet, &(lights).l[5], 6);                                                       \
        gSPLight(packet, &(lights).l[6], 7);                                                       \
        gSPLight(packet, &(lights).a, 8);                                                          \
    }

#define gSPEndDisplayList(packet)                                                                  \
    {                                                                                              \
        Gfx *_g = (packet);                                                                        \
        _g->words.w0 = (u32)G_ENDDL << 24;                                                         \
        _g->words.w1 = 0;                                                                          \
    }

#define gDPPipeSync(packet)                                                                        \
    {                                                                                              \
        Gfx *_g = (packet);                                                                        \
        _g->words.w0 = (u32)G_RDPPIPESYNC << 24;                                                   \
        _g->words.w1 = 0;                                                                          \
    }

/** Emit an RDP full-sync command to the writable graphics packet. */
#define gDPFullSync(packet)                                                                        \
    {                                                                                              \
        Gfx *_g = (packet);                                                                        \
        _g->words.w0 = (u32)G_RDPFULLSYNC << 24;                                                   \
        _g->words.w1 = 0;                                                                          \
    }

#define gSPPopMatrix(packet, stack)                                                                \
    {                                                                                              \
        Gfx *_g = (packet);                                                                        \
        _g->words.w0 = (u32)G_POPMTX << 24;                                                        \
        _g->words.w1 = (stack);                                                                    \
    }

#define gDPSetTexturePersp(packet, mode)                                                           \
    {                                                                                              \
        Gfx *_g = (packet);                                                                        \
        _g->words.w0 = ((u32)G_SETOTHERMODE_H << 24) | (G_MDSFT_TEXTPERSP << 8) | 1;               \
        _g->words.w1 = (mode);                                                                     \
    }

#define gDPSetTextureLUT(packet, mode)                                                             \
    {                                                                                              \
        Gfx *_g = (packet);                                                                        \
        _g->words.w0 = ((u32)G_SETOTHERMODE_H << 24) | (G_MDSFT_TEXTLUT << 8) | 2;                 \
        _g->words.w1 = (mode);                                                                     \
    }

#define gDPSetRenderMode(packet, firstCycle, secondCycle)                                          \
    {                                                                                              \
        Gfx *_g = (packet);                                                                        \
        _g->words.w0 =                                                                             \
            ((u32)G_SETOTHERMODE_L << 24) | (G_MDSFT_RENDERMODE << 8) | (32 - G_MDSFT_RENDERMODE); \
        _g->words.w1 = (firstCycle) | (secondCycle);                                               \
    }

#define GCCc0w0(a, c, Aa, Ac)                                                                      \
    ((((u32)(a) & 15) << 20) | (((u32)(c) & 31) << 15) | (((u32)(Aa) & 7) << 12) |                 \
     (((u32)(Ac) & 7) << 9))
#define GCCc1w0(a, c) ((((u32)(a) & 15) << 5) | ((u32)(c) & 31))
#define GCCc0w1(b, d, Ab, Ad)                                                                      \
    ((((u32)(b) & 15) << 28) | (((u32)(d) & 7) << 15) | (((u32)(Ab) & 7) << 12) |                  \
     (((u32)(Ad) & 7) << 9))
#define GCCc1w1(b, Aa, Ac, d, Ab, Ad)                                                              \
    ((((u32)(b) & 15) << 24) | (((u32)(Aa) & 7) << 21) | (((u32)(Ac) & 7) << 18) |                 \
     (((u32)(d) & 7) << 6) | (((u32)(Ab) & 7) << 3) | ((u32)(Ad) & 7))

#define gDPSetCombineLERP(                                                                         \
    packet, a0, b0, c0, d0, Aa0, Ab0, Ac0, Ad0, a1, b1, c1, d1, Aa1, Ab1, Ac1, Ad1)                \
    {                                                                                              \
        Gfx *_g = (packet);                                                                        \
        _g->words.w0 = ((u32)G_SETCOMBINE << 24) |                                                 \
                       GCCc0w0(G_CCMUX_##a0, G_CCMUX_##c0, G_ACMUX_##Aa0, G_ACMUX_##Ac0) |         \
                       GCCc1w0(G_CCMUX_##a1, G_CCMUX_##c1);                                        \
        _g->words.w1 = GCCc0w1(G_CCMUX_##b0, G_CCMUX_##d0, G_ACMUX_##Ab0, G_ACMUX_##Ad0) |         \
                       GCCc1w1(G_CCMUX_##b1,                                                       \
                               G_ACMUX_##Aa1,                                                      \
                               G_ACMUX_##Ac1,                                                      \
                               G_CCMUX_##d1,                                                       \
                               G_ACMUX_##Ab1,                                                      \
                               G_ACMUX_##Ad1);                                                     \
    }

#define gDPSetCombineMode(packet, firstCycle, secondCycle)                                         \
    gDPSetCombineLERP(packet, firstCycle, secondCycle)

#define gDPSetPrimColor(packet, minimumLevel, lodFraction, red, green, blue, alpha)                \
    {                                                                                              \
        Gfx *_g = (packet);                                                                        \
        _g->words.w0 = ((u32)G_SETPRIMCOLOR << 24) | (((u32)(minimumLevel) & 255) << 8) |          \
                       ((u32)(lodFraction) & 255);                                                 \
        _g->words.w1 = (((u32)(red) & 255) << 24) | (((u32)(green) & 255) << 16) |                 \
                       (((u32)(blue) & 255) << 8) | ((u32)(alpha) & 255);                          \
    }

#define gDPSetEnvColor(packet, red, green, blue, alpha)                                            \
    {                                                                                              \
        Gfx *_g = (packet);                                                                        \
        _g->words.w0 = (u32)G_SETENVCOLOR << 24;                                                   \
        _g->words.w1 = (((u32)(red) & 255) << 24) | (((u32)(green) & 255) << 16) |                 \
                       (((u32)(blue) & 255) << 8) | ((u32)(alpha) & 255);                          \
    }

#define G_MW_SEGMENT 0x06
#define G_MW_PERSPNORM 0x0e
#define G_MW_FOG 0x08
#define G_SETFOGCOLOR 0xf8
#define G_SETBLENDCOLOR 0xf9
#define G_MDSFT_ALPHACOMPARE 0
#define G_MDSFT_TEXTFILT 12
#define G_AC_NONE 0
#define G_TF_POINT (0U << G_MDSFT_TEXTFILT)
#define G_TT_RGBA16 (2U << G_MDSFT_TEXTLUT)
#define G_CULL_FRONT 0x00001000
#define G_MDSFT_RGBDITHER 6
#define G_CD_BAYER (1U << G_MDSFT_RGBDITHER)
#define G_CD_MAGICSQ (0U << G_MDSFT_RGBDITHER)
#define G_CD_NOISE (2U << G_MDSFT_RGBDITHER)
#define G_CD_DISABLE (3U << G_MDSFT_RGBDITHER)
#define G_MDSFT_ALPHADITHER 4
/** Select the inverted alpha-dither pattern in an RDP alpha-dither command. */
#define G_AD_NOTPATTERN (1U << G_MDSFT_ALPHADITHER)
#define G_AD_NOISE (2U << G_MDSFT_ALPHADITHER)
#define G_MDSFT_ZSRCSEL 2
#define G_ZS_PIXEL (0U << G_MDSFT_ZSRCSEL)
#define G_ZS_PRIM (1U << G_MDSFT_ZSRCSEL)
#define G_SETPRIMDEPTH 0xee
#define G_CC_PRIMITIVE 0, 0, 0, PRIMITIVE, 0, 0, 0, PRIMITIVE
#define G_TEXRECT 0xe4
#define G_RDPHALF_1 0xb4
#define G_RDPHALF_2 0xb3
#define G_BL_A_FOG 1
#define ZMODE_DEC 0x0c00
/**
 * Encode a segment-base move-word command, preserving the SDK's sixteen-bit offset packing.
 * @param packet Writable command pointer, evaluated once before the address expression.
 * @param segment Segment selector; ordinary RSP selectors are zero through fifteen.
 * Multiplication by four wraps to sixteen bits before insertion at command bit eight.
 * @param base Physical segment base word, evaluated after writing command word zero.
 */
#define gSPSegment(packet, segment, base)                                                          \
    {                                                                                              \
        Gfx *_g = (packet);                                                                        \
        _g->words.w0 =                                                                             \
            ((u32)G_MOVEWORD << 24) | ((((u32)(segment) << 2) & 0xffff) << 8) | G_MW_SEGMENT;      \
        _g->words.w1 = (u32)(unsigned long)(base);                                                 \
    }

#define gSPPerspNormalize(packet, scale)                                                           \
    {                                                                                              \
        Gfx *_g = (packet);                                                                        \
        _g->words.w0 = ((u32)G_MOVEWORD << 24) | G_MW_PERSPNORM;                                   \
        _g->words.w1 = (scale);                                                                    \
    }

#define gSPFogPosition(packet, minimum, maximum)                                                   \
    {                                                                                              \
        Gfx *_g = (packet);                                                                        \
        _g->words.w0 = ((u32)G_MOVEWORD << 24) | G_MW_FOG;                                         \
        _g->words.w1 = ((u32)(128000 / ((maximum) - (minimum))) << 16) |                           \
                       (((500 - (minimum)) * 256 / ((maximum) - (minimum))) & 0xffff);             \
    }

#define gDPSetFogColor(packet, red, green, blue, alpha)                                            \
    {                                                                                              \
        Gfx *_g = (packet);                                                                        \
        _g->words.w0 = (u32)G_SETFOGCOLOR << 24;                                                   \
        _g->words.w1 = (((u32)(red) & 0xff) << 24) | (((green) & 0xff) << 16) |                    \
                       (((blue) & 0xff) << 8) | ((alpha) & 0xff);                                  \
    }

#define gDPSetBlendColor(packet, red, green, blue, alpha)                                          \
    {                                                                                              \
        Gfx *_g = (packet);                                                                        \
        _g->words.w0 = (u32)G_SETBLENDCOLOR << 24;                                                 \
        _g->words.w1 = ((u32)(red) << 24) | (((green) & 0xff) << 16) | (((blue) & 0xff) << 8) |    \
                       ((alpha) & 0xff);                                                           \
    }

#define gDPSetAlphaCompare(packet, mode)                                                           \
    {                                                                                              \
        Gfx *_g = (packet);                                                                        \
        _g->words.w0 = ((u32)G_SETOTHERMODE_L << 24) | (G_MDSFT_ALPHACOMPARE << 8) | 2;            \
        _g->words.w1 = (mode);                                                                     \
    }

#define gDPSetTextureFilter(packet, mode)                                                          \
    {                                                                                              \
        Gfx *_g = (packet);                                                                        \
        _g->words.w0 = ((u32)G_SETOTHERMODE_H << 24) | (G_MDSFT_TEXTFILT << 8) | 2;                \
        _g->words.w1 = (mode);                                                                     \
    }

#define gDPSetColorDither(packet, mode)                                                            \
    {                                                                                              \
        Gfx *_g = (packet);                                                                        \
        _g->words.w0 = ((u32)G_SETOTHERMODE_H << 24) | (G_MDSFT_RGBDITHER << 8) | 2;               \
        _g->words.w1 = (mode);                                                                     \
    }

#define G_SETGEOMETRYMODE 0xb7
#define gDPSetAlphaDither(packet, mode)                                                            \
    {                                                                                              \
        Gfx *_g = (packet);                                                                        \
        _g->words.w0 = ((u32)G_SETOTHERMODE_H << 24) | (G_MDSFT_ALPHADITHER << 8) | 2;             \
        _g->words.w1 = (mode);                                                                     \
    }

#define gDPSetScissor(packet, mode, left, top, right, bottom)                                      \
    {                                                                                              \
        Gfx *_g = (packet);                                                                        \
        _g->words.w0 = ((u32)G_SETSCISSOR << 24) |                                                 \
                       (((u32)(s32)((f32)(left) * 4.0f) & 0xfff) << 12) |                          \
                       ((u32)(s32)((f32)(top) * 4.0f) & 0xfff);                                    \
        _g->words.w1 = (((u32)(mode) & 3) << 24) |                                                 \
                       (((u32)(s32)((f32)(right) * 4.0f) & 0xfff) << 12) |                         \
                       ((u32)(s32)((f32)(bottom) * 4.0f) & 0xfff);                                 \
    }

#define gDPSetDepthSource(packet, mode)                                                            \
    {                                                                                              \
        Gfx *_g = (packet);                                                                        \
        _g->words.w0 = ((u32)G_SETOTHERMODE_L << 24) | (G_MDSFT_ZSRCSEL << 8) | 1;                 \
        _g->words.w1 = (mode);                                                                     \
    }

#define gDPSetPrimDepth(packet, depth, delta)                                                      \
    {                                                                                              \
        Gfx *_g = (packet);                                                                        \
        _g->words.w0 = (u32)G_SETPRIMDEPTH << 24;                                                  \
        _g->words.w1 = (((u32)(depth) & 0xffff) << 16) | ((u32)(delta) & 0xffff);                  \
    }

#define gSPSetGeometryMode(packet, mode)                                                           \
    {                                                                                              \
        Gfx *_g = (packet);                                                                        \
        _g->words.w0 = (u32)G_SETGEOMETRYMODE << 24;                                               \
        _g->words.w1 = (mode);                                                                     \
    }

#define gDisplayListWords(packet, word0, word1)                                                    \
    {                                                                                              \
        Gfx *_g = (packet);                                                                        \
        _g->words.w0 = (word0);                                                                    \
        _g->words.w1 = (word1);                                                                    \
    }

#define gSPTextureRectangle(packet, xl, yl, xh, yh, tile, s, t, dsdx, dtdy)                        \
    {                                                                                              \
        gDisplayListWords(packet,                                                                  \
                          ((u32)G_TEXRECT << 24) | (((xh) & 0xfff) << 12) | ((yh) & 0xfff),        \
                          ((tile) << 24) | (((xl) & 0xfff) << 12) | ((yl) & 0xfff));               \
        gDisplayListWords(                                                                         \
            packet, (u32)G_RDPHALF_1 << 24, (((s) & 0xffff) << 16) | ((t) & 0xffff));              \
        gDisplayListWords(                                                                         \
            packet, (u32)G_RDPHALF_2 << 24, (((dsdx) & 0xffff) << 16) | ((dtdy) & 0xffff));        \
    }

#endif
