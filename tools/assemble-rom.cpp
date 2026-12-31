// Assemble the USA cartridge piece by piece from the objects of the contemporary build.
//
// Every routine of the inventory is relocated from its compiled object and placed at its retail
// address; read-only sections and data objects that the sources define are placed at their bound
// addresses. Data without a source is read from the code image of the original cartridge, and no
// routine is ever taken from it. The first code region is compressed with LZSS and the second with
// LZHUF, as the original cartridge is, and the boot stub, assets, and header follow the original.
// Every placed byte is compared with the original and the result is reported.
#include <algorithm>
#include <cctype>
#include <cstdlib>
#include <cstring>
#include <filesystem>
#include <fstream>
#include <iomanip>
#include <iostream>
#include <iterator>
#include <map>
#include <memory>
#include <optional>
#include <regex>
#include <set>
#include <sstream>
#include <string>
#include <variant>
#include <vector>

#include "xg1codec.h"

namespace {
namespace fs = std::filesystem;
using Xg1::Bytes;
using Xg1::readWord;
using Xg1::writeWord;

constexpr std::uint32_t kImageBase = 0x8004b400;
constexpr std::size_t kBootRomOffset = 0x1000;
constexpr std::size_t kBootSize = 0x4a0;
constexpr std::size_t kLzssHeader = 0x14a0;
constexpr std::size_t kOverlayPointer = 0x1498;
constexpr std::size_t kRuntimeSize = 0x4fff8;
constexpr std::size_t kOverlaySize = 0xb8120;

Bytes readFile(const fs::path &path) {
    std::ifstream input(path, std::ios::binary);
    if (!input) {
        throw std::runtime_error("cannot open " + path.string());
    }
    return Bytes(std::istreambuf_iterator<char>(input), {});
}

std::string readText(const fs::path &path) {
    auto bytes = readFile(path);
    return std::string(bytes.begin(), bytes.end());
}

// A JSON value of the manifests and the compilation database.
struct Json {
    std::variant<std::nullptr_t,
                 bool,
                 double,
                 std::string,
                 std::vector<Json>,
                 std::map<std::string, Json>>
        value;

    const std::map<std::string, Json> &object() const {
        return std::get<std::map<std::string, Json>>(value);
    }
    const std::vector<Json> &array() const {
        return std::get<std::vector<Json>>(value);
    }
    const std::string &string() const {
        return std::get<std::string>(value);
    }
    bool isObject() const {
        return std::holds_alternative<std::map<std::string, Json>>(value);
    }
    bool isString() const {
        return std::holds_alternative<std::string>(value);
    }
};

class JsonParser {
public:
    explicit JsonParser(const std::string &text) : text_(text) {
    }

    Json parse() {
        auto result = value();
        space();
        if (position_ != text_.size()) {
            throw std::runtime_error("trailing JSON text");
        }
        return result;
    }

private:
    const std::string &text_;
    std::size_t position_ = 0;

    void space() {
        while (position_ < text_.size() &&
               std::isspace(static_cast<unsigned char>(text_[position_]))) {
            ++position_;
        }
    }

    char peek() {
        space();
        if (position_ >= text_.size()) {
            throw std::runtime_error("truncated JSON");
        }
        return text_[position_];
    }

    void expect(char c) {
        if (peek() != c) {
            throw std::runtime_error(std::string("expected ") + c + " in JSON");
        }
        ++position_;
    }

    std::string stringValue() {
        expect('"');
        std::string result;
        while (position_ < text_.size() && text_[position_] != '"') {
            char c = text_[position_++];
            if (c == '\\') {
                char escape = text_.at(position_++);
                switch (escape) {
                case 'n':
                    result += '\n';
                    break;
                case 't':
                    result += '\t';
                    break;
                case 'r':
                    result += '\r';
                    break;
                case 'b':
                    result += '\b';
                    break;
                case 'f':
                    result += '\f';
                    break;
                case 'u': {
                    unsigned code = std::stoul(text_.substr(position_, 4), nullptr, 16);
                    position_ += 4;
                    if (code < 0x80) {
                        result += static_cast<char>(code);
                    } else {
                        throw std::runtime_error("non-ASCII JSON escape");
                    }
                    break;
                }
                default:
                    result += escape;
                }
            } else {
                result += c;
            }
        }
        ++position_;
        return result;
    }

