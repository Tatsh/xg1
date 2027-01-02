#ifndef XG1_GBI_H
#define XG1_GBI_H

/**
 * @file
 * Graphics binary interface of the Nintendo 64 SDK: the RSP and RDP command opcodes, the mode
 * and selector constants, the display-list macros that encode them, and the matrix, vertex,
 * viewport, and light records those commands reference.
 */

#include "ultratypes.h"

/**
 * One 64-bit display-list command for the RSP microcode, in N64 memory order.
 */
typedef union Gfx {
    /** Command as two 32-bit words. */
    struct {
        u32 w0;                  /*!< First word, with the opcode in the high byte, at 0x0. */
        u32 w1;                  /*!< Second word, usually an address or packed operands, at 0x4. */
    } words;                     /*!< Command as two 32-bit words, at 0x0. */
    u64 forceStructureAlignment; /*!< Forces eight-byte alignment of the command, at 0x0. */
} Gfx;

/* Integer halves precede fraction halves in the RSP memory format. */
/**
 * Four-by-four matrix in the RSP 16.16 fixed-point format. The first eight words store the
 * integer halves of the sixteen elements, two per word, and the last eight words store their
 * fraction halves in the same order.
 */
typedef union Mtx {
    s32 m[4][4];                 /*!< Packed integer and fraction halfwords, at 0x0. */
    u64 forceStructureAlignment; /*!< Forces eight-byte alignment of the matrix, at 0x0. */
} Mtx;

/**
 * Sixteen-byte vertex record loaded by gSPVertex() into the RSP vertex buffer.
 */
typedef union Vtx {
    /** Vertex fields in the RSP memory format. */
    struct {
        s16 ob[3]; /*!< Model-space x, y, and z position, at 0x0. */
        u16 flag;  /*!< Flag halfword between the position and the texture coordinates, at 0x6. */
        s16 tc[2]; /*!< Texture s and t coordinates in signed 10.5 fixed point, at 0x8. */
        u8 cn[4];  /*!< Red, green, blue, and alpha, or a signed normal and alpha, at 0xc. */
    } v;           /*!< Vertex fields, at 0x0. */
    u64 forceStructureAlignment; /*!< Forces eight-byte alignment of the vertex, at 0x0. */
} Vtx;

/**
 * Viewport scale and translation read by the RSP, four signed halfwords each.
 */
typedef struct {
    s16 vscale[4]; /*!< Horizontal, vertical, and depth scale, then a fourth halfword, at 0x0. */
    s16 vtrans[4]; /*!< Horizontal, vertical, and depth offset, then a fourth halfword, at 0x8. */
} Vp_t;

/**
 * Viewport record with the eight-byte alignment that the RSP DMA requires.
 */
typedef union {
    Vp_t vp;                        /*!< Scale and translation, at 0x0. */
    u64 forceStructureAlignment[2]; /*!< Forces eight-byte alignment of the viewport, at 0x0. */
} Vp;

/** Number of directional lights in a Lights7 record. */
#define NUMLIGHTS_7 7
/** RSP opcode that loads a block of memory, such as a viewport, light, or matrix. */
#define G_MOVEMEM 0x03
/** G_MOVEMEM index for the viewport. */
#define G_MV_VIEWPORT 0x80
/** RSP opcode that writes one word of microcode state, such as a segment base. */
#define G_MOVEWORD 0xBC
/** G_MOVEMEM index of the first light; each later light adds two. */
#define G_MV_L0 0x86
/** G_MOVEMEM index of the horizontal look-at direction for reflection mapping. */
#define G_MV_LOOKATX 0x84
/** G_MOVEMEM index of the vertical look-at direction for reflection mapping. */
#define G_MV_LOOKATY 0x82
/** G_MOVEWORD index of the number of directional lights. */
#define G_MW_NUMLIGHT 0x02
/** Offset within the G_MW_NUMLIGHT word. */
#define G_MWO_NUMLIGHT 0
/**
 * Encode a directional-light count for the G_MW_NUMLIGHT word.
 * @param n Number of directional lights, excluding the ambient light.
 */
#define NUML(n) (((n) + 1) * 32 + 0x80000000U)

/* The RSP requires each light colour triplet in a four-byte slot. */
/**
 * Ambient light colour in the RSP memory format.
 */
typedef struct {
    u8 col[3];           /*!< Red, green, and blue, at 0x0. */
    u8 colorPadding;     /*!< Unused byte that completes the colour slot, at 0x3. */
    u8 colc[3];          /*!< Copy of the red, green, and blue values, at 0x4. */
    u8 colorCopyPadding; /*!< Unused byte that completes the copied colour slot, at 0x7. */
} Ambient_t;

/**
 * Directional light colour and direction in the RSP memory format.
 */
typedef struct {
    u8 col[3];           /*!< Red, green, and blue, at 0x0. */
    u8 colorPadding;     /*!< Unused byte that completes the colour slot, at 0x3. */
    u8 colc[3];          /*!< Copy of the red, green, and blue values, at 0x4. */
    u8 colorCopyPadding; /*!< Unused byte that completes the copied colour slot, at 0x7. */
    s8 dir[3];           /*!< Signed x, y, and z direction of the light, at 0x8. */
    u8 directionPadding; /*!< Unused byte that completes the direction slot, at 0xb. */
} Light_t;

/**
 * Ambient light with eight-byte alignment.
 */
typedef union {
    Ambient_t l;                 /*!< Ambient colour, at 0x0. */
    u64 forceStructureAlignment; /*!< Forces eight-byte alignment of the light, at 0x0. */
} Ambient;

/**
 * Directional light with eight-byte alignment.
 */
typedef union {
    Light_t l;                      /*!< Colour and direction, at 0x0. */
    u64 forceStructureAlignment[2]; /*!< Forces eight-byte alignment of the light, at 0x0. */
} Light;

/**
 * Horizontal and vertical look-at directions that gSPLookAt() loads for reflection mapping.
 */
typedef struct {
    Light l[2]; /*!< Horizontal direction at 0x0 and vertical direction at 0x10. */
} LookAt;

/**
 * Ambient colour and one directional light in the RSP memory format.
 */
typedef struct {
    Ambient a;  /*!< Ambient RGB and its duplicate, in an eight-byte slot, at 0x0. */
    Light l[1]; /*!< Directional RGB and signed normal record, at 0x8. */
} Lights1;

/** Ambient colour and two directional lights in the RSP memory format. */
typedef struct {
    Ambient a;  /*!< Ambient RGB and its duplicate, in an eight-byte slot. */
    Light l[2]; /*!< Two directional RGB and signed normal records, sixteen bytes each. */
} Lights2;

/**
 * Ambient colour and seven directional lights, loaded by gSPSetLights7().
 */
typedef struct {
    Ambient a;            /*!< Ambient RGB and its duplicate, in an eight-byte slot, at 0x0. */
    Light l[NUMLIGHTS_7]; /*!< Seven directional records, sixteen bytes each, at 0x8. */
} Lights7;

