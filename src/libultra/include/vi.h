#ifndef XG1_VI_H
#define XG1_VI_H

#include "os.h"

typedef struct OSViMode OSViMode;

typedef struct {
    f32 factor;
    u16 offset;
    u32 registerValue;
} OSViScale;

typedef struct OSViContext {
    u16 state;
    u16 retraceCount;
    void *frameBuffer;
    OSViMode *mode;
    u32 control;
    OSMesgQueue *eventQueue;
    OSMesg eventMessage;
    OSViScale xScale;
    OSViScale yScale;
} OSViContext;

#define VI_STATE_YSCALE_UPDATED 0x0004
#define VI_STATE_BUFFER_UPDATED 0x0010

/** @ghidraAddress USA: 0x8009a998 */
extern OSViContext *g_pCurrentVideoContext;

/** @ghidraAddress USA: 0x8009a99c */
extern OSViContext *g_pViNextContext;

/** @ghidraAddress USA: 0x80089ae0 */
OSViContext *__osViGetCurrentContext(void);

/** @ghidraAddress USA: 0x80089ec0 */
void osViSetYScale(f32 scale);

/** @ghidraAddress USA: 0x80089f20 */
void osViSwapBuffer(void *frameBuffer);

#endif