    Json value() {
        char c = peek();
        if (c == '{') {
            ++position_;
            std::map<std::string, Json> members;
            if (peek() == '}') {
                ++position_;
                return {members};
            }
            for (;;) {
                auto key = stringValue();
                expect(':');
                members.emplace(key, value());
                if (peek() == ',') {
                    ++position_;
                    continue;
                }
                expect('}');
                return {members};
            }
        }
        if (c == '[') {
            ++position_;
            std::vector<Json> items;
            if (peek() == ']') {
                ++position_;
                return {items};
            }
            for (;;) {
                items.push_back(value());
                if (peek() == ',') {
                    ++position_;
                    continue;
                }
                expect(']');
                return {items};
            }
        }
        if (c == '"') {
            return {stringValue()};
        }
        if (text_.compare(position_, 4, "true") == 0) {
            position_ += 4;
            return {true};
        }
        if (text_.compare(position_, 5, "false") == 0) {
            position_ += 5;
            return {false};
        }
        if (text_.compare(position_, 4, "null") == 0) {
            position_ += 4;
            return {nullptr};
        }
        std::size_t end = position_;
        while (end < text_.size() && std::strchr("+-0123456789.eE", text_[end])) {
            ++end;
        }
        double number = std::stod(text_.substr(position_, end - position_));
        position_ = end;
        return {number};
    }
};

Json readJson(const fs::path &path) {
    auto text = readText(path);
    return JsonParser(text).parse();
}

std::uint32_t parseAddress(const std::string &text) {
    return static_cast<std::uint32_t>(std::stoul(text, nullptr, 0));
}

// A relocatable big-endian ELF32 MIPS object.
struct Section {
    std::string name;
    std::uint32_t type;
    std::uint32_t flags;
    std::uint32_t offset;
    std::uint32_t size;
    std::uint32_t link;
    std::uint32_t info;
    std::uint32_t alignment;
};

struct Symbol {
    std::string name;
    std::uint32_t value;
    std::uint32_t size;
    std::uint8_t type;
    std::uint8_t binding;
    std::uint16_t section;
};

struct Relocation {
    std::uint32_t offset;
    std::uint32_t symbol;
    std::uint8_t type;
};

struct Object {
    fs::path path;
    Bytes bytes;
    std::vector<Section> sections;
    std::vector<Symbol> symbols;
    std::map<std::uint32_t, std::vector<Relocation>> relocations;

