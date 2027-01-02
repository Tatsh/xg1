#pragma once

/**
 * @file
 * Log output of the host tools.
 */

namespace Tools::Common {

/**
 * Send log messages to standard error as `LEVEL: message`.
 *
 * @param debug Whether debug messages are shown. Information and higher levels are always shown.
 */
void setupLogging(bool debug);

} // namespace Tools::Common
