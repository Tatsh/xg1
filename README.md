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

Reconstructed source of Extreme-G 1 for Nintendo 64. The `n64-us` build compiles it with the
original compilers, links it at the addresses of the original link, and packs a cartridge equal to
the USA release byte for byte.

## Layout

| Path                   | Purpose                                             |
| ---------------------- | --------------------------------------------------- |
| `src/common/`          | Portable game code shared with future ports         |
| `src/n64/`             | Nintendo 64 game and platform code                  |
| `src/common/libultra/` | Portable SDK code and headers                       |
| `src/n64/libultra/`    | Nintendo 64 SDK code and hardware headers           |
| `rom/us/`              | Link of the USA cartridge at its original addresses |
| `libdragon/`           | Link of the 16 MiB cartridge built with libdragon   |
| `cmake/`               | Cross toolchains and build modules                  |
| `tools/`               | Host tools that the build runs, in C++23            |
| `3rdparty/`            | Imported dependencies and licences                  |
| `docs/`                | Research documentation                              |
| `.claude/`             | Shared assistant rules, agents, and skills          |
| `.wiswa-ci/`           | Toolchains, research, and scratch files             |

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

## Host tools

The cross presets configure and build the project under `tools/` with the host compiler before
they compile any game object, and write the tools to `build/<preset>/tools/`. The tools need a
C++23 compiler, CMake 3.28, and zlib. fmt, spdlog, argparse, and nlohmann-json come from vcpkg
when `VCPKG_ROOT` names a checkout, otherwise from the system when installed, and otherwise from
pinned, SHA-256-verified releases. Set `USE_SYSTEM_<NAME>` (`FMT`, `SPDLOG`, `ARGPARSE`, or
`NLOHMANN_JSON`) through `XG1_TOOLS_CMAKE_ARGS` to require the system package and download nothing:

```shell
cmake --preset n64-us -DXG1_TOOLS_CMAKE_ARGS='-DUSE_SYSTEM_FMT=ON;-DUSE_SYSTEM_SPDLOG=ON'
```

| Tool             | Purpose                                                                     |
| ---------------- | --------------------------------------------------------------------------- |
| `section-layout` | Remove the section padding of the old assemblers; launch the GCC compiler   |
| `sn64-compile`   | Compile a unit with SN GCC and ASN64 in place of the CMake compiler command |
| `unpack-rom`     | Expand the code image and archive of the original cartridge                 |
| `pack-rom`       | Pack the program linked at its original addresses into an 8 MiB cartridge   |
| `build-rom`      | Pack the libdragon program into a 16 MiB cartridge                          |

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
The weapon renderer and physics/control units use the same compiler profile. Physics also
uses `-ffast-math` to reproduce the original hardware square-root instructions.

```shell
./.wiswa-ci/setup-toolchain.sh
./.wiswa-ci/setup-ido.sh
./.wiswa-ci/setup-sn64.sh
cmake --preset n64-us
cmake --build --preset n64-us
```

With the original USA ROM supplied, the `rom` target builds the cartridge as the original build
did:

```shell
cmake --preset n64-us -DXG1_ROM=/path/to/original.z64
cmake --build --preset n64-us --target rom
```

1. The old assemblers pad every section to its declared alignment, and the original objects had no
   padding. `section-layout` removes it from each compiled object, so routines pack on four-byte
   boundaries as in the original link.
2. The MIPS linker links every object with `rom/us/xg1-us.ld` and `rom/us/symbols.ld`. The script
   places each compiled section at its original address in three regions (`.boot`, `.main`, and
   `.overlay`) and asserts the address before each section. `rom/us/image.s` supplies the data
   that has no C definition yet from the code image that `unpack-rom` extracts from the original
   cartridge. `symbols.ld` gives the addresses of the data and memory that no source defines yet.
3. `pack-rom` stores `.boot` at cartridge offset `0x1000`, where the IPL3 loads it. `.main`
   follows at `0x14a0` as an LZSS stream with its header, in the slot that the boot routine
   copies. At startup, the boot routine expands the stream in place and enters the game. The game
   expands `.overlay` from the LZHUF stream that follows. The header, IPL3, and assets come from
   the original cartridge, and the tool writes the CIC-6102 checksum.

The result, `build/n64-us/xg1-us.z64`, equals the original USA cartridge.

