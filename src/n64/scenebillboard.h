#ifndef XG1_SCENEBILLBOARD_H
#define XG1_SCENEBILLBOARD_H

#include "gbi.h"
#include "scene.h"

/** Camera-facing scene allocation with an unfinished interior word. */
typedef struct CameraFacingSceneBillboard CameraFacingSceneBillboard;

/**
 * Verified 60-byte constructor extent, with storage at 0x24 still unfinished.
 * Do not allocate or stride this view until the inherited scene prefix and interior word
 * are fully interpreted. Absence of an identified access does not establish padding.
 */
struct CameraFacingSceneBillboard {
    SceneObject scene;     /*!< Existing update/render callbacks and scene linkage. */
    f32 position[3];       /*!< World-space billboard centre at 0x10. */
    Gfx *displayListStart; /*!< First command of the most recent deferred display list. */
    u32 flags;             /*!< Scene traversal flags; construction sets deferred-list bit zero. */
    u8 unrecovered24[4];   /*!< Unfinished word at 0x24, not inferred padding. */
    f32 scale[3];          /*!< XYZ scale applied before camera orientation, at 0x28. */
    u8 *texture;           /*!< Packed 32 by 32 I4 image; high nibble precedes low nibble. */
    u8 color[4];           /*!< Unsigned eight-bit primitive red, green, blue, and alpha. */
};

/** Two-layer billboard texture layout and static display-list extents. */
enum {
    SCENE_BILLBOARD_TEXTURE_WIDTH = 32,       /*!< Both I4 layers have 32 texels per row. */
    SCENE_BILLBOARD_TEXTURE_HEIGHT = 32,      /*!< Both I4 layers have 32 rows. */
    SCENE_BILLBOARD_TEXTURE_MASK = 5,         /*!< Logarithmic wrap extent for both axes. */
    SCENE_BILLBOARD_TEXTURE_BYTES = 512,      /*!< Packed bytes per 32 by 32 I4 image. */
    SCENE_BILLBOARD_TEXTURE_VARIANTS = 3,     /*!< Selectable primary billboard images. */
    SCENE_BILLBOARD_TEXTURE_VARIANT_BASE = 5, /*!< First placement texture selector. */
    SCENE_BILLBOARD_RECORD_BYTES = 32,        /*!< Serialized placement extent. */
    SCENE_BILLBOARD_OPAQUE_ALPHA = 255,       /*!< Alpha assigned when an object is created. */
    SCENE_BILLBOARD_DETAIL_TILE = 1,          /*!< Render tile for the shared second image. */
    SCENE_BILLBOARD_DETAIL_TMEM = 256,        /*!< Detail origin in eight-byte TMEM words. */
    SCENE_BILLBOARD_DETAIL_LINE = 2,          /*!< Eight-byte words per packed I4 row. */
    SCENE_BILLBOARD_DETAIL_LOAD_LAST = 255,   /*!< Last 16-bit load element for the detail image. */
    SCENE_BILLBOARD_DETAIL_DXT = 1024,        /*!< Fixed-point line advance for the detail load. */
    SCENE_BILLBOARD_SETUP_COMMANDS = 14,      /*!< Material commands including the end marker. */
    SCENE_BILLBOARD_GEOMETRY_COMMANDS = 4     /*!< Quad commands including the end marker. */
};

/** Two-texture billboard material setup with white environment colour.
 * @ghidraAddress USA: 0x8010e2c0
 */
extern Gfx g_adCameraBillboardSetup[SCENE_BILLBOARD_SETUP_COMMANDS];
/** Four-vertex quad list with pipe synchronization, two triangles, and an end marker.
 * @ghidraAddress USA: 0x8010b360
 */
extern Gfx g_adCameraBillboardGeometry[SCENE_BILLBOARD_GEOMETRY_COMMANDS];
/** Shared second 32 by 32 I4 image, loaded into the detail tile on every draw.
 * @ghidraAddress USA: 0x8013fcd8
 */
extern u8 g_abCameraBillboardDetailTexture[SCENE_BILLBOARD_TEXTURE_BYTES];
/** Three primary 32 by 32 I4 billboard images selected by placement texture.
 * @ghidraAddress USA: 0x8013f6d8
 */
extern u8 g_aabCameraBillboardTextures[SCENE_BILLBOARD_TEXTURE_VARIANTS]
                                      [SCENE_BILLBOARD_TEXTURE_BYTES];

/** Initial scale before the placement extent determines billboard size.
 * @ghidraAddress USA: 0x8009f138
 */
extern const f32 g_flCameraBillboardInitialScale;
/** Scale from signed extent length to billboard size.
 * @ghidraAddress USA: 0x8009f140
 */
extern const f64 g_dCameraBillboardExtentScale;

/**
 * Build a camera-facing transform and emit a two-texture deferred billboard list.
 * Always refresh orientation from camera target minus eye and the camera up vector. Apply
 * object XYZ scale before that orientation, then add object position minus camera eye.
 * Pack one scene matrix in the requested bank and advance the matrix count once. Emit material,
 * object RGBA, the object image in tile zero, the shared detail image in tile one, the quad,
 * and an end marker. Only the object display-list pointer changes; there is no frame cache.
 * @param camera Readable eye, target, and up vectors; none of the camera state is written.
 * @param object Writable original allocation with a readable 512-byte packed texture.
 * @param bufferIndex Scene matrix bank in the range zero through SCENE_MATRIX_BANK_COUNT minus one.
 * @pre Alternate display-list storage has room for 19 commands and the matrix pool has a free slot.
 * Positions, scales, and intermediate matrix values permit finite signed fixed-point conversion.
 * Orientation helper fallbacks apply to degenerate direction or up vectors. Input allocations,
 * texture storage, matrix pool, and generated commands do not overlap. Matrix services run.
 * Unfinished inherited scene storage and the word at 0x24 are preserved.
 * @ghidraAddress USA: 0x801019fc
 */
void RenderCameraFacingSceneBillboard(RacerCameraState *camera,
                                      CameraFacingSceneBillboard *object,
                                      s32 bufferIndex);

#endif
