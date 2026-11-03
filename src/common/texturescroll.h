#ifndef XG1_TEXTURESCROLL_H
#define XG1_TEXTURESCROLL_H

#include "ultratypes.h"

/* shortcut: only the accessed prefixes are recovered, extend before allocating objects. */
typedef struct {
    u8 unknown[0x80]; /* +0x00 */
    u32 firstPhase;
    u32 secondPhase;
} DecorationScroll;

typedef struct {
    u8 unknown[0x30]; /* +0x00 */
    u32 firstPhase;
    u32 secondPhase;
} TrackEffectScroll;

/** @ghidraAddress USA: 0x801043bc */
void AdvanceTwoLayerDecorationScroll(DecorationScroll *object, void *previous);

/** @ghidraAddress USA: 0x80105994 */
void AdvanceTrackEffectTextureScroll(TrackEffectScroll *object, void *previous);

#endif
