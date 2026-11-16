#include "n64/drafts/pakfilerow.h"

#include "n64/controllerpak.h"
#include "n64/font.h"
#include "n64/graphicsmemory.h"
#include "n64/paklist.h"

s32 HandleControllerPakFileRowEvent(
    MenuEntry *entries, s32 index, s32 event, u32 buttons, void *context) {
    ControllerPakFileRow *file = &g_adControllerPakDirectoryRuntime.rows[index];
    u16 nameStorage[PAK_FILE_ROW_NAME_CHARACTERS + 1];
    Gfx **displayList;
    s32 character, baseline;
    u32 color;

    switch (event) {
    case PAK_FILE_ROW_INITIALIZE:
    case PAK_FILE_ROW_RELEASE:
    case PAK_FILE_ROW_BACKGROUND:
    case PAK_FILE_ROW_SPRITES:
    case PAK_FILE_ROW_TEXT_QUADS:
    case PAK_FILE_ROW_OVERLAY:
        break;
    case PAK_FILE_ROW_UPDATE:
        if (file->present) {
            entries[index].flags &= ~MENU_ENTRY_DISABLED;
        } else {
            entries[index].flags |= MENU_ENTRY_DISABLED;
            entries[index].flags &= ~MENU_ENTRY_SELECTED;
        }
        break;
    case PAK_FILE_ROW_RENDER_TEXT:
        if (file->present) {
            u16 *name = nameStorage;
            u16 *destination = name;
            const u8 *source = file->state.game_name;

            for (character = 0; character < PAK_FILE_ROW_NAME_CHARACTERS; character++, source++) {
                *destination = DecodeControllerPakFontCharacter(*source);
                if (*destination++ == '~') {
                    name[0] = 'O';
                    name[1] = 'T';
                    name[2] = 'H';
                    name[3] = 'E';
                    name[4] = 'R';
                    name[5] = ' ';
                    name[6] = 'G';
                    name[7] = 'A';
                    name[8] = 'M';
                    name[9] = 'E';
                    name[10] = '.';
                    name[11] = 0;
                    name[12] = 0;
                    name[13] = 0;
                    name[14] = 0;
                    name[15] = 0;
                    name[16] = 0;
                }
            }
            name[character] = 0;
        } else {
            nameStorage[0] = 0;
        }
        if (entries[index].flags & MENU_ENTRY_SELECTED) {
            color = g_dwMenuWidgetSecondaryTextColorRgb;
        } else {
            color = g_dwMenuWidgetDefaultTextColorRgb;
        }
        RenderFormattedStyledText(&g_pGraphicsCommandWriteCursor,
                                  g_szPakFileRowStyle,
                                  PAK_FILE_ROW_FONT_HEIGHT,
                                  color,
                                  g_nPakFileManagerOpacity);
        displayList = &g_pGraphicsCommandWriteCursor;
        baseline = entries[index].y + entries[index].height * PAK_FILE_ROW_BASELINE_NUMERATOR /
                                          PAK_FILE_ROW_BASELINE_DENOMINATOR;
        RenderFormattedStyledText(displayList,
                                  g_szPakFileRowNumberFormat,
                                  FONT_ALIGN_RIGHT,
                                  PAK_FILE_ROW_NUMBER_X,
                                  baseline,
                                  PAK_FILE_ROW_REGION_EXTENT,
                                  PAK_FILE_ROW_REGION_EXTENT,
                                  index + 1,
                                  ':',
                                  FONT_ALIGN_LEFT);
        if (file->present) {
            RenderFormattedStyledText(displayList,
                                      g_szPakFileRowNameFormat,
                                      PAK_FILE_ROW_NAME_X,
                                      baseline,
                                      PAK_FILE_ROW_REGION_EXTENT,
                                      PAK_FILE_ROW_REGION_EXTENT,
                                      nameStorage);
            if (file->state.ext_name[0]) {
                u16 extension = DecodeControllerPakFontCharacter(file->state.ext_name[0]);

                RenderFormattedStyledText(displayList,
                                          g_szPakFileRowExtensionFormat,
                                          g_szPakFileRowExtensionSeparator,
                                          extension);
            }
            RenderFormattedStyledText(displayList,
                                      g_szPakFileRowPagesFormat,
                                      FONT_ALIGN_RIGHT,
                                      PAK_FILE_ROW_PAGES_X,
                                      baseline,
                                      PAK_FILE_ROW_REGION_EXTENT,
                                      PAK_FILE_ROW_REGION_EXTENT,
                                      file->state.file_size >> PAK_FILE_ROW_PAGE_SHIFT,
                                      FONT_ALIGN_LEFT);
        }
        break;
    case PAK_FILE_ROW_BUTTON_PRESS:
        if (buttons & (PAK_FILE_ROW_A_BUTTON | PAK_FILE_ROW_START_BUTTON)) {
            return 1;
        }
        break;
    }
    return 0;
}
