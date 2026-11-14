#ifndef XG1_MENU_H
#define XG1_MENU_H

#include "ultratypes.h"

typedef struct MenuScreenDescriptor MenuScreenDescriptor;

enum {
    MENU_STICK_RIGHT = 0x10000,
    MENU_STICK_LEFT = 0x20000,
    MENU_STICK_DOWN = 0x40000,
    MENU_STICK_UP = 0x80000
};

typedef struct {
    s32 connected;
    s32 stickY;
    s32 stickX;
    u32 heldButtons;
    u32 pressedButtons;
    u32 repeatedButtons;
    u32 previousButtons;
    s32 repeatTicks;
    s32 stickRepeatTicks;
} MenuControllerInput;

/** @ghidraAddress USA: 0x80096198 */
extern s32 g_nFrontendActiveControllerPort;

typedef struct {
    void *descriptor;
    u32 flags;
    s32 updateFrameCount;
} MenuScreenLayer;

/** @ghidraAddress USA: 0x80096194 */
extern s32 g_nFrontendControllerPortOverride;

enum { MENU_SCREEN_INDEX_NONE = -5 };

enum {
    MENU_SCREEN_ACTIVE = 2, /*!< Initial flags for a newly inserted screen layer. */
    MENU_SCREEN_CLOSE_REQUESTED = 4,
    MENU_SCREEN_REMOVAL_PENDING = 8,
    MENU_SCREEN_CLOSE_DELAY_FRAMES = 3
};

/** @ghidraAddress USA: 0x8005e690 */
void RequestMenuScreenClose(void *descriptor);

/** Request a fade to a fixed target screen, closing any active fade screen first.
 * @param targetScreen Screen to insert when the outgoing fade completes.
 * @param insertionScreen Screen before which to insert the fade, or null to append it.
 * @pre The screen-layer stack has capacity for a fade screen.
 * @ghidraAddress USA: 0x8005f854
 */
void RequestMenuScreenTransition(MenuScreenDescriptor *targetScreen,
                                 MenuScreenDescriptor *insertionScreen);

/** @ghidraAddress USA: 0x8005f0a4 */
void AdvanceMenuScreenCloseCountdowns(void);

/** @ghidraAddress USA: 0x8005e7a4 */
s32 IsFrontendScreenClosing(void *descriptor);

/** @ghidraAddress USA: 0x8005e6f4 */
void FocusMenuScreen(void *descriptor);

/** @ghidraAddress USA: 0x8005e754 */
s32 IsMenuScreenPresent(void *descriptor);

/** @ghidraAddress USA: 0x8005f114 */
void InitializeMenuFadeTransition(void);

/** @ghidraAddress USA: 0x8015c888 */
extern s32 g_nFrontendTransitionPhase;

/** @ghidraAddress USA: 0x8015c894 */
extern s32 g_nFrontendTransitionOpacity;

/** @ghidraAddress USA: 0x8015c898 */
extern u64 g_qwFrontendWipeRandomSeed;

/** @ghidraAddress USA: 0x8015c828 */
extern MenuScreenLayer g_adFrontendScreenLayers[];

/** @ghidraAddress USA: 0x8009618c */
extern s32 g_nExecutingFrontendScreenLayerIndex;

/** @ghidraAddress USA: 0x80096190 */
extern s32 g_nFocusedFrontendScreenLayerIndex;

/** @ghidraAddress USA: 0x8005e910 */
void *GetFocusedMenuScreen(void);

/** @ghidraAddress USA: 0x800961d4 */
extern s32 g_nNextFrontendTransitionOpeningStyle;

/** @ghidraAddress USA: 0x800961d8 */
extern s32 g_nNextFrontendTransitionOpeningStep;

/** @ghidraAddress USA: 0x800961dc */
extern s32 g_nNextFrontendTransitionClosingStyle;

/** @ghidraAddress USA: 0x800961e0 */
extern s32 g_nNextFrontendTransitionClosingStep;

/** @ghidraAddress USA: 0x800961e4 */
extern u32 g_dwNextFrontendTransitionColor;

/** @ghidraAddress USA: 0x8005e8dc */
void *GetCurrentMenuScreen(void);

/** @ghidraAddress USA: 0x8005f9f4 */
void SetMenuTransitionParameters(
    s32 openingStyle, s32 openingStep, s32 closingStyle, s32 closingStep, u32 color);

/** @ghidraAddress USA: 0x8015c8a4 */
extern f32 g_flLocalizedTextBannerPhase;

/** @ghidraAddress USA: 0x8004c018 */
extern const f64 g_dLocalizedTextBannerPhaseStep;

/** @ghidraAddress USA: 0x8004c020 */
extern const f32 g_flLocalizedTextBannerClosePhase;

/** Advance the localized banner and request closure of its executing screen at the end phase.
 * Every active layer with the same descriptor receives the close flag and countdown. If no
 * screen is executing, the comparison descriptor is null.
 * @pre Banner phase state and the menu screen stack are initialized.
 * @ghidraAddress USA: 0x80060b24
 */
void UpdateAnimatedLocalizedTextBanner(void);

/** @ghidraAddress USA: 0x80095f58 */
extern u32 g_dwMenuLocalizationIdentifier;

/** @ghidraAddress USA: 0x80096188 */
extern s32 g_nMenuScreenCount;

/** @ghidraAddress USA: 0x8005d830 */
u32 GetMenuLocalizationIdentifier(void);

/** @ghidraAddress USA: 0x8005e80c */
s32 GetMenuScreenCount(void);

#endif
