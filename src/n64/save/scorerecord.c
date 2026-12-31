#include "n64/frontend/selectionpanel.h"
#include "n64/results/resultsinit.h"
#include "n64/results/resultsmodel.h"
#include "n64/weapon/weaponcontrols.h"

void InsertRaceHighScoreAndPromptName(void) {
    RacerTrackRecordCandidate *track =
        &g_adPhysicsTrackRecords[g_sPhysicsRaceConfiguration.recordTrackIndex];
    s32 score = g_pPostRaceResults[0].racer->score;
    s32 rank;
    s32 shift;

    if (g_dwSavedRuntimeFeatureFlags & RACER_WEAPON_RANDOM_REFILL_ENABLED) {
        return;
    }
    if (score <= track->scoreRecords[TRACK_RECORD_RANKS - 1].points) {
        return;
    }
    for (rank = 0; score <= track->scoreRecords[rank].points; rank++) {
    }
    for (shift = TRACK_RECORD_RANKS - 1; shift > rank; shift--) {
        track->scoreRecords[shift] = track->scoreRecords[shift - 1];
    }
    track->scoreRecords[rank].points = score;
    for (shift = 0; g_pPostRaceResults[0].profile->name[shift]; shift++) {
        track->scoreRecords[rank].name[shift] = g_pPostRaceResults[0].profile->name[shift];
    }
    track->scoreRecords[rank].name[shift] = 0;
    FormatWideTextFromByteFormatString(g_awPostRaceRecordPrompt, g_szResultsScoreFormat, score);
    QueueSoundEffectWithControls(
        LAP_RECORD_SOUND, LAP_RECORD_SOUND_PITCH, LAP_RECORD_SOUND_VOLUME, LAP_RECORD_SOUND_PAN, 0);
    OpenResultRecordNameEntry((SelectionProfilePrefixCandidate *)g_pPostRaceResults[0].profile,
                              track->scoreRecords[rank].name,
                              g_awPostRaceRecordPrompt,
                              rank + 1);
}
