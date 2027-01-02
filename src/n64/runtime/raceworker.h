#ifndef XG1_N64_RACEWORKER_H
#define XG1_N64_RACEWORKER_H

/**
 * @file
 * State of the race simulation worker thread: per-racer input history, pause and exit
 * requests, the reply messages it sends, and the countdown, pause, and marker constants.
 */

#include "common/sceneanimation.h"
#include "n64/audio/sound.h"
#include "n64/effect/combateffect.h"
#include "n64/graphics/screenshot.h"
#include "n64/hud/racehud.h"
#include "n64/input/controller.h"
#include "n64/race/followcamera.h"
#include "n64/race/racerai.h"
#include "n64/race/racerrankings.h"
#include "n64/results/resultsinit.h"
#include "n64/runtime/gameevent.h"
#include "n64/runtime/raceworker_types.h"
#include "n64/runtime/taskthread.h"
#include "n64/track/trackmotion.h"
#include "n64/weapon/chaseformation.h"
#include "n64/weapon/weaponcontrols.h"

/**
 * Racer index of the simulation loops of the race worker.
 *
 * @ghidraAddress USA: 0x80168820
 */
extern s32 g_nRaceSimulationRacerIndex;
/**
 * One while the worker handles an update command that marks the simulation active, and zero
 * after each update.
 *
 * @ghidraAddress USA: 0x80177260
 */
extern s32 g_nRaceSimulationUpdateActive;
/**
 * Simulation tick at which the countdown started. Racers may move 360 ticks after it.
 *
 * @ghidraAddress USA: 0x8016aa50
 */
extern s32 g_nRaceCountdownStartTick;
/**
 * Nonzero while the race is paused. The simulation tick then stops advancing.
 *
 * @ghidraAddress USA: 0x801771a0
 */
extern s32 g_nRacePaused;
/**
 * Nonzero when the race uses the six-racer chase formation, in single-player score mode.
 *
 * @ghidraAddress USA: 0x801676bc
 */
extern s32 g_nChaseFormationEnabled;
/**
 * State of the six-racer chase formation, updated once per unpaused simulation tick.
 *
 * @ghidraAddress USA: 0x80175d60
 */
extern SixRacerChaseFormationState g_sChaseFormationState;
/**
 * Buttons of each racer on the previous simulation tick, for edge detection.
 *
 * @ghidraAddress USA: 0x80168878
 */
extern s32 g_anRacerPreviousButtons[];
/**
 * Stick X of each racer on the previous simulation tick.
 *
 * @ghidraAddress USA: 0x801688e8
 */
extern s32 g_anRacerPreviousStickX[];
/**
 * Stick Y of each racer on the previous simulation tick, for pause menu navigation.
 *
 * @ghidraAddress USA: 0x80168910
 */
extern s32 g_anRacerPreviousStickY[];
/**
 * Controller input that the AI generates for each racer.
 *
 * @ghidraAddress USA: 0x80167670
 */
extern OSContPad g_adAiControlInputs[];
/**
 * Input of the racer being simulated.
 *
 * @ghidraAddress USA: 0x8016aa54
 */
extern RacerPhysicsInput *g_pCurrentRacerInput;
/**
 * Input mapping applied to AI-controlled racers.
 *
 * @ghidraAddress USA: 0x80095768
 */
extern RacerPhysicsInputMapping g_sDefaultAiInputMapping;
/**
 * Nonzero once the race should end. Set by the finish rules, the pause menu, and the attract
 * timeout.
 *
 * @ghidraAddress USA: 0x80175f48
 */
extern s32 g_nRaceExitRequested;
/**
 * Nonzero while the pause panel is hidden with L and R. The panel then fades out.
 *
 * @ghidraAddress USA: 0x8016a524
 */
extern s32 g_nPauseOverlayHidden;
/**
 * Nonzero when the pause confirmation is for a restart rather than a quit.
 *
 * @ghidraAddress USA: 0x80168824
 */
extern s32 g_nPauseRestartRequested;
/**
 * Nonzero while controller rumble is suppressed, as during a pause.
 *
 * @ghidraAddress USA: 0x80097aa4
 */
extern s32 g_nRumbleSuppressed;
/**
 * Music volume chosen in the options, scaled by the race audio fade.
 *
 * @ghidraAddress USA: 0x80167bf8
 */
extern s32 g_nConfiguredMusicVolume;
/**
 * Buttons of the last simulated racer input, recorded after each update.
 *
 * @ghidraAddress USA: 0x800956b0
 */
extern u32 g_dwLastSimulationInputButtons;
/**
 * Saved exclusive-or state of the bounded random generator. A paused render restores it so
 * that rendering does not advance the generator.
 *
 * @ghidraAddress USA: 0x80095790
 */
extern u16 g_wSavedBoundedRandomXorState;
/**
 * Saved additive state of the bounded random generator, restored with the exclusive-or state.
 *
 * @ghidraAddress USA: 0x80095792
 */
extern u16 g_wSavedBoundedRandomAddState;
/**
 * Index of the graphics frame of the double-buffered task memory that is being built.
 *
 * @ghidraAddress USA: 0x80095a8c
 */
extern s32 g_nGraphicsTaskBufferIndex;
/**
 * Message sent after the race session is initialised.
 *
 * @ghidraAddress USA: 0x8016a130
 */
extern s32 g_nRaceInitializedMessage;
/**
 * Message sent after each simulation update.
 *
 * @ghidraAddress USA: 0x80175d50
 */
extern s32 g_nRaceUpdateCompleteMessage;
/**
 * Message sent after a frame is rendered.
 *
 * @ghidraAddress USA: 0x80168868
 */