/** RSP opcode that calls or branches to another display list. */
#define G_DL 0x06
/** RSP opcode that loads vertices into the vertex buffer. */
#define G_VTX 0x04
/** RSP opcode that ends the display list when a range of vertices lies outside the view. */
#define G_CULLDL 0xBE
/** RSP opcode that draws one triangle. */
#define G_TRI1 0xBF
/** RSP opcode that draws two triangles. */
#define G_TRI2 0xB1
/** RSP opcode that overwrites one word of a loaded vertex. */
#define G_MODIFYVTX 0xB2
/** G_MODIFYVTX byte offset of the texture-coordinate word of a vertex. */
#define G_MWO_POINT_ST 0x14
/** RSP opcode that loads a matrix. */
#define G_MTX 0x01
/** RSP opcode that ends the current display list. */
#define G_ENDDL 0xB8
/** RSP opcode that sets the texture scale, level count, and tile and turns texturing on or off. */
#define G_TEXTURE 0xBB
/** RSP opcode that clears geometry-mode bits. */
#define G_CLEARGEOMETRYMODE 0xB6
/** Turn texturing on in gSPTexture(). */
#define G_ON 1
/** Tile descriptor used for rendering. */
#define G_TX_RENDERTILE 0
/** Geometry-mode bit that computes fog per vertex. */
#define G_FOG 0x00010000
/** Geometry-mode bit that lights vertices from their normals. */
#define G_LIGHTING 0x00020000
/** Geometry-mode bit that discards back-facing triangles. */
#define G_CULL_BACK 0x00002000
/** Geometry-mode bit that generates texture coordinates from normals for reflection mapping. */
#define G_TEXTURE_GEN 0x00040000
/** Geometry-mode bit that generates texture coordinates linearly with G_TEXTURE_GEN. */
#define G_TEXTURE_GEN_LINEAR 0x00080000
/** Geometry-mode bit that computes the texture level of detail. */
#define G_LOD 0x00100000
/** Geometry-mode bit that generates depth values for the depth buffer. */
#define G_ZBUFFER 0x00000001
/** Geometry-mode bit that generates shade colours. */
#define G_SHADE 0x00000004
/** Geometry-mode bit that interpolates shade colours across a triangle. */
#define G_SHADING_SMOOTH 0x00000200
/** RSP opcode that pops the matrix stack. */
#define G_POPMTX 0xBD
/** gSPMatrix() flag that selects the model-view matrix stack. */
#define G_MTX_MODELVIEW 0
/** gSPMatrix() flag that selects the projection matrix. */
#define G_MTX_PROJECTION 1
/** gSPMatrix() flag that multiplies the new matrix with the current one. */
#define G_MTX_MUL 0
/** gSPMatrix() flag that replaces the current matrix. */
#define G_MTX_LOAD 2
/** gSPMatrix() flag that does not push the current matrix first. */
#define G_MTX_NOPUSH 0
/** gSPMatrix() flag that pushes the current matrix first. */
#define G_MTX_PUSH 4
/** RDP opcode that waits for earlier primitives before an attribute change. */
#define G_RDPPIPESYNC 0xE7
/** RDP opcode that waits for earlier tile use before a tile descriptor change. */
#define G_RDPTILESYNC 0xE8
/** RDP full-sync command opcode. */
#define G_RDPFULLSYNC 0xE9
/** RDP opcode that waits for an earlier texture load before the next one. */
#define G_RDPLOADSYNC 0xE6
/** RDP opcode that sets the texture-image address and format. */
#define G_SETTIMG 0xFD
/** RDP opcode that sets a tile descriptor. */
#define G_SETTILE 0xF5
/** RDP opcode that sets the texture coordinates of a tile. */
#define G_SETTILESIZE 0xF2
/** RDP opcode that loads a rectangle of texels into texture memory. */
#define G_LOADTILE 0xF4
/** RDP opcode that loads a contiguous run of texels into texture memory. */
#define G_LOADBLOCK 0xF3
/** RDP opcode that loads a palette into texture memory. */
#define G_LOADTLUT 0xF0
/** Tile descriptor used for texture loads. */
#define G_TX_LOADTILE 7
/** Texture format of direct red, green, blue, and alpha texels. */
#define G_IM_FMT_RGBA 0
/** Texture format of palette indices. */
#define G_IM_FMT_CI 2
/** RDP opcode that sets the scissor rectangle. */
#define G_SETSCISSOR 0xed
/** Scissor mode that draws every scan line. */
#define G_SC_NON_INTERLACE 0
/** Texture format of intensity texels. */
#define G_IM_FMT_I 4
/** Texel size of four bits. */
#define G_IM_SIZ_4b 0
/** Texel size of eight bits. */
#define G_IM_SIZ_8b 1
/** Texel size of sixteen bits. */
#define G_IM_SIZ_16b 2
/** Texel size used to load an eight-bit texture as a block. */
#define G_IM_SIZ_8b_LOAD_BLOCK G_IM_SIZ_16b
/** Count added before G_IM_SIZ_8b_SHIFT rounds an eight-bit texel count up. */
#define G_IM_SIZ_8b_INCR 1
/** Shift that converts an eight-bit texel count into sixteen-bit load units. */
#define G_IM_SIZ_8b_SHIFT 1
/** Bytes in an eight-bit texel. */
#define G_IM_SIZ_8b_BYTES 1
/** Bytes per eight-bit texel in a texture-memory line. */
#define G_IM_SIZ_8b_LINE_BYTES 1
/** Texel size used to load a sixteen-bit texture as a block. */
#define G_IM_SIZ_16b_LOAD_BLOCK G_IM_SIZ_16b
/** Count added before G_IM_SIZ_16b_SHIFT; sixteen-bit counts do not need rounding. */
#define G_IM_SIZ_16b_INCR 0
/** Shift that converts a sixteen-bit texel count into load units. */
#define G_IM_SIZ_16b_SHIFT 0
/** Bytes in a sixteen-bit texel. */
#define G_IM_SIZ_16b_BYTES 2
/** Bytes per sixteen-bit texel in a texture-memory line. */
#define G_IM_SIZ_16b_LINE_BYTES 2
/** Clamp texture coordinates at the tile edge. */
#define G_TX_CLAMP 2
/** Repeat the texture along the axis. */
#define G_TX_WRAP 0
/** Mirror alternate repetitions along a wrapped texture axis. */
#define G_TX_MIRROR 1
/** Texture-coordinate mask of zero; a zero mask disables wrapping. */
#define G_TX_NOMASK 0
/** Texture-coordinate shift of zero. */
#define G_TX_NOLOD 0
/** Largest texel index that one G_LOADBLOCK command loads. */
#define G_TX_LDBLK_MAX_TXL 2047
/** Fraction bits of the G_LOADBLOCK line increment. */
#define G_TX_DXT_FRAC 11
/** Fraction bits of tile coordinates in 10.2 fixed point. */
#define G_TEXTURE_IMAGE_FRAC 2
/**
 * Count the 64-bit texture-memory words of a texture line, with a minimum of one.
 * @param texels Texels in the line.
 * @param bytesPerTexel Bytes in each texel.
 */
#define TXL2WORDS(texels, bytesPerTexel)                                                           \
    (1 > (texels) * (bytesPerTexel) / 8 ? 1 : (texels) * (bytesPerTexel) / 8)
/**
 * Compute the G_LOADBLOCK line increment, the reciprocal of the words per line in 1.11 fixed
 * point, rounded up.
 * @param width Texture width in texels.
 * @param bytesPerTexel Bytes in each texel.
 */
#define CALC_DXT(width, bytesPerTexel)                                                             \
    (((1 << G_TX_DXT_FRAC) + TXL2WORDS(width, bytesPerTexel) - 1) / TXL2WORDS(width, bytesPerTexel))

/**
 * Count the 64-bit texture-memory words of a line of four-bit texels, with a minimum of one.
 * @param texels Texels in the line.
 */
#define TXL2WORDS_4b(texels) (1 > (texels) / 16 ? 1 : (texels) / 16)
/**
 * Compute the G_LOADBLOCK line increment for four-bit texels, rounded up.
 * @param width Texture width in texels.
 */
#define CALC_DXT_4b(width) (((1 << G_TX_DXT_FRAC) + TXL2WORDS_4b(width) - 1) / TXL2WORDS_4b(width))
/** RDP opcode that sets the colour-combiner equation. */
#define G_SETCOMBINE 0xFC
/** RDP opcode that sets the primitive colour. */
#define G_SETPRIMCOLOR 0xFA
/** RDP opcode that sets the environment colour. */
#define G_SETENVCOLOR 0xFB
/** RDP opcode that fills a rectangle. */
#define G_FILLRECT 0xF6
/** RDP opcode that sets the fill colour. */
#define G_SETFILLCOLOR 0xF7
/** Colour-combiner selector for the primitive colour. */
#define G_CCMUX_PRIMITIVE 3
/** Colour-combiner selector for the first-cycle result. */
#define G_CCMUX_COMBINED 0
/** Colour-combiner selector for the shade colour. */
#define G_CCMUX_SHADE 4
/** Colour-combiner selector for the first texel. */
#define G_CCMUX_TEXEL0 1
/** Colour-combiner selector for the second texel. */
#define G_CCMUX_TEXEL1 2
/** Colour-combiner selector for the environment colour. */
#define G_CCMUX_ENVIRONMENT 5
/** Colour-combiner multiplier selector for the environment alpha. */
#define G_CCMUX_ENV_ALPHA 12
/** Colour-combiner multiplier selector for the primitive alpha. */
#define G_CCMUX_PRIMITIVE_ALPHA 10
/** Colour-combiner multiplier selector for interpolated vertex alpha. */
#define G_CCMUX_SHADE_ALPHA 11
/** Colour-combiner selector for zero. */
#define G_CCMUX_0 31
/** Unit colour input for the RDP combiner colour A and D selectors. */
#define G_CCMUX_1 6
/** Alpha-combiner selector for the first texel. */
#define G_ACMUX_TEXEL0 1
/** Alpha-combiner selector for the second texel. */
#define G_ACMUX_TEXEL1 2
/** Alpha-combiner selector for the first-cycle result. */
#define G_ACMUX_COMBINED 0
/** Alpha-combiner selector for the primitive alpha. */
#define G_ACMUX_PRIMITIVE 3
/** Alpha-combiner selector for the shade alpha. */
#define G_ACMUX_SHADE 4
/** Alpha-combiner selector for the environment alpha. */
#define G_ACMUX_ENVIRONMENT 5
/** Alpha-combiner selector for one. */
#define G_ACMUX_1 6
/** Alpha-combiner selector for zero. */
#define G_ACMUX_0 7
/** Texture intensity and alpha multiplied by the primitive colour and alpha. */
#define G_CC_MODULATEIA_PRIM TEXEL0, 0, PRIMITIVE, 0, TEXEL0, 0, PRIMITIVE, 0
/** Texture intensity and alpha multiplied by the shade colour and alpha. */
#define G_CC_MODULATEIA TEXEL0, 0, SHADE, 0, TEXEL0, 0, SHADE, 0
/** Shade colour and alpha passed directly through the combiner. */
#define G_CC_SHADE 0, 0, 0, SHADE, 0, 0, 0, SHADE
/** Texture colour and alpha passed directly through each combiner cycle. */
#define G_CC_DECALRGBA 0, 0, 0, TEXEL0, 0, 0, 0, TEXEL0
/** RSP opcode that sets bits of the high RDP other-mode word. */
#define G_SETOTHERMODE_H 0xBA
/** RSP opcode that sets bits of the low RDP other-mode word. */
#define G_SETOTHERMODE_L 0xB9
/** Bit position of the render mode in the low other-mode word. */
#define G_MDSFT_RENDERMODE 3
/** Bit position of texture perspective correction in the high other-mode word. */
#define G_MDSFT_TEXTPERSP 19
/** Bit position of the palette type in the high other-mode word. */
#define G_MDSFT_TEXTLUT 14
/** Palette type that disables palette lookup. */
#define G_TT_NONE (0U << G_MDSFT_TEXTLUT)
/** Bit position of the cycle type in the high other-mode word. */
#define G_MDSFT_CYCLETYPE 20
/** Cycle type that fills with the fill colour. */
#define G_CYC_FILL (3U << G_MDSFT_CYCLETYPE)
/** Cycle type of one combiner and blender pass per pixel. */
#define G_CYC_1CYCLE (0U << G_MDSFT_CYCLETYPE)
/** Cycle type of two combiner and blender passes per pixel. */
#define G_CYC_2CYCLE (1U << G_MDSFT_CYCLETYPE)
/** Texture perspective correction off. */
#define G_TP_NONE 0
/** Texture perspective correction on. */
#define G_TP_PERSP (1U << G_MDSFT_TEXTPERSP)

