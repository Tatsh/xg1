#include <algorithm>
#include <cstdlib>
#include <exception>
#include <iostream>
#include <string>
#include <vector>

#include <argparse/argparse.hpp>
#include <spdlog/spdlog.h>

#include "fileio.h"
#include "logging.h"
#include "process.h"
#include "sectionlayout.h"

namespace {

constexpr int kUsageErrorStatus = 2;

} // namespace

int main(int argc, char *argv[]) {
    using namespace Tools;
    // Everything after -- is a compiler command, which argparse must not read.
    const auto separator = std::find(argv + 1, argv + argc, std::string("--"));
    std::vector<std::string> command(separator == argv + argc ? separator : separator + 1,
                                     argv + argc);
    argparse::ArgumentParser parser("section-layout", "", argparse::default_arguments::help);
    parser.add_description(
        "Give a compiled object the section layout of the original link. After --, run a compiler "
        "command first and change the object that its -o names.");
    parser.add_argument("object").help("Object to change in place.").nargs(0, 1);
    parser.add_argument("--trim")
        .help("End sections at their last symbol and align code on 4 bytes.")
        .flag();
    parser.add_argument("--align")
        .metavar("SECTION=BYTES")
        .help("Lower the declared alignment of a section.")
        .append()
        .default_value(std::vector<std::string>{});
    parser.add_argument("--debug").help("Enable debug logging.").flag();
    try {
        parser.parse_args(std::vector<std::string>(argv, separator));
    } catch (const std::exception &e) {
        std::cerr << parser.usage() << "\nsection-layout: error: " << e.what() << '\n';
        return kUsageErrorStatus;
    }
    Common::setupLogging(parser.get<bool>("--debug"));
    SectionLayout::Layout layout{.trim = parser.get<bool>("--trim"), .alignments = {}};
    for (const auto &item : parser.get<std::vector<std::string>>("--align")) {
        const auto equals = item.find('=');
        if (equals == std::string::npos) {
            spdlog::error("The alignment {} is not SECTION=BYTES.", item);
            return kUsageErrorStatus;
        }
        layout.alignments[item.substr(0, equals)] =
            static_cast<std::uint32_t>(std::stoul(item.substr(equals + 1)));
    }
    std::string object;
    if (!command.empty()) {
        if (const auto ran =
                Common::run({.arguments = command, .directory = {}, .environment = {}});
            !ran) {
            spdlog::error("{}", ran.error().message);
            return EXIT_FAILURE;
        }
        const auto output = std::ranges::find(command, "-o");
        if (output == command.end() || output + 1 == command.end()) {
            spdlog::error("The compiler command does not name an object with -o.");
            return kUsageErrorStatus;
        }
        object = *(output + 1);
    } else if (const auto named = parser.present("object")) {
        object = *named;
    } else {
        std::cerr << parser.usage()
                  << "\nsection-layout: error: an object or a command is required\n";
        return kUsageErrorStatus;
    }
    auto bytes = Common::readFile(object);
    if (!bytes) {
        spdlog::error("{}", bytes.error().message);
        return EXIT_FAILURE;
    }
    const auto changed = SectionLayout::apply(std::move(*bytes), layout);
    if (!changed) {
        spdlog::error("{} {}", object, changed.error().message);
        return EXIT_FAILURE;
    }
    if (const auto written = Common::writeFile(object, *changed); !written) {
        spdlog::error("{}", written.error().message);
        return EXIT_FAILURE;
    }
    return EXIT_SUCCESS;
}
