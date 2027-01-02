#ifndef XG1_N64_LIBULTRA_SPTASK_H
#define XG1_N64_LIBULTRA_SPTASK_H

/**
 * @file
 * RSP task types and the microcode text size used when the SDK starts an RSP task.
 */

#include "n64/libultra/include/io.h"

/** RSP task type for a graphics display list. */
#define M_GFXTASK 1

/** RSP task type for an audio command list. */
#define M_AUDTASK 2

/** Number of microcode text bytes loaded into RSP instruction memory. */
#define SP_UCODE_SIZE 4096

#endif
