#include "n64/scene/sceneobjectload.h"

#include "n64/resource/resource.h"

void LoadSceneObjectStream(const void *stream) {
    const u8 *cursor = stream;
    s32 finished = 0;
    RenderableSceneObjectCandidate *root;

    root = AllocateMainResourceArena(SCENE_STREAM_ROOT_BYTES);
    if (!root) {
        g_pSceneObjectListRoot = 0;
        return;
    }
    g_dwRaceHudRenderFrameCounter = 0;
    g_pSceneObjectListRoot = &root->scene;
    root->scene.update = 0;
    root->scene.render = 0;
    root->scene.next = 0;
    root->displayListStart = 0;
    root->flags = SCENE_STREAM_ROOT_FLAGS;
    if (!cursor) {
        return;
    }
    CreateSharedPortalMembraneSimulation();
    InitializeProceduralHeatTexturePool();
    if (g_sLiveGameSave.selectedRaceMode == RACE_CONFIGURATION_SOLO_SCORE) {
        InitializeReusableTrackPickupPool();
    }
    do {
        switch (*cursor) {
        case SCENE_STREAM_PICKUP:
            cursor += LoadTrackPickup((TrackPickupSceneRecord *)cursor, 0, PICKUP_LOAD_NO_SLOT);
            break;
        case SCENE_STREAM_HEAT_BILLBOARD:
            cursor +=
                LoadProceduralTextureBillboard((const RaceMarkerSceneRecordCandidate *)cursor);
            break;
        case SCENE_STREAM_RACER_START:
            cursor += LoadRacerStartPosition(cursor);
            break;
        case SCENE_STREAM_PARTICLE_EMITTER:
            cursor += LoadSceneParticleEmitter((SceneParticleEmitterRecord *)cursor);
            break;
        case SCENE_STREAM_NO_ADVANCE:
            break;
        case SCENE_STREAM_PORTAL_PAIR:
            cursor += LoadLinkedTrackPortalPair((TrackPortalSceneRecord *)cursor);
            break;
        case SCENE_STREAM_FLARE_GHOSTS:
            cursor += LoadSceneLensFlareSource(cursor, LENS_FLARE_GHOSTS_ONLY, 0, 0);
            break;
        case SCENE_STREAM_FLARE_HALO_GHOSTS:
            cursor += LoadSceneLensFlareSource(cursor, LENS_FLARE_HALO_WITH_GHOSTS, 0, 0);
            break;
        case SCENE_STREAM_TRACK_FLASH:
            cursor += CreateIntermittentTrackFlash((const RaceMarkerSceneRecordCandidate *)cursor);
            break;
        case SCENE_STREAM_BILLBOARD:
            cursor +=
                LoadCameraFacingSceneBillboard((const RaceMarkerSceneRecordCandidate *)cursor);
            break;
        case SCENE_STREAM_SPRITE_EMITTER:
            cursor += LoadTrackTwelveParticleEmitter((const RaceMarkerSceneRecordCandidate *)cursor,
                                                     SCENE_STREAM_DEFAULT_ATLAS);
            break;
        case SCENE_STREAM_FLARE_HALO:
            cursor += LoadSceneLensFlareSource(cursor, LENS_FLARE_HALO_ONLY, 0, 0);
            break;
        case SCENE_STREAM_FLARE_SMALL_HALO:
            cursor += LoadSceneLensFlareSource(cursor, LENS_FLARE_SMALL_HALO, 0, 0);
            break;
        case SCENE_STREAM_LIT_EMITTER:
            cursor += CreateLitTrackParticleEmitter((LitTrackParticleEmitterRecord *)cursor,
                                                    SCENE_STREAM_EMITTER_ENABLED);
            break;
        case SCENE_STREAM_ALTERNATE_SPRITES:
            cursor += LoadTrackTwelveParticleEmitter((const RaceMarkerSceneRecordCandidate *)cursor,
                                                     SCENE_STREAM_ALTERNATE_ATLAS);
            break;
        case SCENE_STREAM_ROTATING_PROP:
            cursor += CreateSwayingTrackProp((RaceMarkerSceneRecordCandidate *)cursor,
                                             SCENE_STREAM_ROTATING_MODE);
            break;
        case SCENE_STREAM_SPINNING_EFFECT:
            cursor += CreateOrientedSpinningTrackEffect(cursor);
            break;
        case SCENE_STREAM_TWO_LAYER_DECORATION:
            cursor += CreateTwoLayerScrollingDecoration(cursor);
            break;
        case SCENE_STREAM_SWAYING_PROP:
            cursor += CreateSwayingTrackProp((RaceMarkerSceneRecordCandidate *)cursor,
                                             SCENE_STREAM_SWAYING_MODE);
            break;
        case SCENE_STREAM_SCROLLING_EFFECT:
            cursor += CreateScrollingTrackEffect(cursor);
            break;
        case SCENE_STREAM_END:
            finished = 1;
            break;
        default:
            finished = 1;
            break;
        }
    } while (!finished);
    InitializeRandomHorizontalDrift();
    InitializeCombatEffectPool();
    ResetPooledRacerShots();
    InitializeReusableLensFlarePool();
}
