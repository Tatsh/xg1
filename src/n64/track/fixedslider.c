#include "n64/track/fixedslider.h"

s32 HandleFixedPointSliderMenuItem(
    MenuEntry *entries, s32 index, s32 event, u32 buttons, void *context) {
    s32 *value = entries[index].value.sliderValue;
    void (*applyValue)(s32) = entries[index].option.applySliderValue;
    s32 thumbX, nextValue;
    const SpriteFrame *frames;
    s16 trackX, centerY;

    switch (event) {
    case FIXED_SLIDER_RENDER:
        thumbX = entries[index].x + *value * entries[index].width / FIXED_SLIDER_ONE;
        gDPPipeSync(g_pGraphicsCommandWriteCursor++);
        gDPSetRenderMode(g_pGraphicsCommandWriteCursor++, G_RM_XLU_SURF, G_RM_XLU_SURF2);
        gDPSetCombineMode(
            g_pGraphicsCommandWriteCursor++, G_CC_MODULATEIA_PRIM, G_CC_MODULATEIA_PRIM);
        if (entries[index].flags & MENU_ENTRY_SELECTED) {
            gDPSetPrimColor(g_pGraphicsCommandWriteCursor++,
                            0,
                            0,
                            FIXED_SLIDER_SELECTED_COMPONENT,
                            FIXED_SLIDER_SELECTED_COMPONENT,
                            0,
                            FIXED_SLIDER_TRACK_OPACITY);
        } else {
            gDPSetPrimColor(g_pGraphicsCommandWriteCursor++,
                            0,
                            0,
                            FIXED_SLIDER_NORMAL_COMPONENT,
                            FIXED_SLIDER_NORMAL_COMPONENT,
                            FIXED_SLIDER_NORMAL_COMPONENT,
                            FIXED_SLIDER_TRACK_OPACITY);
        }
        frames = GetResourceHandlePointer(g_wGameOptionsSliderSpriteHandle);
        trackX = entries[index].x * FIXED_SLIDER_PIXEL_SCALE;
        centerY = entries[index].y + entries[index].height / 2;
        RenderSpriteWithUniformScale(&g_pGraphicsCommandWriteCursor,
                                     frames,
                                     FIXED_SLIDER_TRACK_FRAME,
                                     trackX,
                                     centerY * FIXED_SLIDER_PIXEL_SCALE,
                                     FIXED_SLIDER_ONE);
        gDPPipeSync(g_pGraphicsCommandWriteCursor++);
        if (entries[index].flags & MENU_ENTRY_SELECTED) {
            gDPSetPrimColor(g_pGraphicsCommandWriteCursor++,
                            0,
                            0,
                            FIXED_SLIDER_SELECTED_COMPONENT,
                            FIXED_SLIDER_SELECTED_COMPONENT,
                            0,
                            FIXED_SLIDER_THUMB_OPACITY);
        } else {
            gDPSetPrimColor(g_pGraphicsCommandWriteCursor++,
                            0,
                            0,
                            FIXED_SLIDER_NORMAL_COMPONENT,
                            FIXED_SLIDER_NORMAL_COMPONENT,
                            FIXED_SLIDER_NORMAL_COMPONENT,
                            FIXED_SLIDER_THUMB_OPACITY);
        }
        frames = GetResourceHandlePointer(g_wGameOptionsSliderSpriteHandle);
        centerY = entries[index].y + entries[index].height / 2;
        RenderSpriteWithUniformScale(&g_pGraphicsCommandWriteCursor,
                                     frames,
                                     entries[index].content.spriteIndex,
                                     (s16)(thumbX * FIXED_SLIDER_PIXEL_SCALE),
                                     centerY * FIXED_SLIDER_PIXEL_SCALE,
                                     FIXED_SLIDER_ONE);
        break;
    case FIXED_SLIDER_REPEAT_INPUT:
        if (buttons & (MENU_STICK_RIGHT | CONT_RIGHT)) {
            if (*value >= FIXED_SLIDER_ONE) {
                return FIXED_SLIDER_HANDLED;
            }
            nextValue = *value + FIXED_SLIDER_STEP;
            if (nextValue > FIXED_SLIDER_ONE) {
                nextValue = FIXED_SLIDER_ONE;
            }
        } else if (buttons & (MENU_STICK_LEFT | CONT_LEFT)) {
            nextValue = *value;
            if (nextValue <= 0) {
                return FIXED_SLIDER_HANDLED;
            }
            nextValue -= FIXED_SLIDER_STEP;
            if (nextValue < 0) {
                nextValue = 0;
            }
        } else {
            return 0;
        }
        *value = nextValue;
        applyValue(nextValue);
        if (!(*value & FIXED_SLIDER_SOUND_MASK)) {
            QueueSoundEffectWithControls(SOUND_EFFECT_MENU_NAVIGATE,
                                         1.0f,
                                         FIXED_SLIDER_SOUND_VOLUME,
                                         FIXED_SLIDER_SOUND_PAN,
                                         0);
        }
        return FIXED_SLIDER_HANDLED;
    }
    return 0;
}