/** Render-mode bit that enables antialiasing. */
#define AA_EN 0x8
/** Render-mode bit that compares each pixel with the depth buffer. */
#define Z_CMP 0x10
/** Render-mode bit that writes the depth buffer. */
#define Z_UPD 0x20
/** Render-mode bit that multiplies coverage by alpha. */
#define CVG_X_ALPHA 0x1000
/** Render-mode bit that uses coverage as alpha. */
#define ALPHA_CVG_SEL 0x2000
/** Render-mode bit that reads the colour image for blending. */
#define IM_RD 0x40
/** Render-mode bit that writes colour only when coverage overflows. */
#define CLR_ON_CVG 0x80
/** Coverage destination mode that wraps the sum. */
#define CVG_DST_WRAP 0x100
/** Coverage destination mode that clamps the sum. */
#define CVG_DST_CLAMP 0
/** Coverage destination mode that writes full coverage. */
#define CVG_DST_FULL 0x200
/** Coverage destination mode that preserves the stored coverage. */
#define CVG_DST_SAVE 0x300
/** Depth mode for opaque surfaces. */
#define ZMODE_OPA 0
/** Depth mode for translucent surfaces. */
#define ZMODE_XLU 0x0800
/** Render-mode bit that forces blending. */
#define FORCE_BL 0x4000
/** Blender colour input for the combiner or first-cycle colour. */
#define G_BL_CLR_IN 0
/** Blender colour input for the colour image. */
#define G_BL_CLR_MEM 1
/** Blender colour input for the fog colour. */
#define G_BL_CLR_FOG 3
/** Blender alpha input for the combiner alpha. */
#define G_BL_A_IN 0
/** Blender alpha input for the colour-image coverage. */
#define G_BL_A_MEM 1
/** Blender alpha input for the shade alpha. */
#define G_BL_A_SHADE 2
/** Blender alpha input for one minus the first alpha. */
#define G_BL_1MA 0
/** Blender alpha input for one. */
#define G_BL_1 2
/** Blender alpha input for zero. */
#define G_BL_0 3
/**
 * Pack the first-cycle blender selectors into render-mode bits 30, 26, 22, and 18.
 * @param a First colour selector.
 * @param b First alpha selector.
 * @param c Second colour selector.
 * @param d Second alpha selector.
 */
#define GBL_c1(a, b, c, d)                                                                         \
    (((u32)(a) << 30) | ((u32)(b) << 26) | ((u32)(c) << 22) | ((u32)(d) << 18))
/**
 * Pack the second-cycle blender selectors into render-mode bits 28, 24, 20, and 16.
 * @param a First colour selector.
 * @param b First alpha selector.
 * @param c Second colour selector.
 * @param d Second alpha selector.
 */
#define GBL_c2(a, b, c, d)                                                                         \
    (((u32)(a) << 28) | ((u32)(b) << 24) | ((u32)(c) << 20) | ((u32)(d) << 16))
/**
 * Render mode for an antialiased translucent surface.
 * @param cycle Cycle number, 1 or 2, appended to GBL_c.
 */
