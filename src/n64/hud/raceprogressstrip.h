#ifndef XG1_N64_RACEPROGRESSSTRIP_H
#define XG1_N64_RACEPROGRESSSTRIP_H

/**
 * @file
 * The race progress strip, a scrolling textured band with one marker per racer placed by its
 * path progress relative to the observing racer, and the HUD texture atlas it draws from.
 */

#include "n64/graphics/raceviewportcamera.h"
#include "n64/graphics/texturequad.h"
#include "n64/race/racerphysics.h"
#include "n64/runtime/graphicsmemory.h"

/**
 * Atlas descriptors, strip geometry in pixels, texture coordinates in S10.5 texels, and marker
 * layout of the progress strip.
 */
enum {
    PROGRESS_STRIP_TEXTURE = 27,         /*!< Atlas descriptor of the scrolling strip image. */
    PROGRESS_MARKER_TEXTURE = 26,        /*!< Atlas descriptor of the marker sheet and palette. */
    PROGRESS_STRIP_VERTICES = 12,        /*!< Vertices of the three strip quads. */
    PROGRESS_TEXTURE_MASK = 5,           /*!< Wrap mask of the strip tile, 32 texels. */
    PROGRESS_TEXTURE_SHIFT = 12,         /*!< Coordinate shift code of the strip tile. */
    PROGRESS_TEXTURE_PERIOD_MASK = 2047, /*!< Wrap of the scroll offset in S10.5 units. */
    PROGRESS_TEXTURE_SCROLL_DIVISOR = 4, /*!< Path progress per unit of scroll offset. */
    PROGRESS_STRIP_OUTER_HALF = 80,      /*!< Distance from the centre to the faded ends. */
    PROGRESS_STRIP_INNER_HALF = 64,      /*!< Distance from the centre to the opaque section end. */
    PROGRESS_STRIP_THICKNESS = 8,        /*!< Strip width across its direction. */
    PROGRESS_STRIP_ALPHA = 190,          /*!< Opacity of the strip and of its inner vertices. */
    PROGRESS_TEXTURE_INNER_START = 128,  /*!< Texture coordinate at the start of the inner quad. */
    PROGRESS_TEXTURE_INNER_END = 1152,   /*!< Texture coordinate at the end of the inner quad. */
    PROGRESS_TEXTURE_OUTER_END = 1280,   /*!< Texture coordinate at the far faded end. */
    PROGRESS_TEXTURE_HEIGHT = 1024,      /*!< Texture coordinate across the strip. */
    PROGRESS_ALPHA_MAX = 255,            /*!< Full colour and opacity. */
    PROGRESS_MARKER_SIZE = 8,            /*!< Height of a human-racer marker in pixels. */
    PROGRESS_HUMAN_MARKER_RIGHT = 9,     /*!< Width of a human-racer marker in pixels. */
    PROGRESS_AI_MARKER_SIZE = 7,         /*!< Width and height of an AI-racer marker in pixels. */
    PROGRESS_MARKER_CENTER = 4,          /*!< Quarter-pixel shift that centres a human marker. */
    PROGRESS_AI_TEXTURE_COLUMN = 32,     /*!< Texture offset of the AI marker within its cell. */
    PROGRESS_NO_HIT = -1,                /*!< Last-hit tick of a racer that has not been hit. */
    PROGRESS_MARKER_TEXTURE_STRIDE = 256, /*!< Texture offset between vehicle marker cells. */
    PROGRESS_TEXTURE_STEP = 1024          /*!< Unit texel step of the marker rectangles. */
};
/** Path-progress units in one lap. */
#define PROGRESS_PERIOD 65536.0f
/** Half a lap of path progress, the wrap limit of the relative progress. */
#define PROGRESS_HALF_PERIOD 32768.0f
/** Strip pixels per unit of relative path progress. */
#define PROGRESS_SCALE (400.0 / 65536.0)
/** Farthest visible marker offset, in quarter pixels. */
#define PROGRESS_VISIBLE_HALF 320.0f
/** Farthest fully opaque marker offset, in quarter pixels. */
#define PROGRESS_SOLID_HALF 256.0f
/** Marker opacity per quarter pixel inside the faded ends. */
#define PROGRESS_EDGE_SCALE (1.0f / 64.0f)
/** Quarter pixels subtracted from every marker offset. */
#define PROGRESS_MARKER_OFFSET 12.0f
/** Ticks over which a hit racer's marker returns to full opacity. */
#define PROGRESS_HIT_FADE_TICKS 90.0
/** Opacity fraction per tick since a racer's last hit. */
#define PROGRESS_HIT_FADE_SCALE (1.0 / 90.0)
/** Combiner that modulates the strip texture by the primitive colour and shade alpha. */
#define PROGRESS_CC_STRIP TEXEL0, 0, PRIMITIVE, 0, TEXEL0, 0, SHADE, 0
/** Combiner that blends the marker texture with the primitive colour and environment alpha. */
#define PROGRESS_CC_MARKER TEXEL0, PRIMITIVE, PRIMITIVE_ALPHA, PRIMITIVE, TEXEL0, 0, ENVIRONMENT, 0
/**
 * Write the position, texture coordinates, and alpha of one strip vertex, with zero depth.
 *
 * @param vertex Writable vertex lvalue.
 * @param x Horizontal position in pixels.
 * @param y Vertical position in pixels.
 * @param s Horizontal texture coordinate in S10.5 texels.
 * @param t Vertical texture coordinate in S10.5 texels.
 * @param a Vertex alpha.
 */
#define PROGRESS_VERTEX(vertex, x, y, s, t, a)                                                     \
    {                                                                                              \
        (vertex).v.ob[0] = (x);                                                                    \
        (vertex).v.ob[1] = (y);                                                                    \
        (vertex).v.ob[2] = 0;                                                                      \
        (vertex).v.tc[0] = (s);                                                                    \
        (vertex).v.tc[1] = (t);                                                                    \
        (vertex).v.cn[3] = (a);                                                                    \
    }
/**
 * HUD texture atlas loaded from the compressed race HUD asset during race initialisation.
 *
 * @ghidraAddress USA: 0x80169cac
 */
extern Ci8Texture *g_pRaceHudTextures;
/**
 * Display list that configures texture rendering for the HUD atlas images.
 *
 * @ghidraAddress USA: 0x80109550
 */
extern Gfx g_adRaceHudTextureSetup[];
/**
 * Draw the progress strip and one marker per racer. The strip texture scrolls with the
 * observing racer's path progress. Each marker sits at the other racer's progress relative to
 * the observer, wrapped to half a lap, fades near the strip ends and after a hit, and uses the
 * racer's transparency. Human and AI racers use different marker cells of their vehicle.
 *
 * @param racer Observing racer whose progress centres the strip.
 * @param viewport Unused by the routine.
 * @param camera Unused by the routine.
 * @param x Horizontal centre of a horizontal strip, or its left edge when vertical.
 * @param y Top of a horizontal strip, or its vertical centre when vertical.
 * @param vertical Zero for a horizontal strip; nonzero for a vertical strip.
 * @pre The HUD atlas, the alternate display-list vertex storage, and the display-list cursor are
 * initialised.
 * @ghidraAddress USA: 0x800beb40
 */
void DrawRaceProgressStrip(RacerPhysicsStateCandidate *racer,
                           RaceViewportRectangleCandidate *viewport,
                           RaceViewportCameraCandidate *camera,
                           s32 x,
                           s32 y,
                           s32 vertical);
#endif
