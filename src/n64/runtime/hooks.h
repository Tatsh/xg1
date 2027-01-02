#ifndef XG1_HOOKS_H
#define XG1_HOOKS_H

/**
 * @file
 * Empty hook routines of the original runtime initialisation and of the main-thread dispatch.
 */

/**
 * Original empty runtime initialisation hook.
 *
 * @ghidraAddress USA: 0x8004e21c
 */
void SkipRuntimeInitializationHook(void);

/**
 * Original empty hook of main-thread dispatch phase one.
 *
 * @param argument Argument of the main thread, unused by the routine.
 * @ghidraAddress USA: 0x8006a3c0
 */
void SkipFirstMainStateDispatchHook(void *argument);

/**
 * Original empty hook of main-thread dispatch phase two.
 *
 * @param argument Argument of the main thread, unused by the routine.
 * @ghidraAddress USA: 0x8006a3c8
 */
void SkipSecondMainStateDispatchHook(void *argument);

/**
 * Original empty hook of main-thread dispatch phase three.
 *
 * @param argument Argument of the main thread, unused by the routine.
 * @ghidraAddress USA: 0x8006a3d0
 */
void SkipThirdMainStateDispatchHook(void *argument);

#endif
