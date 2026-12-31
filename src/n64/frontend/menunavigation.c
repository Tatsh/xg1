#include "n64/frontend/menunavigation.h"

#include "n64/audio/sound.h"
#include "n64/libultra/include/io.h"

#define XG1_MENU_SELECTED_DEFINITION extern __inline__
#include "n64/frontend/menuselected.c"
#undef XG1_MENU_SELECTED_DEFINITION

void MoveMenuSelectionByDirection(MenuEntry *entries, u32 buttons) {
    MenuEntry *entry;
    s32 (*scoreCandidate)(s32 x, s32 y, const MenuEntry *candidate);
    MenuEntry *best;
    s32 bestScore;
    s32 centerY;
    s32 centerX;
    MenuEntry *selected;
    s32 index;
    s32 score;
    s32 pan;

    index = GetSelectedMenuEntryIndex(entries);
    if (index < 0) {
        index = 0;
    }
    selected = &entries[index];
    if ((buttons & (CONT_UP | CONT_LEFT)) == (CONT_UP | CONT_LEFT) ||
        (buttons & (MENU_STICK_UP | MENU_STICK_LEFT)) == (MENU_STICK_UP | MENU_STICK_LEFT)) {
        scoreCandidate = ScoreMenuCandidateUpLeft;
    } else if ((buttons & (CONT_DOWN | CONT_LEFT)) == (CONT_DOWN | CONT_LEFT) ||
               (buttons & (MENU_STICK_DOWN | MENU_STICK_LEFT)) ==
                   (MENU_STICK_DOWN | MENU_STICK_LEFT)) {
        scoreCandidate = ScoreMenuCandidateDownLeft;
    } else if ((buttons & (CONT_UP | CONT_RIGHT)) == (CONT_UP | CONT_RIGHT) ||
               (buttons & (MENU_STICK_UP | MENU_STICK_RIGHT)) ==
                   (MENU_STICK_UP | MENU_STICK_RIGHT)) {
        scoreCandidate = ScoreMenuCandidateUpRight;
    } else if ((buttons & (CONT_DOWN | CONT_RIGHT)) == (CONT_DOWN | CONT_RIGHT) ||
               (buttons & (MENU_STICK_DOWN | MENU_STICK_RIGHT)) ==
                   (MENU_STICK_DOWN | MENU_STICK_RIGHT)) {
        scoreCandidate = ScoreMenuCandidateDownRight;
    } else if (buttons & (CONT_UP | MENU_STICK_UP)) {
        scoreCandidate = ScoreCardinalMenuCandidateUp;
    } else if (buttons & (CONT_DOWN | MENU_STICK_DOWN)) {
        scoreCandidate = ScoreCardinalMenuCandidateDown;
    } else if (buttons & (CONT_LEFT | MENU_STICK_LEFT)) {
        scoreCandidate = ScoreCardinalMenuCandidateLeft;
    } else if (buttons & (CONT_RIGHT | MENU_STICK_RIGHT)) {
        scoreCandidate = ScoreCardinalMenuCandidateRight;
    } else {
        return;
    }

    best = 0;
    bestScore = MENU_ENTRY_DIRECTION_REJECTED;
    centerX = selected->x + selected->width / 2;
    centerY = selected->y + selected->height / 2;
    if (entries->callback) {
        entry = entries;
        do {
#if defined(__mips__) && !defined(XG1_LIBDRAGON_BUILD)
            /* The original big-endian scan reads the aligned fade and flags together. */
            u32 flags = *(const u32 *)&entry->fade;
#else
            u32 flags = entry->flags;
#endif
            if (!(flags & (MENU_ENTRY_SELECTED | MENU_ENTRY_DISABLED))) {
                score = scoreCandidate(centerX, centerY, entry);
                if (score < bestScore) {
                    best = entry;
                    bestScore = score;
                }
            }
            entry++;
        } while (entry->callback);
    }
    if (best) {
        f32 pitch = 1.0f;

        pan =
            (best->x + best->width / 2) * MENU_NAVIGATION_PAN_SPAN / MENU_NAVIGATION_SCREEN_WIDTH +
            MENU_NAVIGATION_PAN_OFFSET;
        if (pan > MENU_NAVIGATION_PAN_MAXIMUM) {
            pan = MENU_NAVIGATION_PAN_MAXIMUM;
        }
        if (pan < 0) {
            pan = 0;
        }
        QueueSoundEffectWithControls(
            SOUND_EFFECT_MENU_NAVIGATE, pitch, MENU_NAVIGATION_SOUND_VOLUME, pan, 0);
        selected->flags &= ~MENU_ENTRY_SELECTED;
        best->flags |= MENU_ENTRY_SELECTED;
    }
}
