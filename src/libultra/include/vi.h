#ifndef XG1_VI_H
#define XG1_VI_H

#include "os.h"

typedef struct {
    u32 ctrl;
    u32 width;
    u32 burst;
    u32 vSync;
    u32 hSync;
    u32 leap;
    u32 hStart;
    u32 xScale;
    u32 vCurrent;
} OSViCommonRegs;

typedef struct {
    u32 origin;
    u32 yScale;
    u32 vStart;
    u32 vBurst;
    u32 vIntr;
} OSViFieldRegs;

typedef struct OSViMode {
    u8 type;
    OSViCommonRegs comRegs;
    OSViFieldRegs fldRegs[2];
} OSViMode;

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

#define VI_STATE_MODE_UPDATED 0x0001
#define VI_STATE_YSCALE_UPDATED 0x0004
#define VI_STATE_BUFFER_UPDATED 0x0010
#define VI_STATE_BLACK 0x0020

#define OS_VI_GAMMA_OFF 0x0002
#define OS_VI_DITHER_FILTER_ON 0x0040

/** @ghidraAddress USA: 0x8009aa48 */
extern OSViMode g_adViNtscBootstrapMode;

/** @ghidraAddress USA: 0x8009aea8 */
extern OSViMode g_adViPalBootstrapMode;

/** @ghidraAddress USA: 0x8009b308 */
extern OSViMode g_adViMpalBootstrapMode;

/** @ghidraAddress USA: 0x8009a998 */
extern OSViContext *g_pCurrentVideoContext;

/** @ghidraAddress USA: 0x8009a99c */
extern OSViContext *g_pViNextContext;

/** @ghidraAddress USA: 0x80089620 */
void osCreateViManager(OSPri priority);

/** @ghidraAddress USA: 0x80089bd0 */
void osViSetSpecialFeatures(u32 features);

/** @ghidraAddress USA: 0x80089ae0 */
OSViContext *__osViGetCurrentContext(void);

/** @ghidraAddress USA: 0x80089af0 */
void osViSetEvent(OSMesgQueue *queue, OSMesg message, u32 retraceCount);

/** @ghidraAddress USA: 0x80089b60 */
void osViSetMode(OSViMode *mode);

/** @ghidraAddress USA: 0x80089ec0 */
void osViSetYScale(f32 scale);

/** @ghidraAddress USA: 0x80089d90 */
void osViSetXScale(f32 scale);

/** @ghidraAddress USA: 0x80089f20 */
void osViSwapBuffer(void *frameBuffer);

/** @ghidraAddress USA: 0x8008a2d0 */
void osViBlack(u8 active);

#endif
