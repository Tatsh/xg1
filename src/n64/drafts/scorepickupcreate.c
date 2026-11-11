#include "common/memory.h"
#include "n64/drafts/trackpickupload.h"
#include "n64/scorepickup.h"
#include "n64/scorepickupinit.h"

s32 CreateTrackScorePickup(const TrackPickupSceneRecord *record) {
    StaticScoreCollectible *object;
    ScorePickupState *state;
    f32 *position;

    object = AllocateSceneObject(STATIC_SCORE_COLLECTIBLE_BYTES);
    if (object) {
        object->renderFlags = STATIC_SCORE_RENDER_FLAGS;
        object->update = UpdateStaticScoreCollectible;
        object->render = RenderStaticScoreCollectible;
        object->position[0] = record->position[0];
        object->position[1] = record->position[1];
        object->position[2] = record->position[2];

        position = object->position;
        state = &object->pickup;
        if (!g_pSharedScorePickupArtwork) {
            g_pSharedScorePickupArtwork = AllocateMainResourceArena(sizeof(WavingArtworkPanel));
            InitializeWavingArtworkPanel(g_pSharedScorePickupArtwork, 0, 0, 1);
            g_pSharedScorePickupArtwork->textureWidth = SCORE_PICKUP_ARTWORK_WIDTH;
            g_pSharedScorePickupArtwork->textureHeight = SCORE_PICKUP_ARTWORK_HEIGHT;
            g_pSharedScorePickupArtwork->phaseRate = SCORE_PICKUP_ARTWORK_PHASE_RATE;
            g_pSharedScorePickupArtwork->displacementScale =
                SCORE_PICKUP_ARTWORK_DISPLACEMENT_SCALE;
            g_pSharedScorePickupArtwork->phaseVariationRate = SCORE_PICKUP_ARTWORK_PHASE_RATE;
            g_pSharedScorePickupArtwork->lastSimulationTick = 0;
        }
        InitializeScorePickupPlacement(state,
                                       position,
                                       record->offset[0],
                                       record->offset[1],
                                       record->offset[2],
                                       g_pSharedScorePickupArtwork);
    }
    return PICKUP_LOAD_RECORD_BYTES;
}
