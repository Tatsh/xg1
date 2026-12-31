#include "n64/scene/playlistrender.h"

#define MIN(a, b) ((a) <= (b) ? (a) : (b))
#define MAX(a, b) ((a) > (b) ? (a) : (b))
#define TEXT_FADE(phase)                                                                           \
    (((PLAYLIST_TEXT_HALF_PHASE - (phase)) < 0 ? PLAYLIST_TEXT_FIXED_ONE - (phase) : (phase)) /    \
     PLAYLIST_TEXT_ALPHA_DIVISOR)

void RenderScenePlaylistPresentation(void) {
    s32 pair;
    s32 phase;
    s32 alpha;
    s32 slidePhase;
    s32 linePhase;
    f32 firstOffset;
    f32 secondOffset;

    RenderScenePlaylistEntry(g_adScenePlaylistAnimations[g_nScenePlaylistCurrentEntry].state,
                             0,
                             PLAYLIST_TRANSITION_NONE,
                             g_nScenePlaylistCurrentOverlayEnabled);
    UpdateScenePlaylistSpatialSoundParameters(
        (ScenePlaylistAnimationPrefixCandidate *)
            g_adScenePlaylistAnimations[g_nScenePlaylistCurrentEntry]
                .state,
        g_pScenePlaylistSoundChannels + g_nScenePlaylistCurrentSoundChannelOffset,
        g_nScenePlaylistTransitionProgressFixed16);
    if (g_nScenePlaylistOutgoingEntry >= 0) {
        RenderScenePlaylistEntry(g_adScenePlaylistAnimations[g_nScenePlaylistOutgoingEntry].state,
                                 g_nScenePlaylistTransitionProgressFixed16,
                                 g_nScenePlaylistOutgoingTransitionPattern,
                                 g_nScenePlaylistOutgoingOverlayEnabled);
        UpdateScenePlaylistSpatialSoundParameters(
            (ScenePlaylistAnimationPrefixCandidate *)
                g_adScenePlaylistAnimations[g_nScenePlaylistOutgoingEntry]
                    .state,
            g_pScenePlaylistSoundChannels + g_nScenePlaylistOutgoingSoundChannelOffset,
            PLAYLIST_TEXT_FIXED_ONE - g_nScenePlaylistTransitionProgressFixed16);
    } else {
        UpdateScenePlaylistSpatialSoundParameters(
            0, g_pScenePlaylistSoundChannels + g_nScenePlaylistOutgoingSoundChannelOffset, 0);
    }
    gDPPipeSync(g_pGraphicsCommandWriteCursor++);
    gSPTexture(g_pGraphicsCommandWriteCursor++, 0xffff, 0xffff, 0, G_TX_RENDERTILE, G_ON);
    gDPSetCycleType(g_pGraphicsCommandWriteCursor++, G_CYC_1CYCLE);
    gSPClearGeometryMode(g_pGraphicsCommandWriteCursor++, G_FOG | G_LIGHTING);
    if ((u32)g_nScenePlaylistTextClockFixed16 <=
        PLAYLIST_TEXT_SLIDING_COUNT * PLAYLIST_TEXT_FIXED_ONE - 1) {
        pair = g_nScenePlaylistTextClockFixed16 / PLAYLIST_TEXT_FIXED_ONE;
        phase = g_nScenePlaylistTextClockFixed16 & PLAYLIST_TEXT_FRACTION_MASK;
        alpha = MAX(MIN(TEXT_FADE(phase), PLAYLIST_TEXT_OPAQUE), 0);
        slidePhase = phase * PLAYLIST_TEXT_SLIDE_RATE_NUMERATOR;
        linePhase = slidePhase / PLAYLIST_TEXT_SLIDE_RATE_DENOMINATOR;
        firstOffset = PLAYLIST_TEXT_SLIDE_DISTANCE - linePhase * PLAYLIST_TEXT_SLIDE_SCALE;
        firstOffset = firstOffset >= 0.0f ? firstOffset : 0.0f;
        firstOffset = firstOffset * firstOffset * firstOffset * PLAYLIST_TEXT_CUBIC_SCALE;
        linePhase =
            slidePhase / PLAYLIST_TEXT_SLIDE_RATE_DENOMINATOR - PLAYLIST_TEXT_SECOND_LINE_DELAY;
        secondOffset = PLAYLIST_TEXT_SLIDE_DISTANCE - linePhase * PLAYLIST_TEXT_SLIDE_SCALE;
        secondOffset = secondOffset >= 0.0f ? secondOffset : 0.0f;
        secondOffset = secondOffset * secondOffset * secondOffset * PLAYLIST_TEXT_CUBIC_SCALE;
        gSPMatrix(g_pGraphicsCommandWriteCursor++,
                  &g_adMenuOrthographicProjection,
                  G_MTX_PROJECTION | G_MTX_LOAD | G_MTX_NOPUSH);
        gSPMatrix(g_pGraphicsCommandWriteCursor++,
                  &g_sMenuIdentityMatrix,
                  G_MTX_MODELVIEW | G_MTX_LOAD | G_MTX_NOPUSH);
        BeginFontRendering(&g_pGraphicsCommandWriteCursor);
        SetFontQuadRenderMode(&g_pGraphicsCommandWriteCursor, 0);
        RenderFormattedStyledText(&g_pGraphicsCommandWriteCursor,
                                  "/mzcgl",
                                  0,
                                  PLAYLIST_TEXT_LARGE_FONT,
                                  PLAYLIST_TEXT_WHITE,
                                  PLAYLIST_TEXT_LIGHT_SHADOW,
                                  alpha);
        RenderFormattedStyledText(&g_pGraphicsCommandWriteCursor,
                                  "rs",
                                  -(s32)firstOffset,
                                  PLAYLIST_TEXT_SLIDING_FIRST_Y,
                                  PLAYLIST_TEXT_WIDTH,
                                  PLAYLIST_TEXT_HEIGHT,
                                  ResolveLocalizedMenuText(pair * 2 + PLAYLIST_TEXT_FIRST_LINE_ID));
        RenderFormattedStyledText(
            &g_pGraphicsCommandWriteCursor,
            "rs",
            (s32)secondOffset,
            PLAYLIST_TEXT_SLIDING_SECOND_Y,
            PLAYLIST_TEXT_WIDTH,
            PLAYLIST_TEXT_HEIGHT,
            ResolveLocalizedMenuText(pair * 2 + PLAYLIST_TEXT_SECOND_LINE_ID));
        EndFontRendering(&g_pGraphicsCommandWriteCursor);
    } else if ((u32)g_nScenePlaylistTextClockFixed16 <=
               PLAYLIST_TEXT_END * PLAYLIST_TEXT_FIXED_ONE - 1) {
        pair = (g_nScenePlaylistTextClockFixed16 / PLAYLIST_TEXT_FIXED_ONE -
                PLAYLIST_TEXT_SLIDING_COUNT) /
                   2 +
               PLAYLIST_TEXT_SLIDING_COUNT;
        phase = ((g_nScenePlaylistTextClockFixed16 -
                  PLAYLIST_TEXT_SLIDING_COUNT * PLAYLIST_TEXT_FIXED_ONE) /
                 2) &
                PLAYLIST_TEXT_FRACTION_MASK;
        pair += pair == PLAYLIST_TEXT_SKIPPED_PAIR;
        alpha = MAX(MIN(TEXT_FADE(phase), PLAYLIST_TEXT_OPAQUE), 0);
        gSPMatrix(g_pGraphicsCommandWriteCursor++,
                  &g_adMenuOrthographicProjection,
                  G_MTX_PROJECTION | G_MTX_LOAD | G_MTX_NOPUSH);
        gSPMatrix(g_pGraphicsCommandWriteCursor++,
                  &g_sMenuIdentityMatrix,
                  G_MTX_MODELVIEW | G_MTX_LOAD | G_MTX_NOPUSH);
        BeginFontRendering(&g_pGraphicsCommandWriteCursor);
        SetFontQuadRenderMode(&g_pGraphicsCommandWriteCursor, 0);
        RenderFormattedStyledText(&g_pGraphicsCommandWriteCursor,
                                  "/mcgl",
                                  0,
                                  PLAYLIST_TEXT_WHITE,
                                  PLAYLIST_TEXT_DARK_SHADOW,
                                  alpha);
        RenderFormattedStyledText(
            &g_pGraphicsCommandWriteCursor,
            "zrs",
            PLAYLIST_TEXT_LARGE_FONT,
            0,
            PLAYLIST_TEXT_STATIC_FIRST_Y,
            PLAYLIST_TEXT_WIDTH,
            PLAYLIST_TEXT_HEIGHT,
            ResolveLocalizedMenuText(pair * 2 + PLAYLIST_TEXT_SECOND_LINE_ID));
        RenderFormattedStyledText(&g_pGraphicsCommandWriteCursor,
                                  "zrs",
                                  PLAYLIST_TEXT_SMALL_FONT,
                                  0,
                                  PLAYLIST_TEXT_STATIC_SECOND_Y,
                                  PLAYLIST_TEXT_WIDTH,
                                  PLAYLIST_TEXT_HEIGHT,
                                  ResolveLocalizedMenuText(pair * 2 + PLAYLIST_TEXT_FIRST_LINE_ID));
        EndFontRendering(&g_pGraphicsCommandWriteCursor);
    }
    g_dwRaceHudRenderFrameCounter++;
}
