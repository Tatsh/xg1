#include "n64/resource/levelresources.h"

#include "common/memory.h"
#include "n64/graphics/textureutil.h"
#include "n64/resource/levelrelocate.h"
#include "n64/resource/lzhuf.h"
#include "n64/resource/resource.h"
#include "n64/resource/romdma.h"
#include "n64/runtime/breakpoint.h"

/*
 * @ghidraAddress USA: 0x8004f954
 */
void *LoadLevelResources(s32 levelIndex) {
    LevelRomHeaderCandidate header;
    LevelObjectRomHeaderCandidate objectHeader;
    s16 xBounds[2];
    s16 yBounds[2];
    s16 zBounds[2];
    s32 index;
    LevelVertexBatchCandidate *vertexBatches;
    Vtx *vertices;
    RaceViewportTrackObjectCandidate *object;
    u32 objectHeadersRomAddress;
    Gfx *displayLists;
    u8 *textureData;
    u8 *levelData;
    LevelRuntimeCandidate *level;
    s16(*textureCoordinates)[2];
    s16(*positionVertices)[3];
    s32 primitiveCombiner;
    LevelTextureCandidate *textures;
    LevelDataRootPrefixCandidate *dataRoot;
    RaceViewportTrackObjectCandidate *objects;
    Gfx *renderState;
    Gfx *cursor;
    Gfx *stateCursor;
    u32 romAddress;
    s32 corner;
    s32 command;
    u8 operand;
    s32 vertexHighByte;
    s32 triangleHighByte;
    s32 firstHighByte;
    s32 secondHighByte;
    s32 positionHighByte;
    u8 coordinateIndex;
    s16 triangleA;
    s16 triangleB;
    u8 red;
    u8 green;
    u8 blue;
    u16 *cachedPalette;

    g_pSharedLevelResource = LoadLzhufResourceIntoHeap(g_dwSharedLevelResourceRomAddress);
    primitiveCombiner = 0;
    if (g_adLevelSecondaryResourceRomAddresses[levelIndex] != 0) {
        g_pLevelSecondaryResource =
            LoadLzhufResourceIntoHeap(g_adLevelSecondaryResourceRomAddresses[levelIndex]);
    }
    romAddress = g_adLevelResourceRomAddresses[levelIndex];
    GetWorkHeapCursor();
    stateCursor = GetWorkHeapCursor();
    renderState = stateCursor;
    g_pLevelInitialTextureState = renderState;
    gDPSetTextureImage(
        stateCursor++, G_IM_FMT_RGBA, G_IM_SIZ_16b, 1, g_abLevelDefaultTexturePixels);
    gDPSetTile(stateCursor++,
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
    gDPLoadSync(stateCursor++);
    gDPLoadBlock(stateCursor++,
                 G_TX_LOADTILE,
                 0,
                 0,
                 LEVEL_DEFAULT_TEXTURE_WIDTH * LEVEL_DEFAULT_TEXTURE_HEIGHT / 4 - 1,
                 CALC_DXT_4b(LEVEL_DEFAULT_TEXTURE_WIDTH));
    gDPPipeSync(stateCursor++);
    gDPSetTile(stateCursor++,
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
    gDPSetTileSize(stateCursor++,
                   LEVEL_DEFAULT_TEXTURE_TILE,
                   0,
                   0,
                   (LEVEL_DEFAULT_TEXTURE_WIDTH - 1) << G_TEXTURE_IMAGE_FRAC,
                   (LEVEL_DEFAULT_TEXTURE_HEIGHT - 1) << G_TEXTURE_IMAGE_FRAC);
    gDPLoadTLUT_pal16(stateCursor++, LEVEL_DEFAULT_PALETTE, g_awLevelDefaultPalette);
    gDPSetCombineMode(stateCursor++, LEVEL_CC_DUAL_TEXTURE, LEVEL_CC_SHADE);
    g_pViewportFirstTextureTileCommand = stateCursor;
    gDPSetTileSize(stateCursor++, G_TX_RENDERTILE, 0, 0, 0, 0);
    gDPSetTileSize(stateCursor++, LEVEL_DEFAULT_TEXTURE_TILE, 0, 0, 0, 0);
    gSPEndDisplayList(stateCursor++);
    g_pViewportSecondTextureTileCommand = stateCursor;
    gDPSetTileSize(stateCursor++, G_TX_RENDERTILE, 0, 0, 0, 0);
    gSPEndDisplayList(stateCursor++);
    AllocateMainResourceArena(((u8 *)stateCursor - (u8 *)renderState) *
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
        textures[index].pixels += (unsigned long)textureData;
        textures[index].palette =
            (u16 *)((unsigned long)textures[index].palette + (unsigned long)textureData);
    }
    levelData = AllocateMainResourceArena(header.levelDataSize);
    DecompressLzhufRomStream(romAddress + header.levelDataOffset, levelData, header.levelDataSize);
    dataRoot = (LevelDataRootPrefixCandidate *)(levelData +
                                                (header.levelRootOffset - header.levelDataOffset));
    textureCoordinates =
        AllocateMainResourceArena(header.textureCoordinateCount * sizeof(*textureCoordinates));
    DecompressLzhufRomStream(romAddress + header.textureCoordinatesOffset,
                             textureCoordinates,
                             header.textureCoordinateCount);
    vertexBatches = AllocateMainResourceArena(header.vertexBatchCount * sizeof(*vertexBatches));
    vertices = AllocateMainResourceArena(
        (header.objectCount * LEVEL_BOUNDING_BOX_VERTEX_COUNT + header.vertexCount) * sizeof(Vtx));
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
        cachedPalette = 0;
        xBounds[0] = objectHeader.minimum[0] - objectHeader.origin[0];
        xBounds[1] = objectHeader.maximum[0] - objectHeader.origin[0];
        yBounds[0] = objectHeader.minimum[1] - objectHeader.origin[1];
        yBounds[1] = objectHeader.maximum[1] - objectHeader.origin[1];
        zBounds[0] = objectHeader.minimum[2] - objectHeader.origin[2];
        zBounds[1] = objectHeader.maximum[2] - objectHeader.origin[2];
        gSPVertex(cursor++, vertices, LEVEL_BOUNDING_BOX_VERTEX_COUNT, 0);
        gSPCullDisplayList(cursor++, 0, LEVEL_BOUNDING_BOX_VERTEX_COUNT);
        for (corner = 0; corner < LEVEL_BOUNDING_BOX_VERTEX_COUNT; ++corner) {
            vertices->v.ob[0] = xBounds[corner & 1];
            vertices->v.ob[1] = yBounds[(corner >> 1) & 1];
            vertices->v.ob[2] = zBounds[(corner >> 2) & 1];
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
                operand = DecodeNextLzhufByte();
                gSPVertex(cursor++, vertices, operand, 0);
                vertexBatches->vertexAddressAndFlags =
                    (u32)(unsigned long)vertices & ~LEVEL_POSITION_BATCH_FLAG;
                vertexBatches->origin[0] = object->origin[0];
                vertexBatches->origin[1] = object->origin[1];
                vertexBatches->origin[2] = object->origin[2];
                ++vertexBatches;
                while (operand != 0) {
                    --operand;
                    vertexHighByte = (u8)DecodeNextLzhufByte();
                    vertexHighByte <<= 8;
                    vertices->v.ob[0] = vertexHighByte | (u8)DecodeNextLzhufByte();
                    vertexHighByte = (u8)DecodeNextLzhufByte();
                    vertexHighByte <<= 8;
                    vertices->v.ob[1] = vertexHighByte | (u8)DecodeNextLzhufByte();
                    vertexHighByte = (u8)DecodeNextLzhufByte();
                    vertexHighByte <<= 8;
                    vertices->v.ob[2] = vertexHighByte | (u8)DecodeNextLzhufByte();
                    vertices->v.flag = 0;
                    coordinateIndex = DecodeNextLzhufByte();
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
                operand = DecodeNextLzhufByte();
                if (cachedPalette != textures[operand].palette) {
                    cachedPalette = textures[operand].palette;
                    if (textures[operand].texelSize == G_IM_SIZ_8b) {
                        gDPLoadTLUT_pal256(cursor++, cachedPalette);
                    } else {
                        gDPLoadTLUT_pal16(cursor++, 0, cachedPalette);
                    }
                }
                if (textures[operand].texelSize == G_IM_SIZ_8b) {
                    if (textures[operand].width * textures[operand].height <=
                        LEVEL_TEXTURE_TMEM_BYTES) {
                        gDPLoadTextureBlock(
                            cursor++,
                            textures[operand].pixels,
                            G_IM_FMT_RGBA,
                            G_IM_SIZ_8b,
                            textures[operand].width,
                            textures[operand].height,
                            0,
                            G_TX_WRAP,
                            G_TX_WRAP,
                            GetTextureDimensionPowerOfTwoExponent(textures[operand].width),
                            GetTextureDimensionPowerOfTwoExponent(textures[operand].height),
                            0,
                            0);
                    }
                } else {
                    if (textures[operand].width * textures[operand].height <=
                        LEVEL_TEXTURE_TMEM_BYTES * 2) {
                        gDPLoadTextureBlock_4b(
                            cursor++,
                            textures[operand].pixels,
                            G_IM_FMT_RGBA,
                            textures[operand].width,
                            textures[operand].height,
                            0,
                            G_TX_WRAP,
                            G_TX_WRAP,
                            GetTextureDimensionPowerOfTwoExponent(textures[operand].width),
                            GetTextureDimensionPowerOfTwoExponent(textures[operand].height),
                            0,
                            0);
                    }
                }
                break;
            case LEVEL_COMMAND_PRIMITIVE_COLOR:
                red = DecodeNextLzhufByte();
                green = DecodeNextLzhufByte();
                blue = DecodeNextLzhufByte();
                gDPSetPrimColor(cursor++, 0, 0, red, green, blue, LEVEL_PRIMITIVE_ALPHA);
                break;
            case LEVEL_COMMAND_TRIANGLE:
                triangleHighByte = (u8)DecodeNextLzhufByte();
                triangleHighByte <<= 8;
                triangleA = triangleHighByte | (u8)DecodeNextLzhufByte();
                gSP1Triangle(
                    cursor++,
                    (triangleA >> LEVEL_TRIANGLE_FIRST_VERTEX_SHIFT) & LEVEL_TRIANGLE_VERTEX_MASK,
                    (triangleA >> LEVEL_TRIANGLE_MIDDLE_VERTEX_SHIFT) & LEVEL_TRIANGLE_VERTEX_MASK,
                    triangleA & LEVEL_TRIANGLE_VERTEX_MASK,
                    0);
                break;
            case LEVEL_COMMAND_TRIANGLE_PAIR:
                firstHighByte = (u8)DecodeNextLzhufByte();
                firstHighByte <<= 8;
                triangleA = firstHighByte | (u8)DecodeNextLzhufByte();
                secondHighByte = (u8)DecodeNextLzhufByte();
                secondHighByte <<= 8;
                triangleB = secondHighByte | (u8)DecodeNextLzhufByte();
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
                gDPSetCombineMode(cursor++, LEVEL_CC_TEXTURE_SHADE, LEVEL_CC_PASS_COMBINED);
                primitiveCombiner = 0;
                break;
            case LEVEL_COMMAND_PRIMITIVE_TEXTURE:
                gDPPipeSync(cursor++);
                gDPSetCombineMode(cursor++, LEVEL_CC_PRIMITIVE_SHADE, LEVEL_CC_PASS_COMBINED);
                primitiveCombiner = 1;
                break;
            case LEVEL_COMMAND_POSITION_VERTICES:
                operand = DecodeNextLzhufByte();
                vertexBatches->vertexAddressAndFlags =
                    (u32)(unsigned long)positionVertices | LEVEL_POSITION_BATCH_FLAG;
                vertexBatches->origin[0] = object->origin[0];
                vertexBatches->origin[1] = object->origin[1];
                vertexBatches->origin[2] = object->origin[2];
                ++vertexBatches;
                while (operand != 0) {
                    positionHighByte = (u8)DecodeNextLzhufByte();
                    positionHighByte <<= 8;
                    (*positionVertices)[0] = positionHighByte | (u8)DecodeNextLzhufByte();
                    positionHighByte = (u8)DecodeNextLzhufByte();
                    positionHighByte <<= 8;
                    (*positionVertices)[1] = positionHighByte | (u8)DecodeNextLzhufByte();
                    positionHighByte = (u8)DecodeNextLzhufByte();
                    positionHighByte <<= 8;
                    (*positionVertices)[2] = positionHighByte | (u8)DecodeNextLzhufByte();
                    ++positionVertices;
                    --operand;
                }
                break;
            case LEVEL_COMMAND_TEXTURE_COORDINATES:
                operand = DecodeNextLzhufByte();
                coordinateIndex = DecodeNextLzhufByte();
                gSPModifyVertex(cursor++,
                                operand,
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
                operand = DecodeNextLzhufByte();
                if (cachedPalette != (u16 *)((u8 *)g_pSharedLevelResource->paletteOffset +
                                             (unsigned long)g_pSharedLevelResource)) {
                    cachedPalette = (u16 *)((u8 *)g_pSharedLevelResource->paletteOffset +
                                            (unsigned long)g_pSharedLevelResource);
                    gDPLoadTLUT_pal256(cursor++, cachedPalette);
                }
                if ((g_pSharedLevelResource->textures + operand)->width *
                        (g_pSharedLevelResource->textures + operand)->height <=
                    LEVEL_TEXTURE_TMEM_BYTES) {
                    gDPLoadTextureBlock(
                        cursor++,
                        (u8 *)(g_pSharedLevelResource->textures + operand)->pixelsOffset +
                            (unsigned long)g_pSharedLevelResource,
                        G_IM_FMT_RGBA,
                        G_IM_SIZ_8b,
                        (g_pSharedLevelResource->textures + operand)->width,
                        (g_pSharedLevelResource->textures + operand)->height,
                        0,
                        G_TX_WRAP,
                        G_TX_WRAP,
                        GetTextureDimensionPowerOfTwoExponent(
                            (g_pSharedLevelResource->textures + operand)->width),
                        GetTextureDimensionPowerOfTwoExponent(
                            (g_pSharedLevelResource->textures + operand)->height),
                        0,
                        0);
                }
                break;
            case LEVEL_COMMAND_SECONDARY_TEXTURE:
                operand = DecodeNextLzhufByte();
                if (cachedPalette != (u16 *)((u8 *)g_pLevelSecondaryResource->paletteOffset +
                                             (unsigned long)g_pLevelSecondaryResource)) {
                    cachedPalette = (u16 *)((u8 *)g_pLevelSecondaryResource->paletteOffset +
                                            (unsigned long)g_pLevelSecondaryResource);
                    gDPLoadTLUT_pal256(cursor++, cachedPalette);
                }
                if ((g_pLevelSecondaryResource->textures + operand)->width *
                        (g_pLevelSecondaryResource->textures + operand)->height <=
                    LEVEL_TEXTURE_TMEM_BYTES) {
                    gDPLoadTextureBlock(
                        cursor++,
                        (u8 *)(g_pLevelSecondaryResource->textures + operand)->pixelsOffset +
                            (unsigned long)g_pLevelSecondaryResource,
                        G_IM_FMT_RGBA,
                        G_IM_SIZ_8b,
                        (g_pLevelSecondaryResource->textures + operand)->width,
                        (g_pLevelSecondaryResource->textures + operand)->height,
                        0,
                        G_TX_WRAP,
                        G_TX_WRAP,
                        GetTextureDimensionPowerOfTwoExponent(
                            (g_pLevelSecondaryResource->textures + operand)->width),
                        GetTextureDimensionPowerOfTwoExponent(
                            (g_pLevelSecondaryResource->textures + operand)->height),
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
