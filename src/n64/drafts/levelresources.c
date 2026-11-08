#include "levelresources.h"

#include "lzhuf.h"
#include "memory.h"
#include "n64/breakpoint.h"
#include "n64/drafts/levelrelocate.h"
#include "n64/romdma.h"
#include "resource.h"
#include "textureutil.h"

/*
 * @ghidraAddress USA: 0x8004f954
 * @stub
 */
void *LoadLevelResources(s32 levelIndex) {
    LevelRomHeaderCandidate header;
    LevelTextureCandidate *textures;
    LevelDataRootPrefixCandidate *dataRoot;
    LevelVertexBatchCandidate *vertexBatches;
    LevelRuntimeCandidate *level;
    RaceViewportTrackObjectCandidate *objects;
    Vtx *vertices;
    s16(*positionVertices)[3];
    s16(*textureCoordinates)[2];
    u8 *textureData;
    u8 *levelData;
    Gfx *renderState;
    Gfx *cursor;
    u32 romAddress;
    u32 objectHeadersRomAddress;
    s32 index;
    s32 boundingVertexIndex;
    u8 vertexIndex;
    LevelObjectRomHeaderCandidate objectHeader;
    RaceViewportTrackObjectCandidate *object;
    Gfx *displayLists;
    s16 xBounds[2];
    s16 yBounds[2];
    s16 zBounds[2];
    s32 command;
    u8 count;
    u8 textureIndex;
    s32 highByte;
    s32 coordinateIndex;
    s16 triangleA;
    s16 triangleB;
    s32 red;
    s32 green;
    s32 blue;
    s32 primitiveCombiner;
    u16 *cachedPalette;

    g_pSharedLevelResource = LoadLzhufResourceIntoHeap(g_dwSharedLevelResourceRomAddress);
    primitiveCombiner = 0;
    if (g_adLevelSecondaryResourceRomAddresses[levelIndex] != 0) {
        g_pLevelSecondaryResource =
            LoadLzhufResourceIntoHeap(g_adLevelSecondaryResourceRomAddresses[levelIndex]);
    }
    romAddress = g_adLevelResourceRomAddresses[levelIndex];
    GetWorkHeapCursor();
    renderState = GetWorkHeapCursor();
    g_pLevelInitialTextureState = renderState;
    cursor = renderState;
    gDPSetTextureImage(cursor++, G_IM_FMT_RGBA, G_IM_SIZ_16b, 1, g_abLevelDefaultTexturePixels);
    gDPSetTile(cursor++,
               G_IM_FMT_RGBA,
               G_IM_SIZ_16b,
               0,
               LEVEL_DEFAULT_TEXTURE_TMEM,
               G_TX_LOADTILE,
               0,
               G_TX_WRAP,
               LEVEL_DEFAULT_TEXTURE_MASK,
               0,
               G_TX_WRAP,
               LEVEL_DEFAULT_TEXTURE_MASK,
               0);
    gDPLoadSync(cursor++);
    gDPLoadBlock(cursor++,
                 G_TX_LOADTILE,
                 0,
                 0,
                 LEVEL_DEFAULT_TEXTURE_WIDTH * LEVEL_DEFAULT_TEXTURE_HEIGHT / 4 - 1,
                 CALC_DXT_4b(LEVEL_DEFAULT_TEXTURE_WIDTH));
    gDPPipeSync(cursor++);
    gDPSetTile(cursor++,
               G_IM_FMT_RGBA,
               G_IM_SIZ_4b,
               TXL2WORDS_4b(LEVEL_DEFAULT_TEXTURE_WIDTH),
               LEVEL_DEFAULT_TEXTURE_TMEM,
               LEVEL_DEFAULT_TEXTURE_TILE,
               LEVEL_DEFAULT_PALETTE,
               G_TX_WRAP,
               LEVEL_DEFAULT_TEXTURE_MASK,
               0,
               G_TX_WRAP,
               LEVEL_DEFAULT_TEXTURE_MASK,
               0);
    gDPSetTileSize(cursor++,
                   LEVEL_DEFAULT_TEXTURE_TILE,
                   0,
                   0,
                   (LEVEL_DEFAULT_TEXTURE_WIDTH - 1) << G_TEXTURE_IMAGE_FRAC,
                   (LEVEL_DEFAULT_TEXTURE_HEIGHT - 1) << G_TEXTURE_IMAGE_FRAC);
    gDPLoadTLUT_pal16(cursor++, LEVEL_DEFAULT_PALETTE, g_awLevelDefaultPalette);
    gDPSetCombineMode(cursor++, LEVEL_CC_DUAL_TEXTURE, LEVEL_CC_SHADE);
    g_pViewportFirstTextureTileCommand = cursor;
    gDPSetTileSize(cursor++, G_TX_RENDERTILE, 0, 0, 0, 0);
    gDPSetTileSize(cursor++, LEVEL_DEFAULT_TEXTURE_TILE, 0, 0, 0, 0);
    gSPEndDisplayList(cursor++);
    g_pViewportSecondTextureTileCommand = cursor;
    gDPSetTileSize(cursor++, G_TX_RENDERTILE, 0, 0, 0, 0);
    gSPEndDisplayList(cursor++);
    AllocateMainResourceArena((cursor - renderState) * sizeof(Gfx) *
                              LEVEL_RENDER_STATE_BUFFER_COUNT);

    ReadUnalignedRomDmaBlocking(romAddress, &header, sizeof(header));
    textures = AllocateMainResourceArena(header.textureCount * sizeof(LevelTextureCandidate));
    DecompressLzhufRomStream(romAddress + header.texturesOffset,
                             textures,
                             header.textureCount * sizeof(LevelTextureCandidate));
    textureData = AllocateMainResourceArena(header.textureDataSize);
    DecompressLzhufRomStream(
        romAddress + header.textureDataOffset, textureData, header.textureDataSize);
    for (index = 0; index < header.textureCount; ++index) {
        textures[index].pixels = textureData + (unsigned long)textures[index].pixels;
        textures[index].palette = (u16 *)(textureData + (unsigned long)textures[index].palette);
    }
    levelData = AllocateMainResourceArena(header.levelDataSize);
    DecompressLzhufRomStream(romAddress + header.levelDataOffset, levelData, header.levelDataSize);
    dataRoot = (LevelDataRootPrefixCandidate *)(levelData +
                                                (header.levelRootOffset - header.levelDataOffset));
    textureCoordinates =
        AllocateMainResourceArena(header.textureCoordinateCount * sizeof(*textureCoordinates));
    DecompressLzhufRomStream(romAddress + header.textureCoordinatesOffset,
                             textureCoordinates,
                             header.textureCoordinateCount * sizeof(*textureCoordinates));
    vertexBatches = AllocateMainResourceArena(header.vertexBatchCount * sizeof(*vertexBatches));
    vertices = AllocateMainResourceArena(
        (header.vertexCount + header.objectCount * LEVEL_BOUNDING_BOX_VERTEX_COUNT) * sizeof(Vtx));
    positionVertices =
        AllocateMainResourceArena(header.positionVertexCount * sizeof(*positionVertices));
    objects = AllocateMainResourceArena(header.objectCount * sizeof(*objects));
    dataRoot->vertexBatches = vertexBatches;
    level = AllocateMainResourceArena(sizeof(*level));
    level->unrecovered00[0] = 0;
    level->unrecovered00[1] = 0;
    level->dataRoot = dataRoot;
    level->objects = objects;
    level->objectCount = header.objectCount;
    objectHeadersRomAddress = romAddress + header.objectHeadersOffset;
    InitializeLzhufByteStream(romAddress + header.geometryCommandsOffset);
    displayLists = GetWorkHeapCursor();
    cursor = displayLists;
    object = objects;
    for (index = 0; index < header.objectCount; ++index) {
        cachedPalette = 0;
        DrainResourceStreamTransfers();
        ReadUnalignedRomDmaBlocking(objectHeadersRomAddress, &objectHeader, sizeof(objectHeader));
        objectHeadersRomAddress += sizeof(objectHeader);
        object->origin[0] = objectHeader.origin[0];
        object->origin[1] = objectHeader.origin[1];
        object->origin[2] = objectHeader.origin[2];
        object->minimum[0] = objectHeader.minimum[0];
        object->minimum[1] = objectHeader.minimum[1];
        object->minimum[2] = objectHeader.minimum[2];
        object->maximum[0] = objectHeader.maximum[0];
        object->maximum[1] = objectHeader.maximum[1];
        object->maximum[2] = objectHeader.maximum[2];
        object->displayList = cursor;
        xBounds[0] = objectHeader.minimum[0] - objectHeader.origin[0];
        xBounds[1] = objectHeader.maximum[0] - objectHeader.origin[0];
        yBounds[0] = objectHeader.minimum[1] - objectHeader.origin[1];
        yBounds[1] = objectHeader.maximum[1] - objectHeader.origin[1];
        zBounds[0] = objectHeader.minimum[2] - objectHeader.origin[2];
        zBounds[1] = objectHeader.maximum[2] - objectHeader.origin[2];
        gSPVertex(cursor++, vertices, LEVEL_BOUNDING_BOX_VERTEX_COUNT, 0);
        gSPCullDisplayList(cursor++, 0, LEVEL_BOUNDING_BOX_VERTEX_COUNT);
        for (boundingVertexIndex = 0; boundingVertexIndex < LEVEL_BOUNDING_BOX_VERTEX_COUNT;
             ++boundingVertexIndex) {
            vertices->v.ob[0] = xBounds[boundingVertexIndex & 1];
            vertices->v.ob[1] = yBounds[(boundingVertexIndex >> 1) & 1];
            vertices->v.ob[2] = zBounds[(boundingVertexIndex >> 2) & 1];
            vertices->v.flag = 0;
            vertices->v.tc[0] = 0;
            vertices->v.tc[1] = 0;
            vertices->v.cn[0] = 0;
            vertices->v.cn[1] = 0;
            vertices->v.cn[2] = 0;
            vertices->v.cn[3] = 0;
            ++vertices;
        }
        while ((command = (u8)DecodeNextLzhufByte()) != LEVEL_COMMAND_END_OBJECT) {
            switch (command) {
            case LEVEL_COMMAND_VERTICES:
                count = (u8)DecodeNextLzhufByte();
                gSPVertex(cursor++, vertices, count, 0);
                vertexBatches->vertexAddressAndFlags =
                    (u32)(unsigned long)vertices & ~LEVEL_POSITION_BATCH_FLAG;
                vertexBatches->origin[0] = object->origin[0];
                vertexBatches->origin[1] = object->origin[1];
                vertexBatches->origin[2] = object->origin[2];
                ++vertexBatches;
                while (count != 0) {
                    --count;
                    highByte = (u8)DecodeNextLzhufByte() << 8;
                    vertices->v.ob[0] = highByte | (u8)DecodeNextLzhufByte();
                    highByte = (u8)DecodeNextLzhufByte() << 8;
                    vertices->v.ob[1] = highByte | (u8)DecodeNextLzhufByte();
                    highByte = (u8)DecodeNextLzhufByte() << 8;
                    vertices->v.ob[2] = highByte | (u8)DecodeNextLzhufByte();
                    vertices->v.flag = 0;
                    coordinateIndex = (u8)DecodeNextLzhufByte();
                    vertices->v.tc[0] = textureCoordinates[coordinateIndex][0];
                    vertices->v.tc[1] = textureCoordinates[coordinateIndex][1];
                    vertices->v.cn[0] = DecodeNextLzhufByte();
                    vertices->v.cn[1] = DecodeNextLzhufByte();
                    vertices->v.cn[2] = DecodeNextLzhufByte();
                    vertices->v.cn[3] = 0;
                    ++vertices;
                }
                break;
            case LEVEL_COMMAND_TEXTURE:
                textureIndex = (u8)DecodeNextLzhufByte();
                if (cachedPalette != textures[textureIndex].palette) {
                    cachedPalette = textures[textureIndex].palette;
                    if (textures[textureIndex].texelSize == G_IM_SIZ_8b) {
                        gDPLoadTLUT_pal256(cursor++, cachedPalette);
                    } else {
                        gDPLoadTLUT_pal16(cursor++, 0, cachedPalette);
                    }
                }
                if (textures[textureIndex].texelSize == G_IM_SIZ_8b) {
                    if (textures[textureIndex].width * textures[textureIndex].height <=
                        LEVEL_TEXTURE_TMEM_BYTES) {
                        gDPLoadTextureBlock(
                            cursor++,
                            textures[textureIndex].pixels,
                            G_IM_FMT_RGBA,
                            G_IM_SIZ_8b,
                            textures[textureIndex].width,
                            textures[textureIndex].height,
                            0,
                            G_TX_WRAP,
                            G_TX_WRAP,
                            GetTextureDimensionPowerOfTwoExponent(textures[textureIndex].width),
                            GetTextureDimensionPowerOfTwoExponent(textures[textureIndex].height),
                            0,
                            0);
                    }
                } else {
                    if (textures[textureIndex].width * textures[textureIndex].height <=
                        LEVEL_TEXTURE_TMEM_BYTES * 2) {
                        gDPLoadTextureBlock_4b(
                            cursor++,
                            textures[textureIndex].pixels,
                            G_IM_FMT_RGBA,
                            textures[textureIndex].width,
                            textures[textureIndex].height,
                            0,
                            G_TX_WRAP,
                            G_TX_WRAP,
                            GetTextureDimensionPowerOfTwoExponent(textures[textureIndex].width),
                            GetTextureDimensionPowerOfTwoExponent(textures[textureIndex].height),
                            0,
                            0);
                    }
                }
                break;
            case LEVEL_COMMAND_PRIMITIVE_COLOR:
                red = DecodeNextLzhufByte();
                green = (u8)DecodeNextLzhufByte();
                blue = (u8)DecodeNextLzhufByte();
                gDPSetPrimColor(cursor++, 0, 0, red, green, blue, LEVEL_PRIMITIVE_ALPHA);
                break;
            case LEVEL_COMMAND_TRIANGLE:
                highByte = (u8)DecodeNextLzhufByte() << 8;
                triangleA = highByte | (u8)DecodeNextLzhufByte();
                gSP1Triangle(
                    cursor++,
                    (triangleA >> LEVEL_TRIANGLE_FIRST_VERTEX_SHIFT) & LEVEL_TRIANGLE_VERTEX_MASK,
                    (triangleA >> LEVEL_TRIANGLE_MIDDLE_VERTEX_SHIFT) & LEVEL_TRIANGLE_VERTEX_MASK,
                    triangleA & LEVEL_TRIANGLE_VERTEX_MASK,
                    0);
                break;
            case LEVEL_COMMAND_TRIANGLE_PAIR:
                highByte = (u8)DecodeNextLzhufByte() << 8;
                triangleA = highByte | (u8)DecodeNextLzhufByte();
                highByte = (u8)DecodeNextLzhufByte() << 8;
                triangleB = highByte | (u8)DecodeNextLzhufByte();
                gSP2Triangles(
                    cursor++,
                    (triangleA >> LEVEL_TRIANGLE_FIRST_VERTEX_SHIFT) & LEVEL_TRIANGLE_VERTEX_MASK,
                    (triangleA >> LEVEL_TRIANGLE_MIDDLE_VERTEX_SHIFT) & LEVEL_TRIANGLE_VERTEX_MASK,
                    triangleA & LEVEL_TRIANGLE_VERTEX_MASK,
                    0,
                    (triangleB >> LEVEL_TRIANGLE_FIRST_VERTEX_SHIFT) & LEVEL_TRIANGLE_VERTEX_MASK,
                    (triangleB >> LEVEL_TRIANGLE_MIDDLE_VERTEX_SHIFT) & LEVEL_TRIANGLE_VERTEX_MASK,
                    triangleB & LEVEL_TRIANGLE_VERTEX_MASK,
                    0);
                break;
            case LEVEL_COMMAND_SHADE_TEXTURE:
                gDPPipeSync(cursor++);
                primitiveCombiner = 0;
                gDPSetCombineMode(cursor++, LEVEL_CC_TEXTURE_SHADE, LEVEL_CC_PASS_COMBINED);
                break;
            case LEVEL_COMMAND_PRIMITIVE_TEXTURE:
                gDPPipeSync(cursor++);
                primitiveCombiner = 1;
                gDPSetCombineMode(cursor++, LEVEL_CC_PRIMITIVE_SHADE, LEVEL_CC_PASS_COMBINED);
                break;
            case LEVEL_COMMAND_POSITION_VERTICES:
                count = (u8)DecodeNextLzhufByte();
                vertexBatches->vertexAddressAndFlags =
                    (u32)(unsigned long)positionVertices | LEVEL_POSITION_BATCH_FLAG;
                vertexBatches->origin[0] = object->origin[0];
                vertexBatches->origin[1] = object->origin[1];
                vertexBatches->origin[2] = object->origin[2];
                ++vertexBatches;
                while (count != 0) {
                    --count;
                    highByte = (u8)DecodeNextLzhufByte() << 8;
                    (*positionVertices)[0] = highByte | (u8)DecodeNextLzhufByte();
                    highByte = (u8)DecodeNextLzhufByte() << 8;
                    (*positionVertices)[1] = highByte | (u8)DecodeNextLzhufByte();
                    highByte = (u8)DecodeNextLzhufByte() << 8;
                    (*positionVertices)[2] = highByte | (u8)DecodeNextLzhufByte();
                    ++positionVertices;
                }
                break;
            case LEVEL_COMMAND_TEXTURE_COORDINATES:
                vertexIndex = (u8)DecodeNextLzhufByte();
                coordinateIndex = (u8)DecodeNextLzhufByte();
                gSPModifyVertex(cursor++,
                                vertexIndex,
                                G_MWO_POINT_ST,
                                ((u32)(textureCoordinates[coordinateIndex][0] / 2) << 16) |
                                    (textureCoordinates[coordinateIndex][1] / 2));
                break;
            case LEVEL_COMMAND_SHARED_TEXTURE_STATE:
                gSPDisplayList(cursor++, g_pLevelInitialTextureState);
                break;
            case LEVEL_COMMAND_RESTORE_COMBINER:
                if (primitiveCombiner == 0) {
                    gDPSetCombineMode(cursor++, LEVEL_CC_TEXTURE_SHADE, LEVEL_CC_PASS_COMBINED);
                } else {
                    gDPSetCombineMode(cursor++, LEVEL_CC_PRIMITIVE_SHADE, LEVEL_CC_PASS_COMBINED);
                }
                break;
            case LEVEL_COMMAND_SHARED_TEXTURE:
                textureIndex = (u8)DecodeNextLzhufByte();
                if (cachedPalette !=
                    (u16 *)((u8 *)g_pSharedLevelResource + g_pSharedLevelResource->paletteOffset)) {
                    cachedPalette = (u16 *)((u8 *)g_pSharedLevelResource +
                                            g_pSharedLevelResource->paletteOffset);
                    gDPLoadTLUT_pal256(cursor++, cachedPalette);
                }
                if (g_pSharedLevelResource->textures[textureIndex].width *
                        g_pSharedLevelResource->textures[textureIndex].height <=
                    LEVEL_TEXTURE_TMEM_BYTES) {
                    gDPLoadTextureBlock(
                        cursor++,
                        (u8 *)g_pSharedLevelResource +
                            g_pSharedLevelResource->textures[textureIndex].pixelsOffset,
                        G_IM_FMT_RGBA,
                        G_IM_SIZ_8b,
                        g_pSharedLevelResource->textures[textureIndex].width,
                        g_pSharedLevelResource->textures[textureIndex].height,
                        0,
                        G_TX_WRAP,
                        G_TX_WRAP,
                        GetTextureDimensionPowerOfTwoExponent(
                            g_pSharedLevelResource->textures[textureIndex].width),
                        GetTextureDimensionPowerOfTwoExponent(
                            g_pSharedLevelResource->textures[textureIndex].height),
                        0,
                        0);
                }
                break;
            case LEVEL_COMMAND_SECONDARY_TEXTURE:
                textureIndex = (u8)DecodeNextLzhufByte();
                if (cachedPalette != (u16 *)((u8 *)g_pLevelSecondaryResource +
                                             g_pLevelSecondaryResource->paletteOffset)) {
                    cachedPalette = (u16 *)((u8 *)g_pLevelSecondaryResource +
                                            g_pLevelSecondaryResource->paletteOffset);
                    gDPLoadTLUT_pal256(cursor++, cachedPalette);
                }
                if (g_pLevelSecondaryResource->textures[textureIndex].width *
                        g_pLevelSecondaryResource->textures[textureIndex].height <=
                    LEVEL_TEXTURE_TMEM_BYTES) {
                    gDPLoadTextureBlock(
                        cursor++,
                        (u8 *)g_pLevelSecondaryResource +
                            g_pLevelSecondaryResource->textures[textureIndex].pixelsOffset,
                        G_IM_FMT_RGBA,
                        G_IM_SIZ_8b,
                        g_pLevelSecondaryResource->textures[textureIndex].width,
                        g_pLevelSecondaryResource->textures[textureIndex].height,
                        0,
                        G_TX_WRAP,
                        G_TX_WRAP,
                        GetTextureDimensionPowerOfTwoExponent(
                            g_pLevelSecondaryResource->textures[textureIndex].width),
                        GetTextureDimensionPowerOfTwoExponent(
                            g_pLevelSecondaryResource->textures[textureIndex].height),
                        0,
                        0);
                }
                break;
            case LEVEL_COMMAND_FIRST_NOOP:
            case LEVEL_COMMAND_LAST_NOOP:
                break;
            default:
                N64_DEBUG_BREAK();
                break;
            }
        }
        gSPEndDisplayList(cursor++);
        ++object;
    }
    DrainResourceStreamTransfers();
    AllocateMainResourceArena((u8 *)cursor - (u8 *)displayLists);
    g_pLevelRuntime = level;
    RelocateLevelPointers((LevelRelocationRootPrefix *)level->dataRoot, levelData);
    return GetWorkHeapCursor();
}
