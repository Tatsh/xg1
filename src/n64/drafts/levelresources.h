#ifndef XG1_LEVELRESOURCES_H
#define XG1_LEVELRESOURCES_H

#include "levelgeometry.h"
#include "n64/drafts/spatialfield.h"
#include "n64/lighting.h"
#include "pointlighttypes.h"
#include "raceviewport.h"

/** ROM resource header; two words remain unfinished rather than proven padding. */
typedef struct {
    u32 objectHeadersOffset;      /*!< Object-header offset within the level resource. */
    s32 objectCount;              /*!< Number of object headers and generated object records. */
    u8 unrecovered08[4];          /*!< Unresolved ROM word at 0x08; the loader does not read it. */
    u32 texturesOffset;           /*!< Offset of source texture descriptors. */
    s32 textureCount;             /*!< Number of texture descriptors. */
    u32 textureDataOffset;        /*!< Offset of compressed texture storage. */
    u32 textureDataSize;          /*!< Texture payload length used by resource loading, in bytes. */
    u32 levelDataOffset;          /*!< Offset of compressed level metadata. */
    u32 levelDataSize;            /*!< Level metadata payload length, in bytes. */
    s32 vertexBatchCount;         /*!< Number of generated level vertex batches. */
    s32 vertexCount;              /*!< Number of full graphics vertices. */
    s32 positionVertexCount;      /*!< Number of position-only source vertices. */
    u32 levelRootOffset;          /*!< Level-root offset within decompressed metadata. */
    u32 textureCoordinatesOffset; /*!< Offset of source texture-coordinate pairs. */
    s32 textureCoordinateCount;   /*!< Number of texture-coordinate pairs. */
    u32 geometryCommandsOffset;   /*!< Offset of encoded object geometry commands. */
    u8 unrecovered40[4];          /*!< Unresolved ROM word at 0x40; the loader does not read it. */
} LevelRomHeaderCandidate;

/** Source object bounds; the trailing ROM word remains unfinished. */
typedef struct {
    s32 origin[3];       /*!< World-space object origin. */
    s32 minimum[3];      /*!< Minimum XYZ bounds. */
    s32 maximum[3];      /*!< Maximum XYZ bounds. */
    u8 unrecovered24[4]; /*!< Unresolved source word at 0x24; the loader does not consume it. */
} LevelObjectRomHeaderCandidate;

/** Relocated texture descriptor with an unfinished byte at 0x03. */
typedef struct {
    u8 width;            /*!< Texture width in texels. */
    u8 height;           /*!< Texture height in texels. */
    u8 texelSize;        /*!< RDP texel-size selector used by geometry commands. */
    u8 unrecovered03[1]; /*!< Unresolved descriptor byte, not proven padding. */
    u8 *pixels;          /*!< Relocated texture image storage. */
    u16 *palette;        /*!< Relocated RGBA16 palette, when used by the texture format. */
} LevelTextureCandidate;

/** Texture entry whose pixel offset is relative to its shared bank. */
typedef struct {
    u32 pixelsOffset; /*!< Byte offset from the shared texture-bank base. */
    s16 width;        /*!< Image width in texels. */
    s16 height;       /*!< Image height in texels. */
} LevelSharedTextureCandidate;

/** Incomplete variable-size texture bank; the one-entry suffix does not establish allocation size.
 */
typedef struct {
    u32 paletteOffset;                       /*!< Palette byte offset from the bank base. */
    u8 unrecovered04[4];                     /*!< Unresolved bank bytes at 0x04..0x07. */
    LevelSharedTextureCandidate textures[1]; /*!< First descriptor of a resource-sized table. */
} LevelSharedTextureBankPrefixCandidate;

/**
 * Incomplete relocated level-root prefix through 0x47; never allocate or stride full roots with it.
 * Interior ranges remain unfinished. Relocation visits lastIndex plus two field records.
 */
