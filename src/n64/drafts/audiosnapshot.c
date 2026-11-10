#include "n64/audiosnapshot.h"

#include "common/libultra/include/memory.h"
#include "n64/drafts/continuoussound.h"
#include "n64/drafts/raceviewport.h"

void SnapshotRacerAudioMotion(void) {
    s32 index;
    RaceViewportCameraCandidate *camera;
    RacerPhysicsStateCandidate *racer;

    for (index = 0; index < g_nActiveRaceViewportCount; index++) {
        camera = &g_adRaceViewportCameras[index];
        g_adAudioListenerSnapshots[index][1 - g_nAudioSnapshotBank].eyePosition[0] =
            camera->view.eyePosition[0];
        g_adAudioListenerSnapshots[index][1 - g_nAudioSnapshotBank].eyePosition[1] =
            camera->view.eyePosition[1];
        g_adAudioListenerSnapshots[index][1 - g_nAudioSnapshotBank].eyePosition[2] =
            camera->view.eyePosition[2];
        g_adAudioListenerSnapshots[index][1 - g_nAudioSnapshotBank].targetPosition[0] =
            camera->view.targetPosition[0];
        g_adAudioListenerSnapshots[index][1 - g_nAudioSnapshotBank].targetPosition[1] =
            camera->view.targetPosition[1];
        g_adAudioListenerSnapshots[index][1 - g_nAudioSnapshotBank].targetPosition[2] =
            camera->view.targetPosition[2];
        g_adAudioListenerSnapshots[index][1 - g_nAudioSnapshotBank].upVector[0] =
            camera->view.upVector[0];
        g_adAudioListenerSnapshots[index][1 - g_nAudioSnapshotBank].upVector[1] =
            camera->view.upVector[1];
        g_adAudioListenerSnapshots[index][1 - g_nAudioSnapshotBank].upVector[2] =
            camera->view.upVector[2];
        memcpy(g_adAudioListenerSnapshots[index][1 - g_nAudioSnapshotBank].velocity,
               camera->frameDisplacement,
               sizeof(camera->frameDisplacement));
        if (camera->racer) {
            g_adAudioListenerSnapshots[index][1 - g_nAudioSnapshotBank].attachedPosition[0] =
                camera->racer->position[0];
            g_adAudioListenerSnapshots[index][1 - g_nAudioSnapshotBank].attachedPosition[1] =
                camera->racer->position[1];
            g_adAudioListenerSnapshots[index][1 - g_nAudioSnapshotBank].attachedPosition[2] =
                camera->racer->position[2];
        } else {
            g_adAudioListenerSnapshots[index][1 - g_nAudioSnapshotBank].attachedPosition[0] = 0;
            g_adAudioListenerSnapshots[index][1 - g_nAudioSnapshotBank].attachedPosition[1] = 0;
            g_adAudioListenerSnapshots[index][1 - g_nAudioSnapshotBank].attachedPosition[2] = 0;
        }
    }
    for (index = 0; index < g_nCollisionRacerLimit; index++) {
        racer = &g_adRacerPhysicsStates[index];
        g_adAudioRacerSnapshots[index][1 - g_nAudioSnapshotBank].position[0] = racer->position[0];
        g_adAudioRacerSnapshots[index][1 - g_nAudioSnapshotBank].position[1] = racer->position[1];
        g_adAudioRacerSnapshots[index][1 - g_nAudioSnapshotBank].position[2] = racer->position[2];
        memcpy(g_adAudioRacerSnapshots[index][1 - g_nAudioSnapshotBank].displacement,
               racer->frameDisplacement,
               sizeof(racer->frameDisplacement));
        g_adAudioRacerSnapshots[index][1 - g_nAudioSnapshotBank].forwardSpeed = racer->forwardSpeed;
        g_adAudioRacerSnapshots[index][1 - g_nAudioSnapshotBank].cameraMode = racer->cameraMode;
        g_adAudioRacerSnapshots[index][1 - g_nAudioSnapshotBank].soundRacerIndex =
            racer->soundRacerIndex;
        g_adAudioRacerSnapshots[index][1 - g_nAudioSnapshotBank].frontContactFrames =
            racer->frontContactFrames;
        g_adAudioRacerSnapshots[index][1 - g_nAudioSnapshotBank].frontContactKind =
            racer->frontTrackContact.kind;
    }
    g_nAudioSnapshotBank = 1 - g_nAudioSnapshotBank;
}
