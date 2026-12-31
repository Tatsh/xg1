#include "n64/scene/lensflareproject.h"

#include "common/vector.h"

#define LENS_FLARE_GHOST_RANGE_SCALE 1.5
#define LENS_FLARE_HALO_RANGE_SCALE 8.0
#define LENS_FLARE_PROJECTED_MINIMUM (-1.1)
#define LENS_FLARE_PROJECTED_MAXIMUM 1.1
#define LENS_FLARE_PROJECTED_MINIMUM_DEPTH (-0.5)
#define LENS_FLARE_WORLD_UP 1.0f
#define LENS_FLARE_DISTANCE_FADE_ONE 1.0

void ProjectLensFlareSourceForView(RaceViewportCameraCandidate *camera,
                                   LensFlareSource *source,
                                   s32 matrixBank) {
    f32 relative[3];
    f32 forward[3];
    f32 toCamera[3];
    f32 matrix[4][4];
    f32 range;
    f32 distanceSquared;
    s32 slot;
    /* GCC uses the incoming pointer for position reads and saves the alias across calls. */
    LensFlareSource *flare = source;

    slot = 0;
    if (camera->racer) {
        slot = camera->racer->soundRacerIndex;
    }
    if (source->kind) {
        range = (f32)camera->farClipDistance * LENS_FLARE_HALO_RANGE_SCALE;
    } else {
        range = (f32)camera->farClipDistance * LENS_FLARE_GHOST_RANGE_SCALE;
    }
    forward[0] = camera->view.targetPosition[0] - camera->view.eyePosition[0];
    forward[1] = camera->view.targetPosition[1] - camera->view.eyePosition[1];
    forward[2] = camera->view.targetPosition[2] - camera->view.eyePosition[2];
    relative[0] = source->renderable.position[0] - camera->view.eyePosition[0];
    relative[1] = source->renderable.position[1] - camera->view.eyePosition[1];
    relative[2] = source->renderable.position[2] - camera->view.eyePosition[2];
    distanceSquared =
        relative[0] * relative[0] + relative[1] * relative[1] + relative[2] * relative[2];
    toCamera[0] = -relative[0];
    toCamera[1] = -relative[1];
    toCamera[2] = -relative[2];
    if (range * range <= distanceSquared || DotProduct3(toCamera, forward) >= 0.0) {
        flare->views[slot].projectedVisible = 0;
        return;
    }
    UnpackRspFixedMatrixToFloat((const u32 *)&camera->projectedView[matrixBank], matrix);
    ProjectPointWithGuardedHomogeneousDivide(matrix, relative, relative);
    if (relative[0] < LENS_FLARE_PROJECTED_MINIMUM || LENS_FLARE_PROJECTED_MAXIMUM < relative[0] ||
        relative[1] < LENS_FLARE_PROJECTED_MINIMUM || LENS_FLARE_PROJECTED_MAXIMUM < relative[1] ||
        relative[2] < LENS_FLARE_PROJECTED_MINIMUM_DEPTH) {
        flare->views[slot].projectedVisible = 0;
        return;
    }
    flare->views[slot].projectedVisible = 1;
    flare->views[slot].projected[0] = relative[0];
    flare->views[slot].projected[1] = relative[1];
    flare->views[slot].projected[2] = relative[2];
    if (flare->kind) {
        flare->views[slot].up[0] = 0;
        flare->views[slot].up[1] = LENS_FLARE_WORLD_UP;
        flare->views[slot].up[2] = 0;
        TransformPointByAffineMatrix(matrix, flare->views[slot].up, flare->views[slot].up);
        flare->views[slot].up[1] = -flare->views[slot].up[1];
    }
    flare->views[slot].distanceFade =
        LENS_FLARE_DISTANCE_FADE_ONE - __builtin_sqrtf(distanceSquared) / range;
}