typedef struct LevelDataRootPrefixCandidate {
    u8 unrecovered00[4];  /*!< Unresolved root word at zero, not proven padding. */
    s32 spatialCellSize;  /*!< World-space cell edge length used by spatial queries. */
    s32 spatialCellsX;    /*!< Number of cells along the X axis. */
    s32 spatialCellsZ;    /*!< Number of cells along the Z axis. */
    s32 spatialOrigin[3]; /*!< World-space origin of the spatial grid. */
    LevelSpatialCellCandidate **spatialCells;   /*!< Relocated row-major cell-pointer table. */
    TrackAmbientColorPlane *ambientColorPlanes; /*!< Relocated 28-byte ambient-colour planes. */
    s16 ambientColorLastIndex; /*!< Final cyclic ambient index; traversal wraps through one. */
    u8 unrecovered26[2];       /*!< Unresolved root bytes at 0x26..0x27, not proven padding. */
    TrackFogPlane *fogPlanes;  /*!< Optional relocated 32-byte fog samples at root offset 0x28. */
    s16 fogLastIndex;          /*!< Final cyclic fog index; traversal wraps through one. */
    u8 unrecovered2e[2];       /*!< Unresolved root bytes at 0x2e..0x2f, not proven padding. */
    TrackVectorFieldRecord *vectorFields; /*!< Relocated 44-byte records at root offset 0x30. */
    s16 vectorFieldLastIndex; /*!< Final cyclic index; traversal wraps through one to this value. */
    u8 unrecovered36[2];      /*!< Unresolved bytes at 0x36..0x37, not proven padding. */
    TrackPathNodeCandidate *pathNodes; /*!< Relocated track-path node array. */
    u8 unrecovered3c[4];               /*!< Unresolved root bytes at 0x3c..0x3f. */
    const void *sceneObjectStream; /*!< Relocated scene record stream used during session setup. */
    LevelVertexBatchCandidate *vertexBatches; /*!< Generated batches used by object geometry. */
} LevelDataRootPrefixCandidate;

/** Runtime resource record with unfinished control and link storage. */
typedef struct {
    u32 unrecovered00[2]; /*!< Reset-only runtime words; semantics remain unfinished. */
    LevelDataRootPrefixCandidate *dataRoot;    /*!< Relocated level-root prefix. */
    u8 unrecovered0c[12];                      /*!< Unresolved resource-link bytes at 0x0c..0x17. */
    RaceViewportTrackObjectCandidate *objects; /*!< Generated render object array. */
    s32 objectCount;                           /*!< Number of generated render objects. */
} LevelRuntimeCandidate;

/** Geometry decoder dimensions, default texture settings, and command bit fields. */
enum {
    LEVEL_BOUNDING_BOX_VERTEX_COUNT = 8, /*!< Corners generated for each object bounding box. */
    LEVEL_RENDER_STATE_BUFFER_COUNT = 2, /*!< Buffered render-state copies. */
    LEVEL_DEFAULT_TEXTURE_WIDTH = 32,    /*!< Default texture width in texels. */
    LEVEL_DEFAULT_TEXTURE_HEIGHT = 32,   /*!< Default texture height in texels. */
    LEVEL_DEFAULT_TEXTURE_MASK = 5,      /*!< Texture wrap mask for a 32-texel dimension. */
    LEVEL_DEFAULT_TEXTURE_TMEM = 128,    /*!< Default secondary texture address in TMEM words. */
    LEVEL_DEFAULT_TEXTURE_TILE = 1,      /*!< Tile used for the secondary default image. */
    LEVEL_DEFAULT_PALETTE = 1,           /*!< Palette selector for the default texture. */
    LEVEL_DEFAULT_PALETTE_COLORS = 16,   /*!< RGBA16 entries in the default palette. */
    LEVEL_TEXTURE_TMEM_BYTES = 2048, /*!< Maximum image size accepted by shared-texture commands. */
    LEVEL_PRIMITIVE_ALPHA = 128,     /*!< Primitive opacity emitted by the colour command. */
    LEVEL_TRIANGLE_VERTEX_MASK = 31, /*!< Mask of each packed five-bit triangle index. */
    LEVEL_TRIANGLE_MIDDLE_VERTEX_SHIFT = 5, /*!< Shift of the middle packed triangle index. */
    LEVEL_TRIANGLE_FIRST_VERTEX_SHIFT = 10, /*!< Shift of the first packed triangle index. */
    LEVEL_POSITION_BATCH_FLAG = 0x80000000U /*!< Mark a position-only vertex batch. */
};

/** Combine the first and second texture samples. */
#define LEVEL_CC_DUAL_TEXTURE TEXEL0, 0, TEXEL1, 0, 0, 0, 0, TEXEL0
/** Multiply the combined colour by vertex shading. */
#define LEVEL_CC_SHADE COMBINED, 0, SHADE, 0, 0, 0, 0, COMBINED
/** Multiply the first texture colour by vertex shading. */
#define LEVEL_CC_TEXTURE_SHADE TEXEL0, 0, SHADE, 0, 0, 0, 0, TEXEL0
/** Multiply primitive colour by vertex shading with opaque alpha. */
#define LEVEL_CC_PRIMITIVE_SHADE PRIMITIVE, 0, SHADE, 0, 0, 0, 0, 1
/** Forward the combined colour and alpha through the next cycle. */
#define LEVEL_CC_PASS_COMBINED 0, 0, 0, COMBINED, 0, 0, 0, COMBINED

