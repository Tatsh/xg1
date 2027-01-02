#ifndef XG1_N64_TEXTRACEHUD_H
#define XG1_N64_TEXTRACEHUD_H

/**
 * @file
 * The text HUD of quarter-screen viewports: its layout, colours, font strings, and the routines
 * that draw each racer value as styled text.
 */

#include "n64/hud/elapsedlaptext.h"
#include "n64/hud/hud.h"
#include "n64/hud/laptimepopup.h"
#include "n64/hud/opponentmarkers.h"
#include "n64/hud/racehud.h"
#include "n64/hud/rearradar.h"
#include "n64/hud/weaponhud.h"
#include "printf.h"

/**
 * Race modes, element positions, and text layout of the quarter-screen text HUD. Positions are
 * in pixels from the viewport origin before the caller offset and the shake are added.
 */
enum {
    TEXT_HUD_SINGLE_HIGH_SCORE_MODE = 2, /*!< Single-player score mode, drawing score digits. */
    TEXT_HUD_SCORE_RANKING_MODE = 4,     /*!< Multiplayer score mode, drawing score text. */
    TEXT_HUD_SUPPRESSED_MODE = 12,       /*!< Attract mode, in which every race HUD is skipped. */
    TEXT_HUD_WEAPON_CAMERA_MODE = 1,     /*!< Racer camera mode that draws the weapon model. */
    TEXT_HUD_OFFSCREEN_MARKER_MODE = 1,  /*!< Marker mode selecting the compact marker image. */
    TEXT_HUD_MESSAGE_MINIMUM_RACERS = 3, /*!< Local players needed for the game-over message. */
    TEXT_HUD_BUFFER_CAPACITY = 8,        /*!< Bytes of each stack buffer for formatted numbers. */
    TEXT_HUD_RENDER_STATE_COMMANDS = 18, /*!< Commands in the shared HUD render-state list. */
    TEXT_HUD_PLACE_COUNT = 4,            /*!< Ordinal strings, from 1st through 4th. */
    TEXT_HUD_PLACE_CAPACITY = 4,         /*!< Bytes of each ordinal string with its terminator. */
    TEXT_HUD_FONT_HEIGHT = 5,            /*!< Styled-text font height of the text elements. */
    TEXT_HUD_REGION_WIDTH = 2,           /*!< Styled-text region width argument. */
    TEXT_HUD_REGION_HEIGHT = 2,          /*!< Styled-text region height argument. */
    TEXT_HUD_POSITION_X = 34,            /*!< Horizontal centre of the race-position text. */
    TEXT_HUD_POSITION_Y = 22,            /*!< Vertical position of the race-position text. */
    TEXT_HUD_BOOST_X = 26,               /*!< Horizontal position of the pickup count. */
    TEXT_HUD_BOOST_Y = 30,               /*!< Vertical position of the pickup count. */
    TEXT_HUD_COMPACT_BOOST_Y = 22,       /*!< Pickup-count row when finish detection is disabled. */
    TEXT_HUD_LAP_X = 154,                /*!< Right edge of the lap text. */
    TEXT_HUD_LAP_Y = 30,                 /*!< Vertical position of the lap text. */
    TEXT_HUD_SCORE_X = 154,              /*!< Right edge of the score text. */
    TEXT_HUD_SCORE_Y = 22,               /*!< Vertical position of the score text. */
    TEXT_HUD_CLOCK_X = 110,              /*!< Horizontal reference of the lap clock text. */
    TEXT_HUD_CLOCK_Y = 22,               /*!< Vertical position of the lap clock text. */
    TEXT_HUD_SPEED_X = 154,              /*!< Right edge of the speed text. */
    TEXT_HUD_SPEED_Y = 116,              /*!< Vertical position of the speed text. */
    TEXT_HUD_HEALTH_X = 27,              /*!< Horizontal position of the health label. */
    TEXT_HUD_HEALTH_Y = 108,             /*!< Vertical position of the health text. */
    TEXT_HUD_ENERGY_X = 26,              /*!< Horizontal position of the energy label. */
    TEXT_HUD_ENERGY_Y = 116,             /*!< Vertical position of the energy text. */
    TEXT_HUD_POPUP_X = 96,               /*!< Horizontal centre of the lap notices. */
    TEXT_HUD_POPUP_Y = 30,               /*!< Vertical position of the lap notices. */
    TEXT_HUD_RECORD_X_OFFSET = 10,       /*!< Leftward inset of the lap-record notice. */
    TEXT_HUD_RECORD_REGION_SIZE = 20,    /*!< Width and height arguments of the notice region. */
    TEXT_HUD_WEAPON_X = 134,             /*!< Horizontal position of the weapon model. */
    TEXT_HUD_WEAPON_Y = 70,              /*!< Vertical position of the weapon model. */
    TEXT_HUD_RADAR_X = 90,               /*!< Horizontal centre of the rear radar. */
    TEXT_HUD_RADAR_Y = 118,              /*!< Vertical position of the rear radar. */
    TEXT_HUD_RADAR_HALF_WIDTH = 26,      /*!< Horizontal radar limit from its centre, in pixels. */
    TEXT_HUD_RADAR_TEXTURE = 28,       /*!< HUD atlas descriptor index for compact radar markers. */
    TEXT_HUD_PULSE_PHASE_MASK = 15,    /*!< Tick bits of the first-place pulse phase. */
    TEXT_HUD_PULSE_DIRECTION_BIT = 16, /*!< Tick bit that reverses the pulse direction. */
    TEXT_HUD_PULSE_FRACTION_SHIFT = 8, /*!< Shift of the phase into a 12-bit fraction. */
    TEXT_HUD_POSITION_FONT_MAXIMUM = 16, /*!< First-place font height at the pulse start. */
    TEXT_HUD_POSITION_FONT_MINIMUM = 10, /*!< First-place font height at the pulse end. */
    TEXT_HUD_OPAQUE = 255,               /*!< Colour byte at the pulse start. */
    TEXT_HUD_HEALTH_VALUE_X_OFFSET = 12  /*!< Horizontal gap between health label and value. */
};

