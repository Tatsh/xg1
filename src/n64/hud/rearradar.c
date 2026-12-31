#include "n64/hud/rearradar.h"

#define XG1_PALETTED_TEXTURE_ORIENTED_QUAD_DEFINITION extern __inline__
#include "n64/graphics/texturequad.c"
#undef XG1_PALETTED_TEXTURE_ORIENTED_QUAD_DEFINITION

void DrawRearRacerRadar(RacerPhysicsStateCandidate *racer,
                        RaceViewportRectangleCandidate *viewport,
                        RaceViewportCameraCandidate *camera,
                        f32 x,
                        f32 y,
                        s32 halfWidth,
                        s32 textureIndex) {
    f32 view[4][4];
    f32 origin[3];
    f32 projected[3];
    RacerPhysicsStateCandidate *other;
    s32 i;
    s32 index;
    f32 visibility;
    f32 depth;
    f32 distance;
    f32 dx;
    f32 dy;
    f32 dz;
    f32 alpha;
    f32 horizontal;
    f32 angle;
    f32 red;
    f32 green;
    f32 blue;
    f32 launchFade;

    (void)viewport;
    visibility = (g_nSimulationTick - REAR_RADAR_START_TICK) / REAR_RADAR_FADE_TICKS;
    if (visibility > REAR_RADAR_MAXIMUM_VISIBILITY) {
        visibility = REAR_RADAR_MAXIMUM_VISIBILITY;
    }
    if (visibility < 0.0f) {
        visibility = 0.0f;
    }
    gSPDisplayList(g_pGraphicsCommandWriteCursor++, g_adRaceHudTextureSetup);
    gDPSetRenderMode(g_pGraphicsCommandWriteCursor++, G_RM_CLD_SURF, G_RM_CLD_SURF2);
    gSPTexture(g_pGraphicsCommandWriteCursor++,
               REAR_RADAR_TEXTURE_SCALE,
               REAR_RADAR_TEXTURE_SCALE,
               0,
               G_TX_RENDERTILE,
               G_ON);
    guLookAtF(view,
              camera->view.eyePosition[0],
              camera->view.eyePosition[1],
              camera->view.eyePosition[2],
              camera->view.targetPosition[0],
              camera->view.targetPosition[1],
              camera->view.targetPosition[2],
              camera->view.upVector[0],
              camera->view.upVector[1],
              camera->view.upVector[2]);
    guMtxXFMF(view,
              racer->position[0],
              racer->position[1],
              racer->position[2],
              &origin[0],
              &origin[1],
              &origin[2]);
    i = g_nCollisionRacerLimit;
    do {
        i--;
        index = g_anLapProgressRacerOrder[(racer->trackProbe.lapProgressOrderIndex + i) %
                                          g_nCollisionRacerLimit];
        if (g_adRacerPhysicsStates[index].transparency != 0) {
            continue;
        }
        other = &g_adRacerPhysicsStates[index];
        guMtxXFMF(view,
                  other->position[0],
                  other->position[1],
                  other->position[2],
                  &projected[0],
                  &projected[1],
                  &projected[2]);
        if (projected[2] > REAR_RADAR_RANGE) {
            break;
        }
        depth = projected[2] - origin[2];
        if (depth <= 0.0f) {
            continue;
        }
        dx = other->position[0] - racer->position[0];
        dy = other->position[1] - racer->position[1];
        dz = other->position[2] - racer->position[2];
        distance = __builtin_sqrtf(dx * dx + dy * dy + dz * dz);
        horizontal = projected[0] - origin[0];
        if (distance > REAR_RADAR_RANGE) {
            break;
        }
        horizontal -= origin[2] * (horizontal / depth);
        horizontal *= REAR_RADAR_HORIZONTAL_SCALE;
        angle = 0.0f;
        if (horizontal < -halfWidth) {
            angle = (f64)(horizontal - -halfWidth) * REAR_RADAR_EDGE_ANGLE_SCALE;
            if (angle < REAR_RADAR_MINIMUM_ANGLE) {
                angle = REAR_RADAR_MINIMUM_ANGLE;
            }
            horizontal = -halfWidth;
        }
        if (horizontal > halfWidth) {
            angle = (f64)(horizontal - halfWidth) * REAR_RADAR_EDGE_ANGLE_SCALE;
            if (angle > REAR_RADAR_MAXIMUM_ANGLE) {
                angle = REAR_RADAR_MAXIMUM_ANGLE;
            }
            horizontal = halfWidth;
        }
        alpha = REAR_RADAR_RANGE - distance;
        alpha = (f64)alpha * REAR_RADAR_DISTANCE_ALPHA_SCALE;
        red = alpha + alpha - REAR_RADAR_COLOR_MAXIMUM;
        if (red < 0.0f) {
            red = 0.0f;
        }
        green = REAR_RADAR_COLOR_MAXIMUM - red;
        blue = 0.0f;
        if (other->lastProjectileLaunchTick != REAR_RADAR_NO_LAUNCH &&
            (f64)(g_nSimulationTick - other->lastProjectileLaunchTick) < REAR_RADAR_LAUNCH_TICKS) {
            launchFade =
                REAR_RADAR_LAUNCH_MAXIMUM -
                (f32)(g_nSimulationTick - other->lastProjectileLaunchTick) * REAR_RADAR_LAUNCH_FADE;
            alpha += (REAR_RADAR_COLOR_MAXIMUM - alpha) * launchFade;
            red += green * launchFade;
            green += (REAR_RADAR_COLOR_MAXIMUM - green) * launchFade;
            blue = launchFade * REAR_RADAR_COLOR_MAXIMUM;
        }
        alpha *= visibility;
        gDPSetPrimColor(g_pGraphicsCommandWriteCursor++, 0, 0, red, green, blue, alpha);
        DrawPalettedTextureOrientedQuad(&g_pRaceHudTextures[textureIndex],
                                        (s32)(horizontal + x),
                                        (s32)(y - REAR_RADAR_TEXTURE_ORIGIN_FLOAT),
                                        -angle,
                                        0,
                                        REAR_RADAR_TEXTURE_ORIGIN,
                                        REAR_RADAR_DEFAULT_EXTENT,
                                        REAR_RADAR_DEFAULT_EXTENT);
    } while (i > 0);
}