/** Encoded level geometry operations, in their original numeric order. */
enum {
    LEVEL_COMMAND_END_OBJECT,           /*!< Finish the current object display list. */
    LEVEL_COMMAND_VERTICES,             /*!< Decode and load full graphics vertices. */
    LEVEL_COMMAND_TEXTURE,              /*!< Select a level texture. */
    LEVEL_COMMAND_PRIMITIVE_COLOR,      /*!< Set primitive RGB and the fixed opacity. */
    LEVEL_COMMAND_TRIANGLE,             /*!< Emit a single packed triangle. */
    LEVEL_COMMAND_TRIANGLE_PAIR,        /*!< Emit two packed triangles. */
    LEVEL_COMMAND_SHADE_TEXTURE,        /*!< Select texture multiplied by vertex shading. */
    LEVEL_COMMAND_PRIMITIVE_TEXTURE,    /*!< Select primitive-colour texturing. */
    LEVEL_COMMAND_POSITION_VERTICES,    /*!< Decode a position-only vertex batch. */
    LEVEL_COMMAND_TEXTURE_COORDINATES,  /*!< Apply source texture-coordinate pairs. */
    LEVEL_COMMAND_SHARED_TEXTURE_STATE, /*!< Select shared texture render state. */
    LEVEL_COMMAND_RESTORE_COMBINER,     /*!< Restore the normal geometry combiner. */
    LEVEL_COMMAND_SHARED_TEXTURE,       /*!< Load an image from the shared bank. */
    LEVEL_COMMAND_SECONDARY_TEXTURE,    /*!< Load an image from the secondary bank. */
    LEVEL_COMMAND_FIRST_NOOP,           /*!< Advance without generating a command. */
    LEVEL_COMMAND_LAST_NOOP             /*!< Advance without generating a command. */
};

/** Current relocated level resources. @ghidraAddress USA: 0x8016f21c */
extern LevelRuntimeCandidate *g_pLevelRuntime;
/** Shared texture resource ROM address. @ghidraAddress USA: 0x8004b680 */
extern u32 g_dwSharedLevelResourceRomAddress;
/** Per-level secondary resource ROM addresses. @ghidraAddress USA: 0x8004b850 */
extern u32 g_adLevelSecondaryResourceRomAddresses[];
/** Per-level primary resource ROM addresses. @ghidraAddress USA: 0x8004b808 */
extern u32 g_adLevelResourceRomAddresses[];
/** Loaded shared texture-bank prefix. @ghidraAddress USA: 0x801688a8 */
extern LevelSharedTextureBankPrefixCandidate *g_pSharedLevelResource;
/** Loaded secondary texture-bank prefix. @ghidraAddress USA: 0x801688cc */
extern LevelSharedTextureBankPrefixCandidate *g_pLevelSecondaryResource;
/** Generated initial texture-state display list. @ghidraAddress USA: 0x801712e8 */
extern Gfx *g_pLevelInitialTextureState;
/** Packed default texture image. @ghidraAddress USA: 0x80095800 */
extern u8 g_abLevelDefaultTexturePixels[512];
/** Default sixteen-colour RGBA16 palette. @ghidraAddress USA: 0x800957e0 */
extern u16 g_awLevelDefaultPalette[LEVEL_DEFAULT_PALETTE_COLORS];

/**
 * Relocate encoded level pointers against their decompressed allocation.
 * @param dataRoot Writable full original root, not merely its recovered C prefix.
 * @param assetBase Base of the complete decompressed metadata allocation.
 * @pre Encoded offsets and table counts address valid storage within the allocation.
 * @ghidraAddress USA: 0x8004f498
 */
void RelocateLevelPointers(void *dataRoot, void *assetBase);

/**
 * Load level metadata, decode geometry, and publish relocated runtime resources.
 * @param levelIndex Valid index in the primary and secondary ROM resource tables.
 * @return Work-heap cursor after the level allocations and generated graphics storage.
 * @pre Resource archives, transfer machinery, texture banks, and allocation arenas are initialised.
 * @stub
 * @ghidraAddress USA: 0x8004f954
 */
void *LoadLevelResources(s32 levelIndex);

#endif
