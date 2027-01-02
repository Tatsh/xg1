#ifndef XG1_MENUQUAD_H
#define XG1_MENUQUAD_H

/**
 * @file
 * Batching of textured menu quads into RSP vertex loads and triangle commands.
 */

#include "gbi.h"

/** Menu quad geometry limits, record capacity, and supported texture depths. */
enum {
    MENU_QUAD_VERTICES_PER_QUAD = 4,       /*!< Vertices appended for each rectangle. */
    MENU_QUAD_VERTEX_FLUSH_THRESHOLD = 29, /*!< Four more vertices would exceed the cache. */
    MENU_QUAD_BATCH_CAPACITY = 32,   /*!< Texture and vertex-index records allocated per batch. */
    MENU_QUAD_TEXTURE_INDEXED_4 = 4, /*!< Four-bit colour-indexed or intensity texels. */
    MENU_QUAD_TEXTURE_INDEXED_8 = 8, /*!< Eight-bit colour-indexed or intensity texels. */
    MENU_QUAD_TEXTURE_RGBA_16 = 16,  /*!< Sixteen-bit RGBA texels. */
    MENU_QUAD_TEXTURE_FRACTION_BITS = 5 /*!< Fractional bits in vertex UV coordinates. */
};

/** Texture change and two-triangle vertex indices for one queued quad. */
typedef struct {
    const void *pixels; /*!< Texture pixels, or null to retain the preceding texture state. */
    u16 width;          /*!< Texture width in texels. */
    u16 height;         /*!< Texture height in texels. */
    u16 paletteIndex;   /*!< Palette bank; only the low four bits enter the render tile. */
    u8 bitsPerPixel;    /*!< Texture depth, one of the MENU_QUAD_TEXTURE values. */
    u8 intensityOnly;   /*!< Nonzero selects intensity instead of indexed texels at depth 4 or 8. */
    u8 vertices[4];     /*!< RSP vertex indices for triangles (0,1,2) and (2,3,0). */
} MenuQuadBatchEntry;

/**
 * First queued vertex, or null before the batch receives geometry.
 * @ghidraAddress USA: 0x80095f48
 */
extern Vtx *g_pMenuQuadBatchVertices;

/**
 * Number of vertices loaded into the RSP cache on the next flush, normally at most 32.
 * @ghidraAddress USA: 0x80095f4c
 */
extern u32 g_dwMenuQuadBatchVertexCount;

/**
 * Number of quad records consumed on the next nonempty flush, at most MENU_QUAD_BATCH_CAPACITY.
 * @ghidraAddress USA: 0x80095f50
 */
extern u32 g_dwMenuQuadBatchQuadCount;

/**
 * Allocated array of MENU_QUAD_BATCH_CAPACITY texture and vertex-index records.
 * @ghidraAddress USA: 0x8015c248
 */
extern MenuQuadBatchEntry *g_pMenuQuadBatchEntries;

/** Nonzero requests clearing the texture pointers in all 32 batch records.
 * Cleared by SetMenuQuadTexture after the pointers are reset.
 * @ghidraAddress USA: 0x80096048
 */
extern u32 g_dwMenuQuadBatchNeedsInitialization;

/**
 * Configure the texture change for the next queued quad without emitting commands.
 * @param displayList Unused display-list cursor.
 * @param pixels Texture pixels, or null to retain the preceding texture on flush.
 * @param bitsPerPixel Texture depth, stored as an unsigned byte.
 * @param intensityOnly Nonzero for intensity texels at depth 4 or 8; stored as a byte.
 * @param width Texture width in texels.
 * @param height Texture height in texels.
 * @param paletteIndex Palette bank, truncated to four bits during flush.
 * @ghidraAddress USA: 0x8005c7b0
 */
void SetMenuQuadTexture(Gfx **displayList,
                        const void *pixels,
                        s32 bitsPerPixel,
                        s32 intensityOnly,
                        u16 width,
                        u16 height,
                        u16 paletteIndex);

/**
 * Append an XY quad and flush when the vertex cache or record capacity is exhausted.
 * Coordinates narrow to 16-bit vertex components. Texture coordinates start at zero and
 * the supplied extents are shifted by five fractional bits, then narrowed to 16 bits.
 * Colours use low-byte red, followed by green, blue, and alpha. Vertex flags are cleared.
 * A null batch vertex pointer starts at the current frame vertex count and resets only the
 * batch vertex count. Texture fields in the current quad record remain unchanged. Record
 * indices are base+3, base+2, base+1, and base; all three allocation counts advance before
 * an automatic flush. The routine does not clip geometry. After a flush, the routine returns
 * without further shared-state writes.
 * @pre Current graphics frame, batch records, and vertex storage are valid and disjoint.
 * Space exists for four vertices and one record before the automatic flush. Signed coordinate
 * sums and the frame vertex count increment fit in 32 bits.
 * @param displayList Nonnull cursor with space for commands emitted by an automatic flush.
 * @param x Left edge in vertex coordinate units.
 * @param y Top edge in vertex coordinate units.
 * @param width Horizontal vertex extent.
 * @param height Vertical vertex extent.
 * @param depth Full ABI word; only the low unsigned halfword enters signed vertex storage.
 * @param textureWidth Horizontal texture extent in texels, converted to five fractional bits.
 * @param textureHeight Vertical texture extent in texels, converted to five fractional bits.
 * @param topLeft Packed colour of the top-left vertex.
 * @param topRight Packed colour of the top-right vertex.
 * @param bottomRight Packed colour of the bottom-right vertex.
 * @param bottomLeft Packed colour of the bottom-left vertex.
 * @ghidraAddress USA: 0x8005c858
 */
