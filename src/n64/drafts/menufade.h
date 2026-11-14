#ifndef XG1_N64_DRAFTS_MENUFADE_H
#define XG1_N64_DRAFTS_MENUFADE_H

#include "n64/menu.h"

/** Fade phases, selector values, opacity endpoint, and insertion flags. */
enum {
    MENU_FADE_OUT = 0,      /*!< Increase opacity and close layers before the fade screen. */
    MENU_FADE_LOAD = 1,     /*!< Wait for the fade screen to become first, then load the target. */
    MENU_FADE_IN = 2,       /*!< Decrease opacity and request fade-screen closure. */
    MENU_FADE_OPAQUE = 255, /*!< Full opacity at the phase boundaries. */
    MENU_FADE_FIRST = -4,   /*!< Select the first screen. */
    MENU_FADE_CURRENT = -3, /*!< Select the executing screen, or first if outside a callback. */
    MENU_FADE_AFTER_CURRENT = -2,    /*!< Select after the executing screen, or the stack end. */
    MENU_FADE_END = -1,              /*!< Select the index after the final active screen. */
    MENU_FADE_FOCUS = 1,             /*!< Focus the inserted target screen. */
    MENU_FADE_CLEAR_FRAMEBUFFER = 1, /*!< Request framebuffer clearing before menu rendering. */
    MENU_FADE_DEFAULT_STEP = 4,      /*!< Initial pending transition step after insertion. */
    MENU_FADE_DEFAULT_COLOR = 0x00ffffff, /*!< White pending transition colour. */
    MENU_FADE_COLOR_CHANNEL_MASK = 0xff   /*!< Isolate one packed transition colour channel. */
};

/** Factory for a transition target, called only when the fixed target is null.
 * @param context Opaque context supplied to the fade-screen update callback.
 * @return Target descriptor passed directly to screen insertion, including a null result.
 */
typedef MenuScreenDescriptor *(*FrontendTransitionScreenFactory)(void *context);

/** Request a fade that creates its target screen through a callback.
 * Active fade layers are marked for closure before the new fade is inserted.
 * @param factory Callback used to create the target when the outgoing fade completes.
 * @param insertionScreen Screen before which to insert the fade, or null to append it.
 * @pre The screen-layer stack has capacity for a fade screen.
 * @ghidraAddress USA: 0x8005f924
 */
void TransitionUsingFrontendScreenFactory(FrontendTransitionScreenFactory factory,
                                          MenuScreenDescriptor *insertionScreen);

/** Fade-screen initialise, cleanup, update, and render callbacks, in order.
 * Only the four-pointer prefix is exposed. Do not allocate or copy a full descriptor with it.
 * The descriptor address identifies the first active layer that permits target loading.
 * @ghidraAddress USA: 0x800961ac
 */
extern void (*g_apfnFrontendTransitionCallbacks[4])(void *context);
/** Transient-message initialise, cleanup, update, and render callbacks, in order.
 * Only the four-pointer prefix is exposed; the full descriptor remains incomplete.
 * The descriptor address is excluded from prior-screen tracking.
 * @ghidraAddress USA: 0x800961e8
 */
extern void (*g_apfnTransientInterfaceMessageCallbacks[4])(void *context);
/** Controller Pak initialise, cleanup, update, and render callbacks, in order.
 * Only the four-pointer prefix is exposed; the full descriptor remains incomplete.
 * The descriptor address is excluded from prior-screen tracking.
 * @ghidraAddress USA: 0x8009759c
 */
extern void (*g_apfnPakOperationCallbacks[4])(void *context);
/** Four-byte nonzero request to clear the framebuffer before menu drawing.
 * @ghidraAddress USA: 0x80095f40
 */
extern s32 g_nClearFramebufferBeforeMenuDraw;
/** Signed opacity increment during the outgoing fade; zero completes immediately.
 * @ghidraAddress USA: 0x800961c4
 */
extern s32 g_nFrontendTransitionOpeningStep;
/** Active outgoing transition style copied from the pending settings.
 * @ghidraAddress USA: 0x800961c0
 */
