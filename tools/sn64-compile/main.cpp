#include <algorithm>
#include <cstdlib>
#include <exception>
#include <filesystem>
#include <iostream>
#include <optional>
#include <ranges>
#include <string>
#include <vector>

#include <argparse/argparse.hpp>
#include <spdlog/spdlog.h>

#include "fileio.h"
#include "functionsizes.h"
#include "logging.h"
#include "process.h"
#include "sectionlayout.h"

namespace {

namespace fs = std::filesystem;
using namespace Tools;

constexpr int kUsageErrorStatus = 2;
constexpr std::uint32_t kRdataAlignment = 4;

// ASN64 rejects the branch optimisation directive of the MIPS assembler.
constexpr std::string_view kNoBranchOptimisation = "\t.set\tnobopt\r\n";

std::vector<std::string> split(const std::string &list) {
    std::vector<std::string> names;
    for (const auto part : std::views::split(list, ',')) {
        names.emplace_back(part.begin(), part.end());
    }
    return names;
}

std::expected<void, Common::Error> compile(const fs::path &root,
                                           const fs::path &toolchains,
                                           const fs::path &temporary,
                                           const std::string &frontend,
                                           const std::string &assembler,
                                           const std::optional<std::vector<std::string>> &names,
                                           std::vector<std::string> command) {
    const auto output = std::ranges::find(command, "-o");
    if (std::ranges::count(command, "-o") != 1 || std::ranges::count(command, "-c") != 1 ||
        output + 1 == command.end()) {
        return std::unexpected(Common::Error{Common::ErrorCode::InvalidInput,
                                             "Expected one CMake C compilation command."});
    }
    const fs::path object = fs::absolute(*(output + 1));
    const fs::path stem = fs::relative(object, root);
    fs::path intermediate = stem;
    intermediate.replace_extension(".i");
    fs::path assembly = stem;
    assembly.replace_extension(".s");
    fs::path linkObject = stem;
    linkObject.replace_extension(".lnk");
    fs::create_directories(temporary);
    const std::map<std::string, std::string> environment{{"TMPDIR", temporary.string()}};
    const fs::path wibo = toolchains / "wibo";

    std::vector<std::string> preprocess = command;
    *std::ranges::find(preprocess, "-c") = "-E";
    preprocess[static_cast<std::size_t>(output - command.begin()) + 1] =
        (root / intermediate).string();
    // SN64 uses unsigned int for sizeof; the generic header fallback of GCC uses unsigned long.
    preprocess.insert(preprocess.end(), {"-D__SIZE_TYPE__=unsigned int", "-P"});
    if (auto ran = Common::run({preprocess, std::nullopt, environment}); !ran) {
        return ran;
    }
    std::vector<std::string> compiler{
        wibo.string(), (toolchains / ("sn64-" + frontend) / "cc1n64.exe").string(), "-quiet"};
    bool mipsAssembler = false;
    for (const auto &item : command | std::views::drop(1)) {
        const bool option = item.starts_with("-m") || item.starts_with("-f") ||
                            item.starts_with("-O") || item.starts_with("-G") ||
                            item.starts_with("-W");
        // The preprocessing step above already handled the preprocessor options.
        if (option && !item.starts_with("-Wa,") && !item.starts_with("-Wp,")) {
            compiler.push_back(item);
            mipsAssembler = mipsAssembler || item == "-mmips-as";
        }
    }
    compiler.insert(compiler.end(), {intermediate.string(), "-o", assembly.string()});
    if (auto ran = Common::run({compiler, root, environment}); !ran) {
        return ran;
    }
    auto source = Common::readTextFile(root / assembly);
    if (!source) {
        return std::unexpected(source.error());
    }
    if (mipsAssembler) {
        for (auto at = source->find(kNoBranchOptimisation); at != std::string::npos;
             at = source->find(kNoBranchOptimisation, at)) {
            source->erase(at, kNoBranchOptimisation.size());
        }
        if (auto written = Common::writeFile(root / assembly, *source); !written) {
            return written;
        }
    }
    const fs::path asn64 =
        toolchains / (assembler == "2.56" ? "sn64-0001" : "sn64-0006") / "asn64.exe";
    if (auto ran = Common::run({{wibo.string(),
                                 asn64.string(),
                                 "-mips3",
                                 "-mfp64",
                                 "-G0",
                                 "-o",
                                 linkObject.string(),
                                 assembly.string()},
                                root,
                                environment});
        !ran) {
        return ran;
    }
    const fs::path converter = toolchains / "psyq-obj-parser/psyq-obj-parser";
    if (auto ran =
            Common::run({{converter.string(), linkObject.string(), "-o", stem.string(), "-b", "-n"},
                         root,
                         environment});
        !ran) {
        return ran;
    }
    auto bytes = Common::readFile(object);
    if (!bytes) {
        return std::unexpected(bytes.error());
    }
    auto sized = Sn64Compile::restoreFunctionSizes(std::move(*bytes), *source, names);
    if (!sized) {
        return std::unexpected(sized.error());
    }
    auto laidOut = SectionLayout::apply(
        std::move(*sized), {.trim = true, .alignments = {{".rdata", kRdataAlignment}}});
    if (!laidOut) {
        return std::unexpected(laidOut.error());
    }
    return Common::writeFile(object, *laidOut);
}

} // namespace

int main(int argc, char *argv[]) {
    const auto separator = std::find(argv + 1, argv + argc, std::string("--"));
    if (separator == argv + argc) {
        std::cerr << "sn64-compile: error: the compiler command must follow --\n";
        return kUsageErrorStatus;
    }
    argparse::ArgumentParser parser("sn64-compile", "", argparse::default_arguments::help);
    parser.add_description("Compile a C unit with SN GCC and ASN64 in place of the CMake compiler "
                           "command that follows --.");
    parser.add_argument("--root").required().help("Directory of the build commands.");
    parser.add_argument("--toolchains").required().help("Directory of the pinned toolchains.");
    parser.add_argument("--temporary").required().help("Directory for temporary files.");
    parser.add_argument("--frontend-release")
        .choices("0001", "0006")
        .default_value(std::string("0001"))
        .help("SN64 compiler build.");
    parser.add_argument("--assembler-release")
        .choices("2.56", "2.72")
        .default_value(std::string("2.72"))
        .help("ASN64 release. 2.56 aligns a double literal after a float on four bytes.");
    parser.add_argument("--unit-functions")
        .metavar("NAMES")
        .help("Comma-separated procedures of a named compilation unit, in order.");
    parser.add_argument("--debug").help("Enable debug logging.").flag();
    try {
        parser.parse_args(std::vector<std::string>(argv, separator));
    } catch (const std::exception &e) {
        std::cerr << parser.usage() << "\nsn64-compile: error: " << e.what() << '\n';
        return kUsageErrorStatus;
    }
    Common::setupLogging(parser.get<bool>("--debug"));
    std::optional<std::vector<std::string>> names;
    if (const auto list = parser.present("--unit-functions")) {
        names = split(*list);
    }
    if (const auto compiled = compile(parser.get<std::string>("--root"),
                                      parser.get<std::string>("--toolchains"),
                                      parser.get<std::string>("--temporary"),
                                      parser.get<std::string>("--frontend-release"),
                                      parser.get<std::string>("--assembler-release"),
                                      names,
                                      std::vector<std::string>(separator + 1, argv + argc));
        !compiled) {
        spdlog::error("{}", compiled.error().message);
        return EXIT_FAILURE;
    }
    return EXIT_SUCCESS;
}
