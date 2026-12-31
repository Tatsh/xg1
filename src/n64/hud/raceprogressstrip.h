#ifndef XG1_N64_RACEPROGRESSSTRIP_H
#define XG1_N64_RACEPROGRESSSTRIP_H
#include "n64/graphics/raceviewportcamera.h"
#include "n64/graphics/texturequad.h"
#include "n64/race/racerphysics.h"
#include "n64/runtime/graphicsmemory.h"

enum {
    PROGRESS_STRIP_TEXTURE = 27,
    PROGRESS_MARKER_TEXTURE = 26,
    PROGRESS_STRIP_VERTICES = 12,
    PROGRESS_TEXTURE_MASK = 5,
    PROGRESS_TEXTURE_SHIFT = 12,
    PROGRESS_TEXTURE_PERIOD_MASK = 2047,
    PROGRESS_TEXTURE_SCROLL_DIVISOR = 4,
    PROGRESS_STRIP_OUTER_HALF = 80,
    PROGRESS_STRIP_INNER_HALF = 64,
    PROGRESS_STRIP_THICKNESS = 8,
    PROGRESS_STRIP_ALPHA = 190,
    PROGRESS_TEXTURE_INNER_START = 128,
    PROGRESS_TEXTURE_INNER_END = 1152,
    PROGRESS_TEXTURE_OUTER_END = 1280,
    PROGRESS_TEXTURE_HEIGHT = 1024,
    PROGRESS_ALPHA_MAX = 255,
    PROGRESS_MARKER_SIZE = 8,
    PROGRESS_HUMAN_MARKER_RIGHT = 9,
    PROGRESS_AI_MARKER_SIZE = 7,
    PROGRESS_MARKER_CENTER = 4,
    PROGRESS_AI_TEXTURE_COLUMN = 32,
    PROGRESS_NO_HIT = -1,
    PROGRESS_MARKER_TEXTURE_STRIDE = 256,
    PROGRESS_TEXTURE_STEP = 1024
};
#define PROGRESS_PERIOD 65536.0f
#define PROGRESS_HALF_PERIOD 32768.0f
#define PROGRESS_SCALE (400.0 / 65536.0)
#define PROGRESS_VISIBLE_HALF 320.0f
#define PROGRESS_SOLID_HALF 256.0f
#define PROGRESS_EDGE_SCALE (1.0f / 64.0f)
#define PROGRESS_MARKER_OFFSET 12.0f
#define PROGRESS_HIT_FADE_TICKS 90.0
#define PROGRESS_HIT_FADE_SCALE (1.0 / 90.0)
#define PROGRESS_CC_STRIP TEXEL0, 0, PRIMITIVE, 0, TEXEL0, 0, SHADE, 0
#define PROGRESS_CC_MARKER TEXEL0, PRIMITIVE, PRIMITIVE_ALPHA, PRIMITIVE, TEXEL0, 0, ENVIRONMENT, 0
#define PROGRESS_VERTEX(vertex, x, y, s, t, a)                                                     \
    {                                                                                              \
        (vertex).v.ob[0] = (x);                                                                    \
        (vertex).v.ob[1] = (y);                                                                    \
        (vertex).v.ob[2] = 0;                                                                      \
        (vertex).v.tc[0] = (s);                                                                    \
        (vertex).v.tc[1] = (t);                                                                    \
        (vertex).v.cn[3] = (a);                                                                    \
    }
/** @ghidraAddress USA: 0x80169cac */
extern Ci8Texture *g_pRaceHudTextures;
/** @ghidraAddress USA: 0x80109550 */
extern Gfx g_adRaceHudTextureSetup[];
/** @ghidraAddress USA: 0x800beb40 */
void DrawRaceProgressStrip(RacerPhysicsStateCandidate *racer,
                           RaceViewportRectangleCandidate *viewport,
                           RaceViewportCameraCandidate *camera,
                           s32 x,
                           s32 y,
                           s32 vertical);
#endif
