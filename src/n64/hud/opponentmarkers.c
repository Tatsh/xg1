#include "n64/hud/opponentmarkers.h"

#define XG1_PALETTED_TEXTURE_ORIENTED_QUAD_DEFINITION extern __inline__
#include "n64/graphics/texturequad.c"
#undef XG1_PALETTED_TEXTURE_ORIENTED_QUAD_DEFINITION

static __inline__ f32
IntersectMarkerRayWithEdge(f32 x1, f32 y1, f32 x2, f32 y2, f32 x3, f32 y3, f32 x4, f32 y4) {
    f32 denominator;

    denominator = (x2 - x1) * (y4 - y3) - (y2 - y1) * (x4 - x3);
    if (__builtin_fabsf(denominator) < OPPONENT_MARKER_INTERSECTION_EPSILON) {
        return OPPONENT_MARKER_NO_INTERSECTION;
    }
    denominator = ((y1 - y3) * (x4 - x3) - (x1 - x3) * (y4 - y3)) / denominator;
    if (denominator <= 0.0f) {
        return OPPONENT_MARKER_NO_INTERSECTION;
    }
    return denominator;
}

void DrawOffscreenOpponentMarkers(RacerPhysicsStateCandidate *racer,
                                  RaceViewportRectangleCandidate *viewport,
                                  RaceViewportCameraCandidate *camera,
                                  s32 mode) {
    f32 forward[3];
    f32 up[3];
    f32 rightDirection[3];
    f32 direction[3];
    f32 left;
    f32 right;
    f32 top;
    f32 bottom;
    f32 centerX;
    f32 centerY;
    f32 topIntersection;
    f32 bottomIntersection;
    f32 leftIntersection;
    f32 rightIntersection;
    f32 parameter;
    f32 horizontalParameter;
    f32 x;
    f32 y;
    s32 alpha;
    s32 minimum;
    s32 maximum;
    s32 i;
    Ci8Texture *texture;
    RacerPhysicsStateCandidate *other;

    minimum = viewport->left;
    if (minimum < OPPONENT_MARKER_LEFT) {
        minimum = OPPONENT_MARKER_LEFT;
    }
    left = minimum;
    maximum = viewport->left + viewport->width;
    if (maximum > OPPONENT_MARKER_RIGHT) {
        maximum = OPPONENT_MARKER_RIGHT;
    }
    right = maximum;
    minimum = viewport->top;
    if (minimum < OPPONENT_MARKER_TOP) {
        minimum = OPPONENT_MARKER_TOP;
    }
    top = minimum;
    maximum = viewport->top + viewport->height;
    if (maximum > OPPONENT_MARKER_BOTTOM) {
        maximum = OPPONENT_MARKER_BOTTOM;
    }
    bottom = maximum;
    forward[0] = camera->view.targetPosition[0] - camera->view.eyePosition[0];
    forward[1] = camera->view.targetPosition[1] - camera->view.eyePosition[1];
    forward[2] = camera->view.targetPosition[2] - camera->view.eyePosition[2];
    centerX = (left + right) * OPPONENT_MARKER_HALF;
    centerY = (top + bottom) * OPPONENT_MARKER_HALF;
    up[0] = camera->view.upVector[0];
    up[1] = camera->view.upVector[1];
    up[2] = camera->view.upVector[2];
    NormalizeVectorComponentsUnchecked(&forward[0], &forward[1], &forward[2]);
    CrossProductWithXAxisFallback(forward, up, rightDirection);
    gSPDisplayList(g_pGraphicsCommandWriteCursor++, g_adRaceHudTextureSetup);
    gDPSetRenderMode(g_pGraphicsCommandWriteCursor++, G_RM_CLD_SURF, G_RM_NOOP2);
    gSPTexture(g_pGraphicsCommandWriteCursor++,
               OPPONENT_MARKER_TEXTURE_SCALE,
               OPPONENT_MARKER_TEXTURE_SCALE,
               0,
               G_TX_RENDERTILE,
               G_ON);
    for (i = 0; i < g_nCollisionRacerLimit; i++) {
        if (i == racer->soundRacerIndex) {
            continue;
        }
        if (g_adRacerPhysicsStates[i].transparency != 0) {
            continue;
        }
        other = &g_adRacerPhysicsStates[i];
        alpha = OPPONENT_MARKER_MAX_ALPHA - (camera->racerLabelOpacity[i] * 3) / 2;
        if (alpha <= 0) {
            continue;
        }
        direction[0] = other->position[0] - camera->view.eyePosition[0];
        direction[1] = other->position[1] - camera->view.eyePosition[1];
        direction[2] = other->position[2] - camera->view.eyePosition[2];
        NormalizeVectorComponentsUnchecked(&direction[0], &direction[1], &direction[2]);
        x = DotProduct3(direction, rightDirection);
        y = -DotProduct3(direction, forward);

        topIntersection = IntersectMarkerRayWithEdge(
            centerX, centerY, centerX + x, centerY + y, left, top, right, top);
        bottomIntersection = IntersectMarkerRayWithEdge(
            centerX, centerY, centerX + x, centerY + y, left, bottom, right, bottom);
        leftIntersection = IntersectMarkerRayWithEdge(
            centerX, centerY, centerX + x, centerY + y, left, top, left, bottom);
        rightIntersection = IntersectMarkerRayWithEdge(
            centerX, centerY, centerX + x, centerY + y, right, top, right, bottom);
        horizontalParameter = OPPONENT_MARKER_MIN(leftIntersection, rightIntersection);
        parameter = OPPONENT_MARKER_MIN(topIntersection, bottomIntersection);
        parameter = OPPONENT_MARKER_MIN(parameter, horizontalParameter);
        x = (f64)centerX + (f64)(x * parameter) * OPPONENT_MARKER_INSET_SCALE;
        y = (f64)centerY + (f64)(y * parameter) * OPPONENT_MARKER_INSET_SCALE;
        gDPSetPrimColor(g_pGraphicsCommandWriteCursor++, 0, 0, 255, 255, 0, alpha);
        texture =
            &g_pRaceHudTextures[mode ? OPPONENT_MARKER_ALTERNATE_TEXTURE : OPPONENT_MARKER_TEXTURE];
        DrawPalettedTextureOrientedQuad(
            texture, (s32)x, (s32)y, 0, 0, 0, (s32)centerX, (s32)centerY);
    }
}
