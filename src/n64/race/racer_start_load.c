#include "n64/race/racerrankings.h"
#include "n64/race/racerreset.h"
#include "n64/results/resultsinit.h"
#include "n64/scene/sceneobjectload.h"

enum { RACER_START_FIND_CLOSEST_NODE = 1 };

s32 LoadRacerStartPosition(const void *source) {
    const RaceMarkerSceneRecordCandidate *record = source;
    RacerPhysicsStateCandidate *racer;
    f32 position[3];
    f32 direction[3];
    s32 racerIndex;

    if (record->subtype >= g_nCollisionRacerLimit) {
        return sizeof(*record);
    }
    racerIndex = g_anLiveRaceGridSlotMap[record->subtype];
    position[0] = (f32)record->position.values[0];
    position[1] = (f32)record->position.values[1];
    position[2] = (f32)record->position.values[2];
    racer = &g_adRacerPhysicsStates[racerIndex];
    direction[0] = (f32)record->extent.values[0];
    direction[1] = (f32)record->extent.values[1];
    direction[2] = (f32)record->extent.values[2];
    InitializeRacerRaceState(racer, direction, position, RACER_START_FIND_CLOSEST_NODE);
    racer->soundRacerIndex = racerIndex;
    return sizeof(*record);
}
