#ifndef XG1_MENU_H
#define XG1_MENU_H

/**
 * @file
 * Frontend controller input, the menu screen-layer stack, and the parameters of the fade between
 * menu screens.
 */

#include "ultratypes.h"

/**
 * Menu screen descriptor, beginning with the lifecycle callbacks and update interval described by
 * MenuScreenLifecyclePrefix. The complete layout is unrecovered.
 */
typedef struct MenuScreenDescriptor MenuScreenDescriptor;

/** Synthetic button bits that UpdateMenuControllerInput sets from the analogue stick. */
enum {
    MENU_STICK_RIGHT = 0x10000, /*!< Stick pushed right of the half-magnitude threshold. */
    MENU_STICK_LEFT = 0x20000,  /*!< Stick pushed left of the half-magnitude threshold. */
    MENU_STICK_DOWN = 0x40000,  /*!< Stick pushed down of the half-magnitude threshold. */
    MENU_STICK_UP = 0x80000     /*!< Stick pushed up of the half-magnitude threshold. */
};

/** Per-port controller state that UpdateMenuControllerInput refreshes for menu screens. */
typedef struct {
    s32 connected;   /*!< One when the last controller read succeeded, zero after an error. */
    s32 stickY;      /*!< Vertical stick, raw value negated and scaled by 256/160, positive down. */
    s32 stickX;      /*!< Horizontal stick, raw value scaled by 256/160, positive right. */
    u32 heldButtons; /*!< Controller buttons plus the synthetic stick bits down this update. */
    u32 pressedButtons;   /*!< Bits down now and up during the previous update. */
    u32 repeatedButtons;  /*!< Down bits, reissued on a new press and at each repeat. */
    u32 previousButtons;  /*!< Bits down during the previous update. */
    s32 repeatTicks;      /*!< Updates remaining before the down bits repeat. */
    s32 stickRepeatTicks; /*!< Updates remaining during which new stick presses are suppressed. */
} MenuControllerInput;

/**
 * Controller port whose input the focused menu reads. UpdateMenuControllerInput sets the
 * override when it is nonnegative, and otherwise the first port with a button down, or zero.
 * @ghidraAddress USA: 0x80096198
 */
extern s32 g_nFrontendActiveControllerPort;

/** One entry of the menu screen-layer stack. */
typedef struct {
    void *descriptor;     /*!< Screen descriptor that begins with MenuScreenLifecyclePrefix. */
    u32 flags;            /*!< Focus, initialise-pending, close-requested, and removal bits. */
    s32 updateFrameCount; /*!< Calls since the last update, or frames remaining once closing. */
} MenuScreenLayer;

/**
 * Controller port that menu input must follow, or minus one to follow the first active port.
 * Name entry sets the port of the entrant whose name is entered.
 * @ghidraAddress USA: 0x80096194
 */
extern s32 g_nFrontendControllerPortOverride;

/** Layer index meaning that no layer is focused or executing. */
enum {
    MENU_SCREEN_INDEX_NONE = -5 /*!< No focused or executing layer. */
};

/** Screen-layer flags and the delay between a close request and removal. */
enum {
    MENU_SCREEN_ACTIVE = 2,            /*!< Initial flags for a newly inserted screen layer. */
    MENU_SCREEN_CLOSE_REQUESTED = 4,   /*!< Closure requested; updates stop for the layer. */
    MENU_SCREEN_REMOVAL_PENDING = 8,   /*!< Countdown finished; release and remove the layer. */
    MENU_SCREEN_CLOSE_DELAY_FRAMES = 3 /*!< Frames counted down after a close request. */
};

/**
 * Request closure of every layer whose descriptor matches, starting a three-frame countdown.
 * @param descriptor Screen descriptor to close; a descriptor not on the stack has no effect.
 * @ghidraAddress USA: 0x8005e690
 */
void RequestMenuScreenClose(void *descriptor);

/** Request a fade to a fixed target screen, closing any active fade screen first.
 * @param targetScreen Screen to insert when the outgoing fade completes.
 * @param insertionScreen Screen before which to insert the fade, or null to append it.
 * @pre The screen-layer stack has capacity for a fade screen.
 * @ghidraAddress USA: 0x8005f854
 */
void RequestMenuScreenTransition(MenuScreenDescriptor *targetScreen,
                                 MenuScreenDescriptor *insertionScreen);

/**
 * Advance the close countdown of every closing layer by one frame and mark a layer for removal
 * once its countdown is zero or negative.
 * @ghidraAddress USA: 0x8005f0a4
 */
void AdvanceMenuScreenCloseCountdowns(void);

/**
 * Check whether a layer with the descriptor has a close request or a pending removal.
 * @param descriptor Screen descriptor to look up.
 * @return One when a matching layer is closing, or zero.
 * @ghidraAddress USA: 0x8005e7a4
 */
s32 IsFrontendScreenClosing(void *descriptor);

/**
 * Focus the first layer with the descriptor, or clear focus when no layer matches.
 * @param descriptor Screen descriptor to focus, or null to clear focus.
 * @ghidraAddress USA: 0x8005e6f4
 */
void FocusMenuScreen(void *descriptor);

/**
 * Check whether any layer of the stack uses the descriptor.
 * @param descriptor Screen descriptor to look up.
 * @return One when a layer matches, or zero.
 * @ghidraAddress USA: 0x8005e754
 */
s32 IsMenuScreenPresent(void *descriptor);

/**
 * Reset the fade phase and opacity and copy the game random state into the wipe seed.
 * @ghidraAddress USA: 0x8005f114
 */
void InitializeMenuFadeTransition(void);

/**
 * Fade phase, from MENU_FADE_OUT through MENU_FADE_IN.
 * @ghidraAddress USA: 0x8015c888
 */