#define RM_AA_XLU_SURF(cycle)                                                                      \
    (AA_EN | IM_RD | CVG_DST_WRAP | CLR_ON_CVG | FORCE_BL | ZMODE_OPA |                            \
     GBL_c##cycle(G_BL_CLR_IN, G_BL_A_IN, G_BL_CLR_MEM, G_BL_1MA))
/**
 * Render mode for a translucent surface that preserves the stored coverage.
 * @param cycle Cycle number, 1 or 2, appended to GBL_c.
 */
#define RM_CLD_SURF(cycle)                                                                         \
    (IM_RD | CVG_DST_SAVE | FORCE_BL | ZMODE_OPA |                                                 \
     GBL_c##cycle(G_BL_CLR_IN, G_BL_A_IN, G_BL_CLR_MEM, G_BL_1MA))
/**
 * Render mode for a translucent surface without antialiasing.
 * @param cycle Cycle number, 1 or 2, appended to GBL_c.
 */
#define RM_XLU_SURF(cycle)                                                                         \
    (IM_RD | CVG_DST_FULL | FORCE_BL | ZMODE_OPA |                                                 \
     GBL_c##cycle(G_BL_CLR_IN, G_BL_A_IN, G_BL_CLR_MEM, G_BL_1MA))
/** First-cycle antialiased translucent surface render mode. */
#define G_RM_AA_XLU_SURF RM_AA_XLU_SURF(1)
/** Second-cycle antialiased translucent surface render mode. */
#define G_RM_AA_XLU_SURF2 RM_AA_XLU_SURF(2)
/** First-cycle coverage-preserving translucent surface render mode. */
#define G_RM_CLD_SURF RM_CLD_SURF(1)
/** Second-cycle coverage-preserving translucent surface render mode. */
#define G_RM_CLD_SURF2 RM_CLD_SURF(2)
/** First-cycle translucent surface render mode. */
#define G_RM_XLU_SURF RM_XLU_SURF(1)
/** Second-cycle translucent surface render mode. */
#define G_RM_XLU_SURF2 RM_XLU_SURF(2)
/**
 * Render mode for an opaque surface without antialiasing.
 * @param cycle Cycle number, 1 or 2, appended to GBL_c.
 */
#define RM_OPA_SURF(cycle)                                                                         \
    (CVG_DST_CLAMP | FORCE_BL | ZMODE_OPA | GBL_c##cycle(G_BL_CLR_IN, G_BL_0, G_BL_CLR_IN, G_BL_1))
/** First-cycle opaque surface render mode. */
#define G_RM_OPA_SURF RM_OPA_SURF(1)
/** Second-cycle opaque surface render mode. */
#define G_RM_OPA_SURF2 RM_OPA_SURF(2)
/**
 * Render mode with every blender selector zero.
 * @param cycle Cycle number, 1 or 2, appended to GBL_c.
 */
#define RM_NOOP(cycle) GBL_c##cycle(0, 0, 0, 0)
/** First-cycle render mode with every blender selector zero. */
#define G_RM_NOOP RM_NOOP(1)
/** Second-cycle render mode with every blender selector zero. */
#define G_RM_NOOP2 RM_NOOP(2)

/** Largest depth-buffer value. */
#define G_MAXFBZ 0x3fff
/**
 * Pack a depth value and its delta into one depth-buffer texel.
 * @param z Depth value, placed above the two delta bits.
 * @param dz Depth delta in the two low bits.
 */
#define GPACK_ZDZ(z, dz) ((z) << 2 | (dz))
/** RDP opcode that sets the colour-image address and format. */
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

/**
 * Set the RDP colour-image address, format, and width.
 * @param packet Writable graphics command pointer, evaluated once.
 * @param format G_IM_FMT_* format, masked to three bits.
 * @param size G_IM_SIZ_* pixel size, masked to two bits.
 * @param width Image width in pixels, from 1 to 4096.
 * @param image Colour-image address in the RDP address space.
 */
#define gDPSetColorImage(packet, format, size, width, image)                                       \
    {                                                                                              \
        Gfx *_g = (packet);                                                                        \
        _g->words.w0 = ((u32)G_SETCIMG << 24) | (((u32)(format) & 7) << 21) |                      \
                       (((u32)(size) & 3) << 19) | (((u32)(width) - 1U) & 4095);                   \
        _g->words.w1 = (u32)(unsigned long)(image);                                                \
    }

/**
 * Pack 8-bit colour channels into a sixteen-bit RGBA 5551 value.
 * @param red Red channel; its top five bits are used.
 * @param green Green channel; its top five bits are used.
 * @param blue Blue channel; its top five bits are used.
 * @param alpha Alpha; its low bit is used.
 */
#define GPACK_RGBA5551(red, green, blue, alpha)                                                    \
    ((((u32)(red) << 8) & 0xF800) | (((u32)(green) << 3) & 0x7C0) | (((blue) >> 2) & 0x3E) |       \
     ((u32)(alpha) & 1))

/**
 * Set the RDP texture-image address, format, and width for later loads.
 * @param packet Writable graphics command pointer, evaluated once.
 * @param format G_IM_FMT_* format, masked to three bits.
 * @param size G_IM_SIZ_* texel size, masked to two bits.
 * @param width Image width in texels, from 1 to 4096.
 * @param image Texture-image address in the RDP address space.
 */
#define gDPSetTextureImage(packet, format, size, width, image)                                     \
    {                                                                                              \
        Gfx *_g = (packet);                                                                        \
        _g->words.w0 = ((u32)G_SETTIMG << 24) | (((u32)(format) & 7) << 21) |                      \
                       (((u32)(size) & 3) << 19) | (((u32)(width) - 1U) & 4095);                   \
        _g->words.w1 = (u32)(unsigned long)(image);                                                \
    }

/**
 * Emit an RDP tile-sync command.
 * @param packet Writable graphics command pointer, evaluated once.
 */
#define gDPTileSync(packet)                                                                        \
    {                                                                                              \
        Gfx *_g = (packet);                                                                        \
        _g->words.w0 = (u32)G_RDPTILESYNC << 24;                                                   \
        _g->words.w1 = 0;                                                                          \
    }

/**
 * Emit an RDP load-sync command.
 * @param packet Writable graphics command pointer, evaluated once.
 */
#define gDPLoadSync(packet)                                                                        \
    {                                                                                              \
        Gfx *_g = (packet);                                                                        \
        _g->words.w0 = (u32)G_RDPLOADSYNC << 24;                                                   \
        _g->words.w1 = 0;                                                                          \
    }

/**
 * Set an RDP tile descriptor.
 * @param packet Writable graphics command pointer, evaluated once.
 * @param format G_IM_FMT_* format, masked to three bits.
 * @param size G_IM_SIZ_* texel size, masked to two bits.
 * @param line Length of one tile line in 64-bit words, masked to nine bits.
 * @param tmem Texture-memory address in 64-bit words, masked to nine bits.
 * @param tile Tile descriptor index, masked to three bits.
 * @param palette Palette number for four-bit palette textures, masked to four bits.
 * @param cmt G_TX_* clamp and mirror flags for t, masked to two bits.
 * @param maskt Wrap mask for t as a power of two, masked to four bits.
 * @param shiftt Level-of-detail shift for t, masked to four bits.
 * @param cms G_TX_* clamp and mirror flags for s, masked to two bits.
 * @param masks Wrap mask for s as a power of two, masked to four bits.
 * @param shifts Level-of-detail shift for s, masked to four bits.
 */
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

/**
 * Set the texture coordinates of a tile descriptor.
 * @param packet Writable graphics command pointer, evaluated once.
 * @param tile Tile descriptor index, masked to three bits.
 * @param uls First s coordinate in 10.2 fixed point, masked to twelve bits.
 * @param ult First t coordinate in 10.2 fixed point, masked to twelve bits.
 * @param lrs Last s coordinate in 10.2 fixed point, masked to twelve bits.
 * @param lrt Last t coordinate in 10.2 fixed point, masked to twelve bits.
 */
#define gDPSetTileSize(packet, tile, uls, ult, lrs, lrt)                                           \
    {                                                                                              \
        Gfx *_g = (packet);                                                                        \
        _g->words.w0 =                                                                             \
            ((u32)G_SETTILESIZE << 24) | (((u32)(uls) & 4095) << 12) | ((u32)(ult) & 4095);        \
        _g->words.w1 =                                                                             \
            (((u32)(tile) & 7) << 24) | (((u32)(lrs) & 4095) << 12) | ((u32)(lrt) & 4095);         \
    }

/**
 * Load a rectangle of the texture image into texture memory through a tile descriptor.
 * @param packet Writable graphics command pointer, evaluated once.
 * @param tile Tile descriptor index, masked to three bits.
 * @param uls First s coordinate in 10.2 fixed point, masked to twelve bits.
 * @param ult First t coordinate in 10.2 fixed point, masked to twelve bits.
 * @param lrs Last s coordinate in 10.2 fixed point, masked to twelve bits.
 * @param lrt Last t coordinate in 10.2 fixed point, masked to twelve bits.
 */
#define gDPLoadTile(packet, tile, uls, ult, lrs, lrt)                                              \
    {                                                                                              \
        Gfx *_g = (packet);                                                                        \
        _g->words.w0 =                                                                             \
            ((u32)G_LOADTILE << 24) | (((u32)(uls) & 4095) << 12) | ((u32)(ult) & 4095);           \
        _g->words.w1 =                                                                             \
            (((u32)(tile) & 7) << 24) | (((u32)(lrs) & 4095) << 12) | ((u32)(lrt) & 4095);         \
    }

/**
 * Load a contiguous run of texels into texture memory through a tile descriptor.
 * @param packet Writable graphics command pointer, evaluated once.
 * @param tile Tile descriptor index, masked to three bits.
 * @param uls First s texel index, masked to twelve bits.
 * @param ult First t texel index, masked to twelve bits.
 * @param lrs Last texel index, limited to G_TX_LDBLK_MAX_TXL.
 * @param dxt Line increment from CALC_DXT(), masked to twelve bits.
 */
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

/**
 * Load a whole eight-bit or sixteen-bit texture at texture-memory address zero and set the
 * render tile to draw it. The macro emits seven commands (texture image, load tile, load sync,
 * load block, pipe sync, render tile, and tile size) and evaluates packet once for each.
 * @param packet Writable graphics command pointer, usually a post-incremented cursor.
 * @param image Texture-image address in the RDP address space.
 * @param format G_IM_FMT_* format.
 * @param size G_IM_SIZ_8b or G_IM_SIZ_16b token; the macro appends suffixes to it.
 * @param width Texture width in texels.
 * @param height Texture height in texels.
 * @param palette Palette number of the render tile.
 * @param cms G_TX_* clamp and mirror flags for s.
 * @param cmt G_TX_* clamp and mirror flags for t.
 * @param masks Wrap mask for s as a power of two.
 * @param maskt Wrap mask for t as a power of two.
 * @param shifts Level-of-detail shift for s.
 * @param shiftt Level-of-detail shift for t.
 */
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

/**
 * Load a whole four-bit texture at texture-memory address zero as sixteen-bit texels and set
 * the render tile to draw it. The macro emits seven commands and evaluates packet once for each.
 * @param packet Writable graphics command pointer, usually a post-incremented cursor.
 * @param image Texture-image address in the RDP address space.
 * @param format G_IM_FMT_* format.
 * @param width Texture width in texels.
 * @param height Texture height in texels.
 * @param palette Palette number of the render tile.
 * @param cms G_TX_* clamp and mirror flags for s.
 * @param cmt G_TX_* clamp and mirror flags for t.
 * @param masks Wrap mask for s as a power of two.
 * @param maskt Wrap mask for t as a power of two.
 * @param shifts Level-of-detail shift for s.
 * @param shiftt Level-of-detail shift for t.
 */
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

/**
 * Load a rectangle of a four-bit texture at texture-memory address zero as eight-bit texels
 * and set the render tile to draw it. The macro emits seven commands and evaluates packet once
 * for each.
 * @param packet Writable graphics command pointer, usually a post-incremented cursor.
 * @param image Texture-image address in the RDP address space.
 * @param format G_IM_FMT_* format.
 * @param width Width of the whole texture image in texels.
 * @param height Height of the whole texture image in texels; the expansion does not use it.
 * @param uls First s texel of the rectangle.
 * @param ult First t texel of the rectangle.
 * @param lrs Last s texel of the rectangle.
 * @param lrt Last t texel of the rectangle.
 * @param palette Palette number of the render tile.
 * @param cms G_TX_* clamp and mirror flags for s.
 * @param cmt G_TX_* clamp and mirror flags for t.
 * @param masks Wrap mask for s as a power of two.
 * @param maskt Wrap mask for t as a power of two.
 * @param shifts Level-of-detail shift for s.
 * @param shiftt Level-of-detail shift for t.
 */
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

/**
 * Load the horizontal and vertical look-at directions for reflection mapping. The macro emits
 * two G_MOVEMEM commands and evaluates packet once for each.
 * @param packet Writable graphics command pointer, usually a post-incremented cursor.
 * @param lookAt Address of a LookAt record in the RSP address space.
 */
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

/**
 * Load palette entries from the texture image through a tile descriptor.
 * @param packet Writable graphics command pointer, evaluated once.
 * @param tile Tile descriptor index, masked to three bits.
 * @param count Index of the last palette entry, one less than the entry count, masked to ten
 * bits.
 */
#define gDPLoadTLUTCmd(packet, tile, count)                                                        \
    {                                                                                              \
        Gfx *_g = (packet);                                                                        \
        _g->words.w0 = (u32)G_LOADTLUT << 24;                                                      \
        _g->words.w1 = (((u32)(tile) & 7) << 24) | (((u32)(count) & 1023) << 14);                  \
    }

/**
 * Load a 256-entry sixteen-bit palette at texture-memory word 256. The macro emits six
 * commands and evaluates packet once for each.
 * @param packet Writable graphics command pointer, usually a post-incremented cursor.
 * @param image Palette address in the RDP address space.
 */
#define gDPLoadTLUT_pal256(packet, image)                                                          \
    {                                                                                              \
        gDPSetTextureImage(packet, G_IM_FMT_RGBA, G_IM_SIZ_16b, 1, image);                         \
        gDPTileSync(packet);                                                                       \
        gDPSetTile(packet, 0, 0, 0, 256, G_TX_LOADTILE, 0, 0, 0, 0, 0, 0, 0);                      \
        gDPLoadSync(packet);                                                                       \
        gDPLoadTLUTCmd(packet, G_TX_LOADTILE, 255);                                                \
        gDPPipeSync(packet);                                                                       \
    }

/**
 * Load a sixteen-entry sixteen-bit palette at texture-memory word 256 plus sixteen times the
 * palette number. The macro emits six commands and evaluates packet once for each.
 * @param packet Writable graphics command pointer, usually a post-incremented cursor.
 * @param palette Palette number, masked to four bits.
 * @param image Palette address in the RDP address space.
 */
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

/**
 * Set the RDP cycle type.
 * @param packet Writable graphics command pointer, evaluated once.
 * @param mode G_CYC_* cycle type.
 */
#define gDPSetCycleType(packet, mode)                                                              \
    {                                                                                              \
        Gfx *_g = (packet);                                                                        \
        _g->words.w0 = ((u32)G_SETOTHERMODE_H << 24) | (G_MDSFT_CYCLETYPE << 8) | 2;               \
        _g->words.w1 = (mode);                                                                     \
    }

/**
 * Set the RDP fill colour.
 * @param packet Writable graphics command pointer, evaluated once.
 * @param color Fill word in the colour-image format; a sixteen-bit image needs the pixel twice.
 */
#define gDPSetFillColor(packet, color)                                                             \
    {                                                                                              \
        Gfx *_g = (packet);                                                                        \
        _g->words.w0 = (u32)G_SETFILLCOLOR << 24;                                                  \
        _g->words.w1 = (color);                                                                    \
    }

/**
 * Fill a rectangle of the colour image, with coordinates in whole pixels.
 * @param packet Writable graphics command pointer, evaluated once.
 * @param left Minimum x coordinate, masked to ten bits.
 * @param top Minimum y coordinate, masked to ten bits.
 * @param right Maximum x coordinate, masked to ten bits.
 * @param bottom Maximum y coordinate, masked to ten bits.
 */
#define gDPFillRectangle(packet, left, top, right, bottom)                                         \
    {                                                                                              \
        Gfx *_g = (packet);                                                                        \
        _g->words.w0 = ((u32)G_FILLRECT << 24) | (((u32)(right) & 1023) << 14) |                   \
                       (((u32)(bottom) & 1023) << 2);                                              \
        _g->words.w1 = (((u32)(left) & 1023) << 14) | (((u32)(top) & 1023) << 2);                  \
    }

/**
 * Set the texture-coordinate scale, level count, and tile, and turn texturing on or off.
 * @param packet Writable graphics command pointer, evaluated once.
 * @param s Scale of s in 0.16 unsigned fixed point, masked to sixteen bits.
 * @param t Scale of t in 0.16 unsigned fixed point, masked to sixteen bits.
 * @param level Number of mipmap levels minus one, masked to three bits.
 * @param tile Tile descriptor index, masked to three bits.
 * @param on G_ON to turn texturing on, or zero to turn it off.
 */
#define gSPTexture(packet, s, t, level, tile, on)                                                  \
    {                                                                                              \
        Gfx *_g = (packet);                                                                        \
        _g->words.w0 = ((u32)G_TEXTURE << 24) | (((u32)(level) & 7) << 11) |                       \
                       (((u32)(tile) & 7) << 8) | ((u32)(on) & 255);                               \
        _g->words.w1 = (((u32)(s) & 65535) << 16) | ((u32)(t) & 65535);                            \
    }

/**
 * Clear geometry-mode bits.
 * @param packet Writable graphics command pointer, evaluated once.
 * @param mode Bitwise OR of the G_* geometry-mode bits to clear.
 */
#define gSPClearGeometryMode(packet, mode)                                                         \
    {                                                                                              \
        Gfx *_g = (packet);                                                                        \
        _g->words.w0 = (u32)G_CLEARGEOMETRYMODE << 24;                                             \
        _g->words.w1 = (mode);                                                                     \
    }

/**
 * Load vertices into the RSP vertex buffer.
 * @param packet Writable graphics command pointer, evaluated once.
 * @param vertices Address of the first Vtx record in the RSP address space.
 * @param count Number of vertices.
 * @param first Vertex-buffer index of the first loaded vertex.
 */
#define gSPVertex(packet, vertices, count, first)                                                  \
    {                                                                                              \
        Gfx *_g = (packet);                                                                        \
        _g->words.w0 = ((u32)G_VTX << 24) | ((((u32)(first) * 2) & 255) << 16) |                   \
                       ((((u32)(count) << 10) | (sizeof(Vtx) * (count) - 1)) & 65535);             \
        _g->words.w1 = (u32)(unsigned long)(vertices);                                             \
    }

/**
 * Encode three vertex-buffer indices as doubled bytes, rotated so the flagged vertex is first.
 * @param v0 First vertex index.
 * @param v1 Second vertex index.
 * @param v2 Third vertex index.
 * @param flag Vertex placed first, 0, 1, or 2; other values select v2.
 */
#define __gsSP1Triangle_w1f(v0, v1, v2, flag)                                                      \
    ((flag) == 0 ? ((((u32)(v0) * 2) & 255) << 16) | ((((u32)(v1) * 2) & 255) << 8) |              \
                       (((u32)(v2) * 2) & 255) :                                                   \
     (flag) == 1 ? ((((u32)(v1) * 2) & 255) << 16) | ((((u32)(v2) * 2) & 255) << 8) |              \
                       (((u32)(v0) * 2) & 255) :                                                   \
                   ((((u32)(v2) * 2) & 255) << 16) | ((((u32)(v0) * 2) & 255) << 8) |              \
                       (((u32)(v1) * 2) & 255))

/**
 * Static initialiser of a gSPVertex() command.
 * @param vertices Address of the first Vtx record in the RSP address space.
 * @param count Number of vertices.
 * @param first Vertex-buffer index of the first loaded vertex.
 */
#define gsSPVertex(vertices, count, first)                                                         \
    {                                                                                              \
        {                                                                                          \
            ((u32)G_VTX << 24) | ((((u32)(first) * 2) & 255) << 16) |                              \
                ((((u32)(count) << 10) | (sizeof(Vtx) * (count) - 1)) & 65535),                    \
                (u32)(unsigned long)(vertices)                                                     \
        }                                                                                          \
    }

/**
 * Static initialiser of a gSP2Triangles() command.
 * @param v00 First vertex index of the first triangle.
 * @param v01 Second vertex index of the first triangle.
 * @param v02 Third vertex index of the first triangle.
 * @param flag0 Vertex placed first in the first triangle, 0, 1, or 2.
 * @param v10 First vertex index of the second triangle.
 * @param v11 Second vertex index of the second triangle.
 * @param v12 Third vertex index of the second triangle.
 * @param flag1 Vertex placed first in the second triangle, 0, 1, or 2.
 */
#define gsSP2Triangles(v00, v01, v02, flag0, v10, v11, v12, flag1)                                 \
    {                                                                                              \
        {                                                                                          \
            ((u32)G_TRI2 << 24) | __gsSP1Triangle_w1f(v00, v01, v02, flag0),                       \
                __gsSP1Triangle_w1f(v10, v11, v12, flag1)                                          \
        }                                                                                          \
    }

/** Static initialiser of a command that ends the display list. */
#define gsSPEndDisplayList() {{(u32)G_ENDDL << 24, 0}}

/**
 * End the current display list when every vertex in a range of the vertex buffer lies outside
 * the view volume.
 * @param packet Writable graphics command pointer, evaluated once.
 * @param first First vertex-buffer index of the range.
 * @param last Last vertex-buffer index of the range.
 */
#define gSPCullDisplayList(packet, first, last)                                                    \
    {                                                                                              \
        Gfx *_g = (packet);                                                                        \
        _g->words.w0 = ((u32)G_CULLDL << 24) | (((first) * 2) & 65535);                            \
        _g->words.w1 = ((last) * 2) & 65535;                                                       \
    }

/**
 * Draw one triangle from the vertex buffer.
 * @param packet Writable graphics command pointer, evaluated once.
 * @param v0 First vertex index.
 * @param v1 Second vertex index.
 * @param v2 Third vertex index.
 * @param flag Vertex placed first, 0, 1, or 2.
 */
#define gSP1Triangle(packet, v0, v1, v2, flag)                                                     \
    {                                                                                              \
        Gfx *_g = (packet);                                                                        \
        _g->words.w0 = (u32)G_TRI1 << 24;                                                          \
        _g->words.w1 = __gsSP1Triangle_w1f(v0, v1, v2, flag);                                      \
    }

/**
 * Overwrite one word of a vertex in the RSP vertex buffer.
 * @param packet Writable graphics command pointer, evaluated once.
 * @param vertex Vertex-buffer index.
 * @param field G_MWO_POINT_* byte offset of the word.
 * @param value Replacement word.
 */
#define gSPModifyVertex(packet, vertex, field, value)                                              \
    {                                                                                              \
        Gfx *_g = (packet);                                                                        \
        _g->words.w0 = ((u32)G_MODIFYVTX << 24) | ((field) << 16) | ((vertex) * 2);                \
        _g->words.w1 = (value);                                                                    \
    }

/**
 * Draw two triangles from the vertex buffer.
 * @param packet Writable graphics command pointer, evaluated once.
 * @param v00 First vertex index of the first triangle.
 * @param v01 Second vertex index of the first triangle.
 * @param v02 Third vertex index of the first triangle.
 * @param flag0 Vertex placed first in the first triangle, 0, 1, or 2.
 * @param v10 First vertex index of the second triangle.
 * @param v11 Second vertex index of the second triangle.
 * @param v12 Third vertex index of the second triangle.
 * @param flag1 Vertex placed first in the second triangle, 0, 1, or 2.
 */
#define gSP2Triangles(packet, v00, v01, v02, flag0, v10, v11, v12, flag1)                          \
    {                                                                                              \
        Gfx *_g = (packet);                                                                        \
        _g->words.w0 = ((u32)G_TRI2 << 24) | __gsSP1Triangle_w1f(v00, v01, v02, flag0);            \
        _g->words.w1 = __gsSP1Triangle_w1f(v10, v11, v12, flag1);                                  \
    }

/**
 * Call another display list and return to the next command when it ends.
 * @param packet Writable graphics command pointer, evaluated once.
 * @param list Address of the called display list in the RSP address space.
 */
#define gSPDisplayList(packet, list)                                                               \
    {                                                                                              \
        Gfx *_g = (packet);                                                                        \
        _g->words.w0 = (u32)G_DL << 24;                                                            \
        _g->words.w1 = (u32)(unsigned long)(list);                                                 \
    }

/**
 * Set the number of directional lights.
 * @param packet Writable graphics command pointer, evaluated once.
 * @param count Number of directional lights, excluding the ambient light.
 */
#define gSPNumLights(packet, count)                                                                \
    {                                                                                              \
        Gfx *_g = (packet);                                                                        \
        _g->words.w0 = ((u32)G_MOVEWORD << 24) | (G_MWO_NUMLIGHT << 8) | G_MW_NUMLIGHT;            \
        _g->words.w1 = NUML(count);                                                                \
    }

/**
 * Load the viewport.
 * @param packet Writable graphics command pointer, evaluated once.
 * @param viewport Address of a Vp record in the RSP address space.
 */
#define gSPViewport(packet, viewport)                                                              \
    {                                                                                              \
        Gfx *_g = (packet);                                                                        \
        _g->words.w0 = ((u32)G_MOVEMEM << 24) | ((u32)G_MV_VIEWPORT << 16) | sizeof(Vp);           \
        _g->words.w1 = (u32)(unsigned long)(viewport);                                             \
    }

/**
 * Load a matrix onto the model-view stack or into the projection matrix.
 * @param packet Writable graphics command pointer, evaluated once.
 * @param matrix Address of an Mtx record in the RSP address space.
 * @param parameters Bitwise OR of the G_MTX_* flags, masked to eight bits.
 */
#define gSPMatrix(packet, matrix, parameters)                                                      \
    {                                                                                              \
        Gfx *_g = (packet);                                                                        \
        _g->words.w0 = ((u32)G_MTX << 24) | (((u32)(parameters) & 255) << 16) | sizeof(Mtx);       \
        _g->words.w1 = (u32)(unsigned long)(matrix);                                               \
    }

/**
 * Load one light into a light slot.
 * @param packet Writable graphics command pointer, evaluated once.
 * @param light Address of a Light or Ambient record in the RSP address space.
 * @param slot One-based light slot; slot n uses G_MOVEMEM index G_MV_L0 plus 2(n - 1).
 */
#define gSPLight(packet, light, slot)                                                              \
    {                                                                                              \
        Gfx *_g = (packet);                                                                        \
        _g->words.w0 = ((u32)G_MOVEMEM << 24) | ((((u32)(slot) - 1) * 2 + G_MV_L0) & 255) << 16 |  \
                       sizeof(Light);                                                              \
        _g->words.w1 = (u32)(unsigned long)(light);                                                \
    }

/**
 * Load seven directional lights into slots one through seven and the ambient light into slot
 * eight. The macro emits nine commands and evaluates packet once for each.
 * @param packet Writable graphics command pointer, usually a post-incremented cursor.
 * @param lights Lights7 lvalue whose member addresses are in the RSP address space.
 */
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

/**
 * End the current display list.
 * @param packet Writable graphics command pointer, evaluated once.
 */
#define gSPEndDisplayList(packet)                                                                  \
    {                                                                                              \
        Gfx *_g = (packet);                                                                        \
        _g->words.w0 = (u32)G_ENDDL << 24;                                                         \
        _g->words.w1 = 0;                                                                          \
    }

/**
 * Emit an RDP pipe-sync command.
 * @param packet Writable graphics command pointer, evaluated once.
 */
#define gDPPipeSync(packet)                                                                        \
    {                                                                                              \
        Gfx *_g = (packet);                                                                        \
        _g->words.w0 = (u32)G_RDPPIPESYNC << 24;                                                   \
        _g->words.w1 = 0;                                                                          \
    }

/**
 * Emit an RDP full-sync command to the writable graphics packet.
 * @param packet Writable graphics command pointer, evaluated once.
 */
#define gDPFullSync(packet)                                                                        \
    {                                                                                              \
        Gfx *_g = (packet);                                                                        \
        _g->words.w0 = (u32)G_RDPFULLSYNC << 24;                                                   \
        _g->words.w1 = 0;                                                                          \
    }

/**
 * Pop the top matrix of a matrix stack.
 * @param packet Writable graphics command pointer, evaluated once.
 * @param stack G_MTX_MODELVIEW.
 */
#define gSPPopMatrix(packet, stack)                                                                \
    {                                                                                              \
        Gfx *_g = (packet);                                                                        \
        _g->words.w0 = (u32)G_POPMTX << 24;                                                        \
        _g->words.w1 = (stack);                                                                    \
    }

/**
 * Turn texture perspective correction on or off.
 * @param packet Writable graphics command pointer, evaluated once.
 * @param mode G_TP_NONE or G_TP_PERSP.
 */
#define gDPSetTexturePersp(packet, mode)                                                           \
    {                                                                                              \
        Gfx *_g = (packet);                                                                        \
        _g->words.w0 = ((u32)G_SETOTHERMODE_H << 24) | (G_MDSFT_TEXTPERSP << 8) | 1;               \
        _g->words.w1 = (mode);                                                                     \
    }

/**
 * Set the palette type of texture lookups.
 * @param packet Writable graphics command pointer, evaluated once.
 * @param mode G_TT_* palette type.
 */
#define gDPSetTextureLUT(packet, mode)                                                             \
    {                                                                                              \
        Gfx *_g = (packet);                                                                        \
        _g->words.w0 = ((u32)G_SETOTHERMODE_H << 24) | (G_MDSFT_TEXTLUT << 8) | 2;                 \
        _g->words.w1 = (mode);                                                                     \
    }

/**
 * Set the RDP render mode, replacing bits 3 through 31 of the low other-mode word.
 * @param packet Writable graphics command pointer, evaluated once.
 * @param firstCycle First-cycle G_RM_* render mode.
 * @param secondCycle Second-cycle G_RM_* render mode.
 */
#define gDPSetRenderMode(packet, firstCycle, secondCycle)                                          \
    {                                                                                              \
        Gfx *_g = (packet);                                                                        \
        _g->words.w0 =                                                                             \
            ((u32)G_SETOTHERMODE_L << 24) | (G_MDSFT_RENDERMODE << 8) | (32 - G_MDSFT_RENDERMODE); \
        _g->words.w1 = (firstCycle) | (secondCycle);                                               \
    }

/**
 * Pack the first-cycle combiner selectors that G_SETCOMBINE stores in its first word.
 * @param a Colour selector A, masked to four bits.
 * @param c Colour selector C, masked to five bits.
 * @param Aa Alpha selector A, masked to three bits.
 * @param Ac Alpha selector C, masked to three bits.
 */
#define GCCc0w0(a, c, Aa, Ac)                                                                      \
    ((((u32)(a) & 15) << 20) | (((u32)(c) & 31) << 15) | (((u32)(Aa) & 7) << 12) |                 \
     (((u32)(Ac) & 7) << 9))
/**
 * Pack the second-cycle colour selectors that G_SETCOMBINE stores in its first word.
 * @param a Colour selector A, masked to four bits.
 * @param c Colour selector C, masked to five bits.
 */
#define GCCc1w0(a, c) ((((u32)(a) & 15) << 5) | ((u32)(c) & 31))
/**
 * Pack the first-cycle combiner selectors that G_SETCOMBINE stores in its second word.
 * @param b Colour selector B, masked to four bits.
 * @param d Colour selector D, masked to three bits.
 * @param Ab Alpha selector B, masked to three bits.
 * @param Ad Alpha selector D, masked to three bits.
 */
#define GCCc0w1(b, d, Ab, Ad)                                                                      \
    ((((u32)(b) & 15) << 28) | (((u32)(d) & 7) << 15) | (((u32)(Ab) & 7) << 12) |                  \
     (((u32)(Ad) & 7) << 9))
/**
 * Pack the second-cycle combiner selectors that G_SETCOMBINE stores in its second word.
 * @param b Colour selector B, masked to four bits.
 * @param Aa Alpha selector A, masked to three bits.
 * @param Ac Alpha selector C, masked to three bits.
 * @param d Colour selector D, masked to three bits.
 * @param Ab Alpha selector B, masked to three bits.
 * @param Ad Alpha selector D, masked to three bits.
 */
#define GCCc1w1(b, Aa, Ac, d, Ab, Ad)                                                              \
    ((((u32)(b) & 15) << 24) | (((u32)(Aa) & 7) << 21) | (((u32)(Ac) & 7) << 18) |                 \
     (((u32)(d) & 7) << 6) | (((u32)(Ab) & 7) << 3) | ((u32)(Ad) & 7))

/**
 * Set the colour combiner to (A - B) * C + D for colour and alpha in both cycles. Each selector
 * is a token that the macro appends to G_CCMUX_ or G_ACMUX_, such as TEXEL0, SHADE, or 0.
 * @param packet Writable graphics command pointer, evaluated once.
 * @param a0 First-cycle colour selector A.
 * @param b0 First-cycle colour selector B.
 * @param c0 First-cycle colour selector C.
 * @param d0 First-cycle colour selector D.
 * @param Aa0 First-cycle alpha selector A.
 * @param Ab0 First-cycle alpha selector B.
 * @param Ac0 First-cycle alpha selector C.
 * @param Ad0 First-cycle alpha selector D.
 * @param a1 Second-cycle colour selector A.
 * @param b1 Second-cycle colour selector B.
 * @param c1 Second-cycle colour selector C.
 * @param d1 Second-cycle colour selector D.
 * @param Aa1 Second-cycle alpha selector A.
 * @param Ab1 Second-cycle alpha selector B.
 * @param Ac1 Second-cycle alpha selector C.
 * @param Ad1 Second-cycle alpha selector D.
 */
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

/**
 * Set the colour combiner from two G_CC_* modes of eight selectors each.
 * @param packet Writable graphics command pointer, evaluated once.
 * @param firstCycle First-cycle G_CC_* mode.
 * @param secondCycle Second-cycle G_CC_* mode.
 */
#define gDPSetCombineMode(packet, firstCycle, secondCycle)                                         \
    gDPSetCombineLERP(packet, firstCycle, secondCycle)

/**
 * Set the primitive colour and level-of-detail parameters.
 * @param packet Writable graphics command pointer, evaluated once.
 * @param minimumLevel Minimum level-of-detail fraction, masked to eight bits.
 * @param lodFraction Primitive level-of-detail fraction, masked to eight bits.
 * @param red Red channel, masked to eight bits.
 * @param green Green channel, masked to eight bits.
 * @param blue Blue channel, masked to eight bits.
 * @param alpha Alpha, masked to eight bits.
 */
#define gDPSetPrimColor(packet, minimumLevel, lodFraction, red, green, blue, alpha)                \
    {                                                                                              \
        Gfx *_g = (packet);                                                                        \
        _g->words.w0 = ((u32)G_SETPRIMCOLOR << 24) | (((u32)(minimumLevel) & 255) << 8) |          \
                       ((u32)(lodFraction) & 255);                                                 \
        _g->words.w1 = (((u32)(red) & 255) << 24) | (((u32)(green) & 255) << 16) |                 \
                       (((u32)(blue) & 255) << 8) | ((u32)(alpha) & 255);                          \
    }

/**
 * Set the environment colour.
 * @param packet Writable graphics command pointer, evaluated once.
 * @param red Red channel, masked to eight bits.
 * @param green Green channel, masked to eight bits.
 * @param blue Blue channel, masked to eight bits.
 * @param alpha Alpha, masked to eight bits.
 */
#define gDPSetEnvColor(packet, red, green, blue, alpha)                                            \
    {                                                                                              \
        Gfx *_g = (packet);                                                                        \
        _g->words.w0 = (u32)G_SETENVCOLOR << 24;                                                   \
        _g->words.w1 = (((u32)(red) & 255) << 24) | (((u32)(green) & 255) << 16) |                 \
                       (((u32)(blue) & 255) << 8) | ((u32)(alpha) & 255);                          \
    }

/** G_MOVEWORD index of the segment base table. */
#define G_MW_SEGMENT 0x06
/** G_MOVEWORD index of the perspective normalisation value. */
#define G_MW_PERSPNORM 0x0e
/** G_MOVEWORD index of the fog multiplier and offset. */
#define G_MW_FOG 0x08
/** RDP opcode that sets the fog colour. */
#define G_SETFOGCOLOR 0xf8
/** RDP opcode that sets the blend colour. */
#define G_SETBLENDCOLOR 0xf9
/** Bit position of the alpha-compare mode in the low other-mode word. */
#define G_MDSFT_ALPHACOMPARE 0
/** Bit position of the texture filter in the high other-mode word. */
#define G_MDSFT_TEXTFILT 12
/** Alpha compare off. */
#define G_AC_NONE 0
/** Point-sampled texture filter. */
#define G_TF_POINT (0U << G_MDSFT_TEXTFILT)
/** Palette type of sixteen-bit RGBA entries. */
#define G_TT_RGBA16 (2U << G_MDSFT_TEXTLUT)
/** Geometry-mode bit that discards front-facing triangles. */
#define G_CULL_FRONT 0x00001000
/** Bit position of the colour dither mode in the high other-mode word. */
#define G_MDSFT_RGBDITHER 6
/** Colour dither with a Bayer matrix. */
#define G_CD_BAYER (1U << G_MDSFT_RGBDITHER)
/** Colour dither with a magic square. */
#define G_CD_MAGICSQ (0U << G_MDSFT_RGBDITHER)
/** Colour dither with noise. */
#define G_CD_NOISE (2U << G_MDSFT_RGBDITHER)
/** Colour dither off. */
#define G_CD_DISABLE (3U << G_MDSFT_RGBDITHER)
/** Bit position of the alpha dither mode in the high other-mode word. */
#define G_MDSFT_ALPHADITHER 4
/** Select the inverted alpha-dither pattern in an RDP alpha-dither command. */
#define G_AD_NOTPATTERN (1U << G_MDSFT_ALPHADITHER)
/** Alpha dither with noise. */
#define G_AD_NOISE (2U << G_MDSFT_ALPHADITHER)
/** Bit position of the depth source in the low other-mode word. */
#define G_MDSFT_ZSRCSEL 2
/** Depth source of the interpolated per-pixel depth. */
#define G_ZS_PIXEL (0U << G_MDSFT_ZSRCSEL)
/** Depth source of the primitive depth from gDPSetPrimDepth(). */
#define G_ZS_PRIM (1U << G_MDSFT_ZSRCSEL)
/** RDP opcode that sets the primitive depth. */
#define G_SETPRIMDEPTH 0xee
/** Primitive colour and alpha passed directly through the combiner. */
#define G_CC_PRIMITIVE 0, 0, 0, PRIMITIVE, 0, 0, 0, PRIMITIVE
/** RDP opcode that draws a textured rectangle. */
#define G_TEXRECT 0xe4
/** RSP opcode that supplies the first extra word of a textured rectangle. */
#define G_RDPHALF_1 0xb4
/** RSP opcode that supplies the second extra word of a textured rectangle. */
#define G_RDPHALF_2 0xb3
/** Blender alpha input for the fog alpha. */
#define G_BL_A_FOG 1
/** Depth mode for decal surfaces. */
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

/**
 * Set the perspective normalisation value.
 * @param packet Writable graphics command pointer, evaluated once.
 * @param scale Normalisation value, such as the one guPerspective() reports.
 */
#define gSPPerspNormalize(packet, scale)                                                           \
    {                                                                                              \
        Gfx *_g = (packet);                                                                        \
        _g->words.w0 = ((u32)G_MOVEWORD << 24) | G_MW_PERSPNORM;                                   \
        _g->words.w1 = (scale);                                                                    \
    }

/**
 * Set the fog range. The high halfword receives 128000 / (maximum - minimum), and the low
 * halfword receives (500 - minimum) * 256 / (maximum - minimum).
 * @param packet Writable graphics command pointer, evaluated once.
 * @param minimum Depth position where fog starts; it must differ from maximum.
 * @param maximum Depth position where fog is complete.
 */
#define gSPFogPosition(packet, minimum, maximum)                                                   \
    {                                                                                              \
        Gfx *_g = (packet);                                                                        \
        _g->words.w0 = ((u32)G_MOVEWORD << 24) | G_MW_FOG;                                         \
        _g->words.w1 = ((u32)(128000 / ((maximum) - (minimum))) << 16) |                           \
                       (((500 - (minimum)) * 256 / ((maximum) - (minimum))) & 0xffff);             \
    }

/**
 * Set the fog colour.
 * @param packet Writable graphics command pointer, evaluated once.
 * @param red Red channel, masked to eight bits.
 * @param green Green channel, masked to eight bits.
 * @param blue Blue channel, masked to eight bits.
 * @param alpha Alpha, masked to eight bits.
 */
#define gDPSetFogColor(packet, red, green, blue, alpha)                                            \
    {                                                                                              \
        Gfx *_g = (packet);                                                                        \
        _g->words.w0 = (u32)G_SETFOGCOLOR << 24;                                                   \
        _g->words.w1 = (((u32)(red) & 0xff) << 24) | (((green) & 0xff) << 16) |                    \
                       (((blue) & 0xff) << 8) | ((alpha) & 0xff);                                  \
    }

/**
 * Set the blend colour.
 * @param packet Writable graphics command pointer, evaluated once.
 * @param red Red channel; the macro does not mask it.
 * @param green Green channel, masked to eight bits.
 * @param blue Blue channel, masked to eight bits.
 * @param alpha Alpha, masked to eight bits.
 */
#define gDPSetBlendColor(packet, red, green, blue, alpha)                                          \
    {                                                                                              \
        Gfx *_g = (packet);                                                                        \
        _g->words.w0 = (u32)G_SETBLENDCOLOR << 24;                                                 \
        _g->words.w1 = ((u32)(red) << 24) | (((green) & 0xff) << 16) | (((blue) & 0xff) << 8) |    \
                       ((alpha) & 0xff);                                                           \
    }

/**
 * Set the alpha-compare mode.
 * @param packet Writable graphics command pointer, evaluated once.
 * @param mode G_AC_* alpha-compare mode.
 */
#define gDPSetAlphaCompare(packet, mode)                                                           \
    {                                                                                              \
        Gfx *_g = (packet);                                                                        \
        _g->words.w0 = ((u32)G_SETOTHERMODE_L << 24) | (G_MDSFT_ALPHACOMPARE << 8) | 2;            \
        _g->words.w1 = (mode);                                                                     \
    }

/**
 * Set the texture filter.
 * @param packet Writable graphics command pointer, evaluated once.
 * @param mode G_TF_* texture filter.
 */
#define gDPSetTextureFilter(packet, mode)                                                          \
    {                                                                                              \
        Gfx *_g = (packet);                                                                        \
        _g->words.w0 = ((u32)G_SETOTHERMODE_H << 24) | (G_MDSFT_TEXTFILT << 8) | 2;                \
        _g->words.w1 = (mode);                                                                     \
    }

/**
 * Set the colour dither mode.
 * @param packet Writable graphics command pointer, evaluated once.
 * @param mode G_CD_* colour dither mode.
 */
#define gDPSetColorDither(packet, mode)                                                            \
    {                                                                                              \
        Gfx *_g = (packet);                                                                        \
        _g->words.w0 = ((u32)G_SETOTHERMODE_H << 24) | (G_MDSFT_RGBDITHER << 8) | 2;               \
        _g->words.w1 = (mode);                                                                     \
    }

/** RSP opcode that sets geometry-mode bits. */
#define G_SETGEOMETRYMODE 0xb7
/**
 * Set the alpha dither mode.
 * @param packet Writable graphics command pointer, evaluated once.
 * @param mode G_AD_* alpha dither mode.
 */
#define gDPSetAlphaDither(packet, mode)                                                            \
    {                                                                                              \
        Gfx *_g = (packet);                                                                        \
        _g->words.w0 = ((u32)G_SETOTHERMODE_H << 24) | (G_MDSFT_ALPHADITHER << 8) | 2;             \
        _g->words.w1 = (mode);                                                                     \
    }

/**
 * Set the scissor rectangle. Each coordinate converts to float, multiplies by four, and
 * truncates to 10.2 fixed point masked to twelve bits.
 * @param packet Writable graphics command pointer, evaluated once.
 * @param mode G_SC_* interlace mode, masked to two bits.
 * @param left Minimum x coordinate in pixels.
 * @param top Minimum y coordinate in pixels.
 * @param right Maximum x coordinate in pixels.
 * @param bottom Maximum y coordinate in pixels.
 */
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

/**
 * Set the depth source.
 * @param packet Writable graphics command pointer, evaluated once.
 * @param mode G_ZS_PIXEL or G_ZS_PRIM.
 */
#define gDPSetDepthSource(packet, mode)                                                            \
    {                                                                                              \
        Gfx *_g = (packet);                                                                        \
        _g->words.w0 = ((u32)G_SETOTHERMODE_L << 24) | (G_MDSFT_ZSRCSEL << 8) | 1;                 \
        _g->words.w1 = (mode);                                                                     \
    }

/**
 * Set the primitive depth used with G_ZS_PRIM.
 * @param packet Writable graphics command pointer, evaluated once.
 * @param depth Depth value, masked to sixteen bits.
 * @param delta Depth delta, masked to sixteen bits.
 */
#define gDPSetPrimDepth(packet, depth, delta)                                                      \
    {                                                                                              \
        Gfx *_g = (packet);                                                                        \
        _g->words.w0 = (u32)G_SETPRIMDEPTH << 24;                                                  \
        _g->words.w1 = (((u32)(depth) & 0xffff) << 16) | ((u32)(delta) & 0xffff);                  \
    }

/**
 * Set geometry-mode bits.
 * @param packet Writable graphics command pointer, evaluated once.
 * @param mode Bitwise OR of the G_* geometry-mode bits to set.
 */
#define gSPSetGeometryMode(packet, mode)                                                           \
    {                                                                                              \
        Gfx *_g = (packet);                                                                        \
        _g->words.w0 = (u32)G_SETGEOMETRYMODE << 24;                                               \
        _g->words.w1 = (mode);                                                                     \
    }

/**
 * Write one command from two raw words.
 * @param packet Writable graphics command pointer, evaluated once.
 * @param word0 First command word.
 * @param word1 Second command word.
 */
#define gDisplayListWords(packet, word0, word1)                                                    \
    {                                                                                              \
        Gfx *_g = (packet);                                                                        \
        _g->words.w0 = (word0);                                                                    \
        _g->words.w1 = (word1);                                                                    \
    }

/**
 * Draw a textured rectangle. The macro emits G_TEXRECT, G_RDPHALF_1, and G_RDPHALF_2 commands
 * and evaluates packet once for each. The macro does not shift the coordinates.
 * @param packet Writable graphics command pointer, usually a post-incremented cursor.
 * @param xl Minimum x coordinate in 10.2 fixed point, masked to twelve bits.
 * @param yl Minimum y coordinate in 10.2 fixed point, masked to twelve bits.
 * @param xh Maximum x coordinate in 10.2 fixed point, masked to twelve bits.
 * @param yh Maximum y coordinate in 10.2 fixed point, masked to twelve bits.
 * @param tile Tile descriptor index, shifted to bit 24 without a mask.
 * @param s Texture s coordinate at the minimum corner in signed 10.5 fixed point.
 * @param t Texture t coordinate at the minimum corner in signed 10.5 fixed point.
 * @param dsdx Change in s per pixel in signed 5.10 fixed point.
 * @param dtdy Change in t per line in signed 5.10 fixed point.
 */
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
