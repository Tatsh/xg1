#ifndef XG1_HOOKS_H
#define XG1_HOOKS_H

/** @ghidraAddress USA: 0x8004e21c */
void SkipRuntimeInitializationHook(void);

/** @ghidraAddress USA: 0x8006a3c0 */
void SkipFirstMainStateDispatchHook(void *argument);

/** @ghidraAddress USA: 0x8006a3c8 */
void SkipSecondMainStateDispatchHook(void *argument);

/** @ghidraAddress USA: 0x8006a3d0 */
void SkipThirdMainStateDispatchHook(void *argument);

#endif
