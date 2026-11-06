#ifndef XG1_RACEWORKER_DRAFT_H
#define XG1_RACEWORKER_DRAFT_H

#include "controller.h"
#include "followcamera.h"
#include "gameevent.h"
#include "racehud.h"
#include "racerai.h"
#include "raceworker_types.h"
#include "resultsinit.h"
#include "sceneanimation.h"
#include "sound.h"
#include "taskthread.h"

typedef struct SixRacerChaseFormationState SixRacerChaseFormationState;

/** @ghidraAddress USA: 0x80168820 */
extern s32 g_nRaceSimulationRacerIndex;
/** @ghidraAddress USA: 0x80177260 */
extern s32 g_nRaceSimulationUpdateActive;
/** @ghidraAddress USA: 0x8016aa50 */
extern s32 g_nRaceCountdownStartTick;
/** @ghidraAddress USA: 0x801771a0 */
extern s32 g_nRacePaused;
/** @ghidraAddress USA: 0x801676bc */
extern s32 g_nChaseFormationEnabled;
/** @ghidraAddress USA: 0x80175d60 */
extern SixRacerChaseFormationState g_sChaseFormationState;
/** @ghidraAddress USA: 0x80168878 */
extern s32 g_anRacerPreviousButtons[];
/** @ghidraAddress USA: 0x801688e8 */
extern s32 g_anRacerPreviousStickX[];
/** @ghidraAddress USA: 0x80168910 */
extern s32 g_anRacerPreviousStickY[];
/** @ghidraAddress USA: 0x80167670 */
extern OSContPad g_adAiControlInputs[];
/** @ghidraAddress USA: 0x8016aa54 */
extern RacerPhysicsInput *g_pCurrentRacerInput;
/** @ghidraAddress USA: 0x80095768 */
extern RacerPhysicsInputMapping g_sDefaultAiInputMapping;
/** @ghidraAddress USA: 0x80175f48 */
extern s32 g_nRaceExitRequested;
/** @ghidraAddress USA: 0x8016a524 */
extern s32 g_nPauseOverlayHidden;
/** @ghidraAddress USA: 0x80168824 */
extern s32 g_nPauseRestartRequested;
/** @ghidraAddress USA: 0x80097aa4 */
extern s32 g_nRumbleSuppressed;
/** @ghidraAddress USA: 0x80167bf8 */
extern s32 g_nConfiguredMusicVolume;
/** @ghidraAddress USA: 0x80167bf4 */
extern s32 g_nConfiguredSoundEffectVolume;
/** @ghidraAddress USA: 0x800956b0 */
extern u32 g_dwLastSimulationInputButtons;
/** @ghidraAddress USA: 0x80095790 */
extern u16 g_wSavedBoundedRandomXorState;
/** @ghidraAddress USA: 0x80095792 */
extern u16 g_wSavedBoundedRandomAddState;
/** @ghidraAddress USA: 0x80095a8c */
extern s32 g_nGraphicsTaskBufferIndex;
/** @ghidraAddress USA: 0x8016a130 */
extern s32 g_nRaceInitializedMessage;
/** @ghidraAddress USA: 0x80175d50 */
extern s32 g_nRaceUpdateCompleteMessage;
/** @ghidraAddress USA: 0x80168868 */
extern s32 g_nRenderCompleteMessage;
/** @ghidraAddress USA: 0x801755b0 */
extern s32 g_nScreenshotCompleteMessage;
/** @ghidraAddress USA: 0x8016a528 */
extern s32 g_nRaceExitRequestedMessage;
/** @ghidraAddress USA: 0x8004bb08 */
extern const char g_szRaceScreenshotName[];
/** @ghidraAddress USA: 0x8004bb14 */
extern const f32 g_flRaceAudioInitialFade;
/** @ghidraAddress USA: 0x8004bb38 */
extern const f32 g_flRaceAudioMaximumFade;