Without `XG1_ROM`, the `rom` target writes `build/n64-us/xg1-us-zeroed.z64`. The data that no
source defines yet, the header, the IPL3, and the assets are zero, and `pack-rom` writes the
cartridge offset of the LZHUF stream into the boot code. The cartridge does not run. CI builds it
to check that every unit compiles and links at its original address. The link uses the GNU
binutils 2.45 assembler and linker of libdragon's toolchain when `N64_INST` is set and
`.wiswa-ci/toolchains/bin` lacks them.

To build a runnable USA test cartridge, provide the original 8 MiB ROM and the libdragon
cross-toolchain location:

```shell
cmake --preset n64-us-libdragon -DXG1_ROM=/path/to/original.z64 -DN64_INST=/path/to/libdragon
cmake --build --preset n64-us-libdragon --target rom
```

The preset compiles every C routine with libdragon GCC and links it by symbol with the
hand-written assembly under `src/`. Code is not copied from the original cartridge, and no routine
is placed at its original address. The build writes `build/n64-us-libdragon/xg1-us.z64`, a 16 MiB
cartridge. The program is stored uncompressed, and the game does not decompress itself at startup.

1. Libdragon's MIPS linker links the program with `libdragon/xg1-us.ld` and
   `libdragon/data/us/symbols.ld`. The program starts after the two frame buffers in low RDRAM,
   and the work heap starts after the BSS. The boot routine `libdragon/bootdirect.c` replaces the
   original decompressor, and `libdragon/gccruntime.c` provides the helpers that GCC calls.
2. `libdragon/data/us/` describes the game's initialised data that has no C definition yet. Each
   file includes its bytes from the code image that the unpacker extracts from the original
   cartridge, and replaces every pointer with a symbol.
3. `build-rom` takes the header, IPL3, and assets from the original cartridge. It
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

The original build linked GCC and SN game objects with an IDO-built SDK library. Original build
files have not been recovered; [compiler identification](docs/compiler.md) separates the observed
matches and link compatibility from the provenance hypothesis.

## Binary access

Access only `extreme-g.extended.z64` through `http://127.0.0.1:8089`. Always pass
`program=extreme-g.extended.z64` explicitly. Correct verified Ghidra metadata as work proceeds.
Never use decompiler output or access Extreme-G 2 or PC binaries.
ROM images, extracted assets, and local toolchains are not distributed here.

## Disassembly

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

## Source organisation

Each source file is one compilation unit of the original build, and its routines are defined in
the order of the original link. Reconstructed C must be derived from disassembly only. Shared game
and SDK sources compile without Nintendo 64 headers. Rendering, hardware access, and code bound to
Nintendo 64 state layouts remain under `src/n64/` until portable interfaces are recovered.

The Nintendo 64 game code under `src/n64/` is grouped by subsystem:

| Directory    | Contents                                                             |
| ------------ | -------------------------------------------------------------------- |
| `audio`      | Sound effects, music, spatial sound, and the audio task              |
| `effect`     | Combat effects, explosions, particles, flashes, and shadows          |
| `frontend`   | Menus, option screens, track and vehicle selection, and text entry   |
| `graphics`   | Frame buffers, matrices, lighting, sprites, and viewport overlays    |
| `hud`        | The race heads-up display                                            |
| `input`      | Controllers and rumble                                               |
| `monitor`    | The cartridge development monitor and its host transfers             |
| `pak`        | Controller Pak dialogs, file manager, and transfers                  |
| `pickup`     | Score and track pickups                                              |
| `race`       | Race setup, racers, physics, AI, and cameras                         |
| `resource`   | ROM access, the LZSS and LZHUF decoders, resources, and localization |
| `results`    | Race results, notifications, and presentations                       |
| `runtime`    | Boot, threads, scheduling, memory, and interrupts                    |
| `save`       | Game saves, driver profiles, and records                             |
| `scene`      | Scene objects, animation, lens flares, and play lists                |
| `text`       | Fonts and text layout                                                |
| `tournament` | Tournament brackets and rosters                                      |
| `track`      | Track paths, collision, portals, and fields                          |
| `transition` | Screen transitions and wipes                                         |
| `weapon`     | Weapons, mounts, and projectiles                                     |

Each directory with C sources lists its files in its own `CMakeLists.txt` and builds a static
library. Parent directories add their children. The `xg1` target builds all directory archives.
In the cross builds, IDO sources compile into external objects archived with their directory's
GCC objects. SN64 sources use a separate object target with their compiler launcher before
archiving. Host builds use the host compiler for all sources. Per-unit flags remain local to
the source directory.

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
the input ROM. The `rom` target of the `n64-us` preset builds the cartridge from the recovered C.