    int sectionIndex(const std::string &name) const {
        for (std::size_t i = 0; i < sections.size(); ++i) {
            if (sections[i].name == name) {
                return static_cast<int>(i);
            }
        }
        return -1;
    }
};

std::uint16_t readHalf(const Bytes &data, std::size_t offset) {
    return static_cast<std::uint16_t>(readWord(data, offset) >> 16);
}

std::string cString(const Bytes &data, std::size_t offset) {
    std::string result;
    while (offset < data.size() && data[offset]) {
        result += static_cast<char>(data[offset++]);
    }
    return result;
}

Object readObject(const fs::path &path) {
    Object object{path, readFile(path), {}, {}, {}};
    const auto &elf = object.bytes;
    if (elf.size() < 0x34 || readWord(elf, 0) != 0x7f454c46 || elf[4] != 1 || elf[5] != 2) {
        throw std::runtime_error(path.string() + " is not a big-endian ELF32 object");
    }
    const auto table = readWord(elf, 0x20);
    const auto entrySize = readHalf(elf, 0x2e);
    const auto count = readHalf(elf, 0x30);
    const auto names = readWord(elf, table + readHalf(elf, 0x32) * entrySize + 0x10);
    for (std::size_t i = 0; i < count; ++i) {
        const auto header = table + i * entrySize;
        object.sections.push_back({cString(elf, names + readWord(elf, header)),
                                   readWord(elf, header + 4),
                                   readWord(elf, header + 8),
                                   readWord(elf, header + 0x10),
                                   readWord(elf, header + 0x14),
                                   readWord(elf, header + 0x18),
                                   readWord(elf, header + 0x1c),
                                   readWord(elf, header + 0x20)});
    }
    for (const auto &section : object.sections) {
        constexpr std::uint32_t kSymbolTable = 2;
        if (section.type != kSymbolTable) {
            continue;
        }
        const auto strings = object.sections.at(section.link).offset;
        for (std::size_t symbol = section.offset; symbol + 16 <= section.offset + section.size;
             symbol += 16) {
            object.symbols.push_back({cString(elf, strings + readWord(elf, symbol)),
                                      readWord(elf, symbol + 4),
                                      readWord(elf, symbol + 8),
                                      static_cast<std::uint8_t>(elf[symbol + 12] & 0xf),
                                      static_cast<std::uint8_t>(elf[symbol + 12] >> 4),
                                      readHalf(elf, symbol + 14)});
        }
    }
    for (const auto &section : object.sections) {
        constexpr std::uint32_t kRel = 9;
        if (section.type != kRel) {
            continue;
        }
        auto &list = object.relocations[section.info];
        for (std::size_t entry = section.offset; entry + 8 <= section.offset + section.size;
             entry += 8) {
            const auto info = readWord(elf, entry + 4);
            list.push_back(
                {readWord(elf, entry), info >> 8, static_cast<std::uint8_t>(info & 0xff)});
        }
    }
    return object;
}

// The IDO procedure table: name and offset in .text of every procedure, private ones included.
std::map<std::string, std::uint32_t> idoProcedures(const Object &object) {
    std::map<std::string, std::uint32_t> procedures;
    const auto index = object.sectionIndex(".mdebug");
    if (index < 0) {
        return procedures;
    }
    const auto &header = object.sections[index];
    const auto &elf = object.bytes;
    if (readWord(elf, header.offset) != 0x70090313) {
        return procedures;
    }
    // Symbolic header: counts and file offsets of the procedure descriptors, local symbols,
    // local strings, and file descriptors.
    const auto base = header.offset;
    const auto procedureCount = readWord(elf, base + 0x18);
    const auto procedureOffset = readWord(elf, base + 0x1c);
    const auto symbolCount = readWord(elf, base + 0x20);
    const auto symbolOffset = readWord(elf, base + 0x24);
    const auto stringOffset = readWord(elf, base + 0x3c);
    const auto fileCount = readWord(elf, base + 0x48);
    const auto fileOffset = readWord(elf, base + 0x4c);
    for (std::size_t file = 0; file < fileCount; ++file) {
        const auto descriptor = fileOffset + file * 0x48;
        const auto stringBase = readWord(elf, descriptor + 0x08);
        const auto symbolBase = readWord(elf, descriptor + 0x10);
        const auto firstProcedure = readHalf(elf, descriptor + 0x28);
        const auto count = static_cast<std::uint16_t>(readWord(elf, descriptor + 0x28) & 0xffff);
        for (std::size_t p = 0; p < count; ++p) {
            if (firstProcedure + p >= procedureCount) {
                break;
            }
            const auto record = procedureOffset + (firstProcedure + p) * 0x34;
            const auto address = readWord(elf, record);
            const auto symbolIndex = readWord(elf, record + 4);
            if (symbolBase + symbolIndex >= symbolCount) {
                continue;
            }
            const auto local = symbolOffset + (symbolBase + symbolIndex) * 12;
            procedures[cString(elf, stringOffset + stringBase + readWord(elf, local))] = address;
        }
    }
    return procedures;
}

// Symbol addresses outside the objects: the inventory, the symbol scripts, and bindings.
// A section of one object linked at a fixed address by the matching symbol script.
struct ObjectBinding {
    std::string objectSuffix;
    std::string section;
    std::uint32_t address;
};

struct Addresses {
    std::vector<ObjectBinding> objectBindings;
    std::map<std::string, std::uint32_t> symbols;
    std::map<std::uint32_t, std::uint32_t> routineSizes;
    std::map<std::string, std::uint32_t> routineNames;
};

Addresses readAddresses(const fs::path &manifests) {
    Addresses result;
    const auto inventory = readText(manifests / "symbol_addrs.us.txt");
    const std::regex routine(R"((\S+) = 0x([0-9A-Fa-f]+); // type:func size:0x([0-9A-Fa-f]+))");
    for (auto it = std::sregex_iterator(inventory.begin(), inventory.end(), routine);
         it != std::sregex_iterator();
         ++it) {
        const auto address = parseAddress("0x" + (*it)[2].str());
        result.routineSizes[address] = parseAddress("0x" + (*it)[3].str());
        result.routineNames[(*it)[1]] = address;
        result.symbols.emplace((*it)[1], address);
    }
    const std::regex assignment(R"((?:PROVIDE\()?\s*(\w+)\s*=\s*(0x[0-9A-Fa-f]+))");
    const std::regex placement(
        R"(\.\S+\s+(0x[0-9A-Fa-f]+)\s*:\s*SUBALIGN\(\d+\)\s*\{\s*\*(\S+)\((\.\w+)\))");
    for (const auto *name : {"symbols.ld", "draft-symbols.ld"}) {
        const auto text = readText(manifests / name);
        for (auto it = std::sregex_iterator(text.begin(), text.end(), placement);
             it != std::sregex_iterator();
             ++it) {
            result.objectBindings.push_back({(*it)[2], (*it)[3], parseAddress((*it)[1])});
        }
        for (auto it = std::sregex_iterator(text.begin(), text.end(), assignment);
             it != std::sregex_iterator();
             ++it) {
            result.symbols.emplace((*it)[1], parseAddress((*it)[2]));
        }
    }
    // An assignment from another symbol takes that symbol's address, as the linker does.
    const std::regex alias(R"((\w+)\s*=\s*([A-Za-z_]\w*)\s*;)");
    for (const auto *name : {"symbols.ld", "draft-symbols.ld"}) {
        const auto text = readText(manifests / name);
        for (auto it = std::sregex_iterator(text.begin(), text.end(), alias);
             it != std::sregex_iterator();
             ++it) {
            const auto target = result.symbols.find((*it)[2]);
            if (target != result.symbols.end()) {
                result.symbols.emplace((*it)[1], target->second);
            }
        }
    }
    const auto bindings = readJson(manifests / "function-bindings.json");
    for (const auto &[name, address] : bindings.object().at("default").object()) {
        result.symbols[name] = parseAddress(address.string());
    }
    return result;
}

// Relocate the bytes [start, end) of one section that is linked at base.
class Relocator {
public:
    Relocator(const Object &object,
              const Addresses &addresses,
              std::map<int, std::uint32_t> sectionBases,
              std::map<std::uint32_t, std::uint32_t> placements = {})
        : object_(object), addresses_(addresses), bases_(std::move(sectionBases)),
          placements_(std::move(placements)) {
    }

