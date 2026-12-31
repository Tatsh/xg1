#include "sectionlayout.h"

#include <algorithm>
#include <format>
#include <optional>
#include <ranges>
#include <stdexcept>

#include "elfobject.h"

namespace Tools::SectionLayout {

namespace {

using Common::ElfObject;
using Common::readBigEndian16;
using Common::readBigEndian32;

constexpr std::uint16_t kEcoffMagic = 0x7009;
constexpr std::uint16_t kEcoffVersion = 0x0313;
constexpr std::size_t kEcoffHeaderBytes = 96;
constexpr std::size_t kEcoffFileDescriptorBytes = 72;
constexpr std::size_t kEcoffProcedureBytes = 52;
constexpr std::size_t kEcoffSymbolBytes = 12;
constexpr std::uint32_t kEcoffSymbolEnd = 8;
constexpr std::uint32_t kEcoffClassText = 1;
constexpr std::uint32_t kCodeAlignment = 4;
// The largest alignment of a C type on the target, that of a double or a 64-bit integer.
constexpr std::uint32_t kDataAlignment = 8;

// IDO records each procedure, including private ones without an ELF symbol, in its ECOFF
// debugging section. A procedure ends at the end record that refers to its start symbol.
std::vector<std::uint32_t> ecoffProcedureEnds(const ElfObject &object) {
    std::vector<std::uint32_t> ends;
    const auto debug = object.findSection(".mdebug");
    if (!debug) {
        return ends;
    }
    const auto &section = object.sections()[*debug];
    const std::span<const std::uint8_t> bytes = object.bytes();
    const std::size_t base = section.offset;
    if (section.size < kEcoffHeaderBytes || readBigEndian16(bytes, base) != kEcoffMagic ||
        readBigEndian16(bytes, base + 2) != kEcoffVersion) {
        return ends;
    }
    const auto header = [&](std::size_t index) {
        return readBigEndian32(bytes, base + 4 + index * 4);
    };
    // Table offsets are file offsets, and every record must lie in the debugging section.
    const auto record = [&](std::uint32_t table, std::uint32_t index, std::size_t size) {
        const std::size_t position = std::size_t{table} + std::size_t{index} * size;
        if (position < base || position + size > base + section.size) {
            throw std::out_of_range("An ECOFF table exceeds its debugging section.");
        }
        return position;
    };
    const std::uint32_t procedureCount = header(5);
    const std::uint32_t procedureTable = header(6);
    const std::uint32_t symbolTable = header(8);
    const std::uint32_t descriptorCount = header(17);
    const std::uint32_t descriptorTable = header(18);
    for (std::uint32_t file = 0; file < descriptorCount; file++) {
        const std::size_t descriptor = record(descriptorTable, file, kEcoffFileDescriptorBytes);
        const std::uint32_t symbolBase = readBigEndian32(bytes, descriptor + 16);
        const std::uint32_t symbolCount = readBigEndian32(bytes, descriptor + 20);
        const std::uint32_t procedureBase = readBigEndian16(bytes, descriptor + 40);
        const std::uint32_t procedures = readBigEndian16(bytes, descriptor + 42);
        for (std::uint32_t index = procedureBase; index < procedureBase + procedures; index++) {
            if (index >= procedureCount) {
                throw std::out_of_range("An ECOFF procedure exceeds its table.");
            }
            const std::size_t procedure = record(procedureTable, index, kEcoffProcedureBytes);
            const std::uint32_t address = readBigEndian32(bytes, procedure);
            const std::uint32_t start = readBigEndian32(bytes, procedure + 4);
            std::optional<std::uint32_t> extent;
            for (std::uint32_t local = start + 1; local < symbolCount; local++) {
                const std::size_t symbol =
                    record(symbolTable, symbolBase + local, kEcoffSymbolBytes);
                const std::uint32_t flags = readBigEndian32(bytes, symbol + 8);
                if (flags >> 26 == kEcoffSymbolEnd && (flags >> 21 & 31) == kEcoffClassText &&
                    (flags & 0xfffff) == start) {
                    if (extent) {
                        throw std::out_of_range("An ECOFF procedure has two end records.");
                    }
                    extent = readBigEndian32(bytes, symbol + 4);
                }
            }
            if (!extent) {
                throw std::out_of_range("An ECOFF procedure has no end record.");
            }
            ends.push_back(address + *extent);
        }
    }
    return ends;
}

std::optional<std::uint32_t> contentEnd(const ElfObject &object,
                                        std::size_t index,
                                        const std::vector<std::uint32_t> &procedureEnds) {
    std::optional<std::uint32_t> end;
    for (const auto &symbol : object.symbols()) {
        if (symbol.section == index && symbol.size && symbol.type != Common::kElfSymbolSection) {
            end = std::max(end.value_or(0), symbol.value + symbol.size);
        }
    }
    if (object.sections()[index].name == ".text" && !procedureEnds.empty()) {
        end = std::max(end.value_or(0), std::ranges::max(procedureEnds));
    }
    return end.transform([](std::uint32_t value) { return (value + 3) & ~3U; });
}

// A data section ends after its last symbol, relocated word, and nonzero byte, rounded up to its
// alignment. Literal pools have no symbols, so their contents bound the end.
std::uint32_t dataEnd(const ElfObject &object, std::size_t index) {
    const auto &section = object.sections()[index];
    std::uint32_t end = 0;
    for (const auto &symbol : object.symbols()) {
        if (symbol.section == index && symbol.type != Common::kElfSymbolSection) {
            end = std::max(end, symbol.value + symbol.size);
        }
    }
    for (const auto &relocations : object.sections()) {
        if (relocations.type != Common::kElfSectionRelocations || relocations.info != index) {
            continue;
        }
        for (std::uint32_t entry = 0; entry + Common::kElfRelocationBytes <= relocations.size;
             entry += Common::kElfRelocationBytes) {
            end = std::max(end, readBigEndian32(object.bytes(), relocations.offset + entry) + 4);
        }
    }
    const auto contents = object.contents(index);
    if (const auto last = std::ranges::find_if(contents | std::views::reverse,
                                               [](std::uint8_t value) { return value != 0; });
        last != (contents | std::views::reverse).end()) {
        end = std::max(end,
                       static_cast<std::uint32_t>(
                           contents.size() - (last - (contents | std::views::reverse).begin())));
    }
    const std::uint32_t alignment = std::max(section.alignment, 1U);
    return (end + alignment - 1) / alignment * alignment;
}

} // namespace

std::expected<std::vector<std::uint8_t>, Common::Error> apply(std::vector<std::uint8_t> bytes,
                                                              const Layout &layout) {
    auto parsed = ElfObject::parse(std::move(bytes));
    if (!parsed) {
        return std::unexpected(parsed.error());
    }
    ElfObject object = std::move(*parsed);
    try {
        const std::vector<std::uint32_t> procedureEnds = ecoffProcedureEnds(object);
        for (std::size_t index = 0; index < object.sections().size(); index++) {
            const Common::ElfSection section = object.sections()[index];
            // The binutils 2.9.5 assembler writes an empty RELA section beside each REL section,
            // and o32 MIPS linkers reject RELA relocations.
            if (layout.trim && section.type == Common::kElfSectionRelocationsWithAddends &&
                section.size == 0) {
                object.setSectionType(index, Common::kElfSectionNull);
                continue;
            }
            std::optional<std::uint32_t> alignment;
            if (const auto wanted = layout.alignments.find(section.name);
                wanted != layout.alignments.end()) {
                alignment = wanted->second;
            }
            const bool code = (section.flags & Common::kElfFlagAlloc) &&
                              (section.flags & Common::kElfFlagExecute);
            if (layout.trim && code) {
                alignment = std::min(alignment.value_or(kCodeAlignment), kCodeAlignment);
            } else if (layout.trim && (section.flags & Common::kElfFlagAlloc) &&
                       (section.type == Common::kElfSectionProgramBits ||
                        section.type == Common::kElfSectionNoBits)) {
                alignment = std::min(alignment.value_or(kDataAlignment), kDataAlignment);
            }
            if (alignment && section.alignment > *alignment) {
                object.setSectionAlignment(index, *alignment);
            }
            // Only code and data have assembler padding. Other allocated sections, such as the
            // MIPS register information, have fixed formats.
            if (!layout.trim || !(section.flags & Common::kElfFlagAlloc) || section.size == 0 ||
                section.type != Common::kElfSectionProgramBits) {
                continue;
            }
            if (!code) {
                if (const std::uint32_t end = dataEnd(object, index); end < section.size) {
                    object.setSectionSize(index, end);
                }
                continue;
            }
            const auto end = contentEnd(object, index, procedureEnds);
            if (!end || *end >= section.size) {
                continue;
            }
            const auto contents = object.contents(index);
            const auto padding = contents.subspan(std::min<std::size_t>(*end, contents.size()));
            if (std::ranges::any_of(padding, [](std::uint8_t value) { return value != 0; })) {
                return std::unexpected(Common::Error{
                    Common::ErrorCode::InvalidInput,
                    std::format("Data follows the last symbol of section {}.", section.name)});
            }
            object.setSectionSize(index, *end);
        }
    } catch (const std::out_of_range &error) {
        return std::unexpected(Common::Error{Common::ErrorCode::InvalidInput, error.what()});
    }
    return object.bytes();
}

} // namespace Tools::SectionLayout
