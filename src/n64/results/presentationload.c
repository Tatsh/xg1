#include "n64/results/presentationload.h"

#include "common/memory.h"
#include "n64/race/racermodel.h"
#include "n64/resource/resource.h"
#include "n64/scene/multipartmodel.h"
#include "n64/scene/sceneobjectload.h"
#include "n64/scene/swayproprender.h"

ScheduledSceneAnimationRecord *LoadScenePresentationResources(s32 selection) {
    ScheduledSceneAnimationRecord *schedule = 0;
    s32 index;
    ScenePresentationPairedRoot *pairedRoot;

    for (index = 0; index < sizeof(g_adSceneAnimationModelResources) /
                                sizeof(g_adSceneAnimationModelResources[0]);
         index++) {
        g_adSceneAnimationModelResources[index].displayList = 0;
    }
    if (selection == SCENE_PRESENTATION_SHARED_IMAGES || selection == SCENE_PRESENTATION_PLAYLIST ||
        selection == SCENE_PRESENTATION_RESULTS) {
        ScenePresentationCommonRoot *root;
        void *images;

        g_nRaceLocalPlayerCount = 0;
        for (index = 0; index < MULTIPART_MODEL_COUNT; index++) {
            g_apSceneAnimationRacerModels[index] = LoadPrimaryRacerModel_8004E380(index);
        }
        root = LoadRelocatedLzssAsset(g_adScenePresentationCommonAsset)->root;
        g_adSceneAnimationModelResources[0].displayList = root->models[0];
        g_adSceneAnimationModelResources[1].displayList = root->models[1];
        g_adSceneAnimationModelResources[6].displayList = root->models[2];
        g_adSceneAnimationModelResources[9].displayList = root->models[3];
        g_adSceneAnimationModelResources[12].displayList = root->models[4];
        g_adSceneAnimationModelResources[13].displayList = root->models[5];
        g_adSceneAnimationModelResources[14].displayList = root->models[6];
        g_nSceneObjectDetachedAllocation = 1;
        InitializeProceduralHeatTexturePool();
        g_pSceneAnimationHeatSimulation = g_pLastAllocatedSceneObject;
        g_nSceneAnimationHeatUpdateTick = g_nSimulationTick;
        for (index = 0; index < SCENE_PRESENTATION_HEAT_WARMUP; index++) {
            g_pSceneAnimationHeatSimulation->update(g_pSceneAnimationHeatSimulation, 0);
        }
        images = AllocateMainResourceArena(
            GetResourceDecodedSize(SCENE_PRESENTATION_SCROLLING_TEXTURE_RESOURCE));
        g_pSceneAnimationScrollingImages = images;
        DecodeResourceIntoBuffer(SCENE_PRESENTATION_SCROLLING_TEXTURE_RESOURCE, images);
        g_nSceneObjectDetachedAllocation = 0;
    } else {
        g_pSceneAnimationHeatSimulation = 0;
        g_pSceneAnimationScrollingImages = 0;
    }
    if (selection == SCENE_PRESENTATION_SHARED_IMAGES || selection == SCENE_PRESENTATION_RESULTS) {
        void *images = AllocateMainResourceArena(
            GetResourceDecodedSize(SCENE_PRESENTATION_LAYERED_ATLAS_RESOURCE));

        g_pSceneAnimationLayeredAtlas = images;
        DecodeResourceIntoBuffer(SCENE_PRESENTATION_LAYERED_ATLAS_RESOURCE, images);
    }
    if (selection == SCENE_PRESENTATION_EXPANDED_SCHEDULE) {
        ScenePresentationExpandedRoot *root =
            LoadRelocatedLzssAsset(g_adScenePresentationExpandedAsset)->root;

        g_adSceneAnimationModelResources[2].displayList = root->models[0];
        g_adSceneAnimationModelResources[3].displayList = root->models[1];
        g_adSceneAnimationModelResources[7].displayList = root->models[2];
        g_adSceneAnimationModelResources[8].displayList = root->models[3];
        schedule = root->schedule;
    }
    if (selection == SCENE_PRESENTATION_SPINNING_SCHEDULE) {
        pairedRoot = LoadRelocatedLzssAsset(g_adScenePresentationSpinningAsset)->root;
        g_adSceneAnimationModelResources[4].displayList = pairedRoot->models[0];
        g_adSceneAnimationModelResources[5].displayList = pairedRoot->models[1];
        schedule = pairedRoot->schedule;
    }
    if ((u32)selection - SCENE_PRESENTATION_SWAY_MODELS_ONLY < 2) {
        pairedRoot = LoadRelocatedLzssAsset(g_adScenePresentationSwayAsset)->root;
        g_adSceneAnimationModelResources[10].displayList = pairedRoot->models[0];
        g_adSceneAnimationModelResources[11].displayList = pairedRoot->models[1];
        if (selection != SCENE_PRESENTATION_SWAY_MODELS_ONLY) {
            schedule = pairedRoot->schedule;
        }
    }
    g_pSwayingTrackPropDisplayList = g_adSceneAnimationModelResources[11].displayList;
    return schedule;
}
