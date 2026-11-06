#ifndef XG1_RACEWORKER_DRAFT_TYPES_H
#define XG1_RACEWORKER_DRAFT_TYPES_H

#include "gbi.h"
#include "io.h"
#include "scene.h"

/* Field recovery is partial; the constructor's 0x3c allocation establishes the extent. */
struct CameraFacingSceneBillboard {
    SceneObject scene;
    f32 position[3];
    Gfx *displayListStart;
    u32 flags;
    u8 unrecovered24[4]; /* +0x24; no padding claim */
    f32 scale[3];
    u8 *texture;
    u8 color[4];
};

/* The scheduler and allocation establish this stride; task fields remain unfinished. */
typedef struct {
    u8 unrecoveredHeader[16];  /* +0x00 */
    OSTask task;               /* +0x10 */
    u8 unrecoveredTaskLink[8]; /* +0x50 */
    Gfx commands[8625];        /* +0x58 */
    u8 renderScratch[0xc5c8];  /* +0x10de0; shared command and vertex arena */
    u16 *framebuffer;
    u8 unrecoveredTaskTail[4]; /* +0x1d3ac; no padding claim */
} RaceWorkerGraphicsFrameCandidate;

#endif
