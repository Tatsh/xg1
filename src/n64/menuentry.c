#include "menuentry.h"

void ReleaseMenuEntryCallbacks(MenuEntry *entries, void *context) {
    s32 index;

    (void)context;
    for (index = 0; entries[index].callback; index++) {
        entries[index].callback(entries, index, MENU_ENTRY_EVENT_RELEASE, 0, 0);
    }
}

s32 GetSelectedMenuEntryIndex(const MenuEntry *entries) {
    s32 index = 0;

    while (entries->callback) {
        if (entries->flags & MENU_ENTRY_SELECTED) {
            return index;
        }
        entries++;
        index++;
    }
    return MENU_ENTRY_NOT_FOUND;
}

void SelectMenuEntryByIndex(MenuEntry *entries, s32 index) {
    s32 i;

    for (i = 0; entries[i].callback; i++) {
        entries[i].flags &= ~MENU_ENTRY_SELECTED;
    }
    if (index >= 0) {
        entries[index].flags |= MENU_ENTRY_SELECTED;
    }
}

s32 ScoreMenuCandidateUpRight(s32 x, s32 y, const MenuEntry *entry) {
    s32 centerX = (s32)((u32)entry->x + entry->width / 2);
    s32 centerY = (s32)((u32)entry->y + entry->height / 2);
    s32 distance;
    u32 horizontalDistance;
    u32 totalDistance;

    if (centerX < x || y < entry->y) {
        return MENU_ENTRY_DIRECTION_REJECTED;
    }
    horizontalDistance = (u32)centerX - x;
    totalDistance = horizontalDistance + ((u32)y - centerY);
    distance = (s32)(horizontalDistance + y - centerY);
    return (s32)(totalDistance +
                 (distance < 0 ? (u32)centerY - (horizontalDistance + y) : (u32)distance) *
                     MENU_ENTRY_OFF_AXIS_WEIGHT);
}

s32 ScoreMenuCandidateUpLeft(s32 x, s32 y, const MenuEntry *entry) {
    s32 centerX = (s32)((u32)entry->x + entry->width / 2);
    s32 centerY = (s32)((u32)entry->y + entry->height / 2);
    s32 distance;
    u32 horizontalDistance;
    u32 totalDistance;

    if (x < centerX || y < entry->y) {
        return MENU_ENTRY_DIRECTION_REJECTED;
    }
    horizontalDistance = (u32)x - centerX;
    totalDistance = horizontalDistance + ((u32)y - centerY);
    distance = (s32)(horizontalDistance + y - centerY);
    return (s32)(totalDistance +
                 (distance < 0 ? (u32)centerY - (horizontalDistance + y) : (u32)distance) *
                     MENU_ENTRY_OFF_AXIS_WEIGHT);
}

s32 ScoreMenuCandidateDownRight(s32 x, s32 y, const MenuEntry *entry) {
    s32 centerX = (s32)((u32)entry->x + entry->width / 2);
    s32 centerY = (s32)((u32)entry->y + entry->height / 2);
    s32 distance;
    u32 horizontalDistance;
    u32 totalDistance;

    if (centerX < x || entry->y < y) {
        return MENU_ENTRY_DIRECTION_REJECTED;
    }
    horizontalDistance = (u32)centerX - x;
    totalDistance = horizontalDistance + ((u32)centerY - y);
    distance = (s32)(horizontalDistance + centerY - y);
    return (s32)(totalDistance +
                 (distance < 0 ? (u32)y - (horizontalDistance + centerY) : (u32)distance) *
                     MENU_ENTRY_OFF_AXIS_WEIGHT);
}

s32 ScoreMenuCandidateDownLeft(s32 x, s32 y, const MenuEntry *entry) {
    s32 centerX = (s32)((u32)entry->x + entry->width / 2);
    s32 centerY = (s32)((u32)entry->y + entry->height / 2);
    s32 distance;
    u32 horizontalDistance;
    u32 totalDistance;

    if (x < centerX || entry->y < y) {
        return MENU_ENTRY_DIRECTION_REJECTED;
    }
    horizontalDistance = (u32)x - centerX;
    totalDistance = horizontalDistance + ((u32)centerY - y);
    distance = (s32)(horizontalDistance + centerY - y);
    return (s32)(totalDistance +
                 (distance < 0 ? (u32)y - (horizontalDistance + centerY) : (u32)distance) *
                     MENU_ENTRY_OFF_AXIS_WEIGHT);
}

s32 ScoreCardinalMenuCandidateRight(s32 x, s32 y, const MenuEntry *entry) {
    s32 centerX = (s32)((u32)entry->x + entry->width / 2);
    s32 centerY = (s32)((u32)entry->y + entry->height / 2);
    s32 distance;
    u32 forwardDistance;

    if (x >= centerX) {
        return MENU_ENTRY_DIRECTION_REJECTED;
    }
    forwardDistance = (u32)centerX - x;
    distance = (s32)((u32)y - centerY);
    if (distance < 0) {
        distance = (s32)((u32)centerY - y);
    }
    return (s32)(forwardDistance + (u32)distance * MENU_ENTRY_OFF_AXIS_WEIGHT);
}

s32 ScoreCardinalMenuCandidateLeft(s32 x, s32 y, const MenuEntry *entry) {
    s32 centerX = (s32)((u32)entry->x + entry->width / 2);
    s32 centerY = (s32)((u32)entry->y + entry->height / 2);
    s32 distance;
    u32 forwardDistance;

    if (centerX >= x) {
        return MENU_ENTRY_DIRECTION_REJECTED;
    }
    forwardDistance = (u32)x - centerX;
    distance = (s32)((u32)y - centerY);
    if (distance < 0) {
        distance = (s32)((u32)centerY - y);
    }
    return (s32)(forwardDistance + (u32)distance * MENU_ENTRY_OFF_AXIS_WEIGHT);
}

s32 ScoreCardinalMenuCandidateDown(s32 x, s32 y, const MenuEntry *entry) {
    s32 centerX = (s32)((u32)entry->x + entry->width / 2);
    s32 centerY = (s32)((u32)entry->y + entry->height / 2);
    s32 distance;
    u32 forwardDistance;

    if (y >= centerY) {
        return MENU_ENTRY_DIRECTION_REJECTED;
    }
    forwardDistance = (u32)centerY - y;
    distance = (s32)((u32)x - centerX);
    if (distance < 0) {
        distance = (s32)((u32)centerX - x);
    }
    return (s32)(forwardDistance + (u32)distance * MENU_ENTRY_OFF_AXIS_WEIGHT);
}

s32 ScoreCardinalMenuCandidateUp(s32 x, s32 y, const MenuEntry *entry) {
    s32 centerX = (s32)((u32)entry->x + entry->width / 2);
    s32 centerY = (s32)((u32)entry->y + entry->height / 2);
    s32 distance;
    u32 forwardDistance;

    if (centerY >= y) {
        return MENU_ENTRY_DIRECTION_REJECTED;
    }
    forwardDistance = (u32)y - centerY;
    distance = (s32)((u32)x - centerX);
    if (distance < 0) {
        distance = (s32)((u32)centerX - x);
    }
    return (s32)(forwardDistance + (u32)distance * MENU_ENTRY_OFF_AXIS_WEIGHT);
}