extern s32 g_nRenderCompleteMessage;
/**
 * Message sent after a screenshot is exported.
 *
 * @ghidraAddress USA: 0x801755b0
 */
extern s32 g_nScreenshotCompleteMessage;
/**
 * Message sent after an update that requests the end of the race.
 *
 * @ghidraAddress USA: 0x8016a528
 */
extern s32 g_nRaceExitRequestedMessage;

/**
 * Load the selected track and its scene objects, and initialise the racers, viewports, pause
 * state, and timing of a race session.
 *
 * @ghidraAddress USA: 0x80051c28
 */
void InitializeRaceSession(void);
/**
 * Advance the six-racer chase formation by one simulation tick.
 *
 * @param state Writable formation state.
 * @ghidraAddress USA: 0x800ab8fc
 */
void UpdateSixRacerChaseFormation(SixRacerChaseFormationState *state);

/** Sounds, countdown ticks, exit delays, and pause-menu steps of the race worker. */
enum {
    RACE_WORKER_PAUSE_NAVIGATE_SOUND = 39,      /*!< Sound of a pause selection change. */
    RACE_WORKER_PAUSE_ACCEPT_SOUND = 40,        /*!< Sound of a pause open, accept, or toggle. */
    RACE_WORKER_COUNTDOWN_SOUND = 46,           /*!< Sound of each countdown step. */
    RACE_WORKER_START_SOUND = 47,               /*!< Sound of the race start. */
    RACE_WORKER_SOUND_PAN_CENTER = 64,          /*!< Sound pan value of the centre position. */
    RACE_WORKER_MENU_SOUND_VOLUME = 0xa000,     /*!< Volume of the pause sounds in 16.16 units. */
    RACE_WORKER_COUNTDOWN_SOUND_VOLUME = 50000, /*!< Volume of the countdown sound. */
    RACE_WORKER_START_SOUND_VOLUME = 60000,     /*!< Volume of the start sound. */
    RACE_WORKER_ALLOW_PAUSE_OVERLAY_TOGGLE = 0x8000, /*!< Input option allowing the L+R toggle. */
    RACE_WORKER_COUNTDOWN_FIRST_TICK = 180,          /*!< Tick of the first countdown sound. */
    RACE_WORKER_COUNTDOWN_SECOND_TICK = 240,         /*!< Tick of the second countdown sound. */
    RACE_WORKER_COUNTDOWN_THIRD_TICK = 300,          /*!< Tick of the third countdown sound. */
    RACE_WORKER_MOVEMENT_START_TICK = 360, /*!< Ticks after the countdown start until movement. */
    RACE_WORKER_ELIMINATION_EXIT_DELAY_TICKS =
        180,                                     /*!< Ticks after an elimination until it counts. */
    RACE_WORKER_FINISH_EXIT_DELAY_TICKS = 40,    /*!< Ticks after the last finish to exit. */
    RACE_WORKER_INPUT_EXIT_TIMEOUT_TICKS = 3600, /*!< Length of an attract race in ticks. */
    PAUSE_MENU_SELECTION_STEP = 255,             /*!< Selection change per pause menu row. */
    PAUSE_MENU_SELECTION_MIDPOINT = 128,         /*!< Selections below this pick the first row. */
    PAUSE_MENU_RESTART_EXIT_MIDPOINT = 384,      /*!< Selections below this pick restart. */
    PAUSE_MENU_SELECTION_SMOOTH_STEP = 48,       /*!< Largest move of a displayed selection. */
    PAUSE_OVERLAY_OPACITY_MAX = 255,             /*!< Full opacity of the pause panel. */
    PAUSE_OVERLAY_FADE_IN_STEP = 40,             /*!< Per-tick opacity gain of the panel. */
    PAUSE_OVERLAY_FADE_OUT_STEP = 32,            /*!< Per-tick opacity loss of the panel. */
    PAUSE_STICK_DEADZONE = 25,                   /*!< Stick Y magnitude that moves a row. */
    RACE_WORKER_EFFECT_MAX_OPACITY = 255         /*!< Opacity of the elimination explosion. */
};

/**
 * Per-tick increase of the race audio fade while unpaused.
 *
 * @ghidraAddress USA: 0x8004bb40
 */
#define RACE_AUDIO_FADE_IN_STEP 0.1
/**
 * Height added to an eliminated racer to move it out of view.
 *
 * @ghidraAddress USA: 0x8004bb48
 */
#define RACE_ELIMINATION_HIDE_HEIGHT 1048576.0
/**
 * Increase of the marker pulse period per racer index.
 *
 * @ghidraAddress USA: 0x8004bb68
 */
#define RACE_MARKER_PULSE_RACER_STEP 0.5
/**
 * Height of a race marker along the racer up vector.
 *
 * @ghidraAddress USA: 0x8004bb70
 */
#define RACE_MARKER_HEIGHT 72.0f
/**
 * Pulse period divisor of the marker of racer zero.
 *
 * @ghidraAddress USA: 0x8004bb78
 */
#define RACE_MARKER_PULSE_DIVISOR_BASE 4.0
/**
 * Amplitude and centre of the marker alpha pulse.
 *
 * @ghidraAddress USA: 0x8004bb80
 */
#define RACE_MARKER_ALPHA_AMPLITUDE 127.0
/**
 * Per-tick decrease of the race audio fade while paused.
 *
 * @ghidraAddress USA: 0x8004bb90
 */
#define RACE_AUDIO_FADE_OUT_STEP 0.1

#endif
