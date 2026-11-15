# Extreme-G 1 reconstruction

Reconstruct the USA Nintendo 64 release of Extreme-G 1 as idiomatic C of its period. Every
recovered routine must eventually compile to the original instruction bytes. Continue from the
largest routine to the smallest; partial progress is not completion of the game.

## Reference binary

- Use only the unmodified USA ROM, game code `NEGE`, SHA-1
  `eb9b273431970a6124319a8fd125f0b2cacd8966`.
- Never use Extreme-G 2, its ROM, or its PC executable as evidence. Do not import another game's
  sources, addresses, structures, compiler assumptions, or regional configuration.
- The Ghidra HTTP bridge is `http://127.0.0.1:8089`. Explicitly specify
  `program=extreme-g.extended.z64` on every program request, including writes and saves.
- Never depend on the active Ghidra tab. Other programs may be open at the same time.
- The ROM bootstrap at `0x1000` loads at `0x8004b400`. The LZSS payload at ROM `0x14a0` loads at
  `0x8004b8a0`; the LZHUF payload at ROM `0x2f480` loads at `0x8009b898`.
- The original extended ROM file covers only the first decompressed payload. Do not infer later
  code bytes from its file offsets. The complete captured image is `.wiswa-ci/reference/ram.bin`,
  spanning `0x8004b400` through `0x801539b7`. Bytes after that range are loader padding.
- Validate captures with the original ROM hash and the pinned decompressed-image SHA-256 in
  `.wiswa-ci/reference.py`. Never change reference bytes or hashes to make reconstructed code pass.

## Disassembly only

- Never request, read, quote, or use Ghidra decompiler output. Do not use a decompiler to produce
  source and then polish its output. Recover C from instructions, data, and callers.
- Read Ghidra disassembly or the splat/spimdisasm output under `.wiswa-ci/splat/asm/`.
- Treat existing names, prototypes, structures, and function boundaries as hypotheses until the
  instructions support them. Ghidra metadata is not independent proof of a source signature.
- Establish arguments from register and stack reads. Check callers and return-value use before
  settling the prototype. Do not reproduce `in_*`, `extraout_*`, or auto-named variables in C.
- Check delay slots, sign extension, load/store width, floating-point conversions, branch-likely
  behaviour, integer overflow, and aliasing. Preserve surprising behaviour when the binary proves it.
- Distinguish a real empty routine from an invalid entry, padding, or an unreachable fragment.
  Investigate references and surrounding bytes before changing a boundary.

## Work order and Ghidra corrections

- Use `.wiswa-ci/reference/functions.json` as the size-sorted work queue. Work in descending routine
  size, resolving ties by address. Write a strong first draft and try to reach 90% assembly similarity.
  At 90%, make a short attempt at 100% when the remaining differences look straightforward.
  Otherwise, commit the partial draft and move to the next largest routine. Record the remaining
  differences so the exact match can be finished later.
- Keep partial C under `src/common/drafts/` or `src/n64/drafts/` and list it in
  `.wiswa-ci/drafts.json`. SDK drafts belong under the corresponding `libultra/drafts/` directory.
  Compile drafts with CMake
  and measure them with `.wiswa-ci/draft-score.py`, using the pinned asm-differ defaults. Do not change
  penalty weights or omit instructions to reach the threshold. Assembly similarity is not exact
  byte equality, and drafts never count towards exact-match totals.
- Correct verified function names, signatures, structures, globals, and boundaries in the XG1
  Ghidra program as work proceeds. The user has authorised these corrections.
- Use exact canonical names for identified standard-library and SDK functions in both C and
  Ghidra, such as `sprintf`. Replace descriptive aliases after verifying identity, and update
  declarations, callers, and symbol mappings together. Do not invent canonical identities.
- Inspect existing structure layouts before editing them. Preserve known fields, offsets, total
  size, and unrelated annotations. Verify the resulting layout after every structural change.
- Replace placeholder names such as `FUN_*` and `DAT_*` with descriptive names only after verifying
  their purpose. Update the source, headers, symbol mappings, and callers together.
- Record the evidence for corrections in `.wiswa-ci/`, save the Ghidra program
  after each verified batch, and refresh the inventory when names or boundaries change.
- Never modify ROM or instruction bytes to compensate for a reconstruction mismatch.
- Build test cartridges from the original USA ROM with the native unpacker, libdragon's MIPS
  linker, and cartridge packer. The generated extended ROM is a build artifact, not the input.
  Report exactly which linked code enters the cartridge; the current target links only the boot
  entry and cache routine and retains the original compressed payloads. A byte-identical test
  cartridge does not establish that the rest of the C reconstruction runs.

## Source and layout

- Use C89 with declarations at the start of blocks, block comments, ordinary control flow, and
  the libultra types in `src/common/libultra/include/ultratypes.h`.
- Write readable C expressions and actual structures. Do not encode instruction sequences as
  register-shaped C, raw opcodes, inline assembly, or `INCLUDE_ASM` merely to obtain a match.
- Put portable shared game code in `src/common` and N64-specific game/platform code in `src/n64`.
  Place portable SDK code and headers in `src/common/libultra`, and N64 SDK implementations and
  hardware headers in `src/n64/libultra`. Apply the same separation to drafts. Shared sources must
  compile without N64 headers; target-bound state layouts and rendering remain in `src/n64` until
  their portable interfaces are recovered. Do not create duplicate implementations for a future port.
  Put imported host-tool dependencies under `.wiswa-ci/` or licensed dependencies in `3rdparty`.
- Prefer original compilation-unit boundaries when evidence identifies them. List sources
  explicitly in CMake. Do not introduce wrappers or helpers solely to manipulate code generation.
