#ifndef XG1_N64_RESULTNAMEENTRY_H
#define XG1_N64_RESULTNAMEENTRY_H

/**
 * @file
 * Name entry for an entrant profile or a ranked record, opened from the results and selection
 * screens, and the handler of its result.
 */

#include "n64/frontend/vehicleselection.h"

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

/** Confirm an accepted entrant name and copy it into the pending ranked-record destination.
 * Empty or all-space names become "Anon." before confirmation. A cancelled entry does not
 * change the profile. In all cases, the frontend controller override is cleared.
 * @param accepted Nonzero when the entered name was accepted.
 * @param context Writable entrant profile whose name was edited.
 * @pre The profile name has a terminator and room for the five-character fallback.
 * @ghidraAddress USA: 0x8006a274
 */
void HandleEntrantNameEntryResult(s32 accepted, void *context);

/** Ranked-record destination retained for the text-entry completion callback.
 * @ghidraAddress USA: 0x8015d368
 */
extern char *g_pResultRecordNameEntryTarget;

#endif
