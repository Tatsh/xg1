#ifndef XG1_LEVELRESOURCES_H
#define XG1_LEVELRESOURCES_H

#include "levelgeometry.h"
#include "pointlighttypes.h"
#include "raceviewport.h"

typedef struct {
    u32 objectHeadersOffset;
    s32 objectCount;
    /* The loader does not read the ROM header word at 0x08. */
    u8 unrecovered08[4];
    u32 texturesOffset;
    s32 textureCount;
    u32 textureDataOffset;
    u32 textureDataSize;
    u32 levelDataOffset;
    u32 levelDataSize;
    s32 vertexBatchCount;
    s32 vertexCount;
    s32 positionVertexCount;
    u32 levelRootOffset;
    u32 textureCoordinatesOffset;
    s32 textureCoordinateCount;
    u32 geometryCommandsOffset;
    /* The loader does not read the ROM header word at 0x40. */
    u8 unrecovered40[4];
} LevelRomHeaderCandidate;

typedef struct {
    s32 origin[3];
    s32 minimum[3];
    s32 maximum[3];
    /* The loader does not consume the ROM object word at 0x24. */
    u8 unrecovered24[4];
} LevelObjectRomHeaderCandidate;

typedef struct {
    u8 width;
    u8 height;
    u8 texelSize;
    /* Descriptor byte 0x03 is not read by the geometry decoder. */
    u8 unrecovered03[1];
    u8 *pixels;
    u16 *palette;
} LevelTextureCandidate;

typedef struct {
    u32 pixelsOffset;
    s16 width;
    s16 height;
} LevelSharedTextureCandidate;

typedef struct {
    u32 paletteOffset;
    /* Texture bank bytes 0x04 through 0x07 remain untraced. */
    u8 unrecovered04[4];
    LevelSharedTextureCandidate textures[1];
} LevelSharedTextureBankPrefixCandidate;

typedef struct {
    u8 unrecovered00[4]; /* +0x00 */
    s32 spatialCellSize;
    s32 spatialCellsX;
    s32 spatialCellsZ;
    s32 spatialOrigin[3];
    LevelSpatialCellCandidate **spatialCells;
    u8 unrecovered20[0x18]; /* +0x20; ambient, fog, and scene records remain unfinished. */
    TrackPathNodeCandidate *pathNodes;
    u8 unrecovered3c[4]; /* +0x3c */
    const void *sceneObjectStream;
    LevelVertexBatchCandidate *vertexBatches;
} LevelDataRootPrefixCandidate;

typedef struct {
    /* Runtime words at 0x00 and 0x04 are cleared before publication. */
    u32 unrecovered00[2];
    LevelDataRootPrefixCandidate *dataRoot;
    /* Runtime bytes 0x0c through 0x17 are not written here. */
    u8 unrecovered0c[12];
    RaceViewportTrackObjectCandidate *objects;
    s32 objectCount;
} LevelRuntimeCandidate;

enum {
    LEVEL_BOUNDING_BOX_VERTEX_COUNT = 8,
    LEVEL_RENDER_STATE_BUFFER_COUNT = 2,
    LEVEL_DEFAULT_TEXTURE_WIDTH = 32,
    LEVEL_DEFAULT_TEXTURE_HEIGHT = 32,
    LEVEL_DEFAULT_TEXTURE_MASK = 5,
    LEVEL_DEFAULT_TEXTURE_TMEM = 128,
    LEVEL_DEFAULT_TEXTURE_TILE = 1,
    LEVEL_DEFAULT_PALETTE = 1,
    LEVEL_DEFAULT_PALETTE_COLORS = 16,
    LEVEL_TEXTURE_TMEM_BYTES = 2048,
    LEVEL_PRIMITIVE_ALPHA = 128,
    LEVEL_TRIANGLE_VERTEX_MASK = 31,
    LEVEL_TRIANGLE_MIDDLE_VERTEX_SHIFT = 5,
    LEVEL_TRIANGLE_FIRST_VERTEX_SHIFT = 10,
    LEVEL_POSITION_BATCH_FLAG = 0x80000000U
};

#define LEVEL_CC_DUAL_TEXTURE TEXEL0, 0, TEXEL1, 0, 0, 0, 0, TEXEL0
#define LEVEL_CC_SHADE COMBINED, 0, SHADE, 0, 0, 0, 0, COMBINED
#define LEVEL_CC_TEXTURE_SHADE TEXEL0, 0, SHADE, 0, 0, 0, 0, TEXEL0
#define LEVEL_CC_PRIMITIVE_SHADE PRIMITIVE, 0, SHADE, 0, 0, 0, 0, 1
#define LEVEL_CC_PASS_COMBINED 0, 0, 0, COMBINED, 0, 0, 0, COMBINED

enum {
    LEVEL_COMMAND_END_OBJECT,
    LEVEL_COMMAND_VERTICES,
    LEVEL_COMMAND_TEXTURE,
    LEVEL_COMMAND_PRIMITIVE_COLOR,
    LEVEL_COMMAND_TRIANGLE,
    LEVEL_COMMAND_TRIANGLE_PAIR,
    LEVEL_COMMAND_SHADE_TEXTURE,
    LEVEL_COMMAND_PRIMITIVE_TEXTURE,
    LEVEL_COMMAND_POSITION_VERTICES,
    LEVEL_COMMAND_TEXTURE_COORDINATES,
    LEVEL_COMMAND_SHARED_TEXTURE_STATE,
    LEVEL_COMMAND_RESTORE_COMBINER,
    LEVEL_COMMAND_SHARED_TEXTURE,
    LEVEL_COMMAND_SECONDARY_TEXTURE,
    LEVEL_COMMAND_FIRST_NOOP,
    LEVEL_COMMAND_LAST_NOOP
};

/** @ghidraAddress USA: 0x8016f21c */
extern LevelRuntimeCandidate *g_pLevelRuntime;
/** @ghidraAddress USA: 0x8004b680 */
extern u32 g_dwSharedLevelResourceRomAddress;
/** @ghidraAddress USA: 0x8004b850 */
extern u32 g_adLevelSecondaryResourceRomAddresses[];
/** @ghidraAddress USA: 0x8004b808 */
extern u32 g_adLevelResourceRomAddresses[];
/** @ghidraAddress USA: 0x801688a8 */
extern LevelSharedTextureBankPrefixCandidate *g_pSharedLevelResource;
/** @ghidraAddress USA: 0x801688cc */
extern LevelSharedTextureBankPrefixCandidate *g_pLevelSecondaryResource;
/** @ghidraAddress USA: 0x801712e8 */
extern Gfx *g_pLevelInitialTextureState;
/** @ghidraAddress USA: 0x80095800 */
extern u8 g_abLevelDefaultTexturePixels[512];
/** @ghidraAddress USA: 0x800957e0 */
extern u16 g_awLevelDefaultPalette[LEVEL_DEFAULT_PALETTE_COLORS];

/** @ghidraAddress USA: 0x8004f498 */
void RelocateLevelPointers(void *dataRoot, void *assetBase);

/** @ghidraAddress USA: 0x8004f954 */
void *LoadLevelResources(s32 levelIndex);

#endif