extern s32 g_nFrontendTransitionOpeningStyle;
/** Active incoming transition style copied from the pending settings.
 * @ghidraAddress USA: 0x800961c8
 */
extern s32 g_nFrontendTransitionClosingStyle;
/** Signed opacity decrement during the incoming fade; zero completes immediately.
 * @ghidraAddress USA: 0x800961cc
 */
extern s32 g_nFrontendTransitionClosingStep;
/** Active transition colour copied from the pending settings.
 * @ghidraAddress USA: 0x800961d0
 */
extern u32 g_dwFrontendTransitionColor;
/** Fixed target descriptor; a nonnull value takes precedence over the factory.
 * @ghidraAddress USA: 0x8015c88c
 */
extern MenuScreenDescriptor *g_pFrontendTransitionTargetScreen;
/** Optional target factory, used when the fixed target is null.
 * @ghidraAddress USA: 0x8015c890
 */
extern FrontendTransitionScreenFactory g_pFrontendTransitionScreenFactory;

/** Replace the menu localisation resource and publish its identifier after successful loading.
 * @param identifier Localisation identifier to publish if resource allocation succeeds.
 * @return One for a nonzero resource handle, or zero after allocation failure.
 * @ghidraAddress USA: 0x8005d7a8
 */
s32 LoadMenuLocalization(u32 identifier);
/** Insert a screen at a direct index or a negative selector relative to the executing layer.
 * @param descriptor Screen descriptor to insert.
 * @param index Insertion index or MENU_FADE_FIRST through MENU_FADE_END selector.
 * @param flags Low bit requests focus for the inserted screen.
 * @pre Stack storage permits an additional layer; resolved insertion index is valid.
 * @ghidraAddress USA: 0x8005e538
 */
void InsertMenuScreen(MenuScreenDescriptor *descriptor, s32 index, u32 flags);

/** Begin a fade transition at the requested screen's position in the layer stack.
 * Capture pending opening/closing style, speed, and colour, then restore defaults.
 * Search for the supplied descriptor and insert the fade screen before it, or at
 * the end if absent. Negative selector handling is preserved if the scan index wraps.
 * @param descriptor Screen descriptor to locate in the active layer stack.
 * @pre The layer count is nonnegative and within allocated storage; insertion has
 * capacity for one additional screen. Shared transition settings are initialised.
 * @ghidraAddress USA: 0x8005f6bc
 */
void BeginFrontendScreenTransition(MenuScreenDescriptor *descriptor);

/** Draw the active fade pattern with clamped opacity and packed RGB channels.
 * The loading phase draws fully opaque colour. An opening or closing phase with
 * a zero step draws nothing. Styles outside the pattern table use a solid fill.
 * @pre Transition state is initialised and the active graphics command buffer
 * has sufficient capacity for the selected pattern.
 * @ghidraAddress USA: 0x8005f528
 */
void RenderMenuScreenFadeOverlay(void);

/**
 * Advance the outgoing fade, target loading, or incoming fade for the current phase.
 * Outgoing completion closes all matching descriptors before the fade screen, preserving the
 * last prior screen except transient-message and Controller Pak layers. Loading waits until the
 * fade screen is first. If the layer after the active stack also identifies the fade screen,
 * compact resources and apply a nonzero changed pending localisation identifier. Insert the fixed
 * target or factory result; without either, request closure of the executing screen. Incoming
 * completion also requests closure of the executing screen. Closure marks every matching layer
 * and sets its countdown to three. Opacity can exceed its nominal range between phase boundaries.
 * @param context Opaque value forwarded unchanged to the optional target factory.
 * @pre Outgoing completion can find a fade descriptor in readable layer storage. Screen count is
 * nonnegative and within allocated storage. Executing indices and the stack-end entry consulted
 * during loading are readable. Signed opacity arithmetic and scan counters do not overflow.
 * @ghidraAddress USA: 0x8005f154
 */
void UpdateMenuScreenFadeTransition(void *context);

#endif
