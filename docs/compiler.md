# Compiler identification

GCC 2.7.2 is the most likely compiler for XG1 game code. Recovered SDK routines match both
GCC 2.7.2 and IDO 5.3. The working hypothesis is GCC game objects linked with mixed SDK
objects. Exact instruction matches support the selected compilers; original build files and
precise vendor distributions remain unconfirmed. No recovered game routine currently requires IDO.

[`DrawRacerWeaponEnergyText`](../src/n64/hudweaponenergy.c) matches all 256 bytes with SN GCC
build `0001` and ASN64 2.72, including its eight-byte palette-scale literal at `0x8009cba0`. The
default binutils 2.6 assembler inserts three floating-point transfer NOPs. Binutils 2.9.5 with
`-mcpu=4300 -mips2 -g -32` also matches the instructions, but pads the literal section to 16
bytes, and the bytes after the literal in the original image belong to other routines.

IDO 5.3 at `-non_shared -G0 -mips2 -O1` reproduces both twelve-byte SP status accessors.
The same volatile register expressions compiled with GCC 2.7.2 at the current `-O2` options
produce sixteen bytes with an additional address-construction instruction. IDO emits the
original `t6` base register and memory access in the return delay slot.

The SDK evidence extends beyond small accessors. The same C source for
[`__osPfsGetNextPage`](../src/n64/libultra/io/pfsreadwritefile.c) at `0x8008d0e0` produces all 252 original
bytes with IDO `-O1`. GCC 2.7.2 with the current `-O2` options produces 204 bytes with different
register allocation, argument stores, and control flow. The comparison links both objects against
the same XG1 addresses and compares every byte without masks. This comparison does not exclude every
GCC version or option combination.

[`__osBlockSum`](../src/n64/libultra/io/pfsdeletefile.c) and
[`osDestroyThread`](../src/n64/libultra/os/destroythread.c) also match all 240 and 248 bytes with IDO
`-O1`. Graphics, audio, operating system, and Controller Pak routines provide further independent
matches. [The matching report](../PROGRESS.md) records accepted sources and exact-byte results.

`alSynSetPriority` requires IDO `-O2` with the same ABI options. `-O1` introduces two sign-extension
instructions and omits one argument store. `-O2` reproduces the original sixteen bytes, including
the two argument-home stores and the priority halfword store at voice offset `0x16`.
Selected source properties override the default IDO `-O1` setting in CMake.

[`alSynAllocVoice`](../src/n64/libultra/audio/synallocvoice.c) at `0x80093d50` matches all 336
bytes through the GCC 2.7.2 source path. Compiling the same C with IDO 5.3 `-O1` produces a
468-byte routine that exceeds its ROM boundary. This is direct evidence that the current SDK
matching set is compiler-mixed; it does not identify the original archive provenance.

`guRotateRPY` and `guScale` match at IDO `-O3`. The original wrappers move all three float
arguments from integer argument registers into `f12`, `f14`, and `f16` before forwarding
them. `-O1` uses stack homes for all three; `-O2` uses float temporaries for only the first
two. `-O3` reproduces every instruction in both 72-byte routines without register hints.
`guTranslateF` matches at `-O2`; `-O1` reloads the destination before each store and exceeds
its 72-byte boundary. These per-unit results do not establish original unit grouping.

IDO `-O3` also matches `alCSPSetBank`, `alCSPSetSeq`, `alCSPSetVol`, and
`alCSPSetChlPriority`. Compared with `-O2`, it removes an extra player argument-home store
while preserving the original event payload stores, argument copies, and call delay slots.

The 64-bit integer helpers match with IDO `-mips3 -32 -O1`. Both operands arrive as pairs
of 32-bit argument registers; the helpers load full doublewords and split the result
between `v0` and `v1`. Omitting `-32` selects unsupported 64-bit compilation. Combining
`-mips2` and `-mips3` is rejected. The integer unit explicitly selects MIPS III and the
remaining units retain MIPS II. IDO warns about MIPS III with 32-bit ucode, but emits all
original instructions, including the unsigned division zero checks and `break 7`.

`alSndpSetSound` also matches at IDO `-O2`. It sign-extends a 16-bit sound identifier into a
32-bit field and stores the argument in its stack home. IDO `-O1` emits sixteen bytes with
different temporary registers and without the argument-home store; the original uses twenty.

## Mixed compiler linking

