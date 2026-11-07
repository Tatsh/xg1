#include "playlistentry.h"

void RenderScenePlaylistEntry(SceneAnimationState *animation,
                              s32 progressFixed16,
                              s32 transitionPattern,
                              s32 overlayEnabled) {
    s32 initialized = 0;
    s32 time, x, i, opacity;
    u16 character[2];
    u16 secondCharacter[2];

    g_nScreenTransitionProgressFixed16 = progressFixed16;
    g_nScreenTransitionPattern = transitionPattern;
    g_nScreenTransitionDepthOnly = 0;
    gDPPipeSync(g_pGraphicsCommandWriteCursor++);
    gSPFogPosition(
        g_pGraphicsCommandWriteCursor++, PLAYLIST_ENTRY_FOG_NEAR, PLAYLIST_ENTRY_FOG_FAR);
    gDPSetFogColor(g_pGraphicsCommandWriteCursor++, 0, 0, 0, PLAYLIST_ENTRY_WHITE);
    UpdateAndDrawSceneAnimationSlots(animation);
    if (animation == g_adScenePlaylistAnimations[PLAYLIST_ENTRY_FIRST_TITLE].state) {
        time = PLAYLIST_ENTRY_MAX((s32)animation->frame - PLAYLIST_ENTRY_FIRST_TITLE_DELAY, 0);
        if (time > 0) {
            BeginFontRendering(&g_pGraphicsCommandWriteCursor);
            gDPSetRenderMode(g_pGraphicsCommandWriteCursor++,
                             PLAYLIST_ENTRY_TRANSLUCENT_RENDER_MODE,
                             G_RM_NOOP2);
            gDPSetDepthSource(g_pGraphicsCommandWriteCursor++, G_ZS_PRIM);
            gDPSetPrimDepth(g_pGraphicsCommandWriteCursor++, PLAYLIST_ENTRY_TITLE_DEPTH, 0);
            gSPTexture(g_pGraphicsCommandWriteCursor++, 0xffff, 0xffff, 0, G_TX_RENDERTILE, G_ON);
            gSPClearGeometryMode(g_pGraphicsCommandWriteCursor++, G_FOG | G_LIGHTING);
            gSPMatrix(g_pGraphicsCommandWriteCursor++,
                      &g_adMenuOrthographicProjection,
                      G_MTX_PROJECTION | G_MTX_LOAD | G_MTX_NOPUSH);
            gSPMatrix(g_pGraphicsCommandWriteCursor++,
                      &g_sMenuIdentityMatrix,
                      G_MTX_MODELVIEW | G_MTX_LOAD | G_MTX_NOPUSH);
            opacity = time * PLAYLIST_ENTRY_TITLE_FADE_RATE;
            if (opacity > PLAYLIST_ENTRY_WHITE) {
                opacity = PLAYLIST_ENTRY_WHITE;
            }
            RenderFormattedStyledText(&g_pGraphicsCommandWriteCursor,
                                      g_szPlaylistTrademarkFormat,
                                      PLAYLIST_ENTRY_TM_FONT_HEIGHT,
                                      PLAYLIST_ENTRY_FOREGROUND_RGB,
                                      opacity,
                                      PLAYLIST_ENTRY_TM_X,
                                      PLAYLIST_ENTRY_TM_Y,
                                      1,
                                      1,
                                      g_szPlaylistTrademarkText);
            SetFontQuadRenderMode(&g_pGraphicsCommandWriteCursor, 0);
            RenderFormattedStyledText(&g_pGraphicsCommandWriteCursor,
                                      g_szPlaylistTitleStyleFormat,
                                      PLAYLIST_ENTRY_TITLE_FONT_HEIGHT,
                                      PLAYLIST_ENTRY_FIRST_CHARACTER_SPACING,
                                      PLAYLIST_ENTRY_FOREGROUND_RGB,
                                      PLAYLIST_ENTRY_SHADOW_RGB);
            x = (PLAYLIST_TEXT_WIDTH - (u16)CalculateFontTextWidth(g_awPlaylistFirstTitle)) / 2;
            for (i = 0; g_awPlaylistFirstTitle[i]; i++) {
                character[0] = g_awPlaylistFirstTitle[i];
                character[1] = 0;
                opacity = (time - i) << PLAYLIST_ENTRY_GLYPH_FADE_SHIFT;
                if (opacity > 0) {
                    if (opacity > PLAYLIST_ENTRY_WHITE) {
                        opacity = PLAYLIST_ENTRY_WHITE;
                    }
                    RenderFormattedStyledText(&g_pGraphicsCommandWriteCursor,
                                              g_szPlaylistTitleGlyphFormat,
                                              opacity,
                                              x,
                                              PLAYLIST_ENTRY_FIRST_TITLE_Y,
                                              1,
                                              1,
                                              character);
                }
                x += (u16)CalculateFontTextWidth(character) + g_nFontCharacterSpacing;
            }
            EndFontRendering(&g_pGraphicsCommandWriteCursor);
            gDPSetDepthSource(g_pGraphicsCommandWriteCursor++, G_ZS_PIXEL);
        }
    } else if (animation == g_adScenePlaylistAnimations[PLAYLIST_ENTRY_SECOND_TITLE].state) {
        time = PLAYLIST_ENTRY_MAX((s32)animation->frame - PLAYLIST_ENTRY_SECOND_TITLE_DELAY, 0);
        if (time > 0) {
            BeginSpriteRendering(&g_pGraphicsCommandWriteCursor);
            gDPSetRenderMode(g_pGraphicsCommandWriteCursor++,
                             PLAYLIST_ENTRY_TRANSLUCENT_RENDER_MODE,
                             G_RM_NOOP2);
            gDPSetCombineMode(
                g_pGraphicsCommandWriteCursor++, G_CC_MODULATEIA_PRIM, G_CC_MODULATEIA_PRIM);
            opacity = time * PLAYLIST_ENTRY_SPRITE_FADE_RATE;
            if (opacity > PLAYLIST_ENTRY_WHITE) {
                opacity = PLAYLIST_ENTRY_WHITE;
            }
            gDPSetPrimColor(g_pGraphicsCommandWriteCursor++,
                            0,
                            0,
                            PLAYLIST_ENTRY_WHITE,
                            PLAYLIST_ENTRY_WHITE,
                            PLAYLIST_ENTRY_WHITE,
                            opacity);
            gDPSetDepthSource(g_pGraphicsCommandWriteCursor++, G_ZS_PRIM);
            gDPSetPrimDepth(g_pGraphicsCommandWriteCursor++, PLAYLIST_ENTRY_TITLE_DEPTH, 0);
            RenderSpriteWithUniformScale(
                &g_pGraphicsCommandWriteCursor,
                GetResourceHandlePointer(g_wScenePlaylistEntrySpriteHandle),
                0,
                PLAYLIST_ENTRY_SPRITE_X,
                PLAYLIST_ENTRY_SPRITE_Y,
                PLAYLIST_ENTRY_SPRITE_SCALE);
            EndSpriteRendering(&g_pGraphicsCommandWriteCursor);
            BeginFontRendering(&g_pGraphicsCommandWriteCursor);
            SetFontQuadRenderMode(&g_pGraphicsCommandWriteCursor, 0);
            gDPSetRenderMode(g_pGraphicsCommandWriteCursor++,
                             PLAYLIST_ENTRY_TRANSLUCENT_RENDER_MODE,
                             G_RM_NOOP2);
            gSPTexture(g_pGraphicsCommandWriteCursor++, 0xffff, 0xffff, 0, G_TX_RENDERTILE, G_ON);
            gSPClearGeometryMode(g_pGraphicsCommandWriteCursor++, G_FOG | G_LIGHTING);
            gSPMatrix(g_pGraphicsCommandWriteCursor++,
                      &g_adMenuOrthographicProjection,
                      G_MTX_PROJECTION | G_MTX_LOAD | G_MTX_NOPUSH);
            gSPMatrix(g_pGraphicsCommandWriteCursor++,
                      &g_sMenuIdentityMatrix,
                      G_MTX_MODELVIEW | G_MTX_LOAD | G_MTX_NOPUSH);
            RenderFormattedStyledText(&g_pGraphicsCommandWriteCursor,
                                      g_szPlaylistTitleStyleFormat,
                                      PLAYLIST_ENTRY_TITLE_FONT_HEIGHT,
                                      PLAYLIST_ENTRY_SECOND_CHARACTER_SPACING,
                                      PLAYLIST_ENTRY_FOREGROUND_RGB,
                                      PLAYLIST_ENTRY_SHADOW_RGB);
            x = (PLAYLIST_TEXT_WIDTH - (u16)CalculateFontTextWidth(g_awPlaylistSecondTitle)) / 2;
            for (i = 0; g_awPlaylistSecondTitle[i]; i++) {
                secondCharacter[0] = g_awPlaylistSecondTitle[i];
                secondCharacter[1] = 0;
                opacity = (time - i * PLAYLIST_ENTRY_SECOND_GLYPH_DELAY_NUMERATOR /
                                      PLAYLIST_ENTRY_SECOND_GLYPH_DELAY_DENOMINATOR)
                          << PLAYLIST_ENTRY_GLYPH_FADE_SHIFT;
                if (opacity > 0) {
                    if (opacity > PLAYLIST_ENTRY_WHITE) {
                        opacity = PLAYLIST_ENTRY_WHITE;
                    }
                    RenderFormattedStyledText(&g_pGraphicsCommandWriteCursor,
                                              g_szPlaylistTitleGlyphFormat,
                                              opacity,
                                              x,
                                              PLAYLIST_ENTRY_SECOND_TITLE_Y,
                                              1,
                                              1,
                                              secondCharacter);
                }
                x += (u16)CalculateFontTextWidth(secondCharacter) + g_nFontCharacterSpacing;
            }
            EndFontRendering(&g_pGraphicsCommandWriteCursor);
            gDPSetDepthSource(g_pGraphicsCommandWriteCursor++, G_ZS_PIXEL);
        }
    }
    if (g_nScreenTransitionProgressFixed16 <= PLAYLIST_ENTRY_FLARE_PROGRESS_LIMIT) {
        ScenePlaylistAnimationPrefixCandidate *playlist =
            (ScenePlaylistAnimationPrefixCandidate *)animation;
        for (i = 0; i < SCENE_PLAYLIST_SLOT_COUNT; i++) {
            if (playlist->slots[i].active && playlist->slots[i].orientationEnabled &&
                playlist->slots[i].kind == PLAYLIST_ENTRY_LENS_FLARE_KIND) {
                RenderLensFlareSourceForView(playlist->slots[i].boundObject, 0, &initialized);
            }
        }
        if (initialized) {
            gDPPipeSync(g_pGraphicsCommandWriteCursor++);
            gDPSetCycleType(g_pGraphicsCommandWriteCursor++, G_CYC_2CYCLE);
            gDPSetTexturePersp(g_pGraphicsCommandWriteCursor++, G_TP_PERSP);
        }
    }
    if (overlayEnabled) {
        RenderScenePlaylistOverlay();
    }
}
