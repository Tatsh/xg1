#pragma once

/**
 * @file
 * Running other programs.
 */

#include <expected>
#include <filesystem>
#include <map>
#include <optional>
#include <string>
#include <vector>

#include "error.h"

namespace Tools::Common {

/** A program to run, with its arguments and environment changes. */
struct Command {
    std::vector<std::string> arguments;             /*!< Program followed by its arguments. */
    std::optional<std::filesystem::path> directory; /*!< Working directory, if not inherited. */
    std::map<std::string, std::string> environment; /*!< Variables set for the program. */
};

/**
 * Run a program and wait for it.
 *
 * @param command Program to run. The program is found through `PATH`.
 * @return Nothing when the program exits with status 0, or an `ErrorCode::Process` error.
 */
std::expected<void, Error> run(const Command &command);

} // namespace Tools::Common
