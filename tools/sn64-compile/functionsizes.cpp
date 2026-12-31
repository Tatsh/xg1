#include "functionsizes.h"

#include <algorithm>
#include <ranges>
#include <regex>
#include <sstream>

#include "elfobject.h"

namespace Tools::Sn64Compile {

namespace {

using Common::ElfObject;
using Common::Error;
using Common::ErrorCode;

std::unexpected<Error> invalid(std::string message) {
    return std::unexpected(Error{ErrorCode::InvalidInput, std::move(message)});
}

// The assembler's .ent and .end markers, in order, as (marker, procedure) pairs.
std::vector<std::pair<std::string, std::string>> boundaries(std::string_view assembly) {
    static const std::regex marker(R"(^\s*\.(ent|end)\s+(\w+)\s*$)");
    std::vector<std::pair<std::string, std::string>> result;
    std::istringstream lines{std::string(assembly)};
    for (std::string line; std::getline(lines, line);) {
        if (!line.empty() && line.back() == '\r') {
            line.pop_back();
        }
        if (std::smatch match; std::regex_match(line, match, marker)) {
            result.emplace_back(match[1], match[2]);
        }
    }
    return result;
}

// The operands of .align directives that apply to .text. Data and jump table alignment is
// excluded.
std::vector<std::string> textAlignments(std::string_view assembly) {
    static const std::regex switchSection(
        R"(^\s*\.(text|data|rdata|sdata|sbss|bss|lit4|lit8)\s*$)");
    static const std::regex namedSection(R"(^\s*\.section\s+\.?([\w.]+).*$)");
    static const std::regex alignment(R"(^\s*\.align\s+(\S+)\s*$)");
    std::string section = "text";
    std::vector<std::string> values;
    std::istringstream lines{std::string(assembly)};
    for (std::string line; std::getline(lines, line);) {
        if (!line.empty() && line.back() == '\r') {
            line.pop_back();
        }
        std::smatch match;
        if (std::regex_match(line, match, switchSection) ||
            std::regex_match(line, match, namedSection)) {
            section = match[1];
        } else if (std::regex_match(line, match, alignment) && section == "text") {
            values.push_back(match[1]);
        }
    }
    return values;
}

} // namespace

std::expected<std::vector<std::uint8_t>, Error>
restoreFunctionSizes(std::vector<std::uint8_t> bytes,
                     std::string_view assembly,
                     const std::optional<std::vector<std::string>> &names) {
    auto parsed = ElfObject::parse(std::move(bytes));
    if (!parsed) {
        return std::unexpected(parsed.error());
    }
    ElfObject object = std::move(*parsed);
    const auto text = object.findSection(".text");
    if (!text || object.sections()[*text].size == 0 || object.sections()[*text].size % 4) {
        return invalid("The unit has no complete text section.");
    }
    const std::uint32_t textSize = object.sections()[*text].size;
    std::vector<std::size_t> functions;
    for (std::size_t index = 0; index < object.symbols().size(); index++) {
        if (object.symbols()[index].type == Common::kElfSymbolFunction &&
            object.symbols()[index].section != 0) {
            functions.push_back(index);
        }
    }
    std::ranges::sort(
        functions, {}, [&](std::size_t index) { return object.symbols()[index].value; });
    const auto markers = boundaries(assembly);
    if (!names) {
        if (markers.size() != 2 || markers[0].first != "ent" || markers[1].first != "end" ||
            markers[0].second != markers[1].second) {
            return invalid("An SN64 unit requires exactly one complete assembler function.");
        }
        if (functions.size() != 1) {
            return invalid("An SN64 unit requires exactly one ELF function.");
        }
        const auto &symbol = object.symbols()[functions.front()];
        if (symbol.name != markers[0].second || symbol.section != *text || symbol.value != 0 ||
            symbol.size != 0) {
            return invalid("The unit requires a sole unsized function at the start of .text.");
        }
        object.setSymbolSize(functions.front(), textSize);
        return object.bytes();
    }
    std::vector<std::pair<std::string, std::string>> expected;
    for (const auto &name : *names) {
        expected.emplace_back("ent", name);
        expected.emplace_back("end", name);
    }
    if (names->size() < 2 || markers != expected) {
        return invalid("The unit's assembler boundaries differ from its declared procedures.");
    }
    if (std::ranges::any_of(textAlignments(assembly),
                            [](const std::string &value) { return value != "2"; })) {
        return invalid("Unit procedures require four-byte assembler alignment.");
    }
    if (functions.size() != names->size()) {
        return invalid("The unit's ELF procedures differ from its declared procedures.");
    }
    for (std::size_t position = 0; position < functions.size(); position++) {
        const auto &symbol = object.symbols()[functions[position]];
        const std::uint32_t start = symbol.value;
        const std::uint32_t end = position + 1 < functions.size() ?
                                      object.symbols()[functions[position + 1]].value :
                                      textSize;
        if (symbol.name != (*names)[position] || symbol.section != *text || symbol.size != 0 ||
            (position == 0 && start != 0) || start % 4 || end % 4 || end <= start) {
            return invalid("The unit requires unsized, contiguous text procedures.");
        }
        object.setSymbolSize(functions[position], end - start);
    }
    return object.bytes();
}

} // namespace Tools::Sn64Compile
