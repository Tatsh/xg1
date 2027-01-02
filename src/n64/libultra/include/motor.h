#ifndef XG1_N64_LIBULTRA_MOTOR_H
#define XG1_N64_LIBULTRA_MOTOR_H

/**
 * @file
 * The SDK Rumble Pak interface, with its prebuilt PIF packets and write patterns, and the
 * routines that initialise, start, and stop the motor.
 */

#include "io.h"

/** Controller query status bit indicating an attached accessory. */
#define CONT_CARD_ON 1

/** Prepared motor-off PIF packets, one per controller port.
 * @ghidraAddress USA: 0x80160998
 */
extern OSPifRam g_adRumbleMotorOffPifPackets[MAXCONTROLLERS];
/** Prepared motor-on PIF packets, one per controller port.
 * @ghidraAddress USA: 0x80160a98
 */
extern OSPifRam g_adRumbleMotorOnPifPackets[MAXCONTROLLERS];
/** Zero-filled motor-off payload.
 * @ghidraAddress USA: 0x80160b98
 */
extern u8 g_abRumbleMotorOffWritePattern[BLOCKSIZE];
/** One-filled motor-on payload.
 * @ghidraAddress USA: 0x80160bb8
 */
extern u8 g_abRumbleMotorOnWritePattern[BLOCKSIZE];

/** Pack a controller-port motor write into one prepared PIF packet.
 * @param channel Controller port, zero through three.
 * @param address Motor accessory block address.
 * @param buffer Readable 32-byte motor payload.
 * @param packet Writable 64-byte PIF packet.
 * @ghidraAddress USA: 0x8008fdd4
 */
void _MakeMotorData(s32 channel, u16 address, u8 *buffer, OSPifRam *packet);

/**
 * Identify a Rumble Pak and prepare its per-channel start and stop command packets.
 * Set the PFS queue, channel, status, and active bank. Write a block of 0x80 to the bank register,
 * retry once for a new-pack error, and require the final byte read back to equal 0x80. Successful
 * identification prepares the motor-address packets with blocks of ones and zeroes.
 * @param queue Initialised SI completion queue with exclusive controller transaction access.
 * @param pfs Writable complete PFS allocation; identification updates its connection fields.
 * @param channel Controller port from zero through three.
 * @return Zero on success, the controller transaction error, controller-failure error four for
 * a new-pack read error, or device error eleven when identification fails.
 * @ghidraAddress USA: 0x8008ff50
 */
s32 osMotorInit(OSMesgQueue *queue, OSPfs *pfs, s32 channel);
/**
 * Send the prepared motor-on packet and check its response CRC against 0xeb.
 * @param pfs Readable PFS connection previously prepared by successful osMotorInit.
 * @return Zero on success, a controller channel error, or controller-failure error four for a
 * response CRC mismatch. SI access is released before return.
 * @ghidraAddress USA: 0x8008fc68
 */
s32 osMotorStart(OSPfs *pfs);
/**
 * Send the prepared motor-off packet and require a zero response CRC.
 * @param pfs Readable PFS connection previously prepared by successful osMotorInit.
 * @return Zero on success, a controller channel error, or controller-failure error four for a
 * response CRC mismatch. SI access is released before return.
 * @ghidraAddress USA: 0x8008fb00
 */
s32 osMotorStop(OSPfs *pfs);

#endif
