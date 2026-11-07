#include "n64/drafts/turnindicator.h"

#include "n64/drafts/racerai.h"
#include "n64/drafts/weaponprojectile.h"

void DrawTrackTurnDirectionIndicator(RaceViewportCameraCandidate *camera,
                                     RacerPhysicsStateCandidate *racer,
                                     s32 x,
                                     s32 y,
                                     f32 scale) {
    f32 rotation[4][4];
    f32 scaling[4][4];
    ProjectileVector3 point;
    f32 delta[3];
    f32 normal[3];
    TrackPathProbeCandidate lookahead;
    TrackPathProbeCandidate *path;
    TrackPathNodeCandidate *nodes;
    s32 sample, current, next, following, branch;
    f32 distance, remaining, lateral, forward;

    path = &racer->trackProbe.path;
    sample = path->activeSample;
    nodes = g_pLevelRuntime->dataRoot->pathNodes;
    point = *(ProjectileVector3 *)path->sampleDirections[sample];
    CrossProductWithXAxisFallback(point.values, path->sampleLateralDirections[sample], normal);
    NormalizeVectorComponentsUnchecked(&normal[0], &normal[1], &normal[2]);
    point = *(ProjectileVector3 *)path->samplePositions[sample];
    current = path->nodeIndices[sample];
    remaining = TURN_INDICATOR_LOOKAHEAD_DISTANCE;
    next = GetNextTrackPathNode(nodes, current);
    following = GetNextTrackPathNode(nodes, next);
    /* The helper also updates width-limit scratch, unused by the indicator. */
    lookahead.sampleSegmentFractions[0] = path->sampleSegmentFractions[sample];
    branch = 0;
    do {
        if (nodes[next].branchLink == PATH_LINK_END) {
            next = GetNextTrackPathNode(nodes, nodes[current].branchLink);
            following = GetNextTrackPathNode(nodes, next);
        }
        if (nodes[next].branchLink != next) {
            branch = 1;
        }
        RefreshTrackProbeFrameAtSavedFraction(
            &lookahead, &nodes[current], &nodes[next], &nodes[following], 0);
        delta[0] = point.values[0] - lookahead.samplePositions[0][0];
        delta[1] = point.values[1] - lookahead.samplePositions[0][1];
        delta[2] = point.values[2] - lookahead.samplePositions[0][2];
        point = *(ProjectileVector3 *)lookahead.samplePositions[0];
        distance = __builtin_sqrtf(delta[0] * delta[0] + delta[1] * delta[1] + delta[2] * delta[2]);
        remaining -= distance;
        current = next;
        next = following;
        following = GetNextTrackPathNode(nodes, following);
    } while (remaining > 0);
    point = *(ProjectileVector3 *)lookahead.sampleDirections[0];
    distance = DotProduct3(normal, point.values);
    point.values[0] -= normal[0] * distance;
    point.values[1] -= normal[1] * distance;
    point.values[2] -= normal[2] * distance;
    NormalizeVectorComponentsUnchecked(&point.values[0], &point.values[1], &point.values[2]);
    lateral = DotProduct3(
        point.values,
        racer->trackProbe.path.sampleLateralDirections[racer->trackProbe.path.activeSample]);
    forward = DotProduct3(
        point.values, racer->trackProbe.path.sampleDirections[racer->trackProbe.path.activeSample]);
    BuildClockwiseEulerZYXRotationMatrix(
        rotation, TURN_INDICATOR_PITCH, -lateral * TURN_INDICATOR_YAW_SCALE, 0);
    if (branch ||
        ((f64)lateral < TURN_INDICATOR_STRAIGHT_MAXIMUM &&
         (f64)lateral > TURN_INDICATOR_STRAIGHT_MINIMUM) ||
        forward < 0) {
        camera->turnIndicatorOpacity = camera->turnIndicatorOpacity > TURN_INDICATOR_FADE_STEP ?
                                           camera->turnIndicatorOpacity - TURN_INDICATOR_FADE_STEP :
                                           0;
    } else {
        camera->turnIndicatorOpacity =
            camera->turnIndicatorOpacity < TURN_INDICATOR_MAX_OPACITY - TURN_INDICATOR_FADE_STEP ?
                camera->turnIndicatorOpacity + TURN_INDICATOR_FADE_STEP :
                TURN_INDICATOR_MAX_OPACITY;
    }
    if (camera->turnIndicatorOpacity) {
        gSPDisplayList(g_pGraphicsCommandWriteCursor++, g_adTurnIndicatorSetup);
        gDPSetRenderMode(g_pGraphicsCommandWriteCursor++,
                         TURN_INDICATOR_DEPTH_MODE(1),
                         TURN_INDICATOR_OPAQUE_MODE(2));
        gDPSetEnvColor(g_pGraphicsCommandWriteCursor++, 0, 0, 0, camera->turnIndicatorOpacity);
        BuildScaleMatrix4x4(scaling, scale, -scale, scale);
        MultiplyMatrices4x4AliasSafe(rotation, scaling, rotation);
        CopyMatrixWithAddedTranslation(rotation, rotation, x, y, 0);
        PackFloatMatrixToRspFixed(
            rotation, &g_pSceneMatrixBuffer[g_nSceneMatrixCount][g_nViewportMatrixBank]);
        gSPMatrix(g_pGraphicsCommandWriteCursor++,
                  &g_adMenuOrthographicProjection,
                  G_MTX_PROJECTION | G_MTX_LOAD | G_MTX_NOPUSH);
        gSPMatrix(g_pGraphicsCommandWriteCursor++,
                  &g_pSceneMatrixBuffer[g_nSceneMatrixCount++][g_nViewportMatrixBank],
                  G_MTX_MODELVIEW | G_MTX_LOAD | G_MTX_NOPUSH);
        gDPSetPrimColor(g_pGraphicsCommandWriteCursor++,
                        0,
                        0,
                        TURN_INDICATOR_MAX_OPACITY,
                        TURN_INDICATOR_MAX_OPACITY,
                        TURN_INDICATOR_BLUE,
                        TURN_INDICATOR_MAX_OPACITY);
        if (camera->turnIndicatorOpacity != TURN_INDICATOR_MAX_OPACITY) {
            gDPSetRenderMode(g_pGraphicsCommandWriteCursor++,
                             TURN_INDICATOR_FADE_MODE(1),
                             TURN_INDICATOR_FADE_MODE(2));
        } else {
            gDPSetRenderMode(g_pGraphicsCommandWriteCursor++,
                             TURN_INDICATOR_OPAQUE_MODE(1),
                             TURN_INDICATOR_OPAQUE_MODE(2));
        }
        gSPDisplayList(g_pGraphicsCommandWriteCursor++, g_adTurnIndicatorModel);
    }
}
