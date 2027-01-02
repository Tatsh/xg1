#pragma once

/**
 * @file
 * Errors that the host tools return.
 */

#include <string>

/**
 * @namespace Tools
 * Host tools of the build.
 */

/** Code that the host tools share. */
namespace Tools::Common {

/** Kind of failure a tool reports. */
enum class ErrorCode {
    InvalidInput, /*!< An input file does not have the expected format. */
    Io,           /*!< Reading or writing a file failed. */
    Process,      /*!< A program that the tool runs failed. */
};

/** Failure returned through `std::expected`. */
struct Error {
    ErrorCode code;      /*!< Kind of failure. */
    std::string message; /*!< Sentence describing the failure, for the log. */
};

} // namespace Tools::Common
