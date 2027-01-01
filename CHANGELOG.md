# Changelog

## Unreleased

### Added

- Verified USA ROM layout and pinned n64split installer with an optional byte comparison.
- `rom` target for the `n64-us` preset that assembles a cartridge at retail addresses from the
  compiled routines and reports how many code bytes match retail.
- Zeroed USA cartridge from the `rom` target when `XG1_ROM` is unset, with the data that no source
  defines yet, the header, the IPL3, and the assets set to zero. CI builds it on every change.
- Download of the pinned original compilers into `XG1_TOOLCHAINS`, by default `toolchains/` under
  the build directory, when the cartridge build is configured.
- Two-command cartridge build with `cmake -G Ninja .. -DXG1_ROM=<original>` and `cmake --build .`.
  Without a toolchain file, the configuration selects the original compilers, and the build
  compiles GNU binutils 2.45 for the link when libdragon's toolchain is absent. `XG1_HOST_BUILD`
  selects the host compiler.
- `n64-us-libdragon` preset that builds a runnable 16 MiB USA cartridge from the reconstructed C
  and assembly, linked by symbol with libdragon GCC, with a native ROM unpacker and packer.
- Audio sample DMA cache draft with sorted lookup, recycled transfers, and verified PI request
  storage.
- Standard MIDI sequence event-decoder draft and variable-length delta reader declaration.
- Exact verification of private IDO procedures with complete ECOFF boundaries and unit placement.
- Exact 768-byte score-pickup artwork renderer with phase appearance, orientation, and matrix banks.
- SDK synthesiser-constructor draft with bus routing, physical-voice chains, and free update lists.
- Frontend controller-input draft with stick directions, edge suppression, repeats, and Start capture.
- Racer engine-sound callback draft with speed response, spatialisation, and bounded volume rises.
- Bezier tangent-control draft with mixed-precision norms, degenerate fallbacks, and overlap handling.
- Portable SDK bcopy draft with alignment paths, overlap handling, and verified destination return.
- Lit track-particle renderer draft with verified culling, matrix transforms, and visibility writes.
- Top-left diagonal wipe draft with complete vertices and verified complementary depth/colour passes.
- Byte-to-wide format parser draft with verified escapes, packed arguments, and signed edge cases.
- Byte-exact teleport-pair constructor draft with verified allocation failures and pool preservation.
- Vehicle-selection statistic draft with class/name labels and five level/label sprite pairs.
- Exact 788-byte weapon-energy gauge with complete four-viewport health and energy palettes.
- Path-probe look-ahead draft with whole-segment traversal and verified terminal-link semantics.
- Fixed-point volume-slider draft with clamped input, setter callbacks, and paired sprite rendering.
- Racer wind callback draft with displacement response, smoothed controls, and release updates.
- Bottom-right diagonal screen-wipe draft with complete vertices and complementary depth regions.
- Byte-exact scene-stream draft with a verified terminator and recovered constructor interfaces.
- Exact 800-byte SDK inode-table transfer with mirror synchronisation and recovery behaviour.
- Scattered screen-wipe draft with diagonal random trajectories and forty-eight tile matrices.
- Font lookup draft with complete database types, strike selection, and recursive fallbacks.
- Byte-exact Controller Pak directory draft with compacted rows and changed-accessory recovery.
- Guided projectile formation constructor draft with mount patterns and restored racer aim.
- Exact 820-byte animation model transform with distance culling and deferred lighting submission.
- Portal membrane normal updater draft with shared track/recovery banks and boundary gradients.
- Audio effect pull draft with delay-section mixing, optional processing, and ring cursor wrapping.
- Byte-exact main-thread draft with event routing and its recovered unreachable return epilogue.
- Exact 844-byte animation lighting submission with both RSP banks and nine graphics commands.
- Procedural menu texture updater draft with plasma waves and mirrored triangle layering.
- Controller Pak port-recovery draft with retry, repair, and Rumble Pak identification paths.
- Byte-exact intermittent flash renderer draft and recovered camera flash-selection fields.
- Linked track portal loader draft with paired endpoints and allocation-failure behaviour.
- Area-explosion constructor draft with family-specific damage and ten-piece debris initialization.
- Controller Pak save-loader draft with checksum validation and a corrected byte-count callback.
- Exact 860-byte SDK video-context swap with scaling, display overrides, and ordered VI writes.
- Controller Pak file-row callback draft with directory availability, file details, and activation.
- Lap-record update draft with sorted insertion, name entry, and fastest-lap highlighting.
- Exact 876-byte track-selection renderer with controls, gradient bars, and record previews.
- Exact 880-byte camera-facing billboard renderer with two I4 texture layers.
- Controller Pak file-manager update draft with refresh, confirmed deletion, and fade completion.
- Checksummed Controller Pak save writer draft with file creation, resizing, and recovery retries.
- Byte-exact contact-effect renderer draft with cached orientation and random highlight palettes.
- Exact 884-byte articulated weapon mount updater with two-sided hinge composition.
- Streaming LZSS decoder draft with DMA prefetch and the original output-limit behaviour.
- Exact 896-byte weapon HUD renderer with transition fades and activity tint.
- Complete byte checks for compiler-generated read-only sections and relocated jump tables.
- Controller Pak dispatcher draft with nested requests and scheduler SI ownership handoff.
- Swaying track prop update draft with nearest-racer repulsion and attached-effect motion.
- Exact 916-byte eight-particle emitter updater with wrapped phase counters and shared drift.
- Position and target frame draft with verified axis conventions and fixed-matrix composition.
- Complete level relocation draft with triangle delta expansion and collision-normal generation.
- Exact 924-byte surface-aligned rotating beam constructor and its verified parameters.
- Exact 468-byte `alLoadParam` for wave installation, decoder setup, and filter resets.
- Reconstructed printf parser and field-helper drafts with complete N64 field-state declarations.
- Exact 1,744-byte racer speedometer with generated gauge palettes and cached finish speed.
- Implemented-function totals alongside exact matches for the USA ROM and each address block.
- Exact 3,368-byte pooled racer shot renderer and its 52-byte literal pool.
- Reconstructed eighteen racer model ROM descriptors with exact data-byte verification.
- Recovered ROM asset sizes and embedded relocation-header offsets in shared descriptor types.
- Reconstructed lighting and material colour wave constants for the vehicle preview.
- Exact byte checks for compiled data and recovered preview scan geometry.
- Recovered model-space front and rear chassis origins and the SDK `guTranslate` declaration.
- Complete follow-camera first draft with separate assembly-similarity reporting.
- Recovered racer camera orientation matrix and split-screen camera viewport selection.
- Recovered camera motion, fog-plane index, and per-racer label visibility, timers, and opacity.
- Complete race viewport rendering first draft with separate assembly-similarity reporting.
- Viewport fog, segment, texture rectangle, and sixteen-colour palette packet macros.
- Recovered racer model display lists, palette animation, height offset, and controller pointer.
- Recovered paired racer lighting layout, ambient plane index, and per-bank light counts.
- Verified viewport rendering signature and shared translation-matrix declaration.
- Complete weapon-controller first draft with separate assembly-similarity reporting.
- Recovered racer weapon activity counters used by firing, sustained effects, and detachment.
- Recovered racer remaining-shot count used by weapon controls and controller transitions.
- Complete physics/control first draft with separate assembly-similarity reporting.
- Generated USA matching reports with routine tables, source links, and address-block totals.
- Extreme-G 1 reconstruction layout, coding rules, formatting, spelling, and lint tools.
- Checksum-verified local n64split installation and USA ROM configuration.
- Pinned IDO 5.3 installation and CMake support for matching SDK units alongside GCC game code.
- Checksum-verified local MIPS linker build as part of toolchain installation.
- Pinned SGI variadic headers in the IDO installer for matching formatted-output wrappers.
- Pinned SGI standard type definitions in the IDO installer for canonical C library interfaces.
- Pinned binutils 2.9.5 installation for source-specific R4300 assembler interlock handling.
- Seven-light RSP packet macros and recovered weapon mount configuration declarations.
- Fixed-point RSP matrix type and matrix-load packet macros.
- RSP reflection-vector packets and RDP tile-loading macros for 4-bit textures.
- Recovered racer up-vector and weapon aim-direction fields.
- Recovered racer lateral direction and track gravity acceleration fields.
- Environment-colour, texture-palette control, and texture block-loading packet macros.
- Recovered glow-point records for the articulated weapon mount.
- Recovered fixed and animated glow-point records for moving weapon effects.
- Recovered paired glow-point records for opposing rotating weapon parts.
- Recovered racer transparency used by rendering and combat effects.
- Vertex-loading and paired-triangle RSP packet macros.
- Recovered glow-point records for the three-arm rotating beam mount.
- Recovered glow-point records for the aimed articulated weapon mount.
- Recovered glow-point records for the scaled articulated weapon mount.
- Texture block-loading RDP macro for 8-bit and 16-bit images.
- Recovered double-buffered scene matrix pool types and rendering bank arguments.
- Original SDK statement blocks for RSP packet macros.
- Recovered weapon deployment offsets, arc amplitude, and transition scaling parameters.
- Optional pinned SN Systems GCC and assembler research toolchains.
- Exact 540-byte weapon displacement helper with SN GCC and ASN64 build support.
- Exact 528-byte float-to-RSP matrix packing routine.
- Weapon renderer draft with 90.14% assembly similarity and separate draft reports.

### Fixed

- Canonical `__osGetId` binding for Controller Pak checks after inventory refreshes.
- Use canonical `_Printf`, `_Litob`, and `_Ldtob` identifiers for the recovered SDK interfaces.
- Separate portable and Nintendo 64 game, SDK, and draft sources, with matching-tool and editor paths.

- Configure VS Code IntelliSense with Libdragon GCC and reconstructed source include directories.
- Install GCC 2.7.2 standard headers during toolchain setup and use the SN64 size type when
  preprocessing SDK memory declarations.
- Generate vehicle preview wave constants in their original literal pool with ASN64 2.72 alignment.
- Include zero instruction runs in draft similarity comparisons.
- Use the canonical `Mtx *` parameter for `guLookAtReflect`.
- Pass camera records to scene render callbacks and eye positions to score-pickup artwork.
- Compare each reconstructed function at its ROM address, including absolute local jumps.
  Reject section-relative jumps across functions without a recovered compilation-unit layout.
