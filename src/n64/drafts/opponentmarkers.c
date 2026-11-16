#include "n64/drafts/opponentmarkers.h"

void DrawOffscreenOpponentMarkers(RacerPhysicsStateCandidate *racer,
                                  RaceViewportRectangleCandidate *viewport,
                                  RaceViewportCameraCandidate *camera,
                                  s32 mode) {
    f32 forward[3];
    f32 up[3];
    f32 rightDirection[3];
    f32 direction[3];
    f32 left, right, top, bottom;
    f32 centerX, centerY;
    f32 horizontal, vertical;
    f32 denominator;
    f32 topIntersection, bottomIntersection, leftIntersection, rightIntersection;
    f32 parameter, horizontalParameter, verticalParameter;
    f32 x, y;
    s32 centerPixelX, centerPixelY;
    s32 alpha;
    s32 value;
    Ci8Texture *texture;
    RacerPhysicsStateCandidate *other;

    value = viewport->left;
    if (value < OPPONENT_MARKER_LEFT) {
        value = OPPONENT_MARKER_LEFT;
    }
    left = value;
    value = viewport->left + viewport->width;
    if (value > OPPONENT_MARKER_RIGHT) {
        value = OPPONENT_MARKER_RIGHT;
    }
    right = value;
    value = viewport->top;
    if (value < OPPONENT_MARKER_TOP) {
        value = OPPONENT_MARKER_TOP;
    }
    top = value;
    value = viewport->top + viewport->height;
    if (value > OPPONENT_MARKER_BOTTOM) {
        value = OPPONENT_MARKER_BOTTOM;
    }
    bottom = value;
    forward[0] = camera->view.targetPosition[0] - camera->view.eyePosition[0];
    forward[1] = camera->view.targetPosition[1] - camera->view.eyePosition[1];
    forward[2] = camera->view.targetPosition[2] - camera->view.eyePosition[2];
    up[0] = camera->view.upVector[0];
    up[1] = camera->view.upVector[1];
    up[2] = camera->view.upVector[2];
    centerX = (left + right) * OPPONENT_MARKER_HALF;
    centerY = (top + bottom) * OPPONENT_MARKER_HALF;
    value = 0;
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
    if (g_nCollisionRacerLimit <= 0) {
        return;
    }
    centerPixelX = centerX;
    centerPixelY = centerY;
    do {
        if (value == racer->soundRacerIndex) {
            continue;
        }
        other = &g_adRacerPhysicsStates[value];
        if (other->transparency != 0) {
            continue;
        }
        alpha = OPPONENT_MARKER_MAX_ALPHA - (camera->racerLabelOpacity[value] * 3) / 2;
        if (alpha <= 0) {
            continue;
        }
        direction[0] = other->position[0] - camera->view.eyePosition[0];
        direction[1] = other->position[1] - camera->view.eyePosition[1];
        direction[2] = other->position[2] - camera->view.eyePosition[2];
        NormalizeVectorComponentsUnchecked(&direction[0], &direction[1], &direction[2]);
        horizontal = DotProduct3(direction, rightDirection);
        vertical = -DotProduct3(direction, forward);

        denominator = -(((centerY + vertical) - centerY) * (right - left));
        if (__builtin_fabsf(denominator) < OPPONENT_MARKER_INTERSECTION_EPSILON) {
            parameter = OPPONENT_MARKER_NO_INTERSECTION;
        } else {
            parameter = (centerY - top) * (right - left) / denominator;
            if (parameter <= 0.0f) {
                parameter = OPPONENT_MARKER_NO_INTERSECTION;
            }
        }
        topIntersection = parameter;
        denominator = -(((centerY + vertical) - centerY) * (right - left));
        if (__builtin_fabsf(denominator) < OPPONENT_MARKER_INTERSECTION_EPSILON) {
            parameter = OPPONENT_MARKER_NO_INTERSECTION;
        } else {
            parameter = (centerY - bottom) * (right - left) / denominator;
            if (parameter <= 0.0f) {
                parameter = OPPONENT_MARKER_NO_INTERSECTION;
            }
        }
        bottomIntersection = parameter;
        denominator = ((centerX + horizontal) - centerX) * (bottom - top);
        if (__builtin_fabsf(denominator) < OPPONENT_MARKER_INTERSECTION_EPSILON) {
            parameter = OPPONENT_MARKER_NO_INTERSECTION;
        } else {
            parameter = -((centerX - left) * (bottom - top)) / denominator;
            if (parameter <= 0.0f) {
                parameter = OPPONENT_MARKER_NO_INTERSECTION;
            }
        }
        leftIntersection = parameter;
        denominator = ((centerX + horizontal) - centerX) * (bottom - top);
        if (__builtin_fabsf(denominator) < OPPONENT_MARKER_INTERSECTION_EPSILON) {
            parameter = OPPONENT_MARKER_NO_INTERSECTION;
        } else {
            parameter = -((centerX - right) * (bottom - top)) / denominator;
            if (parameter <= 0.0f) {
                parameter = OPPONENT_MARKER_NO_INTERSECTION;
            }
        }
        rightIntersection = parameter;
        horizontalParameter = OPPONENT_MARKER_MIN(leftIntersection, rightIntersection);
        verticalParameter = OPPONENT_MARKER_MIN(topIntersection, bottomIntersection);
        parameter = OPPONENT_MARKER_MIN(verticalParameter, horizontalParameter);
        x = (f64)(horizontal * parameter) * OPPONENT_MARKER_INSET_SCALE + (f64)centerX;
        y = (f64)(vertical * parameter) * OPPONENT_MARKER_INSET_SCALE + (f64)centerY;
        gDPSetPrimColor(g_pGraphicsCommandWriteCursor++, 0, 0, 255, 255, 0, alpha);
        texture =
            &g_pRaceHudTextures[mode ? OPPONENT_MARKER_ALTERNATE_TEXTURE : OPPONENT_MARKER_TEXTURE];
        gDPLoadTLUT_pal256(g_pGraphicsCommandWriteCursor++, texture->data + texture->paletteOffset);
        DrawCi8TextureOrientedQuad(texture, (s32)x, (s32)y, 0, 0, 0, centerPixelX, centerPixelY);
    } while (++value < g_nCollisionRacerLimit);
}
