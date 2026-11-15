#ifndef XG1_TEXTRACEHUD_DRAFT_H
#define XG1_TEXTRACEHUD_DRAFT_H

#include "hud.h"
#include "n64/drafts/laptimepopup.h"
#include "n64/drafts/opponentmarkers.h"
#include "n64/elapsedlaptext.h"
#include "n64/weaponhud.h"
#include "printf.h"
#include "racehud.h"
#include "rearradar.h"

enum {
    TEXT_HUD_SINGLE_HIGH_SCORE_MODE = 2,
    TEXT_HUD_SCORE_RANKING_MODE = 4,
    TEXT_HUD_SUPPRESSED_MODE = 12,
    TEXT_HUD_WEAPON_CAMERA_MODE = 1,
    TEXT_HUD_OFFSCREEN_MARKER_MODE = 1,
    TEXT_HUD_MESSAGE_MINIMUM_RACERS = 3,
    TEXT_HUD_BUFFER_CAPACITY = 8,
    TEXT_HUD_RENDER_STATE_COMMANDS = 18,
    TEXT_HUD_PLACE_COUNT = 4,
    TEXT_HUD_PLACE_CAPACITY = 4,
    TEXT_HUD_FONT_HEIGHT = 5,
    TEXT_HUD_REGION_WIDTH = 2,
    TEXT_HUD_REGION_HEIGHT = 2,
    TEXT_HUD_POSITION_X = 34,
    TEXT_HUD_POSITION_Y = 22,
    TEXT_HUD_BOOST_X = 26,
    TEXT_HUD_BOOST_Y = 30,
    TEXT_HUD_COMPACT_BOOST_Y = 22,
    TEXT_HUD_LAP_X = 154,
    TEXT_HUD_LAP_Y = 30,
    TEXT_HUD_SCORE_X = 154,
    TEXT_HUD_SCORE_Y = 22,
    TEXT_HUD_CLOCK_X = 110,
    TEXT_HUD_CLOCK_Y = 22,
    TEXT_HUD_SPEED_X = 154,
    TEXT_HUD_SPEED_Y = 116,
    TEXT_HUD_HEALTH_X = 27,
    TEXT_HUD_HEALTH_Y = 108,
    TEXT_HUD_ENERGY_X = 26,
    TEXT_HUD_ENERGY_Y = 116,
    TEXT_HUD_POPUP_X = 96,
    TEXT_HUD_POPUP_Y = 30,
    TEXT_HUD_RECORD_X_OFFSET = 10,
    TEXT_HUD_RECORD_REGION_SIZE = 20,
    TEXT_HUD_WEAPON_X = 134,
    TEXT_HUD_WEAPON_Y = 70,
    TEXT_HUD_RADAR_X = 90,
    TEXT_HUD_RADAR_Y = 118,
    TEXT_HUD_RADAR_HALF_WIDTH = 26, /*!< Horizontal radar limit from its centre, in pixels. */
    TEXT_HUD_RADAR_TEXTURE = 28,    /*!< HUD atlas descriptor index for compact radar markers. */
    TEXT_HUD_PULSE_PHASE_MASK = 15,
    TEXT_HUD_PULSE_DIRECTION_BIT = 16,
    TEXT_HUD_PULSE_FRACTION_SHIFT = 8,
    TEXT_HUD_POSITION_FONT_MAXIMUM = 16,
    TEXT_HUD_POSITION_FONT_MINIMUM = 10,
    TEXT_HUD_OPAQUE = 255,
    TEXT_HUD_HEALTH_VALUE_X_OFFSET = 12 /*!< Horizontal gap between health label and value. */
};

#define TEXT_HUD_SHAKE_SCALE (1.0 / 15.0)
#define TEXT_HUD_MINIMUM_SHAKE 4.0
#define TEXT_HUD_MINIMUM_SHAKE_FLOAT 4.0f
#define TEXT_HUD_HALF_SHAKE 0.5
#define TEXT_HUD_SPEED_SCALE 3.0f
#define TEXT_HUD_ENERGY_PALETTE_SCALE 0.32
#define TEXT_HUD_RECORD_FADE_SCALE 4.25
#define TEXT_HUD_WEAPON_SCALE 0.2f
#define TEXT_HUD_POSITION_COLOR 0xff00ffffU
#define TEXT_HUD_BOOST_COLOR 0xff0000ffU
#define TEXT_HUD_LAP_COLOR 0xffff00ffU
#define TEXT_HUD_SCORE_COLOR 0xffffffffU
#define TEXT_HUD_SPEED_COLOR 0xffffff00U

/** Display-speed multiplier used by the standalone racer speed text; value is 3.0f.
 * @ghidraAddress USA: 0x8009cb7c
 */
extern const f32 g_flTextHudSpeedScale;

