#include "n64/drafts/laprecords.h"

#include "common/widestring.h"
#include "n64/drafts/postraceresults.h"
#include "n64/drafts/resultsmodel.h"
#include "n64/drafts/selectionpanel.h"
#include "n64/gamesavestate.h"
#include "n64/sound.h"

void UpdatePostRaceLapRecords(s32 updateProgress) {
    s32 humanTicks = LAP_RECORD_MAX_TICKS;
    s32 humanRacer = LAP_RECORD_UNSET;
    s32 fastestTicks = LAP_RECORD_MAX_TICKS;
    s32 fastestRacer = LAP_RECORD_UNSET;
    s32 fastestLap = LAP_RECORD_UNSET;
    RacerTrackRecordCandidate *track =
        &g_adPhysicsTrackRecords[g_sPhysicsRaceConfiguration.recordTrackIndex];
    PostRaceResultCandidate *result;
    RacerLapRecordCandidate *record;
    s32 racer, lap, rank, shift, nameLength;

    if (g_dwSavedRuntimeFeatureFlags &
        (RACER_OPTION_INCREASED_ACCELERATION | RACER_OPTION_UNLIMITED_BOOST)) {
        return;
    }
    for (racer = 0; racer < g_nPostRaceResultCount; racer++) {
        for (lap = 0; lap < LAP_RECORD_LAPS; lap++) {
            s32 ticks = g_pPostRaceResults[racer].racer->lapTicks[lap];

            if (ticks <= 0) {
                break;
            }
            if (ticks < humanTicks && g_pPostRaceResults[racer].profile->humanControlled) {
                humanTicks = ticks;
                humanRacer = racer;
            }
            if (g_pPostRaceResults[racer].racer->lapTicks[lap] < fastestTicks) {
                fastestTicks = g_pPostRaceResults[racer].racer->lapTicks[lap];
                fastestRacer = racer;
                fastestLap = lap;
            }
        }
    }
    if (humanRacer >= 0) {
        result = &g_pPostRaceResults[humanRacer];
        if (updateProgress && result->profile->humanControlled &&
            humanTicks < track->lapRecords[TRACK_RECORD_RANKS - 1].ticks) {
            for (rank = 0; humanTicks >= track->lapRecords[rank].ticks; rank++) {
            }
            if (rank == 0) {
                result->awardedPoints++;
            }
            for (shift = TRACK_RECORD_RANKS - 1; shift > rank; shift--) {
                track->lapRecords[shift] = track->lapRecords[shift - 1];
            }
            record = &track->lapRecords[rank];
            record->ticks = humanTicks;
            for (nameLength = 0; result->profile->name[nameLength]; nameLength++) {
                record->name[nameLength] = result->profile->name[nameLength];
            }
            record->name[nameLength] = 0;
            FormatWideTextFromByteFormatString(
                g_awPostRaceRecordPrompt,
                g_szResultsFinishTimeFormat,
                humanTicks / (LAP_RECORD_TICKS_PER_SECOND * LAP_RECORD_SECONDS_PER_MINUTE),
                humanTicks / LAP_RECORD_TICKS_PER_SECOND % LAP_RECORD_SECONDS_PER_MINUTE,
                humanTicks % LAP_RECORD_TICKS_PER_SECOND * LAP_RECORD_CENTISECONDS /
                    LAP_RECORD_TICKS_PER_SECOND);
            QueueSoundEffectWithControls(LAP_RECORD_SOUND,
                                         LAP_RECORD_SOUND_PITCH,
                                         LAP_RECORD_SOUND_VOLUME,
                                         LAP_RECORD_SOUND_PAN,
                                         0);
            OpenResultRecordNameEntry((SelectionProfilePrefixCandidate *)result->profile,
                                      track->lapRecords[rank].name,
                                      g_awPostRaceRecordPrompt,
                                      rank + 1);
        }
    }
    if (fastestRacer >= 0) {
        g_pPostRaceResults[fastestRacer].highlightedLapIndex = fastestLap;
    }
}
