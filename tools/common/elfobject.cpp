#include "elfobject.h"

#include <algorithm>
#include <format>
#include <stdexcept>

namespace Tools::Common {

namespace {

constexpr std::size_t kElfHeaderBytes = 52;
constexpr std::size_t kSymbolEntryBytes = 16;
constexpr std::size_t kSectionTypeField = 4;
constexpr std::size_t kSectionSizeField = 20;
constexpr std::size_t kSectionAlignmentField = 32;
constexpr std::size_t kSymbolSizeField = 8;

void writeBigEndian32(std::vector<std::uint8_t> &bytes, std::size_t offset, std::uint32_t value) {
    if (offset > bytes.size() || bytes.size() - offset < 4) {
        throw std::out_of_range("An ELF field lies outside the object.");
    }
    bytes[offset] = static_cast<std::uint8_t>(value >> 24);
    bytes[offset + 1] = static_cast<std::uint8_t>(value >> 16);
    bytes[offset + 2] = static_cast<std::uint8_t>(value >> 8);
    bytes[offset + 3] = static_cast<std::uint8_t>(value);
}

std::string stringAt(std::span<const std::uint8_t> bytes, std::size_t offset) {
    if (offset >= bytes.size()) {
        throw std::out_of_range("The object has an invalid ELF string offset.");
    }
    const auto start = bytes.begin() + static_cast<std::ptrdiff_t>(offset);
    const auto end = std::find(start, bytes.end(), 0);
    if (end == bytes.end()) {
        throw std::out_of_range("The object has an unterminated ELF string.");
    }
    return {start, end};
}

} // namespace

std::uint32_t readBigEndian32(std::span<const std::uint8_t> bytes, std::size_t offset) {
    if (offset > bytes.size() || bytes.size() - offset < 4) {
        throw std::out_of_range("A big-endian word lies outside the buffer.");
    }
    return static_cast<std::uint32_t>(bytes[offset]) << 24 |
           static_cast<std::uint32_t>(bytes[offset + 1]) << 16 |
           static_cast<std::uint32_t>(bytes[offset + 2]) << 8 | bytes[offset + 3];
}

std::uint16_t readBigEndian16(std::span<const std::uint8_t> bytes, std::size_t offset) {
    if (offset > bytes.size() || bytes.size() - offset < 2) {
        throw std::out_of_range("A big-endian halfword lies outside the buffer.");
    }
    return static_cast<std::uint16_t>(bytes[offset] << 8 | bytes[offset + 1]);
}

std::expected<ElfObject, Error> ElfObject::parse(std::vector<std::uint8_t> bytes) {
    constexpr std::uint8_t kClass32 = 1;
    constexpr std::uint8_t kBigEndian = 2;
    if (bytes.size() < kElfHeaderBytes || bytes[0] != 0x7f || bytes[1] != 'E' || bytes[2] != 'L' ||
        bytes[3] != 'F' || bytes[4] != kClass32 || bytes[5] != kBigEndian) {
        return std::unexpected(
            Error{ErrorCode::InvalidInput, "The file is not a 32-bit big-endian ELF object."});
    }
    ElfObject object(std::move(bytes));
    try {
        const auto &data = object.bytes_;
        const std::uint32_t headers = readBigEndian32(data, 32);
        const std::uint16_t headerSize = readBigEndian16(data, 46);
        const std::uint16_t count = readBigEndian16(data, 48);
        const std::uint16_t names = readBigEndian16(data, 50);
        for (std::uint16_t index = 0; index < count; index++) {
            const std::size_t header = headers + std::size_t{index} * headerSize;
            object.sections_.push_back({.name = {},
                                        .type = readBigEndian32(data, header + 4),
                                        .flags = readBigEndian32(data, header + 8),
                                        .offset = readBigEndian32(data, header + 16),
                                        .size = readBigEndian32(data, header + 20),
                                        .link = readBigEndian32(data, header + 24),
                                        .info = readBigEndian32(data, header + 28),
                                        .alignment = readBigEndian32(data, header + 32),
                                        .header = header});
        }
        if (names >= object.sections_.size()) {
            throw std::out_of_range("The object has no section name table.");
        }
        for (auto &section : object.sections_) {
            section.name = stringAt(data,
                                    object.sections_[names].offset +
                                        std::size_t{readBigEndian32(data, section.header)});
        }
        for (const auto &table : object.sections_) {
            if (table.type != kElfSectionSymbolTable) {
                continue;
            }
            const auto &strings = object.sections_.at(table.link);
            for (std::size_t entry = table.offset;
                 entry + kSymbolEntryBytes <= table.offset + table.size;
                 entry += kSymbolEntryBytes) {
                object.symbols_.push_back(
                    {.name =
                         stringAt(data, strings.offset + std::size_t{readBigEndian32(data, entry)}),
                     .value = readBigEndian32(data, entry + 4),
                     .size = readBigEndian32(data, entry + 8),
                     .type = static_cast<std::uint8_t>(data.at(entry + 12) & 0xf),
                     .section = readBigEndian16(data, entry + 14),
                     .entry = entry});
            }
        }
    } catch (const std::out_of_range &error) {
        return std::unexpected(Error{ErrorCode::InvalidInput, error.what()});
    }
    return object;
}

std::optional<std::size_t> ElfObject::findSection(std::string_view name) const {
    const auto found =
        std::ranges::find(sections_, name, [](const ElfSection &section) { return section.name; });
    if (found == sections_.end()) {
        return std::nullopt;
    }
    return static_cast<std::size_t>(found - sections_.begin());
}

std::span<const std::uint8_t> ElfObject::contents(std::size_t index) const {
    const auto &section = sections_.at(index);
    if (section.type == kElfSectionNoBits) {
        return {};
    }
    if (std::size_t{section.offset} + section.size > bytes_.size()) {
        throw std::out_of_range(std::format("Section {} lies outside the object.", section.name));
    }
    return std::span(bytes_).subspan(section.offset, section.size);
}

void ElfObject::setSectionSize(std::size_t index, std::uint32_t size) {
    writeBigEndian32(bytes_, sections_.at(index).header + kSectionSizeField, size);
    sections_[index].size = size;
}

void ElfObject::setSectionAlignment(std::size_t index, std::uint32_t alignment) {
    writeBigEndian32(bytes_, sections_.at(index).header + kSectionAlignmentField, alignment);
    sections_[index].alignment = alignment;
}

void ElfObject::setSectionType(std::size_t index, std::uint32_t type) {
    writeBigEndian32(bytes_, sections_.at(index).header + kSectionTypeField, type);
    sections_[index].type = type;
}

void ElfObject::setSymbolSize(std::size_t index, std::uint32_t size) {
    writeBigEndian32(bytes_, symbols_.at(index).entry + kSymbolSizeField, size);
    symbols_[index].size = size;
}

} // namespace Tools::Common
