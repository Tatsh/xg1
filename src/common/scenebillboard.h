#ifndef XG1_SCENEBILLBOARD_H
#define XG1_SCENEBILLBOARD_H

#include "gbi.h"
#include "scene.h"

typedef struct CameraFacingSceneBillboard CameraFacingSceneBillboard;

/* The 60-byte allocation is proven; storage at +0x24 remains unfinished. */
struct CameraFacingSceneBillboard {
    SceneObject scene;
    f32 position[3];
    Gfx *displayListStart;
    u32 flags;
    u8 unrecovered24[4]; /* +0x24; no padding claim. */
    f32 scale[3];
    u8 *texture;
    u8 color[4];
};

#endif
