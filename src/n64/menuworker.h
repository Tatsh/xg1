#ifndef XG1_N64_MENUWORKER_H
#define XG1_N64_MENUWORKER_H

#include "n64/drafts/gamescheduler.h"
#include "n64/frontendexit.h"
#include "n64/menu.h"

/** Menu worker phases, transition increments, and music-selection thresholds. */
enum {
    MENU_WORKER_INACTIVE = 0,             /*!< Initial phase before the first session command. */
    MENU_WORKER_AWAIT_INITIALIZATION = 1, /*!< Race resumed; await another session command. */
    MENU_WORKER_FADE_OUT = 2,             /*!< Increase opacity and attenuate sound effects. */
    MENU_WORKER_DRAIN_RENDERS = 3,     /*!< Wait for six render messages before resource reset. */
    MENU_WORKER_ACTIVE = 4,            /*!< Update menu screens and fade towards visibility. */
    MENU_WORKER_WAIT_RACE = 5,         /*!< Race initialisation requested, not acknowledged. */
    MENU_WORKER_RACE_READY = 6,        /*!< Race acknowledged; wait for the visual transition. */
    MENU_WORKER_FADE_IN = 7,           /*!< Decrease opacity after resuming the race. */
    MENU_WORKER_FADE_FULL = 65536,     /*!< Full opacity in signed 16.16 fixed point. */
    MENU_WORKER_VISUAL_STEP = 273,     /*!< Per-update advance of the shared visual transition. */
    MENU_WORKER_FADE_OUT_STEP = 2184,  /*!< Per-update opacity increase during resource exit. */
    MENU_WORKER_FADE_IN_STEP = 1092,   /*!< Per-update opacity decrease after resource entry. */
    MENU_WORKER_DRAIN_FRAME_COUNT = 6, /*!< Required render messages after fade-out completes. */
    MENU_WORKER_VISUAL_CLOSE_SCREENS = 2, /*!< Renderer completed the initial exit presentation. */
    MENU_WORKER_VISUAL_SCREENS_CLOSING = 3, /*!< Worker requested closure of all screens. */
    MENU_WORKER_MUSIC_STOP_TICKS = 240,     /*!< Stop fade when requesting race initialisation. */
    MENU_WORKER_MUSIC_TRACK_LIMIT = 12,     /*!< Lower signed track indices use individual music. */
    MENU_WORKER_MUSIC_PLAYER_LIMIT = 3, /*!< Lower player counts permit individual track music. */
    MENU_WORKER_MULTIPLAYER_MUSIC_TRACK = 15 /*!< Music for other track/player selections. */
};

/** Conversion from a 16.16 fade value to a double volume multiplier.
 * @ghidraAddress USA: 0x8004bf00
 */
#define MENU_WORKER_FIXED16_SCALE (1.0 / 65536.0)

/** Race-settings override; nonzero suppresses worker music changes.
 * @ghidraAddress USA: 0x80095f64
 */
extern s32 g_nFrontendRaceSettingsOverride;
/** Nonzero requests a depth-buffer clear at the next frame start.
 * @ghidraAddress USA: 0x80095674
 */
extern s32 g_nClearDepthBufferAtFrameStart;
/** Reply token with GAME_EVENT_MENU_INITIALIZED.
 * @ghidraAddress USA: 0x80168990
 */
extern s32 g_nMenuInitializedMessage;
/** Token with GAME_EVENT_RACE_NEEDS_INITIALIZATION after the outgoing fade.
 * @ghidraAddress USA: 0x80175c98
 */
extern s32 g_nRaceNeedsInitializationMessage;
/** Token with GAME_EVENT_INITIALIZE_RACE when menu screens have exited.
 * @ghidraAddress USA: 0x8016ea70
 */
extern s32 g_nInitializeRaceMessage;
/** Token with GAME_EVENT_RESUME_RACE after race and visual readiness.
 * @ghidraAddress USA: 0x80168808
 */
extern s32 g_nResumeRaceMessage;
/** Token with GAME_EVENT_MENU_NEEDS_INITIALIZATION after the incoming fade.
 * @ghidraAddress USA: 0x801712e0
 */
extern s32 g_nMenuNeedsInitializationMessage;
/** Token with GAME_EVENT_MENU_UPDATE_COMPLETE after every update message.
 * @ghidraAddress USA: 0x801712f8
 */
extern s32 g_nMenuUpdateCompleteMessage;

/** Reset menu input, projection matrices, exit state, and rumble suppression.
 * @ghidraAddress USA: 0x8005ba30
 */
void InitializeMenuSceneState(void);
/** Reset interface resources and select a menu or race presentation.
 * @param firstSession Nonzero for initial setup; zero after draining old render work.
 * @ghidraAddress USA: 0x8005bbd0
 */
void InitializeMenuResources(s32 firstSession);
/** Draw the interface and transitions, then advance screen close countdowns.
 * @param phase Menu worker phase from MENU_WORKER_INACTIVE through MENU_WORKER_FADE_IN.
 * @param fade Signed 16.16 opacity from zero through MENU_WORKER_FADE_FULL.
 * @pre Graphics buffers have space and interface resources are initialised.
 * @ghidraAddress USA: 0x8005c0a8
 */
void RenderMenuTransitionFrame(s32 phase, s32 fade);
/** Update menu screen lifecycle and focus.
 * @return Zero when no screen remains; nonzero while the stack remains active.
 * @ghidraAddress USA: 0x8005ec5c
 */
s32 UpdateMenuScreenStack(void);
/** Resolve a screen by an absolute stack index.
 * @param index Valid nonnegative index below GetMenuScreenCount().
 * @param flags Optional writable output for the screen's flags; null skips the output.
 * @return Screen descriptor for the selected slot.
 * @pre The selected slot exists; positive indices are not bounds-checked here.
 * @ghidraAddress USA: 0x8005e81c
 */
MenuScreenDescriptor *GetMenuScreenAtIndex(s32 index, u32 *flags);
/**
 * Update effects on four ports identified as ready Rumble Paks, with temporary SI event routing.
 * Nonzero suppression initialises motors when the preceding suppression value was zero and sends
 * three stop requests per eligible port. Otherwise, positive unpaused durations advance random or
 * decaying activation and decrement. Failed motors retry identification at poll counter sixty,
 * with at most one shared controller query per call. Successful identification defers motor
 * transitions to a later update. Start errors still store the running indication; stop errors
 * preserve it. Increment the recovery counter, wrapping values above sixty to zero, snapshot
 * suppression, and restore the prior SI queue before return.
 * @param blackout Nonzero assigns suppression one; zero does not clear existing suppression.
 * @pre Controller and accessory queues, PFS records, and status storage are initialised. Duration
 * decrements and counter increments fit signed 32 bits. Random callbacks preserve nonzero unsigned
 * divisors after their return. Calls have exclusive access to controller transactions.
 * @ghidraAddress USA: 0x80074c44
 */
void UpdateControllerRumbleMotors(s32 blackout);

#endif
