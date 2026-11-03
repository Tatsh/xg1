# Reconstruction methodology

This tree reconstructs Extreme-G 1 for Nintendo 64. The reference program is
`extreme-g.extended.z64`, reached through the Ghidra HTTP bridge on port 8090.

## Binary evidence

- Access only `extreme-g.extended.z64`. Pass its program name explicitly on every query.
- Correct names, types, and boundaries in Ghidra after verifying the correction against disassembly.
  Record the evidence locally and save the program after a verified batch of corrections.
- Never use Extreme-G 2, its Nintendo 64 ROM, or its PC executable as reconstruction evidence.
- Use disassembly only. Never request, read, or use Ghidra decompiler output. Verify signatures
  against register reads, stack accesses, and callers.
- Reconstruct routines in ascending size order. Investigate suspicious boundaries before treating
  a short instruction fragment as a function. Reproduce genuine empty routines without a stub tag.
- Record research and tool output under `.wiswa-ci/`. Use `.sbclaude-venv` for Python work.

## Addresses and status

- Record a declaration's ROM address in its header Doxygen block as
  `@ghidraAddress USA: 0x80000000`, replacing the example with the verified address.
- Record data without a header declaration in a comment above its definition.
- Mark placeholder routines with `@stub`. Do not count placeholders as reconstructed.
- Preserve descriptive binary names. Replace placeholder names such as `FUN_*` and `DAT_*` in
  local source with evidence-based names, and document the correspondence locally.

## Signatures, types, and source

- Recover arguments and return types before implementing a routine. Check every caller.
- Use C89 for reconstructed game code, with declarations before statements and block comments.
- Use libultra types where available. Do not reproduce Ghidra pseudo-types or auto-named locals.
- Model structure members instead of pointer-plus-offset accesses. Verify N64 layouts with the
  cross compiler; host pointers do not establish a 32-bit console layout.
- Put includes at the top. Declare shared functions, data, and types in their associated headers.
- Group routines by original compilation unit where evidence supports the boundary. List source
  files explicitly in each subsystem's `CMakeLists.txt`.
- Place common game code in `src/common`, platform code in `src/n64`, and SDK code in
  `src/libultra`. Put imported dependencies in `3rdparty` with their licences.
- Retain original data and BSS in assembly until converted. Do not define the same datum twice.
- Document surprising behaviour only when the binary proves it.

## Completion evidence

- Compile reconstructed units with the selected historical compiler and compare against ROM code.
- Treat the compiler version and optimisation flags as provisional until matching evidence exists.
- Update `PROGRESS.md` with verified results. Run `yarn format` and `yarn qa` after changes.
- Commit verified increments frequently. Do not combine unrelated reconstruction batches.
- Do not report a host build, a placeholder, or a compiler smoke test as a matching ROM build.
