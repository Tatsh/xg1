#ifndef XG1_N64_AUDIOSNAPSHOT_H
#define XG1_N64_AUDIOSNAPSHOT_H

/**
 * @file
 * Copy of the listener and racer motion into the inactive audio snapshot bank.
 */

/** Copy current listener and racer motion into the inactive bank, then publish the bank.
 * For each active viewport copy eye, target, up, and frame displacement. Copy the camera
 * owner's position when assigned; otherwise write positive zero to all three attached-position
 * components. For each active racer copy position, frame displacement, forward speed, camera
 * mode, sound racer index, front contact count, and front contact kind. Preserve unused slots
 * and the previously active bank. Publish the opposite bank even when both counts are nonpositive.
 * @pre The bank index is zero or one. Positive viewport and racer counts fit their four- and
 * eight-slot snapshot arrays. Camera and racer arrays use their complete N64 extents. Assigned
 * camera owners have readable positions. Source, snapshot, count, and bank storage are disjoint;
 * callers serialise writers. Consumers must follow the game's snapshot publication protocol.
 * @ghidraAddress USA: 0x8005b7d8
 */
void SnapshotRacerAudioMotion(void);

#endif