A static archive can provide IDO objects to a GCC caller when object formats, endianness, calling
conventions, and data layouts agree. The [GNU linker](https://sourceware.org/binutils/docs/ld/Options.html)
accepts both object files and archives as inputs.

A local probe compiled a caller with GCC 2.7.2, archived the IDO-built `__osSumcalc` object with
GNU `ar`, and linked both with the project MIPS linker. Both objects use big-endian MIPS ELF32.
The resulting caller resolves directly to the extracted 92-byte IDO routine without undefined
symbols. The probe verifies linking, not hardware execution or the original XG1 archive provenance.
Its files are under `.wiswa-ci/compiler-proof-*`.

## GCC evidence

- The existing XG1 symbol map in
  `../ExtremeGRecomp/ExtremeGRecompSyms/extremeg.us.datasyms.toml` records `gcc2_compiled` labels
  at `0x8004d128`, `0x800519a8`, `0x80054668`, `0x80060e88`, `0x8006a3c0`, and `0x800ef650`.
  These are imported metadata, not an embedded compiler version string.
- Read-only Ghidra queries explicitly targeted `extreme-g.extended.z64`.
- `InitializeAnimatedTriangleState` at `0x800f09fc` calls
  `InitializeProceduralPointOscillator` at `0x800f0700`, then initialises three further elements
  at a stride of 60 bytes and clears a word at offset 240.
- A C89 probe of the observed calls and loop compiled with GCC 2.7.2 and binutils 2.6 reproduces
  all 26 instructions, including their ordering and delay slots.

The reference bytes have SHA-256
`76a6ff0bb886b33a8cc4164e418ae2dd8b8e7f070fc0c6c3d695a85d726d9d39`.
The comparison resolves the two `R_MIPS_26` relocations at offsets 32 and 52 to the observed
callee address. It does not mask instruction differences. Zero alignment padding after the
104-byte routine is excluded.

The initial probe differed in return-delay-slot scheduling. Passing `-Wa,-O0` did not resolve
the difference. Binutils 2.6 documents `-g` as disabling NOP removal and branch swapping;
`-Wa,-g` produced the exact match. A modern `objcopy -j` invocation was also rejected by the
historical binary. The comparison reads the ELF section directly instead.

## SN Systems investigation

SN Systems supplied an N64 GCC variant and ASN64 assembler. Its
[development manual](https://ultra64.ca/files/documentation/sn-systems/SN_Systems_PC_Development_System_for_the_Nintendo_64.pdf)
documents the GCC-to-ASN64 build path in chapter 13. The
[compiler archive](https://github.com/decompme/compilers/releases/tag/compilers) provides
GCC 2.7.2 SN32.3.7 build `0001` and Cygnus 2.7.2-970404 SN32.3.7 build `0006`.
Build `0006` accepts `-mcpu=vr4300`; stock GCC 2.7.2 and SN build `0001` reject the option.
The vendor distribution used for XG1 remains unconfirmed.

The installer provides both builds, their ASN64 assemblers, Wibo 1.2.0, and a PsyQ
object-to-ELF converter under `.wiswa-ci/toolchains/`. All four downloads have pinned SHA-256
checks in `.wiswa-ci/sn64.sha256`. Wibo runs the original Windows executables on Linux. The
converter preserves relocations for normal linking; ASN64 produces PsyQ objects rather than ELF.

```shell
./.wiswa-ci/setup-sn64.sh
```

[`CalculateWeaponAttachmentDisplacement`](../src/n64/weapondisplacement.c) matches all 540
original bytes with SN build `0001` and ASN64 2.56. Stock GCC 2.7.2 with `-mcpu=4000` produces
identical linked bytes when assembled with ASN64. The match supports this assembler behaviour
but does not identify a unique compiler vendor. Computing the three arc components before the
transition fraction reproduces the original floating-point register allocation without hints.

[`PackFloatMatrixToRspFixed`](../src/n64/matrixpack.c) also matches all 528 original bytes
with the same SN compiler and assembler settings. Its four rows are explicit C operations,
matching the original straight-line code. Each row converts four signed fixed-point components
before storing the integer and fractional word planes. The scale at `0x8004bc74` is `65536.0f`.
The routine accepts a real `Mtx` output and uses the original ROM-backed scale without a copy.

CMake compiles both sources through `.wiswa-ci/sn64.py`. The launcher preprocesses the actual CMake
command, runs the original SN compiler and assembler, and converts the resulting PsyQ object.
The launcher now uses ASN64 2.72 with compiler build `0001`. Both exact helper matches remain
unchanged. ASN64 2.72 aligns a double literal after a float on an eight-byte boundary;
ASN64 2.56 uses four-byte alignment. With the preview's wave expressions as C literals,
ASN64 2.72 reproduces its complete mixed float and double pool in the 484-byte read-only section
of the [vehicle selection unit](../src/n64/drafts/selectionpanel.c). The alignment comparison
supports the assembler selection but does not establish the original vendor release.

The vehicle selection model preview matches all 8,736 bytes at `0x800e3b48` with build `0001`,
ASN64 2.72, and `-ffast-math`. Each scan plane is drawn through a `static inline` helper.
Integration substitutes its constant and frame-address arguments at every use, which reproduces
the unmerged zero rotation arguments and repeated scratch-matrix addresses. Code outside the
helper retains symbol addresses and the guPosition zero in registers, as the original does. The
matrix pointers are initialised in their declarations, and two locals are reused for unrelated
values. Those choices reproduce the original stack slots and register allocation.
`UpdateRacerScreenFlashDecay` places its `0.01` double four bytes after `1.0f` at `0x8009ea60`.
ASN64 2.56 reproduces that 12-byte pool and the routine byte for byte, and ASN64 2.72 places
the double four bytes later. CMake selects 2.56 for that unit with `ASSEMBLER_RELEASE 2.56`.
The converter preserves function types and relocations but omits function sizes. By default,
the launcher requires one function and restores its size from its complete text extent after
checking the assembler's entry and end directives. A compilation unit with several functions
requires an explicit ordered `FUNCTIONS` list in `xg1_add_sn64_sources`. Every assembler entry/end
pair and ELF function must agree with the list. Procedure boundaries must partition all text
from offset zero, with four-byte alignment. Only symbol size fields change; instructions, data,
and relocations remain byte-identical. Normal matching checks every original procedure boundary
and byte. Existing single-function acceptance remains unchanged.

The four-function [rotation unit](../src/common/matrixrotate.c) matches all 1,004 instruction bytes
and its complete 68-byte read-only section at `0x8004bc18` with build `0001`, ASN64 2.72, `-O3`,
`-mcpu=4000`, and `-fforce-addr`. X, Y, and Z axis builders each occupy 176 bytes; Euler composition
occupies 476 bytes. Ordinary calls to the three axis builders are automatically inlined into
Euler composition. The standalone Euler draft scored 79.33%; recovering the shared compilation
unit also reproduces register allocation, stack size, store order, and all four literal sets.
Mathematical literals generate the original alignment gap without explicit padding or data copies.

Private C for `RenderRacerWeaponController` was compiled and assembled with both SN builds.
Build `0006` with external scalar declarations produced 32,024 instruction bytes against
32,436 original bytes. An earlier displacement helper produced 536 bytes against 540 original bytes.
Those complete instruction comparisons failed. Ordered call targets agreed, but call order and size
similarity do not establish a match. The renderer retains incomplete controller types and phase
definitions.
The renderer now matches all 32,436 bytes with build `0001`, ASN64, and `-ffast-math` in the
[weapon controller unit](../src/n64/drafts/weaponupdate.c). The unit compiles the creation,
update, and render routines together. The render routine's constants follow the update routine's
constants, and only that order places its jump table on the original eight-byte boundary.
Floating-point constants are literals, which the assembler emits in text order without merging
duplicates. Controller fields and state identifiers remain unfinished.

The [physics/control draft](../src/n64/drafts/racerphysics.c) produces 15,956 instruction bytes
against 15,888 original bytes, with 90.23% assembly similarity under the same defaults.
It uses build `0001`, ASN64, and `-ffast-math` for hardware square-root instructions.
Register allocation, stack layout, two compiler-generated floating literals, contact kinds,
and incomplete structures require further reconstruction. The draft does not count towards exact
matching.

## Installed toolchain

- [decompals/mips-gcc-2.7.2 v0.1](https://github.com/decompals/mips-gcc-2.7.2/releases/tag/v0.1)
  supplies GCC 2.7.2 rebuilt to reproduce KMC GCC output.
- [decompals/mips-binutils-2.6 v0.3](https://github.com/decompals/mips-binutils-2.6/releases/tag/v0.3)
  supplies assembler and archive tools. The assembler reports `mips-kmc-elf`.
- [decompals/mips-binutils-egcs-2.9.5 0.6](https://github.com/decompals/mips-binutils-egcs-2.9.5/releases/tag/0.6)
  supplies the alternate R4300 assembler under `.wiswa-ci/toolchains/binutils-2.9.5/`.
  `.wiswa-ci/setup-toolchain.sh` validates both binutils archives against `.wiswa-ci/toolchain.sha256`.
- [decompals/ido-static-recomp v1.2](https://github.com/decompals/ido-static-recomp/releases/tag/v1.2)
  supplies the IDO 5.3 Linux compiler. `.wiswa-ci/setup-ido.sh` validates its archive against
  `.wiswa-ci/ido.sha256` and installs it under `.wiswa-ci/toolchains/ido-5.3/`.
- The installer also validates `stdarg.h` and `sgidefs.h` from the
  [archived SGI headers](https://github.com/calmsacibis995/irix-655-src/tree/5b07f88e77bf9d0a567f96ec473e61e59f75157d/f/root/usr/include)
  against the same checksum file. The headers are installed under the compiler's `include` directory.
  Existing installations require another installer run. Host builds use host system headers.
- GCC and GNU assembler executables are installed under `.wiswa-ci/toolchains/gcc-2.7.2/`.
- Pinned downloads and SHA-256 checks are in `.wiswa-ci/setup-toolchain.sh` and
  `.wiswa-ci/toolchain.sha256`. Run the installer from the repository root on Linux x86_64.

```shell
./.wiswa-ci/setup-toolchain.sh
./.wiswa-ci/setup-ido.sh
./.wiswa-ci/setup-sn64.sh
cmake --preset n64-us
cmake --build --preset n64-us
```

The current compiler flags are:

```text
-pipe -mips2 -mgp32 -mfp32 -G0 -mno-abicalls -fno-pic -O2 -Wa,-g
```

The compiler also receives `-B` with its installation directory to locate its preprocessor,
compiler backend, and assembler. CMake configures static-library probes without a ROM linker.
A matching linker script, SDK headers, and recovered sources are still required for a ROM build.
The flags are verified for one routine, not every compilation unit.

The frontend-startup and race-results units also use `-fforce-addr`. Their stage increments
reuse a global address in `v1`, matching the original twenty-four-byte routines. Without the
option, GCC emits separate symbolic load and store addresses and produces twenty-eight bytes.
An `-O1` probe did not change the result. A volatile declaration introduced an extra load and
did not match; the recovered globals retain ordinary integer types.

The square-root unit uses `-ffast-math -Wa,-O2` after the default flags. GCC 2.7.2 recognises
`__builtin_sqrtf`; without `-ffast-math`, generated code checks the result and may call the
library fallback. The original routine is only `jr ra` with `sqrt.s f0,f12` in its delay slot.
The intrinsic and these unit options reproduce all eight bytes. This match does not identify
the original compiler or establish whether the original SDK routine was written in assembly.

The `n64-us` preset uses Unix Makefiles and CMake's header dependency scanner. Ninja's compiler
dependency command failed because GCC 2.7.2 does not support `-MT` or `-MF`.

The IDO copy unit uses `-O2 -Wo,-loopunroll,0`. Default `-O2` unrolls the byte loop beyond
the original forty-four-byte boundary. `XG1_IDO_OPTIONS` supplies per-source IDO flags through
the custom object build; host compilation does not receive these options. The disabled
unrolling option reproduces the complete original loop without changing its C operations.

The effect-modulation unit uses IDO `-O2 -Wab,-r4300_mul`. Without the assembler option, the final
floating-point multiply occupies the return delay slot. With the option, the multiply precedes
the return and the delay slot is a NOP, matching all 168 original bytes.

The floating matrix-transform unit uses IDO `-O3 -Wab,-r4300_mul`. Without the assembler option,
two additions exchange positions with multiplications in the second and third output components.
The option reproduces all 160 original bytes. Only the effect-modulation and floating
matrix-transform units receive the option; wider coverage remains unconfirmed.

The game rotation-matrix unit uses GCC `-O2` and assembler `-O00`. Binutils 2.6 advertises `-O0`
for redundant-NOP removal without branch swapping, but its option parser tests `arg[1]` against
`'0'`. The double zero selects the intended mode in the unmodified assembler. Default `-g`
introduces an extra NOP after the input float transfer; `-O2` removes the NOP but moves the stack
adjustment into the return delay slot. The selected mode matches the three 176-byte axis rotations.
Only the rotation-matrix unit receives the option; broader coverage remains unconfirmed.

## Local comparison artifacts

`.wiswa-ci/setup-linker.sh` builds GNU binutils 2.45 for `mips-elf` and installs only the
linker into `.wiswa-ci/toolchains/bin/mips-ld`. `setup-toolchain.sh` invokes this step
after installing the historical compiler and assembler. The archive hash is pinned
in `.wiswa-ci/linker.sha256` against the
[GNU release announcement](https://lists.gnu.org/archive/html/info-gnu/2025-07/msg00009.html).
The comparison linker resolves addresses; it does not generate instructions.

The matcher links each function at its original address independently. Source-unit order
does not establish ROM placement. Definitions for other functions resolve against inventory
addresses, and function size and boundary checks run on the original object before linking.
The linked function address is verified before comparing every byte.

Old assemblers may resolve calls between functions in a unit against the `.text` section
instead of a function symbol. Such a relocation cannot independently place its destination
function. The matcher rejects these cross-function references and requires recovery of the
original compilation-unit layout. Local absolute jumps and calls to external symbols are
covered by an assembly-and-link regression test with functions at non-contiguous addresses.

The probe source, assembly, object, Ghidra reference bytes, and assertion-based comparison are in
`.wiswa-ci/compiler-probes/`. Re-run the comparison with:

```shell
.sbclaude-venv/bin/python .wiswa-ci/compiler-probes/check_triangle.py
```

The research artifacts are local and ignored by Git. A clean clone requires repeating the Ghidra
read and probe reconstruction before running the comparison.
