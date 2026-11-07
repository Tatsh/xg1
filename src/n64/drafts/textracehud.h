#ifndef XG1_TEXTRACEHUD_DRAFT_H
#define XG1_TEXTRACEHUD_DRAFT_H

#include "hud.h"
#include "printf.h"
#include "racehud.h"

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
    TEXT_HUD_RADAR_WIDTH = 26,
    TEXT_HUD_RADAR_HEIGHT = 28,
    TEXT_HUD_PULSE_PHASE_MASK = 15,
    TEXT_HUD_PULSE_DIRECTION_BIT = 16,
    TEXT_HUD_PULSE_FRACTION_SHIFT = 8,
    TEXT_HUD_POSITION_FONT_MAXIMUM = 16,
    TEXT_HUD_POSITION_FONT_MINIMUM = 10,
    TEXT_HUD_OPAQUE = 255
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

/** @ghidraAddress USA: 0x80109158 */
extern Gfx g_adTextRaceHudRenderState[TEXT_HUD_RENDER_STATE_COMMANDS];
/** @ghidraAddress USA: 0x80175398 */
extern u16 g_awHudLapRecordText[];
/** @ghidraAddress USA: 0x8009cb68 */
extern const char g_szHudScoreFormat[];
/** @ghidraAddress USA: 0x8009cb70 */
extern const char g_szHudAsciiTextFormat[];
/** @ghidraAddress USA: 0x8009cba8 */
extern const char g_szHudLapTextFormat[];
/** @ghidraAddress USA: 0x8009cbb0 */
extern const char g_szHudLapTotalLabel[];
/** @ghidraAddress USA: 0x8009cbb4 */
extern const char g_szHudBoostTextFormat[];
/** @ghidraAddress USA: 0x8009cbbc */
extern const char g_szHudBoostLabel[];
/** @ghidraAddress USA: 0x8009c9a4 */
extern const char g_szHudRecordTextFormat[];

/** @ghidraAddress USA: 0x800bfd7c */
void RenderCenteredViewportMessage(RaceViewportRectangleCandidate *viewport);
/** @ghidraAddress USA: 0x800c15cc */
void DrawRacerRaceClockText(RacerPhysicsStateCandidate *racer, s32 x, s32 y);
/** @ghidraAddress USA: 0x800c18b4 */
void DrawRacerHealthText(RacerPhysicsStateCandidate *racer, s32 x, s32 y);
/** @ghidraAddress USA: 0x800bfaf4 */
void DrawRacerLapTimePopup(RacerPhysicsStateCandidate *racer, s32 x, s32 y, s32 fontHeight);
/** @ghidraAddress USA: 0x800ba9e0 */
void DrawRacerWeaponHudModel(RacerPhysicsStateCandidate *racer, s32 x, s32 y, f32 scale);
/** @ghidraAddress USA: 0x800be51c */
void DrawOffscreenOpponentMarkers(RacerPhysicsStateCandidate *racer,
                                  RaceViewportRectangleCandidate *viewport,
                                  RaceViewportCameraCandidate *camera,
                                  s32 mode);
/** @ghidraAddress USA: 0x800bde7c */
void DrawForwardRacerRadar(RacerPhysicsStateCandidate *racer,
                           RaceViewportRectangleCandidate *viewport,
                           RaceViewportCameraCandidate *camera,
                           f32 x,
                           f32 y,
                           s32 width,
                           s32 height);

#endif