    std::optional<std::string>
    apply(int sectionIndex, std::uint32_t start, std::uint32_t end, Bytes &bytes) const {
        auto found = object_.relocations.find(static_cast<std::uint32_t>(sectionIndex));
        if (found == object_.relocations.end()) {
            return std::nullopt;
        }
        const auto &list = found->second;
        const auto base = bases_.at(sectionIndex);
        for (std::size_t i = 0; i < list.size(); ++i) {
            const auto &relocation = list[i];
            if (relocation.offset < start || relocation.offset + 4 > end) {
                continue;
            }
            std::uint32_t value = 0;
            if (auto error = symbolValue(relocation.symbol, value)) {
                return error;
            }
            const auto position = relocation.offset - start;
            const auto word = readWord(bytes, position);
            const auto place = base + relocation.offset;
            switch (relocation.type) {
            case 2: // R_MIPS_32
                writeWord(bytes, position, word + value);
                break;
            case 4: { // R_MIPS_26
                auto destination = ((word & 0x3ffffff) << 2 | (place & 0xf0000000)) + value;
                // A call to a routine of the same object goes to where that routine was placed.
                const auto &symbol = object_.symbols.at(relocation.symbol);
                if (symbol.section == object_.sectionIndex(".text")) {
                    const auto callee = placements_.find(((word & 0x3ffffff) << 2) + symbol.value);
                    if (callee != placements_.end()) {
                        destination = callee->second;
                    }
                }
                writeWord(bytes, position, (word & 0xfc000000) | ((destination >> 2) & 0x3ffffff));
                break;
            }
            case 5: { // R_MIPS_HI16, paired with the next R_MIPS_LO16 of the same symbol
                std::int32_t low = 0;
                bool paired = false;
                for (std::size_t j = i + 1; j < list.size(); ++j) {
                    if (list[j].type == 6 && list[j].symbol == relocation.symbol) {
                        const auto lowWord = readWord(
                            object_.bytes, object_.sections[sectionIndex].offset + list[j].offset);
                        low = static_cast<std::int16_t>(lowWord & 0xffff);
                        paired = true;
                        break;
                    }
                }
                if (!paired) {
                    return "unpaired R_MIPS_HI16";
                }
                const auto addend = static_cast<std::int32_t>((word & 0xffff) << 16) + low;
                const auto address = value + static_cast<std::uint32_t>(addend);
                writeWord(
                    bytes, position, (word & 0xffff0000) | (((address + 0x8000) >> 16) & 0xffff));
                break;
            }
            case 6: { // R_MIPS_LO16
                const auto addend = static_cast<std::int16_t>(word & 0xffff);
                // The high half of the addend belongs to the paired R_MIPS_HI16 and does not
                // change the low half.
                const auto address = value + static_cast<std::uint32_t>(addend);
                writeWord(bytes, position, (word & 0xffff0000) | (address & 0xffff));
                break;
            }
            default:
                return "relocation type " + std::to_string(relocation.type);
            }
        }
        return std::nullopt;
    }

private:
    const Object &object_;
    const Addresses &addresses_;
    std::map<int, std::uint32_t> bases_;
    std::map<std::uint32_t, std::uint32_t> placements_;

