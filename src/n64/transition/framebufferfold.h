#ifndef XG1_N64_FRAMEBUFFERFOLD_H
#define XG1_N64_FRAMEBUFFERFOLD_H

/**
 * @file
 * Transform of the framebuffer folding transition.
 */

#include "ultratypes.h"

/** Reserve and build the packed matrix for the framebuffer folding transition.
 * Reserve the current scene matrix slot and viewport bank before calling matrix services.
 * Translate by positive 160 on X, apply roll/pitch/yaw rotation, then translate by negative
 * 160 on X with progress-dependent Y and Z. Compose in call order; the final multiplication
 * aliases its first operand and destination. Return the captured matrix even if helpers
 * change global allocation state.
 * Through progress 32768, roll and pitch are progress times -30/32768 and -45/32768 degrees.
 * Later, roll is -(progress-32768)/256-30 degrees and pitch is -45 degrees. Yaw is zero.
 * Through 32768, final Y and Z are zero. For the next 3072 units, Y is -(progress-32768)/256
 * and Z is zero. Afterwards, Y is (progress-35840)/32-8 and Z is (progress-35840)/64.
 * The Y discontinuity at 35840 is original behaviour. Double arithmetic narrows helper
 * arguments to float; SDK matrix conversion and multiplication use packed signed 16.16.
 * @param progress Signed 16.16 transition progress, normally zero through 65536; not clamped.
 * @return Writable packed matrix as sixteen words in the selected scene matrix bank.
 * @pre Scene matrix buffer is initialised with a free slot and bank zero or one. Allocation
 * count increment and progress subtraction by 32768 fit signed 32 bits. Calls are serial
 * with other matrix allocators. Matrix services are initialised and conversion results fit
 * their signed fixed-point ranges. Helpers preserve valid captured matrix storage.
 * @ghidraAddress USA: 0x800efe78
 */
u32 *BuildFramebufferFoldTransform(s32 progress);

#endif