extern s32 g_nFrontendTransitionPhase;

/**
 * Fade opacity, from zero to MENU_FADE_OPAQUE at the phase boundaries.
 * @ghidraAddress USA: 0x8015c894
 */
extern s32 g_nFrontendTransitionOpacity;

/**
 * Random seed of the scattered-tile wipe, copied from the game random state at fade start.
 * @ghidraAddress USA: 0x8015c898
 */
extern u64 g_qwFrontendWipeRandomSeed;

/**
 * Menu screen-layer stack in drawing order, with g_nMenuScreenCount entries in use. The fade
 * phase at 0x8015c888 follows the array, bounding it at eight layers.
 * @ghidraAddress USA: 0x8015c828
 */
extern MenuScreenLayer g_adFrontendScreenLayers[];

/**
 * Index of the layer whose callback is running, or MENU_SCREEN_INDEX_NONE between callbacks.
 * @ghidraAddress USA: 0x8009618c
 */
extern s32 g_nExecutingFrontendScreenLayerIndex;

/**
 * Index of the layer that receives controller input, or MENU_SCREEN_INDEX_NONE.
 * @ghidraAddress USA: 0x80096190
 */
extern s32 g_nFocusedFrontendScreenLayerIndex;

/**
 * Get the descriptor of the focused layer.
 * @return Focused descriptor, or null when the focus index is outside the stack.
 * @ghidraAddress USA: 0x8005e910
 */
void *GetFocusedMenuScreen(void);

/**
 * Wipe style for the opening half of the next fade, reset to TRANSITION_DIAGONAL_CORNERS when a
 * fade begins.
 * @ghidraAddress USA: 0x800961d4
 */
extern s32 g_nNextFrontendTransitionOpeningStyle;

/**
 * Per-update opacity increase for the opening half of the next fade, or zero to skip the overlay.
 * A fade start resets it to MENU_FADE_DEFAULT_STEP.
 * @ghidraAddress USA: 0x800961d8
 */
extern s32 g_nNextFrontendTransitionOpeningStep;

/**
 * Wipe style for the closing half of the next fade, reset to TRANSITION_TOP_TO_BOTTOM when a fade
 * begins.
 * @ghidraAddress USA: 0x800961dc
 */
extern s32 g_nNextFrontendTransitionClosingStyle;

/**
 * Per-update opacity decrease for the closing half of the next fade, or zero to skip the overlay.
 * A fade start resets it to MENU_FADE_DEFAULT_STEP.
 * @ghidraAddress USA: 0x800961e0
 */
extern s32 g_nNextFrontendTransitionClosingStep;

/**
 * Overlay colour of the next fade, with red in bits 0 to 7, green in bits 8 to 15, and blue in
 * bits 16 to 23. A fade start resets it to MENU_FADE_DEFAULT_COLOR.
 * @ghidraAddress USA: 0x800961e4
 */
extern u32 g_dwNextFrontendTransitionColor;

/**
 * Get the descriptor of the layer whose callback is running.
 * @return Executing descriptor, or null outside a layer callback.
 * @ghidraAddress USA: 0x8005e8dc
 */
void *GetCurrentMenuScreen(void);

/**
 * Set the wipe styles, opacity steps, and colour that the next fade copies when it begins.
 * @param openingStyle Transition pattern of the outgoing half, such as TRANSITION_DISSOLVE.
 * @param openingStep Per-update opacity increase of the outgoing half, or zero for no overlay.
 * @param closingStyle Transition pattern of the incoming half.
 * @param closingStep Per-update opacity decrease of the incoming half, or zero for no overlay.
 * @param color Overlay colour, red in the low byte, then green, then blue.
 * @ghidraAddress USA: 0x8005f9f4
 */
void SetMenuTransitionParameters(
    s32 openingStyle, s32 openingStep, s32 closingStyle, s32 closingStep, u32 color);

/**
 * Animation phase of the localised text banner, reset to zero when a banner starts.
 * @ghidraAddress USA: 0x8015c8a4
 */
extern f32 g_flLocalizedTextBannerPhase;

/**
 * Phase added to the banner phase on each update.
 * @ghidraAddress USA: 0x8004c018
 */
extern const f64 g_dLocalizedTextBannerPhaseStep;

/**
 * Banner phase at or beyond which the banner requests closure of its screen.
 * @ghidraAddress USA: 0x8004c020
 */
extern const f32 g_flLocalizedTextBannerClosePhase;

/** Advance the localised banner and request closure of its executing screen at the end phase.
 * Every active layer with the same descriptor receives the close flag and countdown. If no
 * screen is executing, the comparison descriptor is null.
 * @pre Banner phase state and the menu screen stack are initialised.
 * @ghidraAddress USA: 0x80060b24
 */
void UpdateAnimatedLocalizedTextBanner(void);

/**
 * Four-character locale code of the loaded interface string table, such as
 * MENU_LOCALIZATION_ENGLISH, or zero when no table is loaded.
 * @ghidraAddress USA: 0x80095f58
 */
extern u32 g_dwMenuLocalizationIdentifier;

/**
 * Number of layers in use in g_adFrontendScreenLayers.
 * @ghidraAddress USA: 0x80096188
 */
extern s32 g_nMenuScreenCount;

/**
 * Get the locale code of the loaded interface string table.
 * @return Four-character locale code, or zero when no table is loaded.
 * @ghidraAddress USA: 0x8005d830
 */
u32 GetMenuLocalizationIdentifier(void);

/**
 * Get the number of layers on the menu screen stack.
 * @return Layer count.
 * @ghidraAddress USA: 0x8005e80c
 */
s32 GetMenuScreenCount(void);

#endif
