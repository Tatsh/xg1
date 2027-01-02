#ifndef XG1_N64_DIRECTIONALQUAD_H
#define XG1_N64_DIRECTIONALQUAD_H

/**
 * @file
 * The scene object that draws a two-texture quad oriented by a direction or a camera, and its
 * static display list and vertices.
 */

#include "n64/graphics/matrix.h"
#include "n64/graphics/raceviewportcamera.h"
#include "n64/results/presentation.h"

/** Fixed texture layout and temporary fog range used by the procedural quad. */
enum {
    DIRECTIONAL_QUAD_WIDTH = 32,      /*!< Texture width in texels for both layers. */
    DIRECTIONAL_QUAD_HEIGHT = 48,     /*!< Texture height in texels for both layers. */
    DIRECTIONAL_QUAD_MASK_S = 5,      /*!< Logarithmic S wrap extent. */
    DIRECTIONAL_QUAD_MASK_T = 6,      /*!< Logarithmic T wrap extent, larger than texture height. */
    DIRECTIONAL_QUAD_DETAIL_TILE = 1, /*!< Tile for the I4 layer. */
    DIRECTIONAL_QUAD_DETAIL_TMEM = 384,      /*!< I4 layer origin in eight-byte TMEM words. */
    DIRECTIONAL_QUAD_DETAIL_LINE = 2,        /*!< Eight-byte words per row of the I4 layer. */
    DIRECTIONAL_QUAD_DETAIL_LOAD_LAST = 383, /*!< Last 16-bit load element for the I4 layer. */
    DIRECTIONAL_QUAD_DETAIL_DXT = 1024,      /*!< Fixed-point line advance for the I4 block load. */
    DIRECTIONAL_QUAD_FOG_NEAR = 990,         /*!< Temporary normalised fog onset. */
    DIRECTIONAL_QUAD_FOG_FAR = 1000,         /*!< Normalised far fog position. */
    DIRECTIONAL_QUAD_ALPHA = 255,            /*!< Fixed primitive alpha; only object RGB is read. */
    DIRECTIONAL_QUAD_VERTICES = 4            /*!< Number of static quad vertices. */
};

/** Detached coordinate correction applied about Y, X, and Z, in degrees. */
#define DIRECTIONAL_QUAD_ROTATION 90.0f

/** Full 148-byte allocation, with two explicitly unfinished interior words. */
typedef struct {
    RenderableSceneObjectCandidate renderable; /*!< Scene callbacks, position, and deferred list. */
    u8 unrecoveredBeforeMatrix[4]; /*!< Storage at 0x24 not interpreted by verified accesses. */
    f32 scaleMatrix[4][4]; /*!< Cached scale matrix at 0x28, refreshed once per render frame. */
    u8 unrecoveredBeforeScale[4]; /*!< Storage at 0x68 not interpreted by verified accesses. */
    f32 scale[3];                 /*!< XYZ scale applied before orientation. */
    f32 direction[3];             /*!< Detached forward direction or attached up vector. */
    u16 *colorTexture;            /*!< RGBA16 image with 32 by 48 texels. */
    u8 *detailTexture;            /*!< I4 image with 32 by 48 texels, packed high nibble first. */
    u8 color[3];           /*!< Primitive RGB; natural alignment precedes the frame counter. */
    u32 cachedRenderFrame; /*!< Scale-cache frame, initialised to current frame minus one. */
} DirectionalTexturedSceneQuad;

/**
 * Fourteen-command material setup for the two-texture quad.
 * @ghidraAddress USA: 0x80107188
 */
extern Gfx g_adDirectionalQuadSetup[14];
/**
 * Four static vertices used by both textured triangles.
 * @ghidraAddress USA: 0x801071f8
 */
extern Vtx g_adDirectionalQuadVertices[DIRECTIONAL_QUAD_VERTICES];

/**
 * Generate a deferred, two-texture quad list with one camera-relative scene matrix.
 * The scale matrix refreshes only when the render-frame counter changes. Detached mode
 * applies three 90-degree corrections, then uses object direction and camera-relative
 * position as orientation inputs. Attached mode uses horizontal camera-relative position
 * as direction and object direction as up. Temporary fog uses 990..1000; final commands
 * restore camera fog onset and terminate the alternate list. Main-list storage is unchanged.
 * @param camera Readable full camera with finite eye coordinates and fog onset other than 1000.
 * @param sceneObject Writable 148-byte quad allocation with valid textures and cached scale state.
 * @param bufferIndex Scene matrix bank, zero or one.
 * @pre Alternate storage has room for 22 commands, and the scene matrix pool has one free pair.
 * Orientation inputs are nondegenerate. Scales, positions, and intermediate matrix entries
 * permit finite fixed-point conversion. Fog arithmetic fits signed 32 bits. Unfinished
 * interior words are preserved and do not establish padding or complete reconstruction.
 * @ghidraAddress USA: 0x800b1990
 */
void RenderDirectionalTexturedSceneQuad(RaceViewportCameraCandidate *camera,
                                        SceneObject *sceneObject,
                                        s32 bufferIndex);

#endif