/** @ghidraAddress USA: 0x80109158 */
extern Gfx g_adTextRaceHudRenderState[TEXT_HUD_RENDER_STATE_COMMANDS];
/** @ghidraAddress USA: 0x80175398 */
extern u16 g_awHudLapRecordText[];
/** Zero-padded score format with a trailing line feed. @ghidraAddress USA: 0x8009cb68 */
extern const char g_szHudScoreFormat[];
/** Draw a zero-padded racer score when finish detection is enabled.
 * @param racer Readable racer with the current score.
 * @param x Horizontal text region position in screen pixels.
 * @param y Vertical text region position in screen pixels.
 * @pre Font state and display-list storage are initialized.
 * @ghidraAddress USA: 0x800c153c
 */
void DrawRacerScoreText(RacerPhysicsStateCandidate *racer, s32 x, s32 y);
/** @ghidraAddress USA: 0x8009cb70 */
extern const char g_szHudAsciiTextFormat[];
/** Health label rendered beside its numeric value.
 * @ghidraAddress USA: 0x8009cb80
 */
extern const char g_szHudHealthLabel[];
/** Health-to-palette scale.
 * @ghidraAddress USA: 0x8009cb88
 */
extern const f64 g_dHudHealthPaletteScale;
/** Styled-text commands for right-aligned lap count and total label.
 * @ghidraAddress USA: 0x8009cba8
 */
extern const char g_szHudLapTextFormat[];
/** Byte string containing the lap-total suffix `/3`.
 * @ghidraAddress USA: 0x8009cbb0
 */
extern const char g_szHudLapTotalLabel[];

/** Draw the current racer lap followed by the lap-total suffix.
 * Any nonzero signed lap is decremented before the upper lap-count clamp.
 * Finish-detection disable suppresses rendering entirely.
 * @param racer Readable racer with path progress at the verified field offset.
 * @param x Horizontal text region position in screen pixels.
 * @param y Vertical text region position in screen pixels.
 * @pre Font state, display-list storage, and lap-count configuration are initialized.
 * @ghidraAddress USA: 0x800c1b18
 */
void DrawRacerLapText(RacerPhysicsStateCandidate *racer, s32 x, s32 y);
/** Styled-text command format used to draw the boost-charge count.
 * @ghidraAddress USA: 0x8009cbb4
 */
extern const char g_szHudBoostTextFormat[];
/** Boost-charge label passed to the styled-text formatter.
 * @ghidraAddress USA: 0x8009cbbc
 */
extern const char g_szHudBoostLabel[];

/** Draw the racer's boost-charge count with the shared HUD label and style.
 * @param racer Readable racer whose boost timer count is displayed.
 * @param x Horizontal text position in pixels.
 * @param y Vertical text position in pixels.
 * @pre Font state and graphics command storage are initialised.
 * @ghidraAddress USA: 0x800c1bac
 */
void DrawRacerPickupCountText(RacerPhysicsStateCandidate *racer, s32 x, s32 y);
/** @ghidraAddress USA: 0x8009c9a4 */
extern const char g_szHudRecordTextFormat[];

/**
 * Draw the fading lap-record notice at a screen position and consume one display frame.
 * A zero frame count skips all font work. The notice uses the shared record-text buffer,
 * centered alignment, cyan color, and a twenty-pixel text region.
 * @param racer Writable racer whose record-notification frame count is decremented if nonzero.
 * @param x Horizontal center before the record-text inset.
 * @param y Vertical text position in screen pixels.
 * @param fontHeight Font height passed to the styled-text renderer.
 * @pre Font state, display-list storage, and the record-text buffer are available.
 * @ghidraAddress USA: 0x800bfa0c
 */
void DrawFadingRacerNotification(RacerPhysicsStateCandidate *racer, s32 x, s32 y, s32 fontHeight);
/** Font command format for the localized game-over heading.
 * @ghidraAddress USA: 0x8009cab8
 */
extern const char g_szHudGameOverTextFormat[];

/** Draw the localized game-over heading at the center of a viewport's inset screen rectangle.
 * @param viewport Viewport pixel rectangle to clamp before centering.
 * @ghidraAddress USA: 0x800bfd7c
 */
void RenderCenteredViewportMessage(RaceViewportRectangleCandidate *viewport);
/** @ghidraAddress USA: 0x800c18b4 */
void DrawRacerHealthText(RacerPhysicsStateCandidate *racer, s32 x, s32 y);

/** Draw a racer's cached or measured speed as right-aligned decimal text.
 * An unfinished racer refreshes cachedHudSpeed from frame displacement.
 * @param racer Racer state with readable displacement and writable cached speed.
 * @param x Text origin X in pixels.
 * @param y Text origin Y in pixels.
 * @pre Font rendering is initialised and display-list storage is available.
 * @ghidraAddress USA: 0x800c17e4
 */
void DrawRacerSpeedText(RacerPhysicsStateCandidate *racer, s32 x, s32 y);

#endif
