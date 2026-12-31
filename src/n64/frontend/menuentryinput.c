#include "n64/frontend/menuentryinput.h"

#include "n64/audio/sound.h"

enum {
    MENU_INPUT_BIT_LIMIT = MENU_STICK_RIGHT | MENU_STICK_LEFT | MENU_STICK_DOWN | MENU_STICK_UP,
    MENU_SOUND_SCREEN_WIDTH = 320,
    MENU_SOUND_PAN_SPAN = 63,
    MENU_SOUND_PAN_OFFSET = 32,
    MENU_SOUND_PAN_MAX = 127,
    MENU_SOUND_VOLUME = 0xa000
};

s32 DispatchMenuEntryButtonBits(MenuEntry *entries,
                                s32 index,
                                u32 *buttons,
                                u32 *siblingButtons,
                                u32 *otherButtons,
                                s32 event) {
    s32 handled = 0;
    u32 bit;
    MenuEntry *entry;
    s32 result;
    s32 pan;
    f32 pitch;

    if (*buttons != 0) {
        bit = 1;
        entry = (MenuEntry *)(index * sizeof(*entries) + (unsigned long)entries);
        pitch = 1.0f;
        for (; bit <= MENU_INPUT_BIT_LIMIT - 1; bit <<= 1) {
            if ((*buttons & bit) != 0) {
                result = entry->callback(entries, index, event, bit, 0);
                if (((u32)result - MENU_INPUT_STOP <= MENU_INPUT_STOP_SILENT - MENU_INPUT_STOP ||
                     result == MENU_INPUT_CONTINUE) ||
                    result == MENU_INPUT_CONTINUE_SILENT) {
                    if ((result != MENU_INPUT_STOP_SILENT) &
                        (result != MENU_INPUT_CONTINUE_SILENT)) {
                        pan = ((entry->x + entry->width / 2) * MENU_SOUND_PAN_SPAN) /
                                  MENU_SOUND_SCREEN_WIDTH +
                              MENU_SOUND_PAN_OFFSET;
                        if (pan > MENU_SOUND_PAN_MAX) {
                            pan = MENU_SOUND_PAN_MAX;
                        }
                        if (pan < 0) {
                            pan = 0;
                        }
                        QueueSoundEffectWithControls(
                            SOUND_EFFECT_MENU_ACCEPT, pitch, MENU_SOUND_VOLUME, pan, 0);
                    }
                    *buttons &= ~bit;
                    *siblingButtons &= ~bit;
                    *otherButtons &= ~bit;
                    if ((u32)result - MENU_INPUT_STOP <= MENU_INPUT_STOP_SILENT - MENU_INPUT_STOP) {
                        return MENU_INPUT_STOP;
                    }
                    handled = 1;
                }
            }
        }
    }
    return handled ? MENU_INPUT_CONTINUE : MENU_INPUT_UNHANDLED;
}
