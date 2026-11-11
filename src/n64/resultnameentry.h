#ifndef XG1_N64_RESULTNAMEENTRY_H
#define XG1_N64_RESULTNAMEENTRY_H

#include "n64/vehicleselection.h"

/** Open the entrant-name keyboard and optionally attach a ranked record.
 * @param profile Entrant profile whose name is edited.
 * @param recordName Optional ranked-record name to update on acceptance.
 * @param promptText Optional text substituted into the keyboard prompt.
 * @param recordKind Rank 1-3, or zero for ordinary profile editing.
 * @ghidraAddress USA: 0x800696b4
 */
void OpenResultRecordNameEntry(SelectionProfilePrefixCandidate *profile,
                               char *recordName,
                               const u16 *promptText,
                               s32 recordKind);

/** Copy an accepted entrant name into its pending ranked-record destination.
 * @param accepted Nonzero when the entered name was accepted.
 * @param context Entrant profile whose name was edited.
 * @ghidraAddress USA: 0x8006a274
 */
void HandleEntrantNameEntryResult(s32 accepted, void *context);

/** Ranked-record destination retained for the text-entry completion callback.
 * @ghidraAddress USA: 0x8015d368
 */
extern char *g_pResultRecordNameEntryTarget;

#endif
