# Host tools

The cartridge build configures and builds this project with the host compiler before it compiles
any game object, and writes the tools to `tools/` under the build directory. The tools need a C++23
compiler, CMake 3.28, and zlib. fmt, spdlog, argparse, and nlohmann-json come from vcpkg when
`VCPKG_ROOT` points to a checkout, otherwise from the system when installed, and otherwise from
pinned, SHA-256-verified releases. Set `USE_SYSTEM_<NAME>` (`FMT`, `SPDLOG`, `ARGPARSE`, or
`NLOHMANN_JSON`) through `XG1_TOOLS_CMAKE_ARGS` to require the system package and skip the
download:

```shell
cmake -G Ninja .. -DXG1_TOOLS_CMAKE_ARGS='-DUSE_SYSTEM_FMT=ON;-DUSE_SYSTEM_SPDLOG=ON'
```

| Tool             | Purpose                                                                     |
| ---------------- | --------------------------------------------------------------------------- |
| `section-layout` | Remove the section padding of the old assemblers; launch the GCC compiler   |
| `sn64-compile`   | Compile a unit with SN GCC and ASN64 in place of the CMake compiler command |
| `unpack-rom`     | Expand the code image and archive of the original cartridge                 |
| `pack-rom`       | Pack the program linked at its original addresses into an 8 MiB cartridge   |
| `build-rom`      | Pack the libdragon program into a 16 MiB cartridge                          |

## Cartridge split

Pass the original big-endian USA ROM, SHA-1 `eb9b273431970a6124319a8fd125f0b2cacd8966`, and an
output directory to [n64split](https://github.com/queueRAM/sm64tools). The first run builds the
pinned tool from SHA-256-verified archives into `tools/` under the output directory. Install a C
compiler, CMake, Make, curl, GNU tar, GNU coreutils, and zlib development headers before running
the script.

```shell
sh tools/n64split/split.sh '../Extreme-G (U) [!].z64' build/usa-split
```

The script checks the ROM SHA-1 before splitting. Read the bootstrap in
`build/usa-split/xg1-us.s`. The data after the return delay slot at `0x1240` remains binary. Use
the unpacked code image for compressed segments.

To reassemble and compare all bytes, pass a GNU MIPS binutils prefix as the third argument:

```shell
sh tools/n64split/split.sh '../Extreme-G (U) [!].z64' build/usa-split mips64-elf-
```

The comparison checks the split and the bootstrap disassembly. The compressed payloads come from
the input ROM.
