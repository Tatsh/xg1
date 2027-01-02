#ifndef XG1_N64_SCHEDULEDANIMATIONUPDATE_H
#define XG1_N64_SCHEDULEDANIMATIONUPDATE_H

/**
 * @file
 * Per-frame advancement and reactivation of the scheduled scene animation sequences.
 */

/** Advance enabled scene schedules or reactivate recently visible idle sequences.
 * Visit the loaded prefix in index order, rereading its count after each sequence.
 * Enabled records with positive startup delay decrement the shared descriptor delay only.
 * Otherwise advance by half a frame. For the first two sequences, a nonnull emitter receives
 * 120 emission frames whenever the current animation frame is five after advancement.
 * At or beyond unsigned frameCount minus one, mode zero disables playback and seeks frame
 * zero with slot rebuilding; mode one seeks without disabling; other modes do neither.
 * Enabled sequences record the current simulation tick, including during startup delay.
 * Inactive sequences last visible earlier than tick minus three are untouched. Otherwise,
 * enable playback only when their last update is earlier than tick minus 300, then record
 * the current tick even when playback remains disabled. Equality does not satisfy either
 * earlier-than comparison. A nonpositive loaded count performs no sequence accesses.
 * Reactivation does not advance the sequence in the current call.
 * Helper changes to state pointers, descriptors, emitters, count, and tick affect later reads.
 * @pre Loaded count is zero through six, or negative for a no-op. Referenced enabled states
 * and descriptors are valid complete allocations; emitters are valid when nonnull. Animation
 * resources satisfy advance/seek requirements. Tick subtraction by three and 300 fits s32.
 * Helpers preserve valid referenced storage and a count no greater than six. Shared descriptor
 * delays are updated in traversal order. Calls are serial with loading and visibility updates.
 * @ghidraAddress USA: 0x800fb9f0
 */
void UpdateScheduledSceneAnimationSequences(void);

#endif