    std::optional<std::string> symbolValue(std::uint32_t index, std::uint32_t &value) const {
        const auto &symbol = object_.symbols.at(index);
        if (symbol.section != 0 && symbol.section < 0xff00) {
            auto base = bases_.find(symbol.section);
            if (base == bases_.end()) {
                // A global of an unplaced section that the symbol script assigns takes the
                // assigned address, as the linker does.
                auto known = addresses_.symbols.find(symbol.name);
                if (symbol.binding == 1 && known != addresses_.symbols.end()) {
                    value = known->second;
                    return std::nullopt;
                }
                return "reference to unplaced section " + object_.sections[symbol.section].name;
            }
            value = base->second + symbol.value;
            return std::nullopt;
        }
        if (symbol.section == 0xfff1) { // SHN_ABS
            value = symbol.value;
            return std::nullopt;
        }
        auto found = addresses_.symbols.find(symbol.name);
        if (found == addresses_.symbols.end()) {
            return "unresolved symbol " + symbol.name;
        }
        value = found->second;
        return std::nullopt;
    }
};

std::uint32_t rotate(std::uint32_t value, unsigned bits) {
    return bits ? (value << bits) | (value >> (32 - bits)) : value;
}

void writeChecksum(Bytes &rom) {
    std::uint32_t t1 = 0xf8ca4ddc, t2 = t1, t3 = t1, t4 = t1, t5 = t1, t6 = t1;
    for (std::size_t offset = 0x1000; offset < 0x101000; offset += 4) {
        auto value = readWord(rom, offset);
        if (t6 + value < t6) {
            ++t4;
        }
        t6 += value;
        t3 ^= value;
        auto rotated = rotate(value, value & 31);
        t5 += rotated;
        t2 ^= t2 > value ? rotated : t6 ^ value;
        t1 += t5 ^ value;
    }
    writeWord(rom, 0x10, t6 ^ t4 ^ t3);
    writeWord(rom, 0x14, t5 ^ t2 ^ t1);
}

struct Outcome {
    std::uint32_t address;
    std::uint32_t size;
    std::string name;
    std::string status;
};

std::string hex(std::uint32_t value) {
    std::ostringstream text;
    text << std::hex << std::setw(8) << std::setfill('0') << value;
    return text.str();
}
} // namespace