void QueueMenuTexturedQuadXY(Gfx **displayList,
                             s32 x,
                             s32 y,
                             s32 width,
                             s32 height,
                             s32 depth,
                             s16 textureWidth,
                             s32 textureHeight,
                             u32 topLeft,
                             u32 topRight,
                             u32 bottomRight,
                             u32 bottomLeft);

/**
 * Append an XZ rectangle at a constant Y coordinate, with automatic batch flushing.
 * Vertex order is (x,z), (x+width,z), (x+width,z+length), and (x,z+length). Positions narrow to
 * signed 16-bit vertex storage. Texture coordinates begin at zero and the supplied extents
 * are shifted by five fractional bits, then narrowed to 16 bits. Colours use low-byte red,
 * followed by green, blue, and alpha. All vertex flags are cleared.
 * A null batch vertex pointer starts at the current frame vertex count and resets only the
 * batch vertex count. Texture fields in the current quad record remain unchanged. Record
 * indices are base+3, base+2, base+1, and base. Advance one quad and four batch/frame vertices,
 * then flush at the shared record or vertex threshold. The routine does not clip geometry.
 * After a flush, the routine returns without further shared-state writes.
 * @pre Current graphics frame, batch records, and vertex storage are valid and disjoint.
 * Space exists for four vertices and one record before the automatic flush. Signed coordinate
 * sums and the frame vertex count increment fit in 32 bits.
 * @param displayList Nonnull writable cursor with space for an automatic batch flush.
 * @param x First X edge in vertex coordinate units.
 * @param z First Z edge in vertex coordinate units.
 * @param width Signed extent along X.
 * @param length Signed extent along Z.
 * @param y Full ABI word; only the low unsigned halfword enters signed Y vertex storage.
 * @param textureWidth S extent in texels, converted to five fractional bits.
 * @param textureLength T extent in texels, converted to five fractional bits.
 * @param startLeft Packed colour at (x,z).
 * @param startRight Packed colour at (x+width,z).
 * @param endRight Packed colour at (x+width,z+length).
 * @param endLeft Packed colour at (x,z+length).
 * @ghidraAddress USA: 0x8005cae0
 */
void QueueMenuTexturedQuadXZ(Gfx **displayList,
                             s32 x,
                             s32 z,
                             s32 width,
                             s32 length,
                             s32 y,
                             s16 textureWidth,
                             s32 textureLength,
                             u32 startLeft,
                             u32 startRight,
                             u32 endRight,
                             u32 endLeft);

/**
 * Append an XY quad with explicit texture coordinates and an optional cyclic vertex order.
 * Geometry and UV values narrow to signed 16 bits. Vertex colours use low-byte red, followed
 * by green, blue, and alpha. Capacity exhaustion flushes the batch after appending geometry.
 * A null batch vertex pointer starts at the current frame vertex count and resets only the
 * batch vertex count. Texture fields in the current quad record remain unchanged.
 * @pre The current graphics frame, batch records, and vertex storage are valid and disjoint.
 * @pre Space exists for four vertices and one record before the automatic flush.
 * @pre Signed coordinate sums and the frame vertex count increment fit in 32 bits.
 * @param displayList Nonnull writable cursor with room for an automatic batch flush.
 * @param x Left edge in vertex coordinate units.
 * @param y Top edge in vertex coordinate units.
 * @param width Horizontal vertex extent.
 * @param height Vertical vertex extent.
 * @param depth Only the low 16 bits of the Z coordinate enter vertex storage.
 * @param textureLeft Left S coordinate with five fractional bits.
 * @param textureTop Top T coordinate with five fractional bits.
 * @param textureRight Right S coordinate with five fractional bits.
 * @param textureBottom Bottom T coordinate with five fractional bits.
 * @param topLeft Packed top-left colour.
 * @param topRight Packed top-right colour.
 * @param bottomRight Packed bottom-right colour.
 * @param bottomLeft Packed bottom-left colour.
 * @param rotateVertices Nonzero cyclically rotates the four vertices by one position.
 * @ghidraAddress USA: 0x8005cd68
 */
void QueueMenuTexturedQuadWithUv(Gfx **displayList,
                                 s32 x,
                                 s32 y,
                                 s32 width,
                                 s32 height,
                                 s32 depth,
                                 s32 textureLeft,
                                 s32 textureTop,
                                 s32 textureRight,
                                 s32 textureBottom,
                                 u32 topLeft,
                                 u32 topRight,
                                 u32 bottomRight,
                                 u32 bottomLeft,
                                 s32 rotateVertices);

/**
 * Emit queued vertices, texture changes, and two triangles per quad.
 * A nonzero vertex count resets the vertex pointer and both counts after emission.
 * Every call clears the pixels pointer in all records, including an empty flush.
 * Other record fields remain unchanged. Unsupported depths omit the texture change.
 * @param displayList Nonnull writable cursor with space for all emitted commands.
 * @ghidraAddress USA: 0x8005d12c
 */
void FlushMenuQuadBatch(Gfx **displayList);

#endif
