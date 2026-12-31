#include "n64/results/resultscascade.h"

#include "common/random.h"
#include "n64/results/resultsupdate.h"

void UpdateResultsRowFlipCascade(MenuControllerInput *input, s32 active, s32 step, s32 count) {
    s32 i;

    if (active && g_nPostRaceMaxRowStyle > 0) {
        MenuControllerInput *selectedInput = input + g_nFrontendActiveControllerPort;
        u32 buttons = selectedInput->pressedButtons;

        if (buttons & (MENU_STICK_UP | CONT_UP)) {
            if (g_anPostRaceRowFlipAngles[0] == 0) {
                QueueSoundEffectWithControls(RESULTS_ROW_FLIP_SOUND,
                                             1.0f,
                                             RESULTS_ROW_FLIP_SOUND_VOLUME,
                                             RESULTS_SOUND_PAN_CENTER,
                                             0);
                g_anPostRaceRowFlipAngles[0] += step;
                g_anPostRaceTargetRowStyles[0] = g_adPostRaceResultRowStyles[0] + 1;
                if (g_anPostRaceTargetRowStyles[0] > g_nPostRaceMaxRowStyle) {
                    g_anPostRaceTargetRowStyles[0] = POST_RACE_ROW_FINISH_TIMES;
                }
            }
        } else if (buttons & (MENU_STICK_DOWN | CONT_DOWN)) {
            if (g_anPostRaceRowFlipAngles[0] == 0) {
                QueueSoundEffectWithControls(RESULTS_ROW_FLIP_SOUND,
                                             1.0f,
                                             RESULTS_ROW_FLIP_SOUND_VOLUME,
                                             RESULTS_SOUND_PAN_CENTER,
                                             0);
                g_anPostRaceRowFlipAngles[0] += step;
                g_anPostRaceTargetRowStyles[0] = g_adPostRaceResultRowStyles[0] - 1;
                if (g_anPostRaceTargetRowStyles[0] < 0) {
                    g_anPostRaceTargetRowStyles[0] = g_nPostRaceMaxRowStyle;
                }
            }
        }
    }
    for (i = 0; i < count; i++) {
        if (g_anPostRaceRowFlipAngles[i] != 0) {
            g_anPostRaceRowFlipAngles[i] += step;
            if (g_anPostRaceRowFlipAngles[i] >= RESULTS_CASCADE_FULL_TURN) {
                g_anPostRaceRowFlipAngles[i] = 0;
            } else if (g_anPostRaceRowFlipAngles[i] >= RESULTS_CASCADE_QUARTER_TURN &&
                       g_anPostRaceRowFlipAngles[i] < RESULTS_CASCADE_THREE_QUARTER_TURN) {
                g_anPostRaceRowFlipAngles[i] += RESULTS_CASCADE_HALF_TURN;
                g_adPostRaceResultRowStyles[i] = g_anPostRaceTargetRowStyles[i];
                if (g_adPostRaceResultRowStyles[i] == POST_RACE_ROW_LAP_TIMES) {
                    g_nPostRaceLapTimesViewed = 1;
                }
                if (g_adPostRaceResultRowStyles[i] == POST_RACE_ROW_POINTS) {
                    g_nPostRacePointsViewed = 1;
                }
                if (i < count - 1) {
                    QueueSoundEffectWithControls(
                        RESULTS_ROW_FLIP_SOUND,
                        RESULTS_CASCADE_BASE_PITCH -
                            (f32)((NextMixed64RandomValue() & RESULTS_CASCADE_RANDOM_MASK) * i) *
                                RESULTS_CASCADE_RANDOM_PITCH_SCALE,
                        RESULTS_ROW_FLIP_SOUND_VOLUME,
                        RESULTS_SOUND_PAN_CENTER,
                        0);
                    g_anPostRaceRowFlipAngles[i + 1] += step;
                    g_anPostRaceTargetRowStyles[i + 1] = g_anPostRaceTargetRowStyles[i];
                }
            }
        }
    }
}
