#ifndef XG1_BOOTSTRAP_H
#define XG1_BOOTSTRAP_H

#include "os.h"

enum { BOOTSTRAP_THREAD_ID = 1, GAME_THREAD_PRIORITY = 10 };

/** @ghidraAddress USA: 0x80162ef8 */
extern OSThread g_adBootstrapThread;

/** @ghidraAddress USA: 0x801569c0 */
extern u8 g_abBootstrapThreadStackEnd[];

/** @ghidraAddress USA: 0x8004dc8c */
void StartBootstrapThread(void);

/** @ghidraAddress USA: 0x8004dcec */
void BootstrapGameThreads(void *argument);

#endif
