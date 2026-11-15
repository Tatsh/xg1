#include "n64/drafts/scaledsprite.h"
#include "n64/sprite.h"

void GetSpriteFrameBounds(
    SpriteFrame *frames, s32 frameIndex, s16 *left, s16 *right, s16 *top, s16 *bottom) {
    SpriteFrame *frame;

    frame = &frames[frameIndex];
    *left = frame->leftBound;
    *right = frame->rightBound;
    *top = frame->topBound;
    *bottom = frame->bottomBound;
}