/** Shake range in pixels per unit of steering disruption. */
#define TEXT_HUD_SHAKE_SCALE (1.0 / 15.0)
/** Smallest shake range in pixels, compared in double precision. */
#define TEXT_HUD_MINIMUM_SHAKE 4.0
/** Smallest shake range in pixels, stored in single precision. */
#define TEXT_HUD_MINIMUM_SHAKE_FLOAT 4.0f
/** Fraction of the shake range subtracted to centre the random offset. */
#define TEXT_HUD_HALF_SHAKE 0.5
/** Multiplier converting frame-displacement magnitude to displayed speed. */
#define TEXT_HUD_SPEED_SCALE 3.0f
/** Notice opacity per remaining record-notification frame. */
#define TEXT_HUD_RECORD_FADE_SCALE 4.25
/** Scale of the weapon model in the text HUD. */
#define TEXT_HUD_WEAPON_SCALE 0.2f
/** Packed font colour of the race-position text and the lap-record notice. */
#define TEXT_HUD_POSITION_COLOR 0xff00ffffU
/** Packed font colour of the pickup count. */
#define TEXT_HUD_BOOST_COLOR 0xff0000ffU
/** Packed font colour of the lap text. */
#define TEXT_HUD_LAP_COLOR 0xffff00ffU
/** Packed font colour of the score text. */
#define TEXT_HUD_SCORE_COLOR 0xffffffffU
/** Packed font colour of the speed text. */
#define TEXT_HUD_SPEED_COLOR 0xffffff00U

/**
 * Render-state display list that every race HUD and the centred viewport message call first.
 *
 * @ghidraAddress USA: 0x80109158
 */
extern Gfx g_adTextRaceHudRenderState[TEXT_HUD_RENDER_STATE_COMMANDS];
/**
 * Wide-character lap-record notice, copied from the localised great-lap text with the pause texts.
 *
 * @ghidraAddress USA: 0x80175398
 */
extern u16 g_awHudLapRecordText[];
/** Zero-padded score format with a trailing line feed. @ghidraAddress USA: 0x8009cb68 */
extern const char g_szHudScoreFormat[];
/** Draw a zero-padded racer score when finish detection is enabled.
 * @param racer Readable racer with the current score.
 * @param x Horizontal text region position in screen pixels.
 * @param y Vertical text region position in screen pixels.
 * @pre Font state and display-list storage are initialised.
 * @ghidraAddress USA: 0x800c153c
 */
void DrawRacerScoreText(RacerPhysicsStateCandidate *racer, s32 x, s32 y);
/**
 * Styled-text command string `/mzcra` that draws one byte string. The position, score, speed,
 * and health texts use it.
 *
 * @ghidraAddress USA: 0x8009cb70
 */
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
 * @pre Font state, display-list storage, and lap-count configuration are initialised.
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
/**
 * Styled-text command string `/mzclrs` of the lap-record notice. Its arguments are layout
 * flags, font height, colour, opacity, the text region, and a wide-character string.
 *
 * @ghidraAddress USA: 0x8009c9a4
 */
extern const char g_szHudRecordTextFormat[];

/**
 * Draw the fading lap-record notice at a screen position and consume one display frame.
 * A zero frame count skips all font work. The notice uses the shared record-text buffer,
 * centred alignment, cyan colour, and a twenty-pixel text region.
 * @param racer Writable racer whose record-notification frame count is decremented if nonzero.
 * @param x Horizontal centre before the record-text inset.
 * @param y Vertical text position in screen pixels.
 * @param fontHeight Font height passed to the styled-text renderer.
 * @pre Font state, display-list storage, and the record-text buffer are available.
 * @ghidraAddress USA: 0x800bfa0c
 */
void DrawFadingRacerNotification(RacerPhysicsStateCandidate *racer, s32 x, s32 y, s32 fontHeight);
/** Font command format for the localised game-over heading.
 * @ghidraAddress USA: 0x8009cab8
 */
extern const char g_szHudGameOverTextFormat[];

/** Draw the localised game-over heading at the centre of a viewport's inset screen rectangle.
 * @param viewport Viewport pixel rectangle to clamp before centring.
 * @ghidraAddress USA: 0x800bfd7c
 */
void RenderCenteredViewportMessage(RaceViewportRectangleCandidate *viewport);
/**
 * Draw the health label and the racer's health as decimal text. An unfinished racer refreshes
 * cachedHudHealth from its truncated health, and a finished racer displays the cached value.
 * The colour is the gradient entry for the health times 0.32, clamped to the last entry.
 *
 * @param racer Racer state with readable health and writable cached health.
 * @param x Horizontal position of the label in screen pixels; the value starts 12 pixels right.
 * @param y Vertical text position in screen pixels.
 * @pre Font rendering has begun and graphics command storage is available.
 * @ghidraAddress USA: 0x800c18b4
 */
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
