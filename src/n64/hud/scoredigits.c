#include "n64/graphics/screenwaving.h"
#include "n64/hud/fullracehud.h"

enum {
    SCORE_DIGIT_TEXTURE_BASE = 6,
    SCORE_DECIMAL_BASE = 10,
    SCORE_HUNDREDS_DIVISOR = 100,
    SCORE_HUNDREDS_X = 32,
    SCORE_TENS_X = 40,
    SCORE_ONES_X = 48,
    SCORE_WHITE_COMPONENT = 255
};

void DrawRacerScoreDigits(RacerPhysicsStateCandidate *racer, s32 x, s32 y) {
    s32 hundreds;
    s32 score;
    s32 tens;

    if (g_sPhysicsRaceConfiguration.mode == RACE_CONFIGURATION_MULTIPLAYER_SCORE) {
        DrawScreenWavingArtwork(x, y);
    }
    gSPDisplayList(g_pGraphicsCommandWriteCursor++, g_adRaceHudTextureSetup);
    gDPSetPrimColor(g_pGraphicsCommandWriteCursor++,
                    0,
                    0,
                    SCORE_WHITE_COMPONENT,
                    SCORE_WHITE_COMPONENT,
                    SCORE_WHITE_COMPONENT,
                    SCORE_WHITE_COMPONENT);

    score = racer->score;
    hundreds = score / SCORE_HUNDREDS_DIVISOR;
    DrawPalettedTextureRectangle(
        &g_pRaceHudTextures[SCORE_DIGIT_TEXTURE_BASE + hundreds], x + SCORE_HUNDREDS_X, y);
    tens = score / SCORE_DECIMAL_BASE;
    DrawPalettedTextureRectangle(
        &g_pRaceHudTextures[SCORE_DIGIT_TEXTURE_BASE + tens % SCORE_DECIMAL_BASE],
        x + SCORE_TENS_X,
        y);
    DrawPalettedTextureRectangle(
        &g_pRaceHudTextures[SCORE_DIGIT_TEXTURE_BASE + score % SCORE_DECIMAL_BASE],
        x + SCORE_ONES_X,
        y);
}
