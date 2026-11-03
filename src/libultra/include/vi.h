#ifndef XG1_VI_H
#define XG1_VI_H

typedef struct OSViContext OSViContext;

/** @ghidraAddress USA: 0x8009a998 */
extern OSViContext *gCurrentVideoContext;

/** @ghidraAddress USA: 0x80089ae0 */
OSViContext *__osViGetCurrentContext(void);

#endif