int main(int argc, char **argv) {
    if (argc != 6) {
        std::cerr << "usage: assemble-rom original.z64 build-directory manifest-directory "
                     "output.z64 report.txt\n";
        return 2;
    }
    try {
        const fs::path build = argv[2];
        const fs::path manifests = argv[3];
        const auto original = readFile(argv[1]);
        if (original.size() != 0x800000 || readWord(original, 0) != 0x80371240 ||
            readWord(original, 0x3b) != 0x4e454745) {
            throw std::runtime_error("expected an 8 MiB big-endian NEGE cartridge");
        }

        // The retail code image: boot stub, LZSS region, and LZHUF region.
        Bytes reference(original.begin() + kBootRomOffset,
                        original.begin() + kBootRomOffset + kBootSize);
        const auto lzssStream = kLzssHeader + readWord(original, kLzssHeader + 8);
        const auto runtime = Xg1::decompressLzss(original, lzssStream, kRuntimeSize);
        const auto overlayOffset = readWord(original, kOverlayPointer);
        const auto overlay = Xg1::Lzhuf::decompress(original, overlayOffset + 4, kOverlaySize);
        reference.insert(reference.end(), runtime.bytes.begin(), runtime.bytes.end());
        reference.insert(reference.end(), overlay.bytes.begin(), overlay.bytes.end());

        // Data starts from the retail image; every routine range starts empty and is filled from
        // the objects.
        const auto addresses = readAddresses(manifests);
        Bytes image = reference;
        std::vector<std::uint8_t> claimed(image.size());
        for (const auto &[address, size] : addresses.routineSizes) {
            std::fill_n(image.begin() + (address - kImageBase), size, 0);
        }

        // Sources and their objects.
        std::map<fs::path, fs::path> objectOf;
        const auto commands = readJson(build / "compile_commands.json");
        for (const auto &command : commands.array()) {
            const auto &entry = command.object();
            const auto words = entry.at("command").string();
            std::istringstream stream(words);
            std::string word, previous;
            fs::path output;
            while (stream >> std::quoted(word)) {
                if (previous == "-o") {
                    output = word;
                }
                previous = word;
            }
            objectOf[fs::weakly_canonical(entry.at("file").string())] =
                fs::path(entry.at("directory").string()) / output;
        }
        if (fs::exists(build / "ido-objects.json")) {
            const auto idoObjects = readJson(build / "ido-objects.json");
            for (const auto &[source, object] : idoObjects.object()) {
                objectOf[fs::weakly_canonical(source)] = object.string();
            }
        }
        const auto root = fs::weakly_canonical(manifests / ".." / "..");

        // Every routine each source implements: name and retail address.
        const auto matching = readJson(manifests / "matching.json");
        const auto drafts = readJson(manifests / "drafts.json");
        const auto sectionBindings = readJson(manifests / "section-bindings.json");
        std::map<fs::path, std::map<std::string, std::uint32_t>> routinesOf;
        std::map<fs::path, std::map<std::string, std::uint32_t>> sectionsOf;
        std::map<fs::path, std::uint32_t> draftReadOnly;
        std::map<fs::path, std::uint32_t> draftData;
        std::set<fs::path> exact;
        for (const auto &[source, entries] : matching.object()) {
            const auto path = root / source;
            exact.insert(path);
            for (const auto &[name, address] : entries.object()) {
                routinesOf[path][name] = parseAddress(address.string());
            }
        }
        for (const auto &[source, entry] : drafts.object()) {
            const auto path = root / source;
            const auto &fields = entry.object();
            if (fields.count("rodata_address")) {
                draftReadOnly[path] = parseAddress(fields.at("rodata_address").string());
            }
            if (fields.count("data_address")) {
                draftData[path] = parseAddress(fields.at("data_address").string());
            }
            if (fields.count("functions")) {
                for (const auto &[name, address] : fields.at("functions").object()) {
                    routinesOf[path][name] = parseAddress(address.string());
                }
            } else {
                routinesOf[path][fields.at("function").string()] =
                    parseAddress(fields.at("address").string());
            }
        }
        for (const auto &[source, sections] : sectionBindings.object()) {
            for (const auto &[name, binding] : sections.object()) {
                sectionsOf[root / source][name] =
                    parseAddress(binding.object().at("address").string());
            }
        }

        std::vector<Outcome> outcomes;
        std::set<std::uint32_t> placedRoutines;
        auto claim = [&](std::uint32_t address, std::size_t size) {
            const auto start = address - kImageBase;
            if (address < kImageBase || start + size > image.size()) {
                return false;
            }
            for (std::size_t i = 0; i < size; ++i) {
                if (claimed[start + i]) {
                    return false;
                }
            }
            std::fill_n(claimed.begin() + start, size, 1);
            return true;
        };

        for (const auto &[source, routines] : routinesOf) {
            const auto found = objectOf.find(fs::weakly_canonical(source));
            if (found == objectOf.end()) {
                for (const auto &[name, address] : routines) {
                    outcomes.push_back({address,
                                        addresses.routineSizes.count(address) ?
                                            addresses.routineSizes.at(address) :
                                            0,
                                        name,
                                        "no object"});
                }
                continue;
            }
            const auto object = readObject(found->second);
            const auto text = object.sectionIndex(".text");
            if (text < 0) {
                continue;
            }
            // Sections at fixed addresses: the section bindings, the symbol script, and the
            // read-only data address that a draft records.
            std::map<int, std::uint32_t> boundSections;
            for (const auto &[sectionName, sectionAddress] : sectionsOf[source]) {
                if (object.sectionIndex(sectionName) >= 0) {
                    boundSections[object.sectionIndex(sectionName)] = sectionAddress;
                }
            }
            const auto objectName = found->second.filename().string();
            for (const auto &binding : addresses.objectBindings) {
                if (objectName.size() >= binding.objectSuffix.size() &&
                    objectName.compare(objectName.size() - binding.objectSuffix.size(),
                                       binding.objectSuffix.size(),
                                       binding.objectSuffix) == 0 &&
                    object.sectionIndex(binding.section) >= 0) {
                    boundSections[object.sectionIndex(binding.section)] = binding.address;
                }
            }
            if (draftReadOnly.count(source)) {
                for (const auto *name : {".rodata", ".rdata"}) {
                    if (object.sectionIndex(name) >= 0 &&
                        !boundSections.count(object.sectionIndex(name))) {
                        boundSections[object.sectionIndex(name)] = draftReadOnly.at(source);
                    }
                }
            }
            if (draftData.count(source) && object.sectionIndex(".data") >= 0 &&
                !boundSections.count(object.sectionIndex(".data"))) {
                boundSections[object.sectionIndex(".data")] = draftData.at(source);
            }
            // Routine offsets in .text: exported symbols, then the IDO procedure table.
            std::map<std::string, std::pair<std::uint32_t, std::uint32_t>> offsets;
            for (const auto &symbol : object.symbols) {
                if (symbol.type == 2 && symbol.section == text) {
                    offsets[symbol.name] = {symbol.value, symbol.size};
                }
            }
            for (const auto &[name, offset] : idoProcedures(object)) {
                if (!offsets.count(name)) {
                    offsets[name] = {offset, 0};
                }
            }
            std::map<std::uint32_t, std::uint32_t> placements;
            for (const auto &[name, address] : routines) {
                if (offsets.count(name)) {
                    placements[offsets.at(name).first] = address;
                }
            }
            for (const auto &[name, address] : routines) {
                const auto size =
                    addresses.routineSizes.count(address) ? addresses.routineSizes.at(address) : 0;
                Outcome outcome{address, size, name, ""};
                const auto at = offsets.find(name);
                if (at == offsets.end() || size == 0) {
                    outcome.status = "not in object";
                    outcomes.push_back(outcome);
                    continue;
                }
                const auto offset = at->second.first;
                const auto compiledSize = at->second.second;
                if (compiledSize > size || offset + size > object.sections[text].size + 0x10) {
                    outcome.status = "does not fit";
                    outcomes.push_back(outcome);
                    continue;
                }
                std::map<int, std::uint32_t> bases{{text, address - offset}};
                for (const auto &[index, sectionAddress] : boundSections) {
                    bases[index] = sectionAddress;
                }
                const auto available = std::min<std::uint32_t>(
                    size,
                    object.sections[text].size > offset ? object.sections[text].size - offset : 0);
                Bytes bytes(size);
                std::copy_n(object.bytes.begin() + object.sections[text].offset + offset,
                            available,
                            bytes.begin());
                Relocator relocator(object, addresses, bases, placements);
                if (auto error = relocator.apply(text, offset, offset + available, bytes)) {
                    outcome.status = *error;
                    outcomes.push_back(outcome);
                    continue;
                }
                if (!claim(address, size)) {
                    outcome.status = "overlaps another routine";
                    outcomes.push_back(outcome);
                    continue;
                }
                std::copy(bytes.begin(), bytes.end(), image.begin() + (address - kImageBase));
                placedRoutines.insert(address);
                const bool same = std::equal(
                    bytes.begin(), bytes.end(), reference.begin() + (address - kImageBase));
                outcome.status = same ? "match" : "differs";
                outcomes.push_back(outcome);
            }
            // Bound sections with contents of exact sources.
            for (const auto &[index, sectionAddress] : boundSections) {
                const auto &section = object.sections[index];
                constexpr std::uint32_t kNoBits = 8;
                if (!exact.count(source) || section.type == kNoBits || section.size == 0) {
                    continue;
                }
                Bytes bytes(object.bytes.begin() + section.offset,
                            object.bytes.begin() + section.offset + section.size);
                std::map<int, std::uint32_t> bases = boundSections;
                Relocator relocator(object, addresses, bases);
                if (!relocator.apply(index, 0, section.size, bytes) &&
                    sectionAddress >= kImageBase &&
                    sectionAddress - kImageBase + section.size <= image.size()) {
                    std::copy(
                        bytes.begin(), bytes.end(), image.begin() + (sectionAddress - kImageBase));
                }
            }
        }
        for (const auto &[address, size] : addresses.routineSizes) {
            if (!placedRoutines.count(address) &&
                std::none_of(outcomes.begin(), outcomes.end(), [&](const Outcome &o) {
                    return o.address == address;
                })) {
                std::string name;
                for (const auto &[n, a] : addresses.routineNames) {
                    if (a == address) {
                        name = n;
                        break;
                    }
                }
                outcomes.push_back({address, size, name, "no source"});
            }
        }

        // The encoders must reproduce the retail streams from the retail image byte for byte.
        const auto retailLzss = Xg1::compressLzss(runtime.bytes);
        const auto retailLzhuf = Xg1::Lzhuf::compress(overlay.bytes);
        const bool lzssExact =
            retailLzss.size() == runtime.consumed &&
            std::equal(retailLzss.begin(), retailLzss.end(), original.begin() + lzssStream);
        const bool lzhufExact = retailLzhuf.size() == overlay.consumed &&
                                std::equal(retailLzhuf.begin(),
                                           retailLzhuf.end(),
                                           original.begin() + overlayOffset + 4);

        // The cartridge: compressed regions in the original positions.
        Bytes rom = original;
        std::copy_n(image.begin(), kBootSize, rom.begin() + kBootRomOffset);
        const auto lzss = Xg1::compressLzss(
            Bytes(image.begin() + kBootSize, image.begin() + kBootSize + kRuntimeSize));
        const auto lzhuf = Xg1::Lzhuf::compress(Bytes(image.end() - kOverlaySize, image.end()));
        const auto lzssRoom = overlayOffset - lzssStream;
        const auto lzhufRoom = overlay.consumed;
        bool placedStreams = true;
        if (lzss.size() <= lzssRoom && lzhuf.size() <= lzhufRoom + 0x10) {
            std::fill(rom.begin() + lzssStream, rom.begin() + overlayOffset, 0);
            std::copy(lzss.begin(), lzss.end(), rom.begin() + lzssStream);
            writeWord(rom, kLzssHeader + 0x14, static_cast<std::uint32_t>(lzss.size()));
            std::copy(lzhuf.begin(), lzhuf.end(), rom.begin() + overlayOffset + 4);
        } else {
            placedStreams = false;
        }
        writeChecksum(rom);
        std::ofstream output(argv[4], std::ios::binary);
        if (!output || !output.write(reinterpret_cast<const char *>(rom.data()), rom.size())) {
            throw std::runtime_error("cannot write output ROM");
        }

        std::sort(outcomes.begin(), outcomes.end(), [](const Outcome &a, const Outcome &b) {
            return a.address < b.address;
        });
        std::map<std::string, std::pair<std::size_t, std::size_t>> totals;
        std::size_t codeBytes = 0;
        std::ofstream report(argv[5]);
        for (const auto &outcome : outcomes) {
            totals[outcome.status].first += 1;
            totals[outcome.status].second += outcome.size;
            codeBytes += outcome.size;
            report << hex(outcome.address) << ' ' << std::setw(6) << outcome.size << ' '
                   << std::left << std::setw(26) << outcome.status << std::right << ' '
                   << outcome.name << '\n';
        }
        std::size_t imageMatch = 0;
        for (std::size_t i = 0; i < image.size(); ++i) {
            imageMatch += image[i] == reference[i];
        }
        std::cout << "routines:\n";
        for (const auto &[status, total] : totals) {
            std::cout << "  " << std::left << std::setw(26) << status << std::right << std::setw(5)
                      << total.first << " routines, " << std::setw(7) << total.second << " bytes\n";
        }
        const auto matched = totals["match"].second;
        std::cout << std::fixed << std::setprecision(2) << "matching code bytes: " << matched << '/'
                  << codeBytes << " (" << 100.0 * matched / codeBytes << "%)\n"
                  << "code image bytes equal to retail: " << imageMatch << '/' << image.size()
                  << " (" << 100.0 * imageMatch / image.size() << "%)\n"
                  << "retail LZSS stream (" << runtime.consumed << " bytes) re-encoded "
                  << (lzssExact ? "identically" : "DIFFERENTLY") << "; retail LZHUF stream ("
                  << overlay.consumed << " bytes) re-encoded "
                  << (lzhufExact ? "identically" : "DIFFERENTLY") << '\n'
                  << "compressed streams " << (placedStreams ? "placed" : "too large to place")
                  << "; cartridge "
                  << (rom == original ? "IDENTICAL to retail" : "differs from retail") << '\n';
        return 0;
    } catch (const std::exception &error) {
        std::cerr << "assemble-rom: " << error.what() << '\n';
        return 1;
    }
}
