#ifndef XG1_N64_LIBULTRA_MOTOR_H
#define XG1_N64_LIBULTRA_MOTOR_H

#include "io.h"

/** Controller query status bit indicating an attached accessory. */
#define CONT_CARD_ON 1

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
