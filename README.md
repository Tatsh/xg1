# Extreme-G 1 source reconstruction

<!-- WISWA-GENERATED-README:START -->

[![C++](https://img.shields.io/badge/C++-00599C?logo=c%2B%2B)](https://isocpp.org)
[![GitHub tag (with filter)](https://img.shields.io/github/v/tag/Tatsh/xg1)](https://github.com/Tatsh/xg1/tags)
[![License](https://img.shields.io/github/license/Tatsh/xg1)](https://github.com/Tatsh/xg1/blob/master/LICENSE.txt)
[![GitHub commits since latest release (by SemVer including pre-releases)](https://img.shields.io/github/commits-since/Tatsh/xg1/v0.0.0/master)](https://github.com/Tatsh/xg1/compare/v0.0.0...master)
[![CodeQL](https://github.com/Tatsh/xg1/actions/workflows/codeql.yml/badge.svg)](https://github.com/Tatsh/xg1/actions/workflows/codeql.yml)
[![QA](https://github.com/Tatsh/xg1/actions/workflows/qa.yml/badge.svg)](https://github.com/Tatsh/xg1/actions/workflows/qa.yml)
[![Dependabot](https://img.shields.io/badge/Dependabot-enabled-blue?logo=dependabot)](https://github.com/dependabot)
[![pages-build-deployment](https://github.com/Tatsh/xg1/actions/workflows/pages/pages-build-deployment/badge.svg)](https://tatsh.github.io/xg1/)
[![Stargazers](https://img.shields.io/github/stars/Tatsh/xg1?logo=github&style=flat)](https://github.com/Tatsh/xg1/stargazers)
[![pre-commit.ci status](https://results.pre-commit.ci/badge/github/Tatsh/xg1/master.svg)](https://results.pre-commit.ci/latest/github/Tatsh/xg1/master)
[![CMake](https://img.shields.io/badge/CMake-6E6E6E?logo=cmake)](https://cmake.org/)
[![Prettier](https://img.shields.io/badge/Prettier-black?logo=prettier)](https://prettier.io/)

[![@Tatsh](https://img.shields.io/badge/dynamic/json?url=https%3A%2F%2Fpublic.api.bsky.app%2Fxrpc%2Fapp.bsky.actor.getProfile%2F%3Factor=did%3Aplc%3Auq42idtvuccnmtl57nsucz72&query=%24.followersCount&label=Follow+%40Tatsh&logo=bluesky&style=social)](https://bsky.app/profile/Tatsh.bsky.social)
[![Buy Me A Coffee](https://img.shields.io/badge/Buy%20Me%20a%20Coffee-Tatsh-black?logo=buymeacoffee)](https://buymeacoffee.com/Tatsh)
[![Libera.Chat](https://img.shields.io/badge/Libera.Chat-Tatsh-black?logo=liberadotchat)](irc://irc.libera.chat/Tatsh)
[![Mastodon Follow](https://img.shields.io/mastodon/follow/109370961877277568?domain=hostux.social&style=social)](https://hostux.social/@Tatsh)
[![Patreon](https://img.shields.io/badge/Patreon-Tatsh2-F96854?logo=patreon)](https://www.patreon.com/Tatsh2)

<!-- WISWA-GENERATED-README:STOP -->

Reconstructed source of Extreme-G 1 for Nintendo 64. The build compiles it with the original
compilers, links it at the addresses of the original link, and packs a cartridge equal to the USA
release byte for byte.

The game code compiles with GCC 2.7.2 and the binutils 2.6 assembler, except a few units that
compile with SN Systems GCC builds `0001` and `0006` and ASN64. The libultra SDK units compile with
IDO 5.3, and the hand-written assembly assembles with binutils 2.9.5. The original build linked the
GCC and SN game objects with an IDO-built SDK library; its build files have not been recovered. See
[compiler identification](docs/compiler.md) for the evidence and per-unit options, and the
[assembly audit](docs/assembly.md) for each assembly source and its reason. The layout of the
sources is in [src/n64/README.md](src/n64/README.md), and the host tools of the build are in
[tools/README.md](tools/README.md).

## Building

Provide the original USA cartridge in big-endian order, SHA-1
`eb9b273431970a6124319a8fd125f0b2cacd8966`. From a build directory in the checkout:

```shell
cmake -G Ninja .. -DXG1_ROM=/path/to/original.z64
cmake --build .
```

The build requires Linux x86_64, CMake 3.28, Ninja, Make, a C and C++23 compiler, and zlib. It
writes `xg1-us.z64`, equal to the original USA cartridge.

1. The configuration downloads GCC 2.7.2 with binutils 2.6, binutils 2.9.5, IDO 5.3 with the SGI
   variadic headers, both SN Systems builds with ASN64, the object converter, and wibo into
   `toolchains/`, and checks each SHA-256 digest. Set `XG1_TOOLCHAINS` to use another directory.
   It then builds the [host tools](tools/README.md).
2. The old assemblers pad every section to its declared alignment, and the original objects had no
   padding. `section-layout` removes it from each compiled object, so routines pack on four-byte
   boundaries as in the original link.
3. GNU binutils 2.45 links every object with `rom/us/xg1-us.ld` and `rom/us/symbols.ld`. The build
   uses the `mips64-elf-as` and `mips64-elf-ld` of libdragon's toolchain through `N64_INST` or
   `PATH`, or compiles the pinned GNU release. The script places each compiled section at its
   original address in three regions (`.boot`, `.main`, and `.overlay`) and asserts the address
   before each section. `rom/us/image.s` supplies the data that has no C definition yet from the
   code image that `unpack-rom` extracts from the original cartridge. `symbols.ld` gives the
   addresses of the data and memory that no source defines yet.
4. `pack-rom` stores `.boot` at cartridge offset `0x1000`, where the IPL3 loads it. `.main`
   follows at `0x14a0` as an LZSS stream with its header, in the slot that the boot routine
   copies. At startup, the boot routine expands the stream in place and enters the game. The game
   expands `.overlay` from the LZHUF stream that follows. The header, IPL3, and assets come from
   the original cartridge, and the tool writes the CIC-6102 checksum.

Without `XG1_ROM`, the build writes `xg1-us-zeroed.z64`. The data that no source defines yet, the
header, the IPL3, and the assets are zero, and `pack-rom` writes the cartridge offset of the LZHUF
stream into the boot code. The cartridge does not run. CI builds it to check that every unit
compiles and links at its original address.

## Libdragon cartridge

To build a runnable 16 MiB USA test cartridge, provide the original ROM and the libdragon
cross-toolchain location:

```shell
cmake -G Ninja .. -DCMAKE_TOOLCHAIN_FILE=../cmake/n64-libdragon-toolchain.cmake \
  -DXG1_ROM=/path/to/original.z64 -DN64_INST=/path/to/libdragon
cmake --build .
```

The build compiles every C routine with libdragon GCC and links it by symbol with the hand-written
assembly under `src/`. Code is not copied from the original cartridge, and no routine is placed at
its original address. The program is stored uncompressed, and the game does not decompress itself
at startup.

1. Libdragon's MIPS linker links the program with `libdragon/xg1-us.ld` and
   `libdragon/data/us/symbols.ld`. The program starts after the two frame buffers in low RDRAM,
   and the work heap starts after the BSS. The boot routine `libdragon/bootdirect.c` replaces the
   original decompressor, and `libdragon/gccruntime.c` provides the helpers that GCC calls.
2. `libdragon/data/us/` describes the game's initialised data that has no C definition yet. Each
   file includes its bytes from the code image that the unpacker extracts from the original
   cartridge, and replaces every pointer with a symbol.
3. `build-rom` takes the header, IPL3, and assets from the original cartridge. It writes the
   complete program after the original 8 MiB, and the start of the program at cartridge offset
   `0x1000` for the IPL3 to load the boot code. The boot routine copies the complete program into
   place with one PI transfer. The game loads its second code region with its own LZHUF loader.
   The packer compresses that part of the program after it and sets the program's pointer to the
   stream, then writes the CIC-6102 checksum.

GCC 16 sets errno for square roots unless `-fno-math-errno` is given, and `sqrtf` then calls
itself. The toolchain file selects that flag and the others that prevent GCC from relying on
behaviour the original compilers did not assume.

Extreme-G measures game time with the CPU counter. A cartridge with different code therefore
diverges from the original in attract-mode replays and AI lap times, as the original does when an
emulator changes its cycle count per instruction. Compare cartridges by behaviour, not by frames.

## Development

Use Node.js 22 or newer with the bundled Yarn 4.19.0, clang-format 23.1.3, and pre-commit.
Prettier, Markdownlint, cspell, and clang-format check repository formatting and spelling.
`yarn dict:update` regenerates the spelling dictionary.

```shell
yarn install --immutable
pre-commit install --install-hooks
yarn format
yarn qa
```

The `default` preset compiles the sources with the host compiler. It does not build a cartridge.

```shell
cmake --preset default
cmake --build --preset default
```