- Put includes first. Declare shared functions, data, and types in associated headers. Do not
  duplicate declarations in callers or define static free-function bodies in headers.
- Resolve headers through configured include roots. Do not use parent-directory or other
  file-relative include paths. Give every header a unique include guard, including headers with
  the same basename in shared, N64, SDK, and draft directories. Use an unambiguous include-root
  path when basenames collide.
- Use `g_` and the bridge-required Hungarian type prefix for globals, such as `g_pWorkHeapCursor`
  and `g_dwMenuLocalizationIdentifier`. Keep source declarations, symbol mappings, and Ghidra names
  consistent. Apply verified global names, types, and comments with the atomic `set_global` endpoint.
- Use real pointer, integer, enum, and floating-point types. Model fields instead of pointer-plus-
  offset accesses. Verify N64 offsets and sizes with the cross compiler, not host pointer sizes.
- Use verified symbolic constants for protocol commands, hardware flags, and enumerated states.
  Avoid magic numbers and numeric placeholder identifiers. If a value's meaning is unresolved,
  retain it as an explicit partial draft and record the missing evidence before accepting an exact
  reconstruction.
- Describe unrecovered structure ranges with explicit byte arrays and offset comments. Identify
  an incomplete prefix as incomplete; do not allocate, copy, or stride objects using that prefix.
- Treat every unrecovered range as unfinished reconstruction. Before adding or retaining an
  `unknown` field, investigate constructors, all readers and writers, callers, array strides,
  initial data, and relevant hardware formats. Record unresolved evidence and the next concrete
  investigation in `.wiswa-ci/`.
- Distinguish stored data from compiler alignment padding. Use natural C alignment for proven
  padding instead of dedicated fields, and verify offsets and total size with the N64 compiler.
  An unwritten range is not proof of padding. Preserve explicit storage when a binary format or
  hardware interface requires it.
- Complete reconstruction requires zero unknown fields, including renamed placeholders such as
  opaque byte ranges or generic reserved storage without evidence. Recover semantic fields and
  nested types; do not invent meanings or relabel unresolved bytes as padding to satisfy the goal.
- Fully document public header identifiers, including all structure and union members and enum
  values. Use `/** ... */` blocks, except same-line `/*!< ... */` comments for members and enum
  values. Follow [comments.md](comments.md) for documentation content and scope.
- Record each declaration's verified address in its header Doxygen block as
  `@ghidraAddress USA: 0x80000000`, replacing the example with the actual address.
- Mark an incomplete placeholder body with `@stub` and exclude it from matched-C counts. A proven
  original empty routine is a complete implementation and does not receive `@stub`.
- Partial drafts may retain explicitly unfinished layouts and state identifiers while their meaning
  is investigated. A 90% checkpoint does not resolve those fields or complete reconstruction.
- Retain unconverted data and BSS without duplicate definitions. Do not distribute ROM images,
  decompressed payloads, or generated binary assets in Git.

## Toolchain and byte matching

- GCC 2.7.2 and binutils 2.6 are installed under `.wiswa-ci/toolchains/gcc-2.7.2/`. Treat compiler
  variants and per-unit flags as provisional until byte comparisons support them.
- Use `cmake --preset n64-us` and `cmake --build --preset n64-us`. The historical compiler lacks
  modern dependency flags; this preset uses Unix Makefiles and CMake's dependency scanner.
- Preserve per-unit assembler options. Current game units use `-Wa,-g`; the recovered audio
  accessors need `-Wa,-O2`. Verify generated delay slots rather than generalising from one unit.
- Add exact C sources and reconstructed functions to `.wiswa-ci/matching.json`, and partial
  sources to `.wiswa-ci/drafts.json`. Keep both manifests disjoint. Add independently
  verified external data addresses to `.wiswa-ci/symbols.ld` when needed.
- Run `.sbclaude-venv/bin/python .wiswa-ci/match.py`. It checks the actual CMake-built objects after
  linking external references, compares every original function byte, and rejects boundary errors.
- Do not mask relocations, omit differing instructions, patch compiled bytes, weaken checks, or
  alter expected data to report a match. Resolve relocations against verified symbol addresses.
- A host build, a smoke test, a partial instruction comparison, or one matching function does not
  prove a matching ROM. Report the number and bytes of individually verified functions separately
  from pending routines and whole-ROM reconstruction.

## Validation and commits

- Use the repository's `.sbclaude-venv` for every Python command. Use `.wiswa-ci/` for research,
  generated assembly, toolchains, caches, test output, and temporary files.
- Run the affected matching command against the reference ROM after matching-tool changes and
  inspect its output in `.wiswa-ci/`.
- Run `yarn format` and `yarn qa` after repository edits. Run the relevant cross build and exact
  byte comparisons after source, header, compiler-option, or symbol changes.
- Regenerate `PROGRESS.md` and its detailed tables every commit with
  `.sbclaude-venv/bin/python .wiswa-ci/progress/progress.py`. Follow the Top Gear Rally report layout
  with release totals, Nintendo 64 component totals, and links to address-block tables.
  Calculate matched-routine percentages against the current ROM inventory, to two decimal
  places. Preserve exact-byte acceptance. Store verification evidence, unresolved issues,
  and research notes in `.wiswa-ci/`, without per-commit prose in the report.
- Commit small verified batches frequently, with signing and sign-off. Let pre-commit run and fix
  failures before retrying. Do not bypass hooks or push without a user instruction.
- Follow [the commit skill](../skills/ci/SKILL.md) for component-based commit messages.
  Run checks and commits directly; do not launch agents for committing.
