#ifndef XG1_N64_PAKFILEMANAGERINIT_H
#define XG1_N64_PAKFILEMANAGERINIT_H

/**
 * @file
 * Initialisation of the Controller Pak file-manager screen.
 */

/**
 * Clear displayed file presence, arrange localised action buttons, and queue a directory read.
 * Capture the current request address before two separate localisation queries. Clear only
 * the sixteen directory presence words, then select 16-pixel font height and measure both
 * action labels. German refresh X is 28; other languages use 32. The exit button follows
 * refresh width plus a gap of ten pixels for German, twelve for French, or sixteen otherwise.
 * Initialise entry callbacks with the supplied context and select EXIT at index seventeen.
 * Read the captured request's port after callbacks, then push a list request using the current
 * stack index. Initialise only its operation, port, and response. Start opacity at zero with
 * a positive step of sixteen and publish the displayed port. Other request/directory bytes persist.
 * @param context Frontend context forwarded to the entry-initialisation service.
 * @pre Current request index selects one of six records and has room for a nested request after
 * callbacks. The terminated menu array provides sixteen rows and two actions. Font/localisation
 * services are initialised. Callbacks preserve valid request, directory, and descriptor storage.
 * Existing unresolved shared request words remain unfinished and are preserved.
 * @ghidraAddress USA: 0x80074048
 */
void InitializeControllerPakFileManagerScreen(void *context);

#endif
