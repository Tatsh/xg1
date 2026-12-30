# Extreme-G 1 source reconstruction

<!-- WISWA-GENERATED-README:START -->

[![C++](https://img.shields.io/badge/C++-00599C?logo=c%2B%2B)](https://isocpp.org)
[![pre-commit](https://img.shields.io/badge/pre--commit-enabled-brightgreen?logo=pre-commit)](https://github.com/pre-commit/pre-commit)
[![CMake](https://img.shields.io/badge/CMake-6E6E6E?logo=cmake)](https://cmake.org/)
[![Prettier](https://img.shields.io/badge/Prettier-black?logo=prettier)](https://prettier.io/)

[![@Tatsh](https://img.shields.io/badge/dynamic/json?url=https%3A%2F%2Fpublic.api.bsky.app%2Fxrpc%2Fapp.bsky.actor.getProfile%2F%3Factor=did%3Aplc%3Auq42idtvuccnmtl57nsucz72&query=%24.followersCount&label=Follow+%40Tatsh&logo=bluesky&style=social)](https://bsky.app/profile/Tatsh.bsky.social)
[![Buy Me A Coffee](https://img.shields.io/badge/Buy%20Me%20a%20Coffee-Tatsh-black?logo=buymeacoffee)](https://buymeacoffee.com/Tatsh)
[![Libera.Chat](https://img.shields.io/badge/Libera.Chat-Tatsh-black?logo=liberadotchat)](irc://irc.libera.chat/Tatsh)
[![Mastodon Follow](https://img.shields.io/mastodon/follow/109370961877277568?domain=hostux.social&style=social)](https://hostux.social/@Tatsh)
[![Patreon](https://img.shields.io/badge/Patreon-Tatsh2-F96854?logo=patreon)](https://www.patreon.com/Tatsh2)

<!-- WISWA-GENERATED-README:STOP -->

Reconstruction workspace for Extreme-G 1 on Nintendo 64. Recovered routines are checked byte for
byte against the decompressed USA ROM.

## Layout

| Path                   | Purpose                                       |
| ---------------------- | --------------------------------------------- |
| `src/common/`          | Portable game code shared with future ports   |
| `src/common/drafts/`   | Partial portable game reconstructions         |
| `src/n64/`             | Nintendo 64 game and platform code            |
| `src/n64/drafts/`      | Partial Nintendo 64 game reconstructions      |
| `src/common/libultra/` | Portable SDK code and headers                 |
| `src/n64/libultra/`    | Nintendo 64 SDK code and hardware headers     |
| `cmake/`               | Cross toolchains and build modules            |
| `tools/`               | Native C++ ROM build tools                    |
| `3rdparty/`            | Imported dependencies and licences            |
| `docs/`, `progress/`   | Research documentation and progress reports   |
| `.claude/`             | Shared assistant rules, agents, and skills    |
| `tools/matching/`      | Matching manifests and symbol scripts         |
| `.wiswa-ci/`           | Matching tools, toolchains, and scratch files |

## Development

Use Node.js 22 or newer and the bundled Yarn 4.18.1. Install clang-format 23.1.3 and pre-commit
inside `.sbclaude-venv`.

```shell
python3 -m venv .sbclaude-venv
.sbclaude-venv/bin/python -m pip install -r .wiswa-ci/requirements.txt
export PATH="$PWD/.sbclaude-venv/bin:$PATH"
export PRE_COMMIT_HOME="$PWD/.wiswa-ci/cache/pre-commit"
yarn install --immutable
pre-commit install --install-hooks
yarn format
yarn qa
```

Prettier, Markdownlint, cspell, and clang-format check repository formatting and spelling.
`yarn dict:update` regenerates the spelling dictionary. Format commands include untracked source
files and support an empty source tree.

```shell
cmake --preset default
cmake --build --preset default
```

The default preset compiles recovered sources with a host compiler. It does not build a game or ROM.

## VS Code

Open `xg1-src` as the workspace folder and install the recommended Microsoft C/C++ extension.
IntelliSense queries `mips64-libdragon-elf-gcc` from VS Code's `PATH` with the 32-bit ABI and
project include directories. Launch VS Code from a shell with the Libdragon toolchain available.
CMake Tools does not supply IntelliSense configuration for this workspace.

The C/C++ extension has no MIPS IntelliSense mode. The configuration uses its 32-bit GCC parser
with compiler-provided macros and system headers. Use the historical N64 build for layout and
instruction checks. Libdragon GCC is used only for editor configuration.

After changing compiler paths, run `C/C++: Reset IntelliSense Database` and reload the window.

## Nintendo 64 compiler

GCC 2.7.2 reproduces recovered XG1 game routines exactly. GCC units use the binutils 2.6
assembler; hand-written assembly sources use binutils 2.9.5. The installer provides both under
`.wiswa-ci/toolchains/`.
See [compiler identification](docs/compiler.md) for evidence, flags, pinned downloads, and limitations.
See the [assembly audit](docs/assembly.md) for each retained assembly source and its reason.

`.wiswa-ci/setup-sn64.sh` installs pinned SN Systems GCC, ASN64, and object-conversion tools.
The weapon displacement helper and float-to-RSP matrix packer match with SN build `0001` and
ASN64 2.72. CMake selects this toolchain for their sources; the host preset uses the host compiler.
ASN64 2.72 reproduces the vehicle preview's eight-byte double-literal alignment.
The shared rotation unit matches all four functions and its complete constant section with
build `0001` and `-O3`, including automatic inlining of axis builders into Euler composition.
The procedural quad loader matches with SN build `0006` and `-ffast-math`.
Its CMake object target selects that frontend explicitly; other SN units retain build `0001`.
`xg1_add_sn64_sources` also accepts `ASSEMBLER_RELEASE 2.56` for units whose original double
literal follows a float on a four-byte boundary, such as the screen flash decay routine.
The weapon renderer and physics/control drafts use the same compiler profile. Physics also
uses `-ffast-math` to reproduce the original hardware square-root instructions.

```shell
./.wiswa-ci/setup-toolchain.sh
./.wiswa-ci/setup-ido.sh
./.wiswa-ci/setup-sn64.sh
cmake --preset n64-us
cmake --build --preset n64-us
```

With the original USA ROM supplied, the `rom` target assembles a cartridge at retail addresses:

```shell
cmake --preset n64-us -DXG1_ROM=/path/to/original.z64
cmake --build --preset n64-us --target rom
```

`tools/assemble-rom.cpp` starts from the retail code image, clears every inventoried routine, and
places each routine from its compiled object with its relocations resolved. Routines without C
remain cleared. It then compresses the first code region with LZSS and the second with LZHUF into
their retail positions and writes `build/n64-us/xg1-us.z64`. `build/n64-us/xg1-us-report.txt`
lists every routine as matching, differing, too large for its retail range, or unresolved, and
the tool prints the share of code bytes and image bytes that equal retail.

To build a runnable USA test cartridge, provide the original 8 MiB ROM and the libdragon
cross-toolchain location:

```shell
cmake --preset n64-us-libdragon -DXG1_ROM=/path/to/original.z64 -DN64_INST=/path/to/libdragon
cmake --build --preset n64-us-libdragon --target rom
```

The preset compiles every C routine, drafts included, with libdragon GCC and links it by symbol
with the hand-written assembly under `src/`. Code is not copied from the original cartridge, and
no routine is placed at its original address. The build writes `build/n64-us-libdragon/xg1-us.z64`,
a 16 MiB cartridge.

1. Libdragon's MIPS linker links the program with `libdragon/xg1-us.ld` and
   `libdragon/data/us/symbols.ld`. The program starts after the two frame buffers in low RDRAM,
   and the work heap starts after the BSS. The boot routine `libdragon/bootdirect.c` replaces the
   original decompressor, and `libdragon/gccruntime.c` provides the helpers that GCC calls.
2. `libdragon/data/us/` describes the game's initialised data that has no C definition yet. Each
   file includes its bytes from the code image that the unpacker extracts from the original
   cartridge, and replaces every pointer with a symbol.
3. `tools/build-rom.cpp` takes the header, IPL3, and assets from the original cartridge. It
   writes the complete program after the original 8 MiB, and the start of the program at
   cartridge offset `0x1000` for the IPL3 to load the boot code. The boot routine copies the
   complete program into place with one PI transfer. The game loads its second code region with
   its own LZHUF loader. The packer compresses that part of the program after it and sets the
   program's pointer to the stream, then writes the CIC-6102 checksum.

`.wiswa-ci/data-skeleton.py` regenerates `libdragon/data/us/` after C defines more data objects.

GCC 16 sets errno for square roots unless `-fno-math-errno` is given, and `sqrtf` then calls
itself. The toolchain file selects that flag and the others that prevent GCC from relying on
behaviour the original compilers did not assume.

Extreme-G measures game time with the CPU counter. A cartridge with different code therefore
diverges from the original in attract-mode replays and AI lap times, as the original does when an
emulator changes its cycle count per instruction. Compare cartridges by behaviour, not by frames.

Selected libultra SDK units match IDO 5.3, with per-unit optimisation and architecture options.
The default SDK options are `-non_shared -G0 -mips2 -O1`. The pinned IDO installer
places the compiler and pinned SGI variadic headers under `.wiswa-ci/toolchains/ido-5.3/`.
Run the installer again to add the headers to an existing installation. CMake builds selected SDK units
with IDO and the remaining recovered sources with GCC. The host preset compiles both groups
with the host compiler.

Exact instruction comparisons support GCC for game code and IDO for selected SDK routines.
The likely original build linked GCC game objects with an IDO-built SDK library. Original build
files have not been recovered; [compiler identification](docs/compiler.md) separates the observed
matches and link compatibility from the provenance hypothesis.

## Binary access

Access only `extreme-g.extended.z64` through `http://127.0.0.1:8089`. Always pass
`program=extreme-g.extended.z64` explicitly. Correct verified Ghidra metadata as work proceeds.
Never use decompiler output or access Extreme-G 2 or PC binaries.
ROM images, extracted assets, and local toolchains are not distributed here.

## Disassembly and matching

The original USA ROM must have SHA-1 `eb9b273431970a6124319a8fd125f0b2cacd8966`.
Open the prepared XG1 program in Ghidra on port 8089, then capture its loaded code and split it
with [splat](https://github.com/ethteck/splat) and spimdisasm:

```shell
.sbclaude-venv/bin/python .wiswa-ci/reference.py '../Extreme-G (U) [!].z64'
.sbclaude-venv/bin/python .wiswa-ci/split.py
```

The capture validates the original ROM hash, bootstrap bytes, and a pinned SHA-256 of the entire
decompressed code image. It includes both code regions, not only the LZSS boot payload.
Generated assembly, binary data, and the linker script go under `.wiswa-ci/splat/`.

`setup-toolchain.sh` also builds the big-endian MIPS linker from pinned GNU binutils 2.45
sources into `.wiswa-ci/toolchains/bin/mips-ld`. The linker build requires a host C/C++ compiler,
GNU Make, curl, tar with XZ support, and sha256sum. To install only the linker, run
`./.wiswa-ci/setup-linker.sh`. Sources, build output, and temporary files remain under `.wiswa-ci/`.

```shell
.sbclaude-venv/bin/python .wiswa-ci/match.py
```

`tools/matching/matching.json` maps every reconstructed C function to its original address. The checker
compiles the sources with GCC 2.7.2, SN GCC 2.7.2, or IDO 5.3, resolves external symbols with the
MIPS linker, and compares all original function bytes. A byte difference, an unknown source,
an unresolved symbol, or a function crossing the original boundary fails the check.
Reports go under `.wiswa-ci/matching/`.

The checker also measures every routine in a draft source. Original compilation-unit boundaries
are unknown, so such a routine counts when its own bytes equal the original at its original
address. Its compiled extent must equal the original size. Calls to other procedures of the same
draft resolve to their original addresses, and the unit's constants are placed at its recorded
read-only address. A draft unit with a recorded `data_address` also has its initialised data
placed there, and every linked data byte must equal the reference image. Totals report these
routines separately from routines in exact sources.

Private IDO procedures use compiler ECOFF records from the original CMake object. Their manifest
must describe every procedure and preserve the compilation unit's original layout. Verification
checks complete instruction coverage, linked symbol addresses, and every original function byte.

`tools/matching/section-bindings.json` places compiler-generated read-only sections, including
local jump tables, at verified ROM addresses and sizes. The checker rejects writable or executable section
bindings, requires the complete compiled section extent, and compares every linked section byte
against the reference image as well as every function byte.

`tools/matching/matching-data.json` records addresses and sizes for reconstructed initialised data objects.
The same checker links their CMake objects without changing internal section layout and compares
every object byte, including resolved pointers. Data results go into `data-report.json` separately
from CPU routine totals. The RSP boot routine matches all 208 bytes. The RSP audio task entry
matches all 208 bytes at `0x80076a10`. The audio command loader
matches all 52 bytes at `0x80076ae0`. The DMA read and write routines each match all 44 bytes at
`0x80076b14` and `0x80076b40`, respectively. The buffer load and save handlers each match all 64 bytes
at `0x80076ba4` and `0x80076be4`, respectively.
The ADPCM book loader matches all 60 bytes at `0x80076c24`.
The segment handler matches all 28 bytes at `0x80076c60`.
The buffer setup handler matches all 60 bytes at `0x80076c7c`.
The buffer clear handler matches all 56 bytes at `0x80076b6c`.
The volume handler matches all 100 bytes at `0x80076cb8`.
The stereo interleave handler matches all 128 bytes at `0x80076d1c`.
The DMEM move handler matches all 64 bytes at `0x80076d9c`.
The loop address handler matches all 36 bytes at `0x80076ddc`.
The mixer matches all 120 bytes at `0x800777b4`.
The graphics matrix multiply matches all 100 bytes at `0x80077f10`.
The graphics viewport load matches all 40 bytes at `0x80077f74`.
The graphics combined-matrix load matches all 72 bytes at `0x80077f9c`.
The graphics move-memory copy matches all 16 bytes at `0x80077fe4`.
Racer model descriptors and preview scan geometry match all 536 bytes.
The vehicle selection unit matches all 14,176 instruction bytes, including the 8,736-byte model
preview, and its complete 484-byte mixed float and double pool.

Routines are investigated from largest to smallest. Inventory entries remain pending until their
boundaries and code are verified. Reconstructed C must be derived from disassembly only.

Write a strong first draft, then work towards 90% assembly similarity. At 90%, finish an exact
match when the remaining work looks straightforward. Otherwise, commit the partial draft and
continue with the next largest routine. [Partial drafts](DRAFTS.md) record measured similarity
separately from exact-match progress.

Drafts are under `src/common/drafts/` or `src/n64/drafts/`, compiled by CMake, and listed in
`tools/matching/drafts.json`. SDK drafts use the corresponding `libultra/drafts/` directory.
Shared game and SDK sources compile without Nintendo 64 headers. Rendering, hardware access, and
code bound to Nintendo 64 state layouts remain under `src/n64/` until portable interfaces are recovered.
Run `.sbclaude-venv/bin/python .wiswa-ci/draft-score.py` to regenerate their scores and assembly diffs.

Each directory with C sources lists its files in its own `CMakeLists.txt` and builds a static
library. Parent directories add their children. The `xg1` target builds all directory archives.
For matching builds, IDO sources compile into external objects archived with their directory's
GCC objects. SN64 sources use a separate object target with their compiler launcher before
archiving. Host builds use the host compiler for all sources. Per-unit flags remain local to
the source directory; the matching tools verify individual compiled objects.

The pinned asm-differ dependency uses its default penalty weights. Draft globals have verified
addresses in `tools/matching/draft-symbols.ld`; compilation-unit data layout may still be provisional.

## Progress reports

[Matching progress](PROGRESS.md) lists implemented functions against the ROM inventory and each
64 KiB address block, with exact matches and partial C drafts counted separately. Drafts do not
contribute verified code bytes. Routine tables include exact match status,
references, length, address, the current Ghidra signature, and a source link.

```shell
.sbclaude-venv/bin/python .wiswa-ci/progress/progress.py
```

The generator runs the complete byte matcher and reads metadata only from the XG1 Ghidra program
on port 8089. A missing or inconsistent scan fails generation. Unmeasured routines contribute
zero verified bytes. The scripts under `.wiswa-ci/progress/` are versioned; generated logs and
other scratch files remain ignored.

## Cartridge split

Pass the original big-endian USA ROM to [n64split](https://github.com/queueRAM/sm64tools).
The first run builds the pinned tool from SHA-256-verified archives. Install a C compiler, CMake,
Make, curl, GNU tar, GNU coreutils, and zlib development headers before running the script.

```shell
sh tools/n64split/split.sh '../Extreme-G (U) [!].z64'
```

The script checks the ROM SHA-1 before splitting. Read the bootstrap in
`.wiswa-ci/usa-split/xg1-us.s`. The data after the return delay slot at
`0x1240` remains binary. Use the unpacked code image for compressed segments.

To reassemble and compare all bytes, pass a GNU MIPS binutils prefix as the second argument:

```shell
sh tools/n64split/split.sh '../Extreme-G (U) [!].z64' mips64-elf-
```

The comparison checks the split and the bootstrap disassembly. The compressed payloads come from
the input ROM. Only the separate matching build measures the recovered C.
