#include "common/memory.h"
#include "n64/results/presentation.h"
#include "n64/scene/sceneallocation.h"
#include "n64/scene/sceneobjectload.h"
#include "n64/track/portalgrid.h"
#include "n64/track/portalnormals.h"
#include "n64/track/recoveryportal.h"

enum { PORTAL_MEMBRANE_SCENE_UNCULLED = 8, PORTAL_MEMBRANE_UNRENDERED_FRAME_OFFSET = 1 };

s32 CreateSharedPortalMembraneSimulation(void) {
    PortalMembraneSimulation *simulation;

    simulation = AllocateSceneObject(sizeof(*simulation));
    if (!simulation) {
        return -1;
    }
    simulation->renderFlags = PORTAL_MEMBRANE_SCENE_UNCULLED;
    simulation->scene.update = (SceneObjectUpdate *)UpdatePortalMembraneWaves;
    simulation->scene.render = (SceneObjectRender *)UpdatePortalMembraneVertexNormals;

    simulation->vertices[0] = AllocateMainResourceArena(PORTAL_WAVE_SAMPLES * sizeof(Vtx));
    simulation->vertices[1] = AllocateMainResourceArena(PORTAL_WAVE_SAMPLES * sizeof(Vtx));
    g_apTrackPortalMembraneVertices[0] = simulation->vertices[0];
    g_apTrackPortalMembraneVertices[1] = simulation->vertices[1];
    InitializePortalMembraneGrids(simulation, PORTAL_GRID_TRACK);

    simulation->vertices[0] = AllocateMainResourceArena(PORTAL_WAVE_SAMPLES * sizeof(Vtx));
    simulation->vertices[1] = AllocateMainResourceArena(PORTAL_WAVE_SAMPLES * sizeof(Vtx));
    g_apRecoveryPortalMembraneVertices[0] = simulation->vertices[0];
    g_apRecoveryPortalMembraneVertices[1] = simulation->vertices[1];
    InitializePortalMembraneGrids(simulation, PORTAL_GRID_RECOVERY);

    simulation->updateTick = 0;
    simulation->lastNormalFrame =
        g_dwRaceHudRenderFrameCounter - PORTAL_MEMBRANE_UNRENDERED_FRAME_OFFSET;
    return 0;
}