/** @ghidraAddress USA: 0x80051c28 */
void InitializeRaceSession(void);
/** @ghidraAddress USA: 0x800ab8fc */
void UpdateSixRacerChaseFormation(SixRacerChaseFormationState *state);
/** @ghidraAddress USA: 0x800b6320 */
void ProcessRacerWeaponControls(RacerPhysicsInput *input,
                                RacerPhysicsStateCandidate *racer,
                                u32 previousButtons,
                                const RacerPhysicsInputMapping *mapping);
/** @ghidraAddress USA: 0x800ac38c */
void IntegrateRacerTrackConstrainedMotion(RacerPhysicsStateCandidate *racer);
/** @ghidraAddress USA: 0x800b6a90 */
void *CreateAreaExplosionWithDebris(f32 position[3], f32 direction[4], s32 opacity, s32 kind);
/** @ghidraAddress USA: 0x800b8d30 */
void *CreateSpinningAreaBlast(f32 position[3], f32 direction[4], s32 unusedOpacity, s32 kind);
/** @ghidraAddress USA: 0x800a521c */
void UpdateRacerProgressRankings(void);
/** @ghidraAddress USA: 0x8006a3d8 */
void ExportMaskedBlurScreenshotTga(const char *name, u16 *current, u16 *previous);

enum {
    RACE_WORKER_PAUSE_NAVIGATE_SOUND = 39,
    RACE_WORKER_PAUSE_ACCEPT_SOUND = 40,
    RACE_WORKER_COUNTDOWN_SOUND = 46,
    RACE_WORKER_START_SOUND = 47,
    RACE_WORKER_SOUND_PAN_CENTER = 64,
    RACE_WORKER_MENU_SOUND_VOLUME = 0xa000,
    RACE_WORKER_COUNTDOWN_SOUND_VOLUME = 50000,
    RACE_WORKER_START_SOUND_VOLUME = 60000,
    RACE_WORKER_ALLOW_PAUSE_OVERLAY_TOGGLE = 0x8000,
    RACE_WORKER_COUNTDOWN_FIRST_TICK = 180,
    RACE_WORKER_COUNTDOWN_SECOND_TICK = 240,
    RACE_WORKER_COUNTDOWN_THIRD_TICK = 300,
    RACE_WORKER_MOVEMENT_START_TICK = 360,
    RACE_WORKER_ELIMINATION_EXIT_DELAY_TICKS = 180,
    RACE_WORKER_FINISH_EXIT_DELAY_TICKS = 40,
    RACE_WORKER_INPUT_EXIT_TIMEOUT_TICKS = 3600,
    PAUSE_MENU_SELECTION_STEP = 255,
    PAUSE_MENU_SELECTION_MIDPOINT = 128,
    PAUSE_MENU_RESTART_EXIT_MIDPOINT = 384,
    PAUSE_MENU_SELECTION_SMOOTH_STEP = 48,
    PAUSE_OVERLAY_OPACITY_MAX = 255,
    PAUSE_OVERLAY_FADE_IN_STEP = 40,
    PAUSE_OVERLAY_FADE_OUT_STEP = 32,
    PAUSE_STICK_DEADZONE = 25,
    RACE_WORKER_EFFECT_MAX_OPACITY = 255
};

/** @ghidraAddress USA: 0x8004bb40 */
#define RACE_AUDIO_FADE_IN_STEP 0.1
/** @ghidraAddress USA: 0x8004bb48 */
#define RACE_ELIMINATION_HIDE_HEIGHT 1048576.0
/** @ghidraAddress USA: 0x8004bb68 */
#define RACE_MARKER_PULSE_RACER_STEP 0.5
/** @ghidraAddress USA: 0x8004bb70 */
#define RACE_MARKER_HEIGHT 72.0f
/** @ghidraAddress USA: 0x8004bb78 */
#define RACE_MARKER_PULSE_DIVISOR_BASE 4.0
/** @ghidraAddress USA: 0x8004bb80 */
#define RACE_MARKER_ALPHA_AMPLITUDE 127.0
/** @ghidraAddress USA: 0x8004bb90 */
#define RACE_AUDIO_FADE_OUT_STEP 0.1

#endif
