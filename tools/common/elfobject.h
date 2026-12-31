#pragma once

#include <cstdint>
#include <expected>
#include <optional>
#include <span>
#include <string>
#include <string_view>
#include <vector>

#include "error.h"

namespace Tools::Common {

/** Section type of a section with program-defined contents, such as `.text` or `.data`. */
constexpr std::uint32_t kElfSectionProgramBits = 1;
/** Section type of a section without file contents, such as `.bss`. */
constexpr std::uint32_t kElfSectionNoBits = 8;
/** Section type of a symbol table. */
constexpr std::uint32_t kElfSectionSymbolTable = 2;
/** Section type of an unused section header. */
constexpr std::uint32_t kElfSectionNull = 0;
/** Section type of relocations with addends. */
constexpr std::uint32_t kElfSectionRelocationsWithAddends = 4;
/** Section type of relocations without addends. */
constexpr std::uint32_t kElfSectionRelocations = 9;
/** Size of a relocation without an addend. */
constexpr std::uint32_t kElfRelocationBytes = 8;
/** Section flag of a section that occupies memory at run time. */
constexpr std::uint32_t kElfFlagAlloc = 2;
/** Section flag of a section of instructions. */
constexpr std::uint32_t kElfFlagExecute = 4;
/** Symbol type of a function. */
constexpr std::uint8_t kElfSymbolFunction = 2;
/** Symbol type of a section symbol. */
constexpr std::uint8_t kElfSymbolSection = 3;

/** A section header of an ELF object. */
struct ElfSection {
    std::string name;        /*!< Section name. */
    std::uint32_t type;      /*!< Section type, such as `kElfSectionNoBits`. */
    std::uint32_t flags;     /*!< Section flags, such as `kElfFlagAlloc`. */
    std::uint32_t offset;    /*!< File offset of the section contents. */
    std::uint32_t size;      /*!< Size in bytes. */
    std::uint32_t link;      /*!< Index of the associated section. */
    std::uint32_t info;      /*!< Index of the section that a relocation section changes. */
    std::uint32_t alignment; /*!< Declared alignment in bytes. */
    std::size_t header;      /*!< File offset of the section header. */
};

/** A symbol of an ELF object. */
struct ElfSymbol {
    std::string name;      /*!< Symbol name. */
    std::uint32_t value;   /*!< Offset in its section. */
    std::uint32_t size;    /*!< Size in bytes. */
    std::uint8_t type;     /*!< Symbol type, such as `kElfSymbolFunction`. */
    std::uint16_t section; /*!< Index of the defining section, or 0 when undefined. */
    std::size_t entry;     /*!< File offset of the symbol table entry. */
};

/** A 32-bit big-endian MIPS ELF object that can be edited in place. */
class ElfObject {
public:
    /**
     * Read an object from its bytes.
     *
     * @param bytes Object file contents.
     * @return The object, or an `ErrorCode::InvalidInput` error.
     */
    static std::expected<ElfObject, Error> parse(std::vector<std::uint8_t> bytes);

    /** @return Every section, in header order. */
    [[nodiscard]] const std::vector<ElfSection> &sections() const {
        return sections_;
    }

    /** @return Every symbol of every symbol table. */
    [[nodiscard]] const std::vector<ElfSymbol> &symbols() const {
        return symbols_;
    }

    /** @return The object file contents, including any edits. */
    [[nodiscard]] const std::vector<std::uint8_t> &bytes() const {
        return bytes_;
    }

    /**
     * Find a section by name.
     *
     * @param name Section name.
     * @return The index of the first section with that name.
     */
    [[nodiscard]] std::optional<std::size_t> findSection(std::string_view name) const;

    /**
     * Return the contents of a section.
     *
     * @param index Section index.
     * @return The section bytes, empty for a section without file contents.
     */
    [[nodiscard]] std::span<const std::uint8_t> contents(std::size_t index) const;

    /** Set the size of section `index`. */
    void setSectionSize(std::size_t index, std::uint32_t size);

    /** Set the declared alignment of section `index`. */
    void setSectionAlignment(std::size_t index, std::uint32_t alignment);

    /** Set the size of symbol `index`. */
    void setSymbolSize(std::size_t index, std::uint32_t size);

    /** Set the type of section `index`. */
    void setSectionType(std::size_t index, std::uint32_t type);

private:
    explicit ElfObject(std::vector<std::uint8_t> bytes) : bytes_(std::move(bytes)) {
    }

    std::vector<std::uint8_t> bytes_;
    std::vector<ElfSection> sections_;
    std::vector<ElfSymbol> symbols_;
};

/**
 * Read a big-endian 32-bit integer.
 *
 * @param bytes Byte buffer.
 * @param offset Offset of the integer.
 * @return The integer in host byte order.
 */
std::uint32_t readBigEndian32(std::span<const std::uint8_t> bytes, std::size_t offset);

/**
 * Read a big-endian 16-bit integer.
 *
 * @param bytes Byte buffer.
 * @param offset Offset of the integer.
 * @return The integer in host byte order.
 */
std::uint16_t readBigEndian16(std::span<const std::uint8_t> bytes, std::size_t offset);

} // namespace Tools::Common
