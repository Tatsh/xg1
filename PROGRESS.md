# Reconstruction progress

Repository layout and development tools are configured. No game routines have been reconstructed
in this tree. Compiler identification and matching results belong in `docs/compiler.md`.

## 2026-11-03 matching tools and first routines

- Captured 1,167 function entries from the XG1 program and sorted them by size.
- Verified the loaded code against independent decompression of the original ROM. Eight bytes
  after the LZHUF payload are loader padding and are outside the captured reference range.
- Pinned the 1,082,808-byte reference image with SHA-256
  `8cfcb7b4ce2319e0ffd707120b1370cd0c68549dbba41528835e086af40e9ce4`.
- Installed splat 0.50.1, spimdisasm 1.42.4, and GNU MIPS linker 2.45 locally.
- Split functions into assembly and retained intervening data as binary, without decompilation.
- `tools/match.py` verified five eight-byte C functions, totalling 40 bytes. The remaining
  inventory entries are pending. The full game is not reconstructed.
- The four-byte entry at `0x8005ba2c` is under investigation. Its bytes are `0d0a0973`, it follows
  a return and delay-slot NOP, and it decodes as a call outside the loaded address space.

### Boundary correction

The invalid four-byte function annotation at `0x8005ba2c` was removed from Ghidra after inspecting
the surrounding instructions and confirming the absence of references. The bytes were preserved.
The next inventory capture should include 1,166 ROM functions. The preceding routine ends with
`jr ra` and its NOP at `0x8005ba24` and `0x8005ba28`; the next real routine starts at `0x8005ba30`.

### Sequence accessors

Four further eight-byte routines now match, bringing the total to 9 of 1,166 functions and
72 bytes. The routines read compressed-sequence ticks, sequence-player state, and MIDI ticks,
and clear the synthesiser player head. Their Ghidra prototypes were corrected and saved.

The SDK unit requires assembler optimisation (`-Wa,-O2`) to place the loads in return delay slots.
The matching tool now checks the actual CMake-built objects, including per-unit flags.
Only the accessed structure prefixes are represented in C; full object layouts remain pending.

### Racer weapon setter and background callback

Two more eight-byte routines match, bringing the total to 11 of 1,166 functions and 88 bytes.
`SetRacerPendingWeapon` writes its second argument to the 32-bit field at offset `0x4f0`.
Caller disassembly passes a racer pointer and a sign-extended weapon value. Racer-array increments
of `0x770` establish the structure size. The field was added to Ghidra as `nPendingWeapon` without
moving the existing model or camera fields. The other routine is the original empty tournament
background callback. Both prototypes were corrected and saved.

### Legacy ROM splitter

Built n64split v0.4a from pinned source with local static Capstone and libyaml dependencies.
The first build failed because the source archive omitted its image-header submodule; the
installer now downloads and verifies the exact required submodule revision as well.
Upstream compiler warnings are retained in `.wiswa-ci/n64split-build.log`.

The USA configuration split the original ROM successfully. Byte comparisons verified that both
binary output ranges match their original ROM slices exactly. Full loaded-code disassembly
continues to use splat and the ROM-validated reference image.

### Menu callback signatures

Seven more eight-byte routines match, bringing the total to 18 of 1,166 inventoried functions
(144 bytes). Menu descriptors at `0x800961ac`, `0x800961e8`, `0x80096200`, and `0x8009759c`
store initialization, cleanup, update, and rendering pointers at offsets 0, 4, 8, and 12.
`UpdateMenuScreenStack` calls initialization and cleanup with the context at `0x8016a470` in
`a0`, without consuming a return value. `RenderMenuScreenStack` passes the same context and a
focus flag in `a1`. These instructions establish the empty callbacks' source signatures.
The context remains an opaque pointer until its structure is recovered.

All seven prototypes were corrected and saved in Ghidra. Exact comparison of every recovered
routine passed after the CMake cross build. The next eight-byte entries are `SquareRootFloat`
and `__osCleanupThread`; their possible assembly origins need investigation before C recovery.

### Floating-point square root

`SquareRootFloat` at `0x8007c600` reads `f12` and returns a single-precision square root in
`f0`. Calls from `guLookAtF`, `guLookAtReflectF`, `guNormalize`, and `guAlignF` use the same
floating-point argument and result registers. GCC 2.7.2 compiles its square-root intrinsic to
the original eight bytes with `-ffast-math -Wa,-O2`. Default options produce an extra
exceptional-result check and library fallback. All 19 recovered routines passed the full
matching check (152 bytes). The host build also passed. The corrected Ghidra prototype was
saved and read back.

`__osCleanupThread` remains pending. `osCreateThread` installs its address in the saved return
address at thread offset `0x104`. Its two instructions call `osDestroyThread` with a null
thread argument and provide no return sequence. An ordinary C call produces a different
prologue and return path; the non-returning platform entry needs further compiler investigation.

### Scene callbacks and pending SDK entries

The remaining SDK empty routines have no inbound references in the Ghidra query results or
generated function assembly. Their argument lists remain unresolved. These entries are
`0x80080010`, `0x80080018`, `0x8008010c`, `0x800805bc`, `0x80081404`, `0x80081e04`,
`0x80082778`, `0x80083604`, `0x80083f70`, `0x800845cc`, `0x800845d4`, `0x80085000`,
`0x80085140`, and `0x800937f8`. The assembly-reference scan is recorded in
`.wiswa-ci/reference/sdk-empty-references.json`. These routines remain in the inventory.

Five later eight-byte entries have verified callback uses. Constructors install the scene
update callbacks at object offset 0 (`0x800b17b0`, `0x801007a4`, and `0x801018f0`).
`UpdateSceneObjectList` passes the object in `a0` at `0x8009f654` and ignores the return value.
The formation constructor installs its rendering callback at effect offset `0x264`.
`RenderActiveCombatEffects` passes a view pointer, effect pointer, and view index at
`0x800b4c74`. Sibling renderers use the index to select a matrix at a 64-byte stride.

Animation-slot cleanup has three direct callers. They pass a kind loaded with `lh` or `lhu`,
a slot pointer, and a flag of zero or one. No caller consumes a return value. Object, view,
effect, and slot arguments remain opaque pointers until their layouts are recovered.

All five callbacks match the original bytes. The complete check now passes for 24 functions
(192 bytes). Their Ghidra prototypes were corrected, saved, and read back.

### First twelve-byte recoveries

Five CP0 accessors remain pending (`0x800762dc`, `0x800762e8`, `0x8007f220`, `0x8007f4c0`,
and `0x8007fec0`). Their `mfc0` and `mtc0` operations require a suitable compiler intrinsic
or a separately identified original assembly boundary. The SP status accessors at `0x80089490`
and `0x80089610` also need compiler investigation before recovery.

`__osViGetCurrentContext` loads a pointer from `0x8009a998`. Video initialization stores the
address `0x8009a938` there, and the manager dereferences the returned pointer. The context type
remains opaque. Assembler scheduling places the pointer load in the return delay slot.

`SelectRacerWeaponCode61` writes the word 61 at racer offset `0x4d8`. Weapon creation and
dispatch callers pass a racer pointer and ignore the return value. The field is distinct from
pending weapon at `0x4f0`. The cross-compiler layout probe verifies both offsets and the
unchanged `0x770` size. The first layout probe failed because the compiler archive has no
`stddef.h`; a local offset macro allowed the compile-time checks to pass.

The corresponding Ghidra field and prototypes were corrected and saved. Existing model,
pending-weapon, and camera fields retain their offsets. Both recovered routines pass exact
byte comparison, bringing the total to 26 functions and 216 bytes.

### IDO SDK compiler

The SP status getter and setter each access the volatile word at `0xa4040010`. Setter callers
pass status masks in `a0` and ignore the return value; the getter caller tests bits of `v0`.
A C probe with GCC 2.7.2 produced sixteen-byte routines. IDO 5.3 with
`-non_shared -G0 -mips2 -O1` reproduced both twelve-byte instruction sequences exactly,
including `t6` and the return delay slot. No SDK source was imported.

Installed the pinned IDO static recompilation release v1.2 with archive SHA-256
`ab5c741561f80913d58c8b074771f23941a3edd312505a8ebed6d1dfeb65e506`.
The compiler rejects `-version`; installation is verified by the checksum and real compilation.
The initial probe used an existing local compiler copy; the project installer then downloaded
and installed the pinned archive before the integrated build.

CMake now builds the two selected SDK files with IDO. The matcher reads the actual generated
IDO object paths alongside GCC compile commands and rejects sources with duplicate compiler
outputs. All 28 recovered functions pass byte comparison (240 bytes). Five tool tests pass,
including the conflicting-output check.

Both unsigned SP status prototypes were corrected in Ghidra, saved, and read back. The host
build and ShellCheck also passed.

### Frontend and heap accessors

Recovered the first six sixteen-byte game routines from their loads, stores, and callers.
`GetWorkHeapCursor` returns the cursor advanced by `AllocateMainResourceArena`.
`GetMenuLocalizationIdentifier` returns the four-character identifier compared with language
codes by UI callers. `GetMenuScreenCount` returns the count updated by menu stack insertion
and removal. The frontend initializer clears the stage used by the startup switch, and the
font setter stores the flag tested by glyph batching.

`CalculateControllerPakFileSize` adds `0x103` and clears the low eight bits with 32-bit
wraparound. Its C arithmetic is unsigned. A host assertion probe passed page-boundary and
overflow cases, including `0xfffffefd` returning zero. All six routines match, bringing the
total to 34 functions and 336 bytes. Host and cross builds passed.

The bridge rejected the first global rename because `gWorkHeapCursor` lacked the required
`g_` prefix and type prefix. Atomic `set_global` calls applied the accepted names and types.
Source declarations and linker symbols now use the same names, including the existing video
context pointer. The global updates and six function prototypes were saved in Ghidra.

### Remaining sixteen-byte routines

`alSynSetPriority` matches with IDO 5.3 at `-O2`. Its body stores the priority halfword at voice
offset `0x16`; its caller passes the synthesizer, voice pointer, and priority in `a0` through
`a2`. IDO `-O1` emits two extra sign-extension instructions and a different argument-home
sequence. The recovered voice type is an explicit incomplete prefix. A cross-compiler assertion
verifies the priority offset.

The scene-list helper copies the successor pointer at offset `0x0c` to its destination, then
clears the source link. The scene allocator uses the same link offset. Its C body matches all
sixteen bytes, and a cross-compiler assertion verifies the prefix layout. No callers were found.
The C interface is provisionally void; Ghidra retains its unknown return type while gaining the
two verified pointer arguments.

Lens-flare reset clears the count capped at 32 by registration. Score-pickup reset clears the
pointer allocated and initialised by the pickup constructor. Atomic global updates applied the
verified names and comments without replacing existing types. Function metadata was saved and
read back. All 38 recovered routines match (400 bytes), and the host build passed.

Seven sixteen-byte entries remain pending. Three vector transfers (`0x800761b0`, `0x800761e8`,
and `0x8007e6a0`) use the kernel register `k0`; `0x8007f4d0` and `0x8007f4e0` access control
registers. Their original assembly boundaries or suitable compiler intrinsics need investigation.
The thread-pop C probe preserves the list operation but IDO uses `t6` instead of the original
`t9` at `0x8007ee14`. The unreferenced camera hook at `0x800a2e28` reserves and releases a
16-byte frame despite having no other effects. Its original local declarations are unresolved.

### Twenty-byte setters

`RequestStopAllSoundEffects` sets a word flag consumed and cleared by sound-effect updates.
`SetFontLineSpacing` masks its argument to eight bits before storing a word used by text layout.
Both match with the game compiler options. The font API uses `u8` to preserve the mask.

`alSndpSetSound` sign-extends its 16-bit identifier into the 32-bit current-sound field at
offset `0x3c`. Callers load signed halfword identifiers, then query or stop the selected sound.
IDO `-O1` produced a sixteen-byte routine with different temporary registers and without the
argument-home store; the matcher rejected the short section. IDO `-O2` reproduces all twenty
bytes. The sound-player prefix remains incomplete, and a cross-compiler assertion verifies
the field offset. All 41 recovered routines match (460 bytes). The host build also passed.

Two twenty-byte monitor vector templates at `0x80076188` and `0x800761c0` remain pending.
They transfer control through `k0` after writing a CP0 register. Their assembly boundaries or
matching compiler intrinsics need investigation.

### Heap checkpoints, stage increments, and worker extent

Heap checkpoint save and restore copy the cursor to and from `0x80094b74`. Their UI callers
ignore return values. The existing Ghidra name `g_pSavedHeapTop` and pointer annotation were
preserved. Character spacing sign-extends a byte into its word-sized text-layout setting.
The startup increment is a Controller Pak completion callback; its dispatcher supplies context
and result arguments. The save-prompt increment has no static callers, and its C void interface
remains provisional while Ghidra retains an unknown return type.

Both stage increments require GCC `-fforce-addr` to match. Default `-O2` and `-O1` probes
produced twenty-eight bytes with separate symbolic addresses. A volatile declaration added a
load instead of matching. `-fforce-addr` reproduces the original twenty-four bytes with ordinary
integer declarations. GCC rejected the separate `-mno-split-addresses` probe as unsupported.

The worker was queued as twenty-four bytes, but its original unreachable epilogue occupies
`0x800750c0` through `0x800750cf`. The four instructions restore `ra`, release the frame,
return, and execute a NOP. The next function begins at `0x800750d0`. GCC emits the same full
forty-byte routine for the infinite operation loop. The first matching attempt rejected the
compiled body against the truncated inventory entry.

A guarded Ghidra script checked all forty original bytes and the next function entry before
extending only the worker body and marking it non-returning. The bridge response included
compilation diagnostics from other existing scripts; independent disassembly readback verified
the requested correction. The program was saved, and a fresh capture retained the pinned RAM
hash. The inventory and splat output now include the original epilogue. No instruction bytes
were modified. The worker passes a pointer sentinel of `-1` to the operation processor, whose
other callers supply a menu-screen descriptor.

All 47 recovered routines pass exact byte comparison (620 bytes). The host build also passed.
Global and prototype corrections were saved and read back.

### Twenty-four-byte SDK helpers

`FreeSynthParameterUpdate` pushes an update onto the synthesizer free list at offset `0x2c`.
Its body loads the driver singleton once. `alFxParam` replaces a filter's source pointer only
for parameter 1 and returns zero on both paths. Its direct caller passes the source pointer
itself rather than a pointer to a parameter value. `osGetThreadPri` returns the priority at
thread offset 4, substituting the running thread when its argument is null.

All three compile to their original twenty-four bytes with IDO 5.3 at `-O2`. Cross-compiler
assertions verify the free-list, filter-source, update-link, and thread-priority offsets.
The thread and audio types remain explicit incomplete prefixes. Existing Ghidra names
`g_pAudioDriver` and `g_pOsRunningThread`, pointer types, and function prototypes were verified
and preserved. All 50 recovered routines pass exact comparison (692 bytes), and the host build
passed. The current twenty-four-byte inventory is fully matched; smaller pending entries
remain documented above.

### Twenty-eight-byte resource, sound, scroll, and sequence routines

Music and sound-effect volume setters store their scale and request a refresh. Their callers
pass integer settings, including values converted from floating-point fade calculations.
The existing Ghidra global names and types were preserved.

The resource-size getter indexes sixteen-byte archive records and reads the decoded size at
offset 8. Resource loader calls use the same stride and size field for allocation. The source
models the whole record stride with explicit unrecovered byte ranges. A verified Ghidra record
type replaced the previously untyped archive-index pointer.

Both scrolling updates modify two 32-bit phases; renderers mask their low twelve bits.
Unsigned C preserves increment and decrement wraparound. Constructors install the updates as
scene callbacks. The dispatcher also maintains the previous list node in `a1`, established
before the first call and after each iteration. The two new updates and three existing empty
scene updates now include the unused previous-node argument in source and Ghidra.

Sequence marker get and set copy the cursor, tick count, and signed running-status halfword.
Cross-compiler assertions verify the sequence and marker offsets. The filter initializer's
callers supply pull and parameter-handler function addresses. Pull dispatch passes four register
arguments and a fifth stack argument, then uses its returned command-list pointer; parameter
dispatch passes three register arguments. The source uses typed function pointers and a verified
twenty-byte filter layout. All three SDK routines match with IDO 5.3 at `-O2`.

All eight new routines match. The complete check passes for 58 functions and 916 bytes.
Host builds and N64 layout assertions passed. Ghidra types and prototypes were saved and read
back. Sequence markers and scene scroll objects remain incomplete source types.

Three twenty-eight-byte entries remain pending. The monitor data and instruction cache helpers
at `0x800762a4` and `0x800762c0` execute cache instructions. Interrupt restore at `0x8007efd0`
reads and writes CP0 status. Matching compiler intrinsics or their original assembly boundaries
still need investigation.

### Thirty-two-byte compression and string wrappers

`InitializeTrackPortalLinkState` remains pending. Its constant at `0x8004b998` is
`-0.7f`. A direct C initializer with GCC 2.7.2 produces an immediate floating-point load
instead of the original pooled load. `-membedded-data` and MIPS III did not change the
result; `-mno-gas` is unsupported. IDO 5.3 at `-O1` and `-O2` uses a pool but different
register allocation and store ordering. A static const candidate still folds to an
immediate load in GCC. Original assembler behaviour and constant placement need further
investigation; no substitute global or encoded instructions were added.

The next three entries wrap LZHUF initialization, byte reads, and whole-stream decoding.
The byte-read wrapper truncates the decoder result to eight unsigned bits. The decoder
itself finishes with a left shift and arithmetic right shift by sixteen, establishing
a signed sixteen-bit result rather than its former unsigned Ghidra declaration.
Resource-loading callers pass a ROM address, destination buffer, and decoded length to
the whole-stream wrapper. Neither packed-geometry wrapper has a recorded static caller;
their declarations follow the forwarded arguments and returned byte.

The two string wrappers forward two or three substitution strings. The shared routine
reads sixteen-bit characters, expands numbered placeholders into a shared buffer, and
returns its address. Both wrapper callers use the returned pointer. All five wrappers
match with the existing GCC settings: 63 functions and 1,076 bytes in total. Ghidra
prototypes were saved and read back. The bridge rejected const-qualified pointer types;
Ghidra uses unsigned-short pointers while C retains const-qualified inputs.

### Thirty-two-byte seed, resource handle, and save wrappers

The random seed setter zero-extends its unsigned 32-bit input into the 64-bit state at
`0x80096050`. The following generator multiplies both words, propagates carry, and mixes
cross-word shifts, supporting a single unsigned 64-bit object. A direct assignment using
the period compiler's `unsigned long long` extension matches all thirty-two bytes.
Ghidra now types the state as one eight-byte value rather than two undefined words.

The resource-handle getter truncates its input to sixteen bits, indexes eight-byte records,
and returns the pointer at offset zero. The allocator, free routine, and allocation-size
getter establish the record stride. Offset four holds either allocation size or a free-list
link; C retains an explicit byte range for those state-dependent contents. Cross-compiler
assertions verify the full record size, offsets, and 64-bit integer width.

The save-size wrapper calls the serializer with a null destination. The serializer skips
writes while counting bytes and returns that count. The export wrapper serializes into its
buffer and returns one. Its address is installed by `QueuePostRaceSaveSnapshot`; the Pak
writer invokes the callback with the resource buffer in `a0`. All four additions match with
the existing GCC settings, bringing the total to 67 functions and 1,204 bytes. Host builds
passed. Ghidra global types, names, and function prototypes were saved and read back.

### Remaining thirty-two-byte string, SDK, and spinning-effect routines

The string-size helper scans through the null terminator and returns the consumed byte
count. Its host-transfer callers use the count to send filenames. Unsigned byte pointers
reproduce the original `lbu` instructions; the initial plain-char candidate emitted `lb`.
Host assertions cover an empty string, a filename, bytes above 127, and an embedded null.

The sound-state getter indexes the selected forty-eight-byte sound record and loads its
state at offset `0x28`. The allocator independently uses the same stride and initializes
that field. The player stores the selected index at `0x3c` and the state-array pointer at
`0x40`. IDO `-O1` and a direct array expression at `-O2` differed in register allocation;
a local array pointer and pointer-addition expression match at `-O2`. Existing Ghidra SDK
layouts and the getter's prototype were verified and preserved. The SP yield routine
matches at `-O1`, calling the status writer with `0x400`.

The spinning-effect constructor installs the update at scene-object offset zero. Its
renderer reads the angle as degrees and masks the texture phase to twelve bits. The
update adds the angular step and increments an unsigned phase, preserving wraparound.
Its second argument is the previous node supplied by the scene dispatcher. Cross-compiler
assertions verify the sound-record size, player fields, and spinning-effect offsets.

All four additions match: 71 functions and 1,332 bytes. Host builds passed. Verified string
and scene callback prototypes were saved and read back in Ghidra. Interrupt disable at
`0x8007efb0` remains pending because it reads and writes CP0 status, alongside the previously
recorded hardware routines. The portal initializer's constant lowering is still pending.

### First thirty-six-byte compression and string wrappers

`InterpolateIntegersFixed12` remains pending. Its original expression is a sum of two
weighted integer products followed by an arithmetic shift by twelve. GCC candidates
retain the operation but differ in register allocation and multiply scheduling. Default
assembler settings also insert extra NOPs. `-O1`, `-O2`, assembler optimization, disabling
the VR4300 multiply fix, and selecting the VR4300 assembler target did not reproduce the
original. Scratch candidates and assembly remain under `.wiswa-ci/`; no unmatched source
was added to the manifest.

The LZSS wrapper forwards the ROM address, destination, and decoded byte count while
supplying `0x7fffffff` as the compressed-input limit. The decoder compares that input
limit unsigned and the decoded count signed. The one-string wrapper forwards its format
and first string, with null second and third arguments, to the previously inspected
numbered-string substitution routine. Both wrappers match with existing GCC settings.

All 73 recovered functions match exactly, totaling 1,404 bytes. Host builds passed.
Verified wrapper prototypes and the decoder's unsigned ROM address were saved and read
back in Ghidra; the decoder's existing byte-pointer destination type was preserved.

### Thirty-six-byte memory-fill routines

The two byte-fill entries have identical loops and distinct callers. The first clears
a Controller Pak input buffer; the second clears scene-animation descriptors. Their
source symbols retain address suffixes to distinguish the duplicate Ghidra names.
The word-fill caller supplies `0xdeadbeef` and shifts its byte count right by two,
confirming that the third argument counts words. None of the observed callers uses
a return value.

Unsigned count candidates generated forty-four-byte loops. Signed counts reproduce
the original thirty-six-byte loops with existing GCC settings. The source retains
both byte-fill bodies and their original call targets. All three routines, including
their absolute jumps to the loop tests, match exactly.

Host assertions cover zero counts with null destinations, low-byte truncation, a
single-byte write, word counts, and unchanged surrounding elements. Host builds passed.
Ghidra prototypes were saved and read back. All 76 recovered functions match, totaling
1,512 bytes.

### Thirty-six-byte font selection, wide-string length, and list insertion

The font-family setter stores an unsigned byte in a word and clears two glyph lookup
caches. `LookupFontGlyph` compares the family word with strike family bytes and reuses
the cached character range and face strike. The family address had a misleading
`g_aRacers[9].aRaceSimulationState[172]` label. Ghidra's type validator confirmed no
conflicting data at that address; the correction changed only the four-byte global,
its name, and its comment. Existing racer types were preserved. Both cache pointers
now have pointer types while their record layouts remain unrecovered.

The wide-string length helper counts sixteen-bit characters, excludes the terminator,
and returns only the low sixteen bits of the count. No static caller is recorded.
The counter remains full-width until the return conversion, matching the original loop.

`alLink` inserts a node after another node and updates the successor's previous pointer
when a successor exists. Audio event queues and voice recycling use this helper.
The existing Ghidra eight-byte link type and function prototype were correct and were
preserved. IDO `-O1` emitted a larger body; `-O2` matches exactly. Cross-compiler assertions
verify both link offsets and its full size.

All three additions match, bringing the total to 79 functions and 1,620 bytes. Host checks
cover font-family truncation and cache invalidation, empty and high-character strings,
lengths 65,535 and 65,537, and list insertion with and without a successor. Host builds
passed. Ghidra corrections were saved and read back.

### Thirty-six-byte SDK delay and formatter-copy helpers

The sequence voice delay helper subtracts the current microsecond time from the envelope
deadline at offset `0x24`, returning 1,000 when the signed difference is negative. Its
callers pass player time and use the result for synthesizer volume updates. The sequence
constructor allocates and links voices with a fifty-six-byte stride, independently
confirming the full object size. C uses unsigned subtraction followed by a signed
conversion to preserve the observed clock wraparound. Existing Ghidra voice fields and
the function prototype were verified and preserved.

The formatter's output callback calls the forward-copy routine and returns the copied
buffer address plus its byte count. The forward-copy instructions establish its
destination-return contract. The callback exceeded its original boundary at IDO `-O1`
and matches at `-O2`; the delay helper also matches at `-O2`. The new SDK memory header
is an explicit IDO build dependency. Touching the header rebuilt the callback object.

All 81 recovered functions match, totaling 1,692 bytes. Host checks cover positive,
zero, negative, and wrapping clock differences. Callback checks cover zero length,
end-pointer arithmetic, copied contents, and surrounding bytes using a forward-copy
fixture; the forward-copy body itself remains outside the matched manifest. Cross
assertions verify the voice size and deadline offset. Host builds passed. The corrected
Ghidra callback prototype was saved and read back.

### Last thirty-six-byte HUD vertex setter and pending plane helpers

The previous ambient-color and fog-plane helpers at `0x800a1d78` and `0x800a2220`
remain pending. They read an index from `a3`, decrement it, and substitute a signed
halfword from the current track header when the decremented index is zero. No static
callers are recorded in Ghidra. An aligned scan of the captured RAM found neither
absolute function pointers nor direct JAL instructions targeting either entry. The
unused argument slots and full interfaces still need evidence; no guessed prototypes
or source bodies were added.

`SetHudSpriteVertex` writes position, texture coordinates, and alpha, with zero depth.
The neighboring progress-strip renderer repeats those stores every sixteen bytes,
establishing the full vertex stride. Bytes at offsets 6–7 and 12–14 remain explicit
unrecovered ranges. The setter also has no recorded static caller or aligned pointer
or direct JAL reference in captured RAM; its declaration follows register and stack
dataflow. The return type remains provisional because no caller uses it.

The setter matches with existing GCC settings. All 82 recovered functions match,
totaling 1,728 bytes. Host assertions verify narrowing, zero depth, untouched ranges,
and surrounding vertices. Cross assertions verify size and every accessed offset.
Host builds passed. The new Ghidra vertex type and prototype were saved and read back.

### First forty-byte matrix and presentation helpers

The bootstrap cache writeback routine at `0x8004b464` remains pending because it executes
cache instructions. `ResetWorkHeap` selects an optional base or the default heap, but
GCC candidates still differ in destination-address placement. Locals, conditional
assignments, a ternary expression, `-O1`, `-O2`, `-fforce-addr`, and disabled instruction
scheduling did not match. An assignment followed by a null check also emitted an extra
store. Probe assembly and objects remain under `.wiswa-ci/`. The unreferenced contact
initializer at `0x8004ee30` clears eight words except a `-1` at offset `0x18`; its record
field meanings remain unrecovered. Neither pending C body was added to the manifest.

The matrix wrapper exchanges its input and output arguments before calling `guMtxL2F`.
Callers select fixed matrices at sixty-four-byte intervals. The converter reads eight
integer words and eight fraction words and writes four rows of four floats, confirming
both array sizes. The existing square-root declaration remains in the SDK geometry header.

The race-interface callback starts the frontend exit visual only from state zero and
clears its progress. The Pak dispatcher supplies its context and result arguments.
`-fforce-addr` reproduces the original cached global address. The frontend worker advances
the progress to `0x10000`. The text-color setter forces the primary color's high byte and
restores the secondary sentinel `0x00ff00ff`; glyph drawing substitutes the primary color
when that sentinel is present. The viewport setter stores three color bytes and an
untruncated opacity word. Lens-flare rendering supplies its color and opacity arguments.

All four additions match: 86 functions and 1,888 bytes. Host assertions cover inactive
and already-active transition states, color and opacity storage, and matrix argument
forwarding through a converter fixture. The actual converter body remains unmatched.
Cross assertions verify both matrix array sizes. Host builds passed. Eight global names,
types, and comments and all four prototypes were saved and read back in Ghidra.

### Forty-byte controller query, PI queue, and string length

The SDK cache writeback at `0x8007e4f0` remains pending because it executes cache
instructions. The scale helper at `0x80086ae0` also remains pending. An explicit
five-bit shift mask adds an instruction absent from the ROM. The period-style shift
candidate has different NOP placement at IDO `-O1` and omits a NOP at `-O2`. MIPS I
produces the same differences; this toolchain rejects MIPS III. The candidate is kept
under `.wiswa-ci/`, outside the matched sources.

`osContGetQuery` calls the initialization-data decoder with a local presence-mask byte
and the caller's status pointer. The decoder writes four-byte status records: type,
status, and error at offsets 0, 2, and 3. `osPiGetCmdQueue` returns null when its manager
is inactive and otherwise returns the command-queue pointer at offset 8. Manager
initialization writes its callbacks through offset `0x18`, supporting the existing
twenty-eight-byte Ghidra descriptor. Its SDK name `g_piDeviceManager`, complete Ghidra
type, interior labels, and annotations were preserved. C uses one descriptor object,
with explicit unrecovered tail bytes rather than overlapping globals.

Both wrappers match at IDO `-O1`; PI getter output at `-O2` differs in address caching
and branch scheduling. The string-length helper matches at `-O2`, excludes its terminator,
and retains a character-pointer interface. All existing Ghidra prototypes were verified
and preserved. Host fixtures cover query-pointer forwarding, status records, inactive
and nonzero manager states, null queues, empty strings, high bytes, and embedded nulls.
Controller I/O was represented by a decoder fixture; hardware behavior was not tested.
Cross assertions verify status and manager sizes and accessed offsets. Host builds passed.
All 89 recovered functions match exactly, totaling 2,008 bytes.

The next-plane helpers at `0x800a1d50` and `0x800a21f8` remain pending alongside the
previous-plane helpers. They use `a3` as an index and wrap against signed header counts.
Ghidra records no callers, leaving their unused argument slots and full interfaces
unresolved.

### Forty-byte bracket cleanup and static collectible update

The tournament screen descriptor at `0x8010d87c` registers its cleanup callback
at offset 4. Screen-stack dispatch passes a context pointer and ignores its return.
`ReleaseTournamentBracketScreen` releases the procedural menu background before
restoring the heap checkpoint. The background release obtains its handle from a
global and does not consume an incoming argument.

The track-score constructor allocates eighty-four bytes, installs the static update
callback at offset 0, and stores three position floats at offset `0x10`. Pickup state
begins at offset `0x28`. Its initializer and updater access forty-four bytes, including
an artwork pointer at state offset `0x18`. The static callback forwards the state and
position addresses. Scene-list dispatch also passes a previous-object pointer, unused
by this callback. Both state-updater callers ignore its return value. Unrecovered
record ranges remain explicit byte arrays.

The two additions match exactly. All 91 recovered functions match, totaling 2,088 bytes.
Host assertions verify background release before the actual heap-restore routine and
state/position forwarding through an updater fixture. The actual background-release
and state-update bodies remain unmatched. Cross assertions verify both record sizes
and all accessed field offsets. Host builds, formatting, and QA passed. Four Ghidra
prototypes and two new record layouts were saved and read back with the XG1 program
explicitly selected. No ROM or instruction bytes changed.

### First forty-four-byte graphics and resource helpers

`ResetIndexedObjectPointerCache` remains pending. Its loop clears 255 words backward
from `0x8017f138` through `0x8017ed40`, then clears `0x80106eec`. The sole recorded
caller ignores its result. No consumers or complete cache extent have been recovered,
so existing pointer-cache labels do not yet establish a typed array declaration.

`AllocateGraphicsFrameContexts` requests `0x3a760` bytes from the main resource arena
and stores the returned pointer at `0x80177288`. The frontend worker repeats the same
allocation and passes the global to graphics-frame setup. The recovered wrapper takes
no arguments and performs no return-value transformation.

`GetResourceHandleAllocationSize` indexes eight-byte records with an unsigned
sixteen-bit handle. An inactive record returns zero without consuming its second word.
An active record returns the complete allocation-size word. Heap initialization and
freeing store a sixteen-bit free-list handle at the same offset. Allocation writes a
complete size word, so the former unrecovered four-byte range is now a union. The
record remains eight bytes with its data pointer and state at offsets 0 and 4.

The first getter candidate used a local entry pointer and differed in register
allocation. Direct array indexing matches exactly. Both additions pass byte comparison,
bringing coverage to 93 functions and 2,176 bytes. Host fixtures verify allocation size
and result storage, inactive records with stale size data, high-bit sizes, zero sizes,
and the last initialized handle. The allocator body remains unmatched. Cross assertions
verify the union size, record size, and field offsets. Ghidra prototypes and the graphics
global were saved and read back. The union size and enclosing record layout were verified.

### Forty-four-byte Pak cleanup and message queue creation

`ReleaseControllerPakFileManagerScreen` forwards its screen-context pointer and the
descriptor table at `0x800976b8` to `ReleaseMenuEntryCallbacks`. The screen descriptor
registers cleanup at `0x800976a8`. Screen-stack dispatch ignores the cleanup return value.
The worker ignores its incoming context, dispatches release event 1, and advances by
fifty-two bytes until a null callback. The table contains sixteen file-row callbacks,
two text-button callbacks, and a null callback at `0x80097a60`. C records the verified
stride and leaves field bytes unrecovered. The Ghidra table label and comment were
corrected without replacing existing table data or interior annotations. Its first
callback remains typed as a pointer.

`osCreateMesgQueue` initializes both waiting-thread lists to the shared sentinel,
clears the valid-message count and first index, and stores the supplied capacity and
message buffer. Initialization consumes three arguments, returns no result, and does
not initialize the buffer contents. All six stores agree with the existing complete
twenty-four-byte Ghidra queue. The routine matches at IDO `-O1`.

Raw sentinel words at `0x8009a5f8` are null and `-1`. Separate queue heads follow at
`0x8009a600` and `0x8009a604`. Ghidra now applies an eight-byte thread-prefix type to
the sentinel while preserving its existing global label and the full 432-byte thread
type. Source uses the existing thread prefix and does not allocate complete threads.
Ghidra layouts and prototype corrections were saved and read back.

All 95 recovered functions match exactly, totaling 2,264 bytes. Host fixtures verify
Pak argument forwarding, all queue fields, unchanged message buffers and sentinel,
zero capacity, negative capacity, and null buffers. The actual menu-release worker
remains unmatched. Cross assertions verify the menu stride, queue size and offsets,
and sentinel prefix size and priority offset. No queue scheduling or hardware behavior
was exercised.

### Forty-four-byte device busy and access release helpers

The SP busy helper reads `0xa4040010` once and returns integer 1 when any bit in
`0x1c` is set, otherwise 0. Its callers poll that result before SP operations.
The SI helper reads `0xa4800018` once and tests mask `0x03`; raw SI operations
branch on its result. Ghidra return types now describe full integer results
instead of byte-sized Boolean values. Both prototype changes were saved and read back.

The first IDO `-O1` candidates used ordinary locals and emitted a stack spill plus
different temporary registers. Period-style `register` locals reproduce both original
instruction sequences exactly. The register reads remain volatile.

Both access-release wrappers send a null message to their respective access queues
with flag 0. Queue creation initializes one slot and deposits a null token; acquisition
performs a blocking receive. Existing complete Ghidra queue types and SDK global
labels were preserved. SI callers ignore release results. No PI release callers or
aligned pointers were found by Ghidra or a raw RAM search for its address and direct
JAL encoding. Its existing SDK void interface was retained. The captured code proves
the nonblocking send but does not independently establish return use by absent callers.

All four routines match at IDO `-O1`. Coverage is 99 functions and 2,440 bytes.
Host assertions use anonymous mapped pages at both register addresses, covering every
individual status bit, all bits set, unrelated bits, and unchanged register values.
Send fixtures verify queue identity, null messages, flag 0, and both success and failure
results. The actual message sender remains unmatched. These checks simulate registers
and sending; hardware I/O, queue scheduling, and concurrent access were not exercised.

### Forty-four-byte forward copy and portal update

The three sixty-four-bit shift helpers remain pending. They spill two doubleword
arguments, perform native variable shifts, and split the result across `v0` and `v1`.
IDO MIPS II compilation of equivalent C emits helper calls rather than the native
instructions. The installed compiler rejects MIPS III because its implied 64-bit
compilation mode is unsupported. Candidates remain under `.wiswa-ci/`.

The forward-copy helper preserves the original destination as its return value and
copies individual bytes in increasing address order. Its already-recovered formatter
wrapper adds the count to that result. Zero count performs no reads or writes.
Default IDO `-O2` unrolls ordinary and post-decrement loops beyond the original boundary.
IDO `-O1` produces a frame and different registers. Register pointer locals at `-O2`
with `-Wo,-loopunroll,0` match every byte. CMake now accepts per-source IDO options
without passing those flags to the host compiler. The existing Ghidra prototype was
verified and preserved; C retains its const-qualified source pointer.

The linked-portal constructor allocates two 608-byte endpoints, installs the update
callback, and converts position coordinates to floats at offset `0x10`. Transit storage
starts at `0x28` and occupies the remainder of each endpoint. Constructor stores link
each state to its partner through endpoint offset `0x238`, or state offset `0x210`.
The wrapper forwards both states and its position array. Both transit-updater callers
ignore its return. The updater accesses the paired record and the position as three
floats. Unrecovered storage remains byte arrays. Source and Ghidra layouts agree;
new layouts and prototypes were saved and read back.

The vector-length helper at `0x800f7488` remains pending. The C candidate squares and
adds three doubles, converts the sum to float, applies float square root, and converts
the result back to double. GCC produces the required operations, but the assembler
adds a leading NOP. Disabling the VR4300 multiply fix removes that NOP and the required
NOP between the first two multiplies. Assembler `vr4300` selection retains the leading
NOP; the compiler rejects `r4300` CPU selection. No unmatched math source was added.

Both additions match exactly, bringing coverage to 101 functions and 2,528 bytes.
Host assertions verify copied bytes, guard bytes, zero count with null pointers,
self-copy, both overlap directions, and the actual formatter copy wrapper. Portal
fixtures verify both state pointers and the position-array address. The actual transit
updater remains unmatched. Cross assertions verify endpoint and state storage sizes
and every accessed offset. All five tooling tests passed after the CMake change.

### First forty-eight-byte model, scratch, vector, and string helpers

The two primary-racer model loaders have identical instructions and use the same
sixteen-byte descriptor table. The first has callers in scene presentation, vehicle
selection, and results initialization. Ghidra reports no callers for the second.
Both consume an index, call the relocated LZSS loader, and return the loaded header's
root pointer. Existing address-qualified inventory symbols distinguish the C routines
without inventing different model roles or changing the Ghidra names.

The LZSS loader reads the descriptor ROM address at offset 0 and segment selector
at offset `0x0c`. It processes relocation metadata at header offsets 4 and 8 and
replaces the root word at offset 0 with a relocated pointer. C models the descriptor
and twelve-byte header, leaving unconverted fields as bytes. New Ghidra types preserve
the existing sixteen-byte descriptor extent and annotations. Four prototype updates
and both record layouts were saved and read back. Existing scratch-pointer types,
allocator prototype, and dot-product prototype were verified and preserved.

Default GCC address allocation differs for both model wrappers. `-fforce-addr`
reproduces the original table-base and index registers. Scratch allocation requests
`0x9600` bytes and assigns the returned pointer to both base and cursor. The dot product
multiplies corresponding float components and adds the first two products before the
third. The wide-string copier consumes halfwords through the first zero and always
writes a terminator; a null source produces an empty destination. Callers ignore its
return value.

All five additions match exactly, bringing coverage to 106 functions and 2,768 bytes.
Host assertions verify descriptor selection, root and null-root results through a
loader fixture, scratch allocation size and pointer reset, dot-product cancellation
order, high-bit string elements, self-copy, null and empty sources, and guard elements.
The actual relocated loader and allocator bodies remain unmatched. Cross assertions
verify descriptor and header sizes and offsets and three-float vector size.

### Forty-eight-byte interrupt, cosine, matrix, and unlink wrappers

The monitor interrupt wrapper reads the status register through `__osGetSR`, ORs in
the supplied mask, and calls `__osSetSR_mfs`. Callers restore saved masks and ignore
its return. The two called routines directly access CP0 register 12 and remain
unmatched. The C wrapper matches with GCC. N64 platform source now occupies `src/n64`,
so its directory placeholder was removed.

`coss` adds a quarter-turn (`0x4000`) to its unsigned sixteen-bit angle and forwards
the wrapped angle to `sins`. It returns the signed sixteen-bit sine result. IDO `-O1`
produces different argument loads and omits the required explicit mask; `-O2` matches
all forty-eight bytes. The existing Ghidra cosine and sine prototypes were preserved.

`guMtxIdent` allocates a sixty-four-byte float matrix on the stack, initializes its
identity values, and passes that matrix and the caller's destination to `guMtxF2L`.
The existing float initializer and converter types agree with the instructions.
The wrapper matches at IDO `-O1`; its corrected Ghidra prototype was saved and read
back. IDO custom objects now explicitly depend on the shared geometry header.

`alUnlink` updates each present neighbor and leaves the removed node's links intact.
The existing eight-byte Ghidra link layout and void prototype were verified and
preserved. The routine matches at IDO `-O2` and interoperates with the recovered
insertion routine.

All four additions match exactly, bringing coverage to 110 functions and 2,960 bytes.
Host assertions verify status-read/write ordering and OR behavior, every sixteen-bit
angle through a sine fixture, matrix-call order and source/destination forwarding,
and unlinking middle, head, tail, and isolated nodes. Cross assertions verify link
size and offsets and both matrix sizes. CP0 access, the actual sine routine, and the
matrix initializer/converter remain unmatched and were represented by host fixtures.

### Forty-eight-byte sequence events and sound priority

Play and stop create sixteen-byte sequence events with type 15 and 17 respectively,
then post to the player's queue at offset `0x48` with zero delay. Only the type
halfword is initialized. Event posting copies sixteen bytes, and queue initialization
writes two link heads plus a word at offset `0x10`, confirming the existing twenty-byte
Ghidra queue. The player constructor initializes callbacks through offset `0x78`,
consistent with the existing 124-byte player. C now includes the queue and remaining
player storage. Complete Ghidra event, queue, and player layouts were preserved.

IDO `-O1` spills and reloads the incoming player argument and exceeds the original
boundary. Both wrappers match at `-O2`. Their corrected void prototypes were saved and
read back. Existing callers ignore their return values. Event payload bytes remain
uninitialized to reproduce the original routines.

The MIDI big-endian reader at `0x80084448` remains pending. It advances the cursor twice
and returns a sign-extended sixteen-bit result. IDO `-O1` adds a frame and extra cursor
loads. `-O2` candidates with combined or separate cursor updates, signed or unsigned
locals, and register declarations still differ in temporary allocation. The candidate
was moved to `.wiswa-ci/` and excluded from matched C. Ghidra's unsigned return type was
corrected to signed short and saved.

The priority setter indexes forty-eight-byte sound states with a signed sixteen-bit
sound ID and stores an unsigned byte priority into the halfword at offset `0x20`.
It does not validate the ID. Direct indexing and a local element pointer allocate
different registers. A register local for the array base matches at IDO `-O2`.
The existing Ghidra priority field and prototype were preserved. Source sound-player
storage now includes the existing eighty-four-byte Ghidra extent rather than a prefix.

All three additions match exactly, bringing coverage to 113 functions and 3,104 bytes.
Host assertions verify event type, queue address, zero delay, and unchanged player
storage through a posting fixture. Priority checks cover every byte value, signed
indices within a valid backing array, unchanged neighboring states, and untouched
fields. Cross assertions verify event, queue, sequence-player, sound-player, and
sound-state sizes and accessed offsets. The actual event poster remains unmatched;
audio hardware and asynchronous event handling were not exercised.

### Forty-eight-byte synth allocation, bus append, AI busy, and collision dot product

The synth allocator pops the head at driver offset `0x2c`, clears the returned update's
next pointer, and returns null for an empty list. Synth initialization allocates update
records in twenty-eight-byte units and links them at that stride. C now includes their
full storage and the existing seventy-six-byte driver extent. Ghidra's complete update
and driver layouts and allocator prototype were verified and preserved.

Both bus handlers append a source only for parameter 2, increment the count after the
store, and return zero for every parameter. They do not check capacity. The auxiliary
constructor installs the first handler and initializes count, capacity, and input-array
fields at offsets `0x14`, `0x18`, and `0x1c`. Driver setup invokes both handlers.
The thirty-two-byte bus layout and existing Ghidra handler prototypes were preserved.
Both C routines retain their address-qualified inventory symbols. Allocation and bus
handlers match at IDO `-O2`.

The AI busy helper reads `0xa450000c` once and returns integer 1 only for a set high
bit. The buffer-submission caller branches on its full integer result. A register
status local matches at IDO `-O1`. Ghidra's byte-sized Boolean return type was corrected
to integer. The later collision dot product has the same instructions as the earlier
three-float dot product, with the same addition order. It matches with default GCC
flags. Both verified prototype changes were saved and read back.

The sixty-four-bit multiply helper at `0x80091f28` remains pending alongside the shift
helpers. It uses native doubleword loads and unsigned multiplication before splitting
the low result. IDO MIPS II compilation of the C candidate emits a call to `__ll_mul`
instead of those native instructions. The candidate remains under `.wiswa-ci/`.

All five additions match exactly, bringing coverage to 118 functions and 3,344 bytes.
Host assertions verify pool exhaustion, cleared links, payload preservation, and reuse
through the actual free routine. Bus checks cover both handlers, ignored parameters,
append order, null sources, and the absence of a capacity check within valid backing
storage. An anonymous mapped page simulates AI status for every bit and mixed values.
Dot-product checks cover corresponding components and cancellation order. Cross
assertions verify update, driver, and bus sizes and accessed offsets. Audio hardware,
concurrency, and DSP processing were not exercised.

### Last forty-eight-byte pickup render and first fifty-two-byte menu helpers

Combat-effect pool initialization links twenty-five records at a `0x270` stride.
The dropped-pickup constructor initializes pickup state at offset 0, position floats
at `0x248`, and the renderer callback at `0x264`. The render dispatcher passes camera,
record, and view index. The wrapper saves the alternate display-list cursor at `0x254`
before forwarding camera, pickup state, position, and view to the artwork renderer.
The artwork renderer consumes the camera and position as three floats; dispatchers
ignore its return. The new record preserves the complete 624-byte pool extent.

The current-menu getter returns null for every negative executing-layer index and
otherwise reads the descriptor at the start of a twelve-byte layer. A negative-test
early return generated a fifty-six-byte function. Testing for a nonnegative index
first reproduces the original fifty-two-byte layout. No upper-bound check was added.

Transition setup stores four signed style/step words and a complete color word.
Screen activation copies these to active settings. Transition updates add the opening
step and subtract the closing step from progress; fade drawing extracts the stored
color bytes. The fifth argument comes from the caller's stack. All values are stored
without validation or truncation.

Layer dispatch tests flags at offset 4 and increments the field at offset 8 until the
descriptor update interval is reached, then resets the field. Its former close-delay
label was corrected to an update-frame counter. Ghidra now has typed layer and dropped
pickup records, ten corrected global names/types/comments, and four verified prototypes.
Existing layer interior labels and data were preserved by typing the first pointer
separately. All changes were saved and read back with the XG1 program selected.

All three additions match exactly, bringing coverage to 121 functions and 3,496 bytes.
Host assertions verify cursor capture before rendering, forwarded arguments, unchanged
record bytes, negative menu indices, null descriptors, intact layers, and all five
transition fields including high-bit color values. The actual artwork renderer remains
unmatched. Cross assertions verify complete record sizes and accessed offsets.

### Fifty-two-byte audio initialization and heap setup

`alInit` initializes only when the global audio driver is null. It publishes the
supplied driver before calling `alSynNew` with the original configuration pointer.
Subsequent calls leave the active driver intact. Both existing Ghidra prototypes
were verified and preserved; source uses an opaque configuration type.

`alHeapInit` advances an unaligned base to the next sixteen-byte boundary and leaves
an aligned base unchanged. It sets current to the aligned base, stores the supplied
length without subtracting the alignment adjustment, and clears allocation count.
The existing sixteen-byte Ghidra heap and unsigned length prototype were preserved.
Both routines match at IDO `-O2`.

The bank and sequence event wrappers at `0x80081220` and `0x800812b0` remain pending.
They post event types 14 and 13 with a pointer at event offset 4 and delay zero.
The C candidates emit an extra player-parameter spill. IDO `-O1`, `-O2`, register
parameters, reversed field-assignment order, and alternative pointer-payload layouts
did not match. Candidates and their header are retained under `.wiswa-ci/csp-probes/`;
no unmatched event wrapper was added to source or the manifest. Their verified Ghidra
void prototypes were corrected, saved, and read back. Existing event layouts remain intact.

All 123 recovered functions match exactly, totaling 3,600 bytes. Host assertions verify
publication before construction, original argument forwarding, initialization once,
all sixteen base alignments, reset heap fields, unchanged supplied lengths including
high-bit values, and guard words. Cross assertions verify heap size and every offset.
The actual synth constructor remains unmatched and was represented by a fixture.

### Structure recovery completion requirement

Complete reconstruction requires zero unknown fields. Placeholder byte arrays remain
unfinished work, including arrays renamed without semantic evidence. Proven compiler
alignment gaps should use natural alignment, with N64 offsets and sizes verified.
Hardware and binary format storage requires separate evidence.

Initial investigation found two cases requiring further work. `SetHudSpriteVertex`
at `0x800beb1c` writes position at offsets 0, 2, and 4, texture coordinates at 8
and 10, and alpha at 15. The setter alone does not establish the purpose of bytes
6 through 7 or 12 through 14. Ghidra returned no references to the setter; the next
investigation must inspect raw call targets, vertex templates, and graphics commands
which consume these records before changing their layout.

`alEvtqNew` at `0x8008112c` clears the queue word at offset 16 separately from
both list heads, then links event records with stride 28. Initialisation proves
the word is explicitly written, but does not establish its meaning or prove padding.
The next investigation must trace accesses to offset 16 through event queue users
and embedded player queues. No field was relabelled on the initial evidence.

### Fifty-two-byte save filter, SP PC, and animation sound routines

`alSaveParam` stores a source pointer for parameter 1 and an output buffer pointer
for parameter 6. Other parameters have no effect; every path returns zero. IDO
`-O2` reproduces all 52 bytes. The complete 28-byte save filter has its existing
20-byte filter, output pointer at 20, and first-frame word at 24. Ghidra layout
and prototype were inspected and preserved; cross assertions verify the layout.

`__osSpSetPc` returns -1 without writing the PC register when SP status bit 0 is
clear. Otherwise it writes the supplied 32-bit value and returns zero. IDO `-O1`
matches all 52 bytes. `osSpTaskLoad` calls it with `0x04001000` and retries on -1.
The existing integer return and unsigned argument prototype were verified.

`PlaySceneAnimationSoundEvent` does nothing for sound zero, otherwise queues
sound minus one with pitch 1.0, volume 65536, pan 64, and effects mix zero.
Its caller at `0x800f6790` supplies a signed identifier, animation pointer,
unsigned event parameter, and unsigned sound. The first three are unused by
the wrapper. Its Ghidra prototype was corrected to void with four arguments,
saved, and read back. GCC matches all 52 bytes.

The tempo helper at `0x800813d0` remains pending. Both callers pass the player
in `a0` and tempo in `f12`. A standalone IDO C candidate emits an argument
transfer absent from the ROM; static-helper probes at `-O2` and `-O3` did not
resolve the mismatch. The preceding routine has its own return and delay slot,
which rules out a skipped prologue immediately before the entry. Compiler or
compilation-unit calling convention remains unresolved. No unmatched C was added.

All 126 reconstructed functions match exactly, totalling 3,756 bytes. Host
assertions verify save-filter dispatch and untouched bytes, animation sound
forwarding, and SP return values and writes with every status bit in simulated
register pages. These checks do not exercise SP hardware. The host CMake build
passes. Direct cross-layout compilation initially lacked the compiler prefix,
then lacked SDK headers; a self-contained offset assertion with the configured
compiler prefix passes. The bridge prototype write required JSON rather than
form parameters; the corrected request and readback succeeded.

### Function placement in byte comparisons

Adding a matching fade initializer before an existing menu accessor exposed a placement
error. The matcher previously linked all unit text at the first manifest address;
absolute jumps within other functions consequently had incorrect destinations. Each
function is now linked at its own ROM address, accounting for its object offset.
Other function symbols resolve against inventory addresses. Boundary checks inspect
the unchanged object before linking, and the linked entry address is verified.

An assembly-and-link regression verifies local absolute jumps, external calls, and
non-contiguous function addresses, and rejects incorrect linked addresses and incomplete
manifests. Initial probes required separate global directives and explicit function
types for the old assembler. A call within the same unit exposed section-relative
relocations that cannot independently place another function. These references are
explicitly rejected pending original compilation-unit layout recovery. They are not
patched or omitted from comparison. All six tool tests pass, and all 126 committed
functions plus the two pending additions pass full byte comparisons under the new placement.

### Fifty-six-byte decoded word and fade initialisation

`ReadPackedGeometryDecodedWord` reads two decoder bytes in big-endian order.
Each signed decoder result is narrowed to eight bits before combination. Moving
the high-byte shift before the second call reproduces the original scheduling;
the first expression scheduled the mask in the call delay slot and did not match.
All 65,536 word values pass host assertions with high decoder bits set. Ghidra
already had the verified unsigned return and parameterless prototype.

`InitializeMenuFadeTransition` snapshots the complete 64-bit game random state,
clears transition phase and opacity, and stores the snapshot for wipe rendering.
The fade updater dispatches phases zero, one, and two. The overlay renderer clamps
signed opacity to zero through 255. The wipe renderer reads both saved seed words
and multiplies them by its element index before reseeding. These users establish
the global meanings beyond the initializer stores.

Ghidra phase and opacity globals now have signed integer types. The seed snapshot
has its complete unsigned 64-bit type, with the low-word interior label preserved
and clarified. The initializer has a void prototype. Metadata was saved and read
back. Splitting a 64-bit shift into separate word stores emitted redundant GCC
instructions; a local union probe also failed. The direct 64-bit snapshot assignment
matches and preserves semantics on both host and N64 byte orders. Host assertions
exercise all 64 input bits, unchanged generator state, and reset phase and opacity.

HUD field research found a candidate hardware layout in Nintendo's
[gSPVertex reference](https://ultra64.ca/files/documentation/online-manuals/man/n64man/gsp/gSPVertex.html).
Its vertex flag is at offset 6 and color or normal components occupy offsets 12
through 14 before alpha at 15. These bytes are explicit hardware-format fields,
not compiler padding. Application of this layout to the existing HUD type remains
an inference pending consumer evidence. An aligned raw RAM scan found neither a
direct JAL nor a stored pointer to `SetHudSpriteVertex`, confirming that the empty
Ghidra reference list alone was not the only search. The next step is to inspect
nearby graphics routines and vertex templates for shared buffer consumers.

All 128 reconstructed functions match exactly, totalling 3,868 bytes. The host
build, native assertions, six tool tests, formatting, and QA pass. No HUD field
was relabelled without the remaining consumer evidence.

### Fifty-six-byte font batch allocation

`AllocateFontBatchBuffers` allocates 6144 bytes for queued glyph records, publishes
the pointer, then allocates 768 bytes for grouping records. Each allocator result
is stored without a null check, including repeated calls. The allocator rounds its
unsigned size to sixteen bytes and returns a pointer or null; its verified Ghidra
prototype was corrected along with the wrapper return type.

`QueueDeferredFontGlyph` at `0x80062940` establishes the complete six-byte record.
The first unsigned halfword combines a previous-record index in bits 4 through 15
and a color-table index in bits 0 through 3. Signed x and y occupy offsets 2 and 4.
`FlushFontGlyphBatch` reads signed coordinates, obtains the color through the low
four bits, and follows the high twelve-bit record index until zero. The queue limits
the record index to 1024; index zero is the list terminator.

Queue creation and flush traversal establish the complete twelve-byte group.
Offset 0 is the first glyph record index, offset 4 is the 16.16 scale, and offset 8
is a glyph pointer. Matching scale and pointer select an existing group; capacity
is 64. Scale multiplies glyph dimensions before a sixteen-bit shift in the renderer.
Both source types have semantic fields throughout, with no placeholder storage.
Ghidra types and global pointers were added, saved, and read back at verified sizes.

All 129 reconstructed functions match exactly, totalling 3,924 bytes. Native assertions
verify allocation order and sizes, pointer publication before the second call, repeated
calls with null allocator results, and unchanged batching enable state. N64 assertions
verify every field offset and both complete sizes. Actual allocation and rendering remain
unmatched; native checks use an allocator fixture.

### Menu entry variants and fifty-six-byte platform routines

The selected-menu-index routine at `0x8006f1f8` remains pending while its record
variants are recovered. A null event callback terminates the 52-byte array; bit 0
of the halfword at 38 selects an entry. Selection and rendering consumers also
establish disabled and hidden flag bits. Position and dimensions at offsets 4
through 16 are signed words; directional selection computes rectangle centres.

A raw-data scan identified callback tables for text buttons, cycling choices,
sliders, artwork, text-entry keys and fields, race and track categories, and
tournament roster entries. Their shared data ranges are not uniform. The cycling
handler uses a choice index at 20, count at 24, and text-key array pointer at 28;
the artwork handler uses offset 28 for an allocated object and offset 32 for a
resource handle. Text entry uses offset 32 as a blink counter. Several panel
handlers write fixed-point animation positions at 40 and 44; the track selection
handler increments offset 48 as a preview frame counter. The twelve-byte tail is
therefore real state, not padding. Full callback-specific union members and the
animation helper accesses require further investigation before replacing the
existing placeholder record or adding its matching accessor.

`__osDisableInt_800750D0` obtains CPU status through the existing CP0 helper,
clears interrupt-enable bit 0, writes status through the existing setter, and
returns the original bit. GCC reproduces all 56 bytes without inline assembly.
Existing Ghidra prototypes and caller uses were verified and preserved.

`WriteMfsCmdReg` waits while either low PI status bit is set, then stores the
supplied word through the supplied volatile pointer. `WritePiMappedByte` aligns
its address, merges the selected byte, and forwards the address and whole word.
The existing void return, pointer argument, and unsigned value prototype were
preserved. Default assembler flags emitted extra load-delay NOPs; per-unit
`-Wa,-O2` reproduces the original 56 bytes, including the final store delay slot.

All 131 reconstructed functions match exactly, totalling 4,036 bytes. Native
assertions verify all CPU status bits, one read and one write, and the original
interrupt bit result. Simulated PI pages verify ignored upper status bits, full
word stores, and all three busy-bit combinations. A timer observes the unchanged
destination before clearing busy bits; each command then completes. The host
build passes. CP0 and cartridge hardware were not exercised.

### Fifty-six-byte audio shutdown and voice recycling

`alClose` checks the global driver, clears the supplied driver's player list,
and then clears the global driver pointer. It does not substitute the global
pointer for the supplied argument. A null global skips the call. IDO `-O2`
matches all 56 bytes. Ghidra has no references to the wrapper; the existing
driver-pointer and void-return prototype agrees with the unchanged `a0` forwarded
to `ClearAudioSynthPlayers`, whose only effect is a head-pointer clear.

`QueuePhysicalVoiceForRecycling` unlinks the voice's embedded link and inserts it
after the driver's pending-voice list head at offset 20. The physical voice link
is at offset zero. Source retains an opaque physical-voice pointer and casts to
its verified intrusive link; it does not allocate or stride incomplete voice objects.
Both callers forward actual physical voices, and the pending recycler moves these
nodes to the free list at offset 4. The priority allocator selects from pending or
free lists and inserts chosen nodes into the allocated list at offset 12.

The entire 76-byte synth driver now has semantic fields, replacing both placeholder
ranges. Constructor and frame-builder instructions establish the three list heads,
parameter and current sample counters, heap and DMA factory, free update pointer,
main and auxiliary buses, output filter, physical voice limit, auxiliary bus count,
output rate, and maximum output block size. The output block limit is initialised
to 160 and bounds frame chunks. Player callback intervals are converted with the
signed output rate, and the current sample counter advances by each emitted chunk.

`alLoadNew` calls the DMA factory with a state-pointer address and stores the returned
DMA callback. PCM and ADPCM loaders pass ROM address, signed byte count, and state;
the callback result is an unsigned buffer address used in commands. A metadata-only
Ghidra script verified the existing function-definition types and the complete
driver layout. Existing Ghidra driver, physical-voice, and callback types were
preserved. Unrelated script compilation diagnostics appeared before successful
execution; only this program's data-type results were used.

The initial voice-queue candidate at IDO `-O1` reloaded an argument where the ROM
uses a register move. Typed casts, embedded-link access, and register parameter
probes did not change `-O1` output. IDO `-O2` reproduces the complete body without
register annotations or a partial physical-voice definition in source.

All 133 reconstructed functions match exactly, totalling 4,148 bytes. N64 assertions
verify the complete driver size and all sixteen field offsets. Native assertions
verify conditional shutdown, argument forwarding and global publication order with
a head-clear fixture, and first, middle, and last node recycling into empty and
nonempty pending lists using the actual link helpers. Other driver fields and all
voice payload bytes remain unchanged. The host build passes. Full physical voice
filters, audio rendering, and hardware operation remain unreconstructed or untested.

### Remaining fifty-six-byte screen and pickup wrappers

The pool initializer at `0x800a13b0` remains pending. It prepends 1024 twelve-byte
records at `0x80177768` to the existing head at `0x80106dc8`, writing only each
record's word at offset 8. It does not clear the head first. Searches of inventoried
assembly and aligned raw pointers found no other direct head or pool consumers.
Words at offsets 0 and 4 remain unresolved. The next investigation must trace
base-relative references and the initializer's calling context before defining
the complete node type or accepting the existing influence-link interpretation.

`ReleaseTournamentResultsScreen` releases the procedural background, frees the
current sixteen-bit results resource handle, and restores the heap checkpoint.
Results initializers store the handle returned by loading resource `0x1a`; renderers
pass the same handle to drawing helpers. The cleanup callback is stored in the
screen descriptor at `0x8010d31c`. The global is read after background cleanup,
and the wrapper does not clear it. The resource-free function masks its argument
to sixteen bits and returns without a meaningful result; its prototype is now void.

`LoadTournamentBracketBackgroundModel` loads the descriptor at `0x8004b688`, reads
the first pointer in the relocated root table, and publishes it at `0x8017ac10`.
The renderer uses the published pointer in display-list commands. Descriptor ROM
address `0x0010ec90` and segment selector 5 were verified in captured data.

Tracing the asset loader recovered both remaining header words. Offset 4 points
to a table of target offsets and masks for pointer relocation. Offset 8 points
to locations where the loader emits segment-setting commands and physical base
addresses. Both words are encoded offsets masked to 24 bits, with zero indicating
an absent table. They remain offsets after loading; only the root word becomes
a pointer. The complete twelve-byte source header no longer has unknown fields.
Descriptor offsets 4 and 8 remain separate unresolved fields; the loader does not
read them, and they were not inferred from the header layout.

`RenderStaticScoreCollectible` captures the alternate display-list cursor at object
offset 28, then forwards camera, pickup state at 40, position at 16, and view index.
The verified pointer replaces four bytes of its existing placeholder range; bytes
32 through 39 still need constructor and dispatcher evidence. Ghidra header and
pickup fields were refined in place with size and unchanged-field guards. Both
layouts, the new globals, and four corrected prototypes were saved and read back.

All 136 reconstructed functions match exactly, totalling 4,316 bytes. Host assertions
verify cleanup order and handle reads after background cleanup, all sixteen handle
bits, first root selection including a null first entry, unchanged asset metadata,
cursor capture before rendering, exact forwarded arguments, and unchanged object
bytes. N64 assertions verify twelve-byte header and 84-byte pickup sizes and accessed
offsets. The host build passes. Actual loading, freeing, and rendering remain fixtures
in native checks; the wrappers match the complete ROM instruction sequences.

### Reproducible local comparison linker

Toolchain setup previously installed GCC and the assembler but required a manually
supplied MIPS linker. `setup-linker.sh` now builds binutils 2.45 for `mips-elf` and
installs the big-endian ELF32 linker under `.wiswa-ci/toolchains/bin/mips-ld`.
The compiler installer invokes this step. The archive SHA-256 is pinned against
GNU's release announcement, and verification precedes extraction. Sources, build
files, download cache, and temporary files remain under `.wiswa-ci/`.

A fresh source build completed and the installed linker reports binutils 2.45
with `elf32ebmip` emulation. All six tool tests pass with this installation, including
absolute local jumps, external calls, and non-contiguous placement. All 136 functions
still match exactly, totalling 4,316 bytes. An isolated corrupt-archive run failed
checksum verification before extraction or installation. Shell syntax and ShellCheck
checks pass. Host compiler and build utilities remain external prerequisites.

### Sixty-byte music stop, string append, and sprite cleanup

`RequestMusicStop` always clears the requested sequence index to -1. It preserves
controller states 0 and 4 and changes every other value to fade-out state 3.
The controller updater subtracts the fade step in state 3, posts the SDK stop
event at zero volume, and enters state 4 until the player stops. Existing signed
global types and the void prototype were verified and preserved.

`AppendWideString` scans the destination terminator, appends sixteen-bit source
units, and writes a terminating zero. A null source appends nothing. The original
body provides no capacity check. The source retains these behaviours and has a
corrected void, two-pointer Ghidra prototype.

`EndSpriteRendering` appends a pipe synchronisation packet and restores texture
perspective correction. The setup list at `0x80096600` disables perspective at
`0x80096628`; cleanup emits the same other-mode command with bit 19 enabled.
The eight-byte GBI packet union and two SDK-style macros express the commands
without CPU assembly or placeholder fields. The packet argument is evaluated
once in each macro. Unsigned opcode shifts avoid signed-shift overflow.
Nintendo's [texture perspective reference](https://ultra64.ca/files/documentation/online-manuals/man/n64man/gdp/gDPSetTexturePersp.html)
and [pipe synchronisation reference](https://ultra64.ca/files/documentation/online-manuals/man/n64man/gdp/gDPPipeSync.html)
confirm the command purposes. New Ghidra packet types and the cursor prototype
were verified, saved, and read back.

The float interpolation helper at `0x80056b64` remains pending. Its three floats
arrive in `f12`, `f14`, and `a2`, returning through `f0`. Raw doubles at `0x8004bcd8`
and `0x8004bce0` are 4096 and 1/4096. Instructions multiply weight and the second
value as float, combine with the first value's double-weighted contribution,
multiply by the double reciprocal, and narrow to float. C expression, double
temporary, division, and scheduling-option probes differ in register assignment
or constant-load placement. The compiler also emits a local literal pool whose
original placement needs explicit handling; it was not patched or ignored.
No unmatched interpolation body was added to source or the manifest.

Verified argument storage was corrected for both pending float helpers in Ghidra.
The interpolation prototype's default placement used `a0` for the third float;
custom storage now uses `a2_lo`, with `f12`, `f14`, and return `f0` verified.
The tempo helper now uses a four-byte player pointer in `a0_lo` and float tempo
in `f12`, with a void return. The first guard incorrectly assumed a contiguous
52-byte Ghidra body; the existing body excludes its unreachable duplicate store.
The corrected guard preserves the exact address ranges and all 52 raw bytes.
A subsequent register-name guard was corrected for Ghidra's low-word alias.
Both failed transactions rolled back. Successful storage writes were read back
and saved. No function boundaries or instruction bytes changed.

All 139 reconstructed functions match exactly, totalling 4,496 bytes. Native
assertions cover all music states including signed extremes, 49 string length
combinations with high-bit code units, null sources, source and guard preservation,
exact packet words, cursor advance, and single macro-argument evaluation. They pass
with undefined-behaviour sanitisation. N64 assertions verify packet size, word
offsets, and eight-byte alignment. The host build passes; RDP hardware was not tested.

### Uniform sprite scaling and PI word access

`RenderSpriteWithUniformScale` forwards the same unsigned 16.16 scale for both
axes and clears the intensity-only flag. Caller instructions establish signed
sixteen-bit coordinates, including the right-justified stack argument at offset
`0x12`. The full renderer bypasses indexed palettes and selects intensity format
when its final flag is set. Its complete epilogue establishes no return value;
an initial pointer-return inference from a partial listing was corrected to void
before committing. Both Ghidra prototypes now agree with the verified argument
storage. The frame pointer remains forward-declared in C and untyped in Ghidra
until the complete record is recovered.

`GetSpriteFrameBounds` at `0x80064c58` remains pending. Its record stride is 24
bytes, and its four outputs read the first four sixteen-bit fields. The renderer
reads a tile count at offset 8, bit depth at 10, palette offset at 12, and tile
stream offset at 16. The final four bytes have no established purpose. A possible
eight-byte alignment requirement is only a hypothesis, so no padding field or
invented meaning was introduced. The next investigation must locate another
consumer, the asset producer, or a format constraint that resolves those bytes
and the exact meanings of the first four fields.

`ReadMfsCmdReg` polls both PI busy bits before loading the supplied volatile word.
`StoreByteThroughAlignedRamWord` preserves the other three bytes of an aligned
RAM word and replaces the selected big-endian byte with the low byte of its
value argument. The reader initially failed the strict comparison because the
writer's assembler setting moved its load into the return delay slot. A separate
unit preserves the reader's default `-Wa,-g` setting. An attempted `-Wa,-O0`
override also moved the load and was removed. The store matches with the existing
writer's `-Wa,-O2` setting. No reference bytes or matching checks changed.

All 142 reconstructed functions match exactly, totalling 4,676 bytes. Native
undefined-behaviour checks cover signed coordinate extremes, all scale bits,
both forwarded scale arguments, and the cleared flag. The byte-store checks
exercise all 256 byte values at each of four positions, high input bits, and
neighbouring word guards. PI checks cover upper status bits and busy values 1,
2, and 3; a signal changes the target word before clearing busy, proving the
reader loads after waiting. Ghidra signatures and storage were read back and
saved. PI and RDP hardware remain untested; unresolved fields remain unfinished.

### Complete resource archive entries

Both placeholder ranges in `ResourceArchiveEntry` are now recovered. Offset 0
is the ROM offset relative to the archive base. Offset 4 is the compression tag,
offset 8 remains the decoded size, and offset 12 is the compressed size. All
fields are unsigned words, with a sixteen-byte record stride and no padding.

`InitializeMovableResourceHeap` reads the entry count at the archive base,
allocates count times sixteen bytes, and copies the index from archive base plus
eight. `DecodeResourceIntoBuffer`, `LoadResourceWithMovableHandle`, and
`LoadResourceIntoPermanentStorage` compare offset 4 against `COPY`, `LZSS`, and
`LHUF`. Each path adds offset 0 to the archive base. The copy path uses offset 8
as the byte count. LZSS receives offset 8 as decoded length and offset 12 as
compressed length; its DMA refill loop decrements that compressed byte count.
LZHUF receives the decoded length and does not read offset 12.

The archive-base global at `0x8004b650` supplies ROM address `0x7a2df0`.
Direct inspection of the hash-verified original USA ROM confirms 50 entries,
all tagged `LZSS`, and every compressed range lies inside the original ROM.
N64 compiler assertions verify all four offsets and the sixteen-byte size.
The existing Ghidra decoded-size field, its annotation, structure extent, and
alignment were preserved. The refined layout was read back and saved. This
record is complete; the separate relocated-asset descriptor remains unresolved.

### Controller Pak dialog cleanup and sprite asset investigation

`ReleaseControllerPakDialogScreen` invokes the button-table cleanup before
reading and freeing the dialog background handle. Initialisation loads archive
resource 29 into the sixteen-bit handle at `0x8015e9d8`. Rendering reads the same
handle and passes its resource pointer to `RenderSpriteWithUniformScale`.
The original button table at `0x800975c8` has three 52-byte callback records and
a null-callback terminator. Its interior fields and annotations remain intact.
Ghidra now has a void cleanup prototype, the typed unsigned handle, and the
verified table identifier. Both globals have evidence comments.

The cleanup matches all sixty original bytes. Native assertions cover null and
non-null contexts, table selection, callback order, and a callback that changes
the global handle. The freed value is read after the callback and remains in
the global, matching the original instructions.

The sprite investigation decoded all 50 archive resources directly from the
hash-verified original USA ROM using the LZSS flag, dictionary, and copy rules
from `DecodeLzssStream`. Candidate frame tables in resources 23 through 32, 43,
45, and 46 comprise 82 records. Their first tile offsets divide by the known
24-byte frame stride, their bit depths are 4 or 8, and every final word is zero.
These observations do not prove that the final word is alignment padding.

Tests of the first four fields as exact tile bounds failed. Resource 25 frame 0
has header values `(0, 26, 0, 36)` and tile bounds `(1, 26, 0, 33)`. An enclosure
test also failed at frame 2, whose tile bounds extend to 27 while its header
ends at 26. Tile allocation or image margins may explain the differences, but
that interpretation remains unverified. `GetSpriteFrameBounds` remains pending
until the asset semantics and final word are resolved. No guessed structure or
padding field was added.

### Typed sequence event variants and natural alignment

`ALSequenceEvent` now has a sixteen-bit type followed by a twelve-byte payload
union at offset 4. The fourteen-byte placeholder is removed. MIDI parsing at
`0x800805c4` writes delta ticks at offset 4, status and data bytes at offsets
8 through 10, and compressed note duration at offset 12. Ordinary MIDI parsing
at `0x80083fc4` writes the same timing and message fields. Tempo parsing writes
status, meta type, length, and three big-endian tempo bytes. The tempo fields
span offsets 8 through 13. The compressed parser omits length, but the ordinary
parser writes offset 10 explicitly. A separate tempo variant models bytes 11 through 13;
MIDI duration occupies offsets 12 through 15 in the MIDI variant.

The event dispatcher at `0x80081e0c` and its jump table at `0x8004cb4c` establish
voice-end pointers, voice ramps, signed sequence volume, bank and sequence
pointers, and channel priority. Type 6 reads a voice pointer at offset 4, ramp
duration at 8, and volume at 12. Types 22 and 23 read a sequence voice and
oscillator state at offsets 4 and 8; type 23 also reads channel at 12. Their
rescheduling paths write the same fields. `alCSPSetChlPriority` writes type 12
and the channel and priority bytes at offsets 4 and 5. Type 10 loads the signed
volume halfword at offset 4 into the player before updating active voices.

Natural N64 alignment places the payload at 4, MIDI duration at 12, and the
next twelve-byte voice-ramp or oscillator object after its final byte. The event
header gap and variant tail gaps require no dedicated fields. Compiler
assertions verify every field offset and each complete variant size. Ghidra
now models the new variants and natural alignment. Existing union members,
known fields, and annotations were preserved. The first transaction rolled
back because the sequence type is `ALCompressedSequence` in Ghidra rather than
the C alias `ALCSeq`. The corrected transaction succeeded and was read back.

`alCSPSetVol` remains unmatched. Its ROM body stores the signed halfword argument
in its home slot and posts type 10 with zero delay. IDO `-O2` with typed payload
variants reproduces the body except for an extra store of the player argument.
Register-qualified parameters, an explicit prior prototype, `-g0`, and removal
of a probe-only event-pointer cast do not remove that store. `-O1` introduces
argument reloads and a different schedule. A 32-bit volume parameter changes
the required halfword handling and also fails. No unmatched body or compiler
workaround was added. The next compiler investigation must explain argument
home-store elimination in this SDK unit rather than mask the extra instruction.

All 143 reconstructed functions still match exactly, totalling 4,736 bytes.
Native play and stop assertions verify event types, queue address, zero delay,
and unchanged player storage under undefined-behaviour sanitisation. The host
build passes. Other audio structures remain incomplete; typed event payloads
do not resolve the remaining sequence-player or voice-state fields.

### Racer flash state and model attachment

`SetRacerScreenFlash` stores float intensity at `0x6ac`, float delay frames at
`0x6b0`, and four preset colour bytes at `0x6b4` in the existing `0x770`-byte
racer record. `UpdateRacerScreenFlashDecay` subtracts 1 from a non-zero delay
before fading intensity by 0.01 per update and clamping intensity to zero.
`DrawRacerScreenFlash` consumes the first three colour bytes as RGB and computes
opacity from intensity. The fourth preset byte is copied but is not read by
that renderer; no alpha-field interpretation was required in C.

The four presets at `0x8010d988` are white, yellow, cyan, and red, each followed
by 255. Portal transit passes float arguments through integer registers `a1`
and `a2`, with colour index in `a3`. Ghidra initially assigned the floats to
`f12` and `f14` and the index to `a1`; custom storage now records the verified
`a0` through `a3` locations. All sixty code bytes were preserved during the
metadata correction. This is the ordinary C mixed-argument ABI, not evidence
of a custom calling convention in the original source.

The first flash build exceeded the function boundary because GCC materialised
each indexed colour address separately. The existing `-fforce-addr` per-unit
option produces the original shared address and all sixty bytes match.
The new fields replace part of the existing source placeholder. Ghidra's known
model pointer, camera pointer, remaining fields, and annotations were preserved.
Other racer ranges remain unresolved and are not counted as recovered padding.

Both 64-byte `AttachPrimaryRacerModel` entries load the indexed asset descriptor
through `LoadRelocatedLzssAsset` and store its root at racer offset `0x1f0`.
Race initialisation calls the first entry and reads the stored pointer after
return, rather than using a return value. The second entry has the same body
and no discovered callers. Both source declarations are void with signed model
indices, preserving the first entry's existing Ghidra signature. The second
Ghidra signature was corrected. The source racer type now exposes the already
verified model pointer rather than including the pointer in an unknown range.

The remaining sixty-byte collision wrappers at `0x800b16f0` and `0x800b172c`
remain pending. Their three arguments are float vectors; each forwards the
current geometry pointer to its grid routine and returns the accumulated hit
result. Shot callers branch on the return value; the racer physics caller uses
the output vector. The loader allocates a 32-byte `LoadedLevelResources`,
clears words 0 and 4, and writes geometry at 8, object records at 24, and object
count at 28. Bytes 12 through 23 are not written by this constructor. These
observations do not identify the first two words or prove middle padding.
The next investigation must trace container aliases and additional consumers
before a source container type is introduced. Existing Ghidra geometry metadata
is also incomplete; grid code reads beyond its current 72-byte extent.

The three sixty-byte unsigned division and remainder entries at `0x80091dec`,
`0x80091e28`, and `0x80091e90` use native MIPS III doubleword division and split
the result across `v0` and `v1`. They remain pending with the earlier 64-bit
helpers until the compiler mode reproduces those instructions and their ABI.
No helper calls or hand-encoded instructions were substituted.

All 146 reconstructed functions match exactly, totalling 4,924 bytes. N64
assertions verify racer size and known model, weapon, and flash offsets.
Native checks verify all four presets, copied fourth bytes, float bit patterns
including signed zero and quiet NaN, and unchanged surrounding racer storage.
Attachment checks cover both entries, descriptor selection, load-before-store
ordering, null roots, and preservation of every other racer byte. The native
checks pass under undefined-behaviour sanitisation. Whole-ROM reconstruction
remains incomplete.

### Sprite setup, independent scales, and PI byte reads

`BeginSpriteRendering` emits a display-list call to the seven-command setup
list at `0x80096600`, advances the packet cursor once, and clears the cached
palette pointer and both quad-mode words. The setup list ends at `0x80096630`.
The new SDK-style `gSPDisplayList` macro evaluates both arguments once and
stores the N64 pointer representation in the second packet word. The cached
palette points to sixteen-bit palette data. The quad-mode test selects menu
batching, and the renderer flushes a completed batch after each sprite frame.

The word at `0x8015d360` stores the second argument of
`EnableBatchedSpriteQuadDrawing`; setup and rectangle mode clear it. Only those
three writes were found in the captured assembly. The former flag identifier
was not supported by a reader or bit operation. Source and Ghidra now identify
the stored batch argument without asserting flag meanings. Its application
semantics remain unresolved, and the next search must consider indirect
consumers or evidence that the option was unused in this build. Explicit
stores prove real storage; the word was not removed as padding.

`RenderSpriteWithAxisScales` forwards independent unsigned 16.16 scales and
clears the intensity-only flag. Signed sixteen-bit coordinates use the same
argument locations as the uniform wrapper, including stack offset `0x12` for
the fifth argument. The unused source frame layout remains forward-declared;
the wrapper does not allocate or stride incomplete frame objects.

`ReadPiMappedByte` aligns its address down to four bytes, calls the existing
PI-status-aware word reader once, and extracts the selected big-endian byte.
Native pointer arithmetic uses `unsigned long` before conversion to the word
pointer, preserving host pointer width and the original 32-bit N64 operation.
The new unit uses the default assembler setting, preserving the original
return sequence. No original compilation-unit grouping has been established.

All 149 reconstructed functions match exactly, totalling 5,116 bytes. Native
checks verify exact setup packet words, cursor advance, state resets, packet
guards, and single evaluation of both macro arguments. Forwarding checks cover
signed coordinate extremes and independent scale and index bits. PI checks
exercise every byte value at all four offsets, the aligned word address, and
one word-reader call per byte. The initial fixtures failed compilation because
GCC diagnosed local addresses stored in fixture globals. Static fixture
lifetimes resolve the diagnostics; the unchanged production routines then pass
under undefined-behaviour sanitisation. Ghidra list types, globals, prototypes,
and argument storage were corrected. PI and RDP hardware remain untested.

### Thread dequeue, sequence files, SP start, and byte search

`__osDequeueThread` walks a queue through pointers to its next-link slots,
removes the first matching thread, and preserves the removed thread's next
pointer. Empty queues and absent targets are unchanged. The routine only
accesses the recovered thread prefix; source does not allocate or stride
incomplete thread objects. IDO `-O2` removed the original eight-byte frame and
changed register allocation. Default `-O1` spilled both locals and exceeded
the boundary. Register-qualified locals under `-O1` reproduce all 64 bytes.

`alSeqFileNew` adds a 32-bit ROM base to each eight-byte sequence record's ROM
address. Revision and lengths are unchanged. The count is a signed halfword;
zero and negative counts skip the loop. `InitializeGameAudioRuntime` first
loads four header bytes, then allocates and loads `4 + 8 * count` bytes. Music
playback passes the relocated address to PI DMA rather than dereferencing a
CPU pointer. The source record therefore uses an integer ROM address. Both
record words and all file-header fields are recovered without unknown fields
or dedicated padding. The one-entry trailing-array declaration is not an
allocation-size formula.

The original USA ROM has the sequence table at `0x77f950`, revision `0x5331`,
and 16 entries. Its first payload offset is `0x84`, immediately after the
four-byte header and sixteen eight-byte records. Every offset-plus-length
range lies inside the hash-verified ROM. Ghidra's former sequence byte pointer
is now an unsigned ROM address, and the relocation base parameter is an
integer. Existing lengths, header layout, and annotations were preserved.

`osSpTaskStartGo` polls the SP busy helper before writing `0x125` to SP status.
The mask enables interrupt-on-break and clears single-step, broke, and halt,
as defined by SGI's [RCP register header](https://ultra64.ca/files/documentation/online-manuals/man/header/rcp.htm).
The task argument is unused. The later
[function manual](https://ultra64.ca/files/documentation/online-manuals/man/n64man/os/osSpTaskStartGo.html)
prints an integer return declaration, but no return-value use was found in
the game's four callers. The existing void Ghidra prototype was preserved.
The default IDO setting reproduces the original argument-home store, polling
loop, status write, and return sequence.

`FindByteInString` searches for the low eight bits of its integer argument,
returns the first matching byte, and returns null when a non-zero byte is
absent. Searching for zero returns the terminator. The implementation handles
high-bit bytes independently of host plain-char signedness and does not
modify the input. The existing Ghidra signature was verified and preserved.

All 153 reconstructed functions match exactly, totalling 5,372 bytes. N64
assertions verify the complete sequence-record and file-header layouts.
Native checks cover queue removal at every position, absent and null targets,
unchanged thread suffixes, maximum signed sequence counts, ROM-address wrap,
unchanged revision and lengths, and allocation guards. String checks cover
all byte values, high and negative argument bits, empty strings, and terminator
positions against the host library's bounded byte search. SP checks verify
poll-before-start ordering for zero through 31 busy responses and exactly one
status write. The initial strict host build diagnosed a signed fixture
conditional and the unused task parameter. Corrected fixture signedness and
an explicit void cast resolve the warnings without disabling checks; the
production byte comparison still passes. Native checks pass under
undefined-behaviour sanitisation. Actual SP execution remains untested.

### Spatial sound, wide formatting, save filters, and access queues

`PlaySpatialSound` forwards six position and velocity floats, a sample number,
and a listener selector with a fixed-point volume of `0x10000`. The parameter
calculator subtracts listener position and velocity and projects relative
velocity for pitch adjustment. Calls to the parameterised routine do not use
its return value. Both signatures are void; Ghidra's custom storage now uses
`f12`, `f14`, `a2`, and `a3` for the first four floats and stack slots for the
remaining arguments. Argument widths, body addresses, and instruction bytes
were verified before and after the storage correction.

`FormatWideTwoDigitInteger` writes the quotient and remainder by ten as two
halfwords followed by a zero terminator. It does not clamp values or add a
minus sign. Default assembler scheduling exceeded the function boundary;
a separate formatting unit with `-Wa,-O2` reproduces all 68 bytes. Original
compilation-unit grouping remains unproved.

`alSaveNew` initialises the existing complete save-filter descriptor through
`alFilterNew`, selecting type three and the save callbacks, then clears the
output buffer and sets the first-frame flag. Default IDO `-O1` exceeded the
boundary through argument reloads; `-O2` matches. No placeholder fields were
added. N64 assertions confirm the 28-byte descriptor and both suffix offsets.

`__osSiGetAccess` and `__osPiGetAccess` initialise their queues only when the
initialised flag is zero, then receive one token with blocking mode one.
Their constructors create one-message queues and send an initial null token.
Both acquisition routines ignore the receive result and message value.
Default IDO `-O1` matches both routines.

All 158 reconstructed functions match exactly, totalling 5,712 bytes. Native
checks under undefined-behaviour sanitisation verify float-bit forwarding,
fixed volume, queue initialisation and receive ordering, queue selection,
nonzero initialisation flags, and the complete save-filter descriptor with
allocation guards. Wide formatting is checked against host formatting for
zero through 99 and literal halfword fixtures for negative, out-of-range,
and extreme signed values. Actual audio and PI/SI concurrency remain untested.

The remaining 68-byte entries still require complete track-path node,
loaded-level resource, waving-panel, sprite-frame, or lens-flare pool types.
The waving-panel constructor clears 64 records of 20 bytes before its state
at `0x500`; trace its oscillator and mesh consumers next. The lens-flare pool
constructor allocates 240 bytes, including three sixteen-entry arrays, but
the final word's role remains unresolved. The sprite frame's zero final
word and track node's word at offset 20 are not established padding. Trace
their format producers and all consumers before adding source definitions.

### Complete standard MIDI sequences and markers

`alSeqNew` establishes every field of the 28-byte standard MIDI sequence.
The first two words are the original buffer and track start, followed by
the read cursor and accumulated ticks. The byte length at offset 16 bounds
look-ahead in `alSeqNextDelta`. The float at offset 20 is the reciprocal of
the MIDI division at offset 24, measured in quarter notes per tick. Running
status is the signed halfword at offset 26. The constructor accepts format
zero with one track, rejects a division with its high bit set, and advances
past the track header before storing the track start. Source now exposes
the complete sequence without unrecovered ranges. Ghidra already had the
correct sequence fields; their offsets and total size were preserved.

`alSeqNewMarker` scans from the track start, saves the cursor, status, and
tick position before the selected event, and records the ticks after that
event at marker offset eight. `ScheduleNextStandardSequenceEvent` compares
the upcoming tick position with that word as a loop boundary. Source now
exposes the word as `nextEventTicks`. Ghidra's four-byte placeholder became
the verified tick field. Its dedicated two-byte suffix was removed in favour
of natural alignment after the status halfword. The marker remains 16 bytes
with four-byte alignment and four semantic fields. Existing cursor, tick,
and status fields and annotations were preserved. The completed Ghidra type
is `ALSeqMarker`; the scanner and look-ahead signatures were corrected.

N64 compiler assertions verify every offset and both complete type sizes.
Native checks under undefined-behaviour sanitisation verify the existing
location getters and setters across tick and status extremes, preserving
all other sequence fields, the marker's next-event ticks, natural alignment
bytes, and allocation guards. Reconstruction count remains 158 routines
and 5,712 matching bytes. The larger constructor and scanner remain unmatched.

### Unchecked normalisation, byte comparison, and matrix wrappers

`NormalizeVectorComponentsUnchecked` computes a single-precision length and
divides the three pointed-to components in order. Each later component is
read after the preceding write; aliased pointers therefore observe earlier
divisions. The routine does not test zero length. GCC's default square-root
fallback exceeded the boundary; `-ffast-math` reproduces all 72 bytes. Both
existing dot products in the vector unit still match with the added option.
Callers pass three float addresses and ignore the return value. Ghidra's
existing void prototype was verified and preserved.

`CompareMemoryBytes` compares unsigned bytes and returns exactly minus one,
zero, or one. Its two callers compare 16-byte and 32-byte Controller Pak
buffers and test the result for equality. The count is a signed integer;
an unsigned-count probe emitted an extra frame and a different loop. Signed
countdown reproduces the original entry jump, decrement delay slot, byte
comparisons, and return sequence. Negative counts do not skip the loop.
Ghidra's unresolved prototype now has two byte pointers and a signed count.

`guRotateRPY` and `guScale` construct a local float matrix through their
corresponding float helper, then pass the complete matrix and destination
to `guMtxF2L`. IDO `-O1` spilled all float arguments; `-O2` spilled the third.
Register parameter hints did not resolve the difference. IDO `-O3` reproduces
all 72 bytes in each wrapper with ordinary parameters. An exploratory `-O4`
invocation produced an intermediate object under its basename rather than
the requested executable object path; the intermediate was moved into the
scratch directory and was not used as a match. Original unit grouping remains
unproved. `guTranslateF` initialises an identity matrix and stores translation
in its final row. Default `-O1` reloaded the destination three times and
exceeded the boundary; `-O2` matches all 72 bytes.

The five matrix helper and wrapper signatures use the first four integer
argument registers, including the three float arguments. Ghidra custom
storage was verified after correction, preserving parameter types and
annotations, function bodies, and every instruction byte. The program was
saved. Its float registers in the wrappers are implementation temporaries.

All 163 reconstructed routines match exactly, totalling 6,072 bytes. Native
checks under undefined-behaviour sanitisation compare all 65,536 byte pairs
against host `memcmp`, check mismatch positions and unchanged buffers, and
exercise zero and early-mismatch negative counts. Normalisation checks cover
all 27 component alias combinations against a double-precision norm and
multiplicity formula, signed zero, zero length, overflowed length, and
infinite inputs. The first strict C89 fixture build rejected C99 host maths
declarations; the research fixture passes with C99, while production source
remains C89. Matrix checks verify float-bit forwarding (including NaNs),
helper-before-conversion ordering, all sixteen matrix elements, identity
suffix preservation, and allocation guards. RSP matrix execution and N64
floating-point exception behaviour remain untested.

Remaining 72-byte entries need further work. The arena allocator explicitly
executes `break` on exhaustion; preserve that path without replacing it with
an ordinary return. Paired colour gradients require the complete 120-byte
gradient type and their interpolation state. Projectile sound forwarding
requires its scene-object variant. The busy-wait routine reads a volatile
global an extra time after incrementing it; preserve those accesses. Thread
enqueue uses the hand-written scheduler register convention and writes the
queue field beyond the current source prefix. Channel priority and voice
pan require sequence-player, channel, instrument, and voice fields. Results
notification requires the meanings of its conditional clears and counter.

### Sequence control events and volatile delay

Revisiting the smaller pending setters with IDO `-O3` resolves the extra
player argument-home store previously emitted at `-O2`. `alCSPSetBank` and
`alCSPSetSeq` now match all 52 bytes; `alCSPSetVol` matches all 60 bytes.
The setters queue event types 14, 13, and 10 with zero microsecond delay.
Their payloads are a bank pointer, compressed sequence pointer, and signed
16-bit volume. The complete event union was recovered before these bodies;
no placeholder fields were added. Audio initialisation selects a bank, and
music playback queues the compressed sequence before play. Ghidra's existing
three signatures already had the verified types and were preserved.

The same compiler setting matches all 72 bytes of `alCSPSetChlPriority`.
It queues event type 12 with separate channel and priority bytes and zero
delay. Audio initialisation invokes it for channels zero through 15 with
priority `16 - channel`. Both arguments are masked to a byte by the caller.
Ghidra's unresolved prototype now has the player pointer and two byte
arguments, with a void return. The existing complete channel-priority
payload supplies both source fields.

`BusyWaitIterations` resets the signed volatile global `g_nSpinDelayCounter`
and increments it until it is at least the signed request. Zero and negative
requests only reset the counter. Its seven calls occur in host command and
cartridge transfer paths. GCC's ordinary volatile post-increment reproduces
the otherwise redundant read after the increment store and every original
address reload. The routine matches all 72 bytes with the existing default
settings of the adjacent PI word-reader unit. Ghidra's verified global name,
integer type, and void function signature were preserved; its comment now
references the current function identifier. Program changes were saved.

All 168 reconstructed routines match exactly, totalling 6,380 bytes. Native
checks under undefined-behaviour sanitisation verify bank and sequence
pointer forwarding including null, all 65,536 signed-volume values, all
65,536 channel-priority pairs, one immediate queue call per setter, and
unchanged player bytes. Delay checks cover reset from a nonzero counter,
requests from minus eight through 512, and the minimum signed request.
Host command timing and real audio scheduling remain untested.

The 48-byte MIDI word reader remains pending. A signed-halfword local with
the shift in the second assignment reproduces its instruction count at
IDO `-O2` and `-O3`, but temporary register allocation still differs. The
unsigned local forms remain oversized. These probes are not source matches.

### Complete compressed-sequence state

The compressed-sequence prefix is now the complete 248-byte `ALCSeq`, with
semantic fields throughout. `alCSeqNew` stores the data pointer, clears the
active-track mask and accumulated timing, sets the previous-delta flag, and
initialises sixteen track states. It derives each active cursor from the
data base and the corresponding 32-bit track offset. Its reciprocal division
is stored as quarter notes per tick at offset eight. The marker scanner
uses a 248-byte local sequence immediately before its event buffer.

`ReadCompressedSequenceTrackByte` establishes both cursor arrays and the
sixteen remaining-byte counters. Byte `0xfe` starts a backward reference;
a second `0xfe` escapes the byte. A reference stores its cursor at the main
cursor minus the encoded displacement minus four, consumes bytes through
that cursor, and decrements the selected byte counter. This is real decoder
state rather than padding. Event decoding establishes the per-track running
status array. The event scanner and next-delta helper subtract the previous
elapsed delta from active track deltas when the flag is set; look-ahead then
clears the flag to prevent a second subtraction. Position capture and restore
copy both cursor arrays, both byte arrays, and all sixteen track deltas.

The complete 68-byte `ALCSeqData` has sixteen unsigned track offsets followed
by unsigned ticks per quarter note. All sixteen sequence headers in the
hash-verified USA ROM have division 384. Every nonzero offset is at least
68 and below its sequence length; active-track counts range from two to
twelve. These are data offsets, not CPU pointers. Ghidra already had the
verified full sequence and data-header layouts; both were inspected and
preserved. No unresolved field was relabelled as padding.

N64 assertions verify every field offset and both sizes. Native checks under
undefined-behaviour sanitisation verify tick retrieval across unsigned
extremes and preserve the entire sequence plus allocation guards. The voice
type remains an incomplete prefix and retains its allocation warning.
Existing reconstructed code still requires byte comparison after this header
change; the larger decoder and constructor bodies remain unmatched.

The subsequent full byte comparison passes all 168 routines and 6,380 bytes
with the completed types. Formatting, QA, and the host build also pass.

### MIPS III integer runtime helpers

IDO `-mips3 -32 -O1` resolves seven smaller pending integer routines. The
logical right shift, left shift, and arithmetic right shift match 44 bytes
each. Multiplication matches 48 bytes; unsigned division and both copies
of unsigned remainder match 60 bytes each. Four 32-bit argument-home stores
reassemble the two doubleword operands through aligned loads. The result
is split into signed-extended 32-bit halves in `v0` and `v1`. Both remainder
copies retain address-qualified source identifiers because they are separate
original routines with identical bodies.

The left-shift and multiplication bodies use unsigned arithmetic before
returning the signed bit pattern. This preserves low-bit overflow behaviour.
Arithmetic right shift uses the signed 64-bit type. N64 assertions verify
both integer widths and signedness. Native checks under undefined-behaviour
sanitisation compare 8,926 arithmetic cases and 12,672 shift cases against
Python arbitrary-precision results. Cases include all single-bit values,
signed and unsigned extremes, wraparound products, random operands, and
every shift from zero through 63. Native checks exclude zero divisors and
out-of-range shifts. The matched MIPS instructions mask shift counts to six
bits and execute `break 7` on zero division; their hardware traps remain
untested.

The initial integrated build rejected simultaneous MIPS II and MIPS III
options. IDO source properties now select the architecture before invoking
the compiler, with MIPS II as the existing default. The integer unit selects
MIPS III plus `-32`. A standalone probe without `-32` failed because this
IDO installation does not support 64-bit compilation. The accepted settings
emit a warning about MIPS III and 32-bit ucode, but every original byte
matches. Matching rules and reference bytes were preserved.

Ghidra's existing signatures and custom storage already use the verified
argument pairs and split return registers. They were inspected and preserved.
All 175 reconstructed routines match exactly, totalling 6,740 bytes. The
larger signed division, combined division/remainder, and signed modulus
helpers remain later in the size-ordered queue.

### Focused menus, sprite rectangles, accessory selection, and host requests

`GetFocusedMenuScreen` first rejects a negative focused layer index, then
checks an unsigned upper bound against the menu count before reading the
descriptor from the complete twelve-byte layer record. A negative count
therefore behaves as a large unsigned bound; source preserves that behaviour.
`FocusMenuScreen` searches the same layer array and stores minus five when
the requested descriptor is absent. `UpdateMenuScreenStack` also updates
the focused index. Controller Pak entry points query the focused descriptor
before switching nested screens. Ghidra's focused-index global now has its
signed integer type and the getter has its pointer return signature.

`UseSpriteTextureRectangleRendering` emits an RDP pipe sync and disables
texture perspective, then clears both quad-batch globals. The cached palette
is preserved. Source uses the existing complete `Gfx` packet type, SDK macros,
and `G_TP_NONE` constant. Ghidra's unresolved signature now has a display-list
cursor argument and a void return.

`FindUsableControllerPakPort` returns the first of four accessory-state
entries equal to two or four, or minus one. Startup passes the selected
port to capacity checking and save loading. Other Controller Pak routines
index the same four words at four-byte strides and update their states.
Ghidra's former four undefined words are now a complete signed integer array.
Its three interior labels were verified after the type change and preserved.
The global array and signed selection result have matching source declarations.

`SendHostCommand101` disables interrupts, submits command `0x101` with three
zero argument words, restores the exact saved mask, and returns the host
result unchanged. The shared request routine writes its argument words to
cartridge monitor registers before polling command completion and reading
the result register. Its existing integer signature and command enumeration
were preserved in Ghidra. The wrapper now has its verified integer return
and parameterless signature. All four function corrections were read back
and the program was saved. The bridge initially rejected a pointer return
without whitespace after the star; the corrected declaration succeeded.

All four routines match their original 76 bytes with default GCC options.
Coverage is 179 routines and 7,044 matching bytes. Native checks under
undefined-behaviour sanitisation cover menu boundaries and unsigned count
behaviour, 20,736 accessory-state combinations against a first-set-bit table,
unchanged menu and accessory storage, exact RDP packet words and cursor
advance, packet guards, palette preservation, and 1,156 mask/result pairs.
Host spies verify disable-before-submit-before-restore ordering, one request,
zero argument words, and unchanged result bits. Actual Controller Pak, RDP,
and cartridge monitor execution remain untested.

The smaller floating-point routines remain pending after further probes.
IDO `-O3` makes the double power-of-two scaler 36 bytes, omitting an original
NOP after multiplication; MIPS I and MIPS III settings do not restore it.
The double vector-length routine still has a leading assembler NOP mismatch.
Its actual preceding routine ends in a NOP return delay slot, suggesting
original unit grouping as the next investigation. No boundary was changed.
Translation and scale matrix probes still use immediate float construction.
The [GCC MIPS backend](https://github.com/decompals/mips-gcc-2.7.2/blob/main/config/mips/mips.c)
emits `li.s` for the constant. An SGI assembler experiment required removal
of unsupported metadata directives from scratch assembly and still emitted
immediate construction. That experiment is not a source match or build path.
The original literal-load lowering and placement remain unresolved.

### Unresolved host opcode excluded from matched source

The preceding four-routine result included a premature host-command candidate.
Opcode `0x101` at `0x80075db4` has no verified semantic definition. The XG1
instructions establish three zero argument words and an unchanged result,
but not the host operation. Ghidra's `MfsCommand` enumeration has only
`MFS_CMD_GET_FILE_DIR_ID = 0x707`; it does not define `0x101`. The captured
enumeration inspection is `.wiswa-ci/inspect-mfs-command.log`.

Adjacent wrappers submit `0x202` with a filename and mode, `0x404` with a
file handle, and `0x505` before copying received bytes. These operations
provide file-transfer context without proving the first opcode's meaning.
The monitor command loop also writes `0x101` to `0xb1fffffc`, a different
register from the host request command register at `0xb1ffffe0`. Equating
those writes would require additional protocol evidence. Web searches of
the register addresses and opcode produced no protocol definition. The
[SN Systems N64 manual](https://ultra64.ca/files/documentation/sn-systems/SN_Systems_PC_Development_System_for_the_Nintendo_64.pdf)
did not establish this register map or opcode either. Association with
that development system remains unverified.

The candidate source and header now reside under `.wiswa-ci/` and are
excluded from CMake and the matching manifest. The earlier 179-routine
count is superseded by 178 routines and 6,968 bytes pending fresh validation.
The existing numeric Ghidra label remains an unresolved hypothesis; a
semantic rename requires host-service protocol documentation or receiver
evidence. Reconstruction rules now explicitly reject magic protocol values
and numeric placeholder identifiers in accepted source.

Fresh strict matching verifies all 178 remaining reconstructed routines,
totalling 6,968 bytes. Formatting, QA, and the native build pass after
exclusion. The Ghidra function comment now documents the unresolved opcode
and separate register use; existing comments were preserved and the program
was saved. The remaining menu, sprite, and accessory changes are pending
their source commit. The rule correction is prepared separately.

### Verified Controller Pak selection states

`InitializeControllerPakPortWithRecovery` dispatches the zero result from
`osPfsInitPak` to `0x80071d2c`, as verified against its twelve-entry jump
table at `0x8004c6e8`. A passed `VerifyControllerPakFileReadWrite` check
stores state two at `0x80071de4`. File listing, capacity checks, and loading
require this state before their SDK file operations. Source now uses
`CONTROLLER_PAK_READY` for this value.

`EnsureControllerPakSaveCapacity` compares free bytes plus the existing
save size against the requested size, and checks the sixteen-file limit.
On insufficient capacity it displays a three-option dialog. Option zero
retries, option one opens the file manager and retries, and option two
stores state four at `0x80072c6c`, then clears the operation-success flag.
Source uses `CONTROLLER_PAK_SAVE_CAPACITY_REJECTED` for this value and
preserves the selector's acceptance of that state. The controller-count
constant also replaces the loop and array-bound literals. Other accessory
states remain outside this routine's declarations pending their full recovery.

All 178 reconstructed routines still match exactly, totalling 6,968 bytes.
The menu, sprite, and 20,736-combination accessory checks pass under
undefined-behaviour sanitisation after the constant substitutions. The
native build, formatting, and QA pass. Ghidra's array plate comment now
records both verified meanings with instruction addresses; the sixteen-byte
integer-array type and earlier comments were preserved and the program saved.

### SI raw writes and global interrupt-mask updates

`__osSiRawWriteIo` checks the existing SI busy helper once. Any nonzero
result returns minus one without accessing the requested address. Otherwise
it ORs the device address with `K1BASE`, performs one volatile word write,
and returns zero. `osInitialize` calls this routine with physical PIF RAM
address `0x1fc007fc`, adds the PIF control bit to the previously read value,
and retries on the busy result. Source preserves OR-based address conversion
without adding an address mask or extra validation.

`__osSetGlobalIntMask` disables interrupts, ORs the requested bits into
`g_dwOsGlobalInterruptMask` at `0x8009a5e8`, and restores the saved interrupt
enable value. The adjacent reset routine and context-switch code read and
update the same word. Existing Ghidra prototypes, unsigned global type,
and address were inspected and already agree with the instructions.
The helper at `0x8007efb0` returns the previous CP0 interrupt-enable bit;
the restore helper at `0x8007efd0` ORs that bit back into CP0 status.

Both 76-byte routines match after compiling with IDO MIPS II `-O1` and
linking all calls and data references. The mask setter requires a period
`register` local to preserve its saved value in a callee-saved register.
The initial ordinary-local candidate compiled to 68 bytes and did not
match. Strict matching now verifies 180 routines and 7,120 bytes.

Native checks under undefined-behaviour sanitisation map a guarded memory
page at the routine's expected uncached virtual address. Thirty-four data
patterns verify physical and already-uncached address writes, exact target
word changes, one busy-helper call per invocation, and five distinct nonzero
busy results. Busy calls with an unmapped address also return without an
access. Another 39,304 mask combinations verify disable/update/restore
ordering, exact restoration, and the read of global policy after disabling
interrupts. Actual SI and CP0 execution remain untested.

The preceding MIDI variable-length reader remains pending. The recovered
seven-bit continuation loop compiles to 76 bytes at IDO `-O2` and `-O3`,
but four instructions use different temporary registers. Signed, unsigned,
byte-width, and split-assignment probes did not resolve the mismatch.
An accumulator-first spelling also differed. These are scratch candidates,
not accepted source. No matching rules or reference bytes were changed.

### Complete framebuffer tile-transition descriptors

`SelectFramebufferTileTransition` stores signed progress, starts at the
descriptor table, and selects the first matching identifier or the first
zero-identifier sentinel. A request for identifier zero therefore selects
the sentinel. The captured table at `0x8010d330` has two twenty-byte
descriptors followed by a zero descriptor. `PrepareFramebufferTileTransition`
also scans at twenty-byte strides. The selected pointer is at `0x8010d36c`
and callback progress is at `0x8017abe8`.

`RenderFramebufferTileTransition` establishes every descriptor field. It
uses the callback at offset four to obtain a fixed-point matrix, calls
frame setup at offset eight, calls tile rendering at offset twelve with
progress, column, row, and the four-vertex block, then calls frame completion
at offset sixteen. The two initial records refer to the fold transform and
fade callbacks, or scatter setup and tile rendering. The complete source
descriptor has no unknown fields. Ghidra's new type has size twenty and
offsets zero, four, eight, twelve, and sixteen. Its three globals and five
previously undefined function signatures were corrected, read back, and saved.

The tile renderer writes four sixteen-byte vertex records and submits their
address in the RSP vertex-load command at `0x800efda8`. Position halfwords,
the explicit flag halfword, texture-coordinate halfwords, and colour/alpha
bytes agree with the SDK's documented
[vertex format](https://ultra64.ca/files/documentation/online-manuals/functions_reference_manual_2.0i/gsp/gSPVertex.html).
The new `Vtx` colour layout includes its eight-byte union alignment.
The flag word is explicit hardware-format storage, not compiler padding.
N64 compiler assertions verify vertex size sixteen, offsets zero, six,
eight, and twelve, alignment eight, and every descriptor offset and size.
Ghidra layout inspection independently verifies the same sizes and alignment.
The first scratch assertion build failed because this historical compiler
installation lacks `stddef.h`; a local offset macro resolved that fixture
dependency without changing production source or the build toolchain.

The first selector candidate exceeded the original function boundary.
GCC `-fforce-addr`, already recovered for related frontend units, preserves
the shared global-pointer address. The descriptor declarations also require
mutable pointees; a const-qualified candidate still differed in alias-driven
load ordering. The resulting idiomatic sentinel loop matches all 76 bytes.
Strict matching verifies 181 routines and 7,196 bytes. Native checks under
undefined-behaviour sanitisation cover 2,187 descriptor configurations,
seven identifier requests, and six signed progress values, totalling 91,854
cases. They verify first-match selection, early sentinels, missing identifiers,
progress replacement, unchanged descriptors, and absence of callback execution.
Actual RSP rendering remains untested.

`AdvanceTournamentBracketEntrantCount` remains pending its data model.
Its counter address `0x801682d0` is an interior tournament-configuration
field in the live game-save object. A new standalone global would disguise
that relationship. Its terminal menu selection also requires the unrecovered
fifty-two-byte menu-entry layout. Recover both containing types before
accepting the routine as source.

### Access-queue initializers and matrix conversion wrappers

The SI and PI access-queue initializers set their existing initialisation
flag before calling `osCreateMesgQueue`, pass the existing single token
slot with capacity one, then post a null token using `OS_MESG_NOBLOCK`.
The slot addresses are `0x801608a8` and `0x80162ea8`, respectively. Both
initializers ignore the send result and repeat construction when called
again, even if the flag was already set. Source preserves those behaviours.
The queues, token-slot types, names, and function signatures already agree
with Ghidra metadata and were preserved. Both 80-byte bodies match with
default IDO MIPS II `-O1` settings.

`guAlign` and `guRotate` each build a sixteen-float temporary matrix, pass
angle and all three axis arguments to their floating-point helper, then
convert the same temporary into the caller's fixed-point matrix. The last
float arrives on the stack; the first three arrive through integer argument
registers and are moved to floating-point registers before the helper call.
Their source follows the previously recovered matrix wrappers and matches
all 80 bytes at IDO `-O3`. Existing Ghidra signatures were inspected along
with all parameter storage; their integer-register aliases and final stack
argument already agree with the instructions.

All 185 reconstructed routines match exactly, totalling 7,516 bytes. Native
checks under undefined-behaviour sanitisation cover fifty SI/PI constructions
with varied initial flags and send results, exact queue and token-slot
arguments, call ordering, unchanged adjacent queue state, and ignored errors.
Another 8,192 alignment/rotation wrapper calls verify every combination of
eight float bit patterns across four arguments, exact temporary handoff,
conversion ordering, destination identity, all sixteen output words, and
allocation guards. Patterns include signed zero, unit values, a subnormal,
infinities, and a quiet NaN. Floating-point helper mathematics and real
access-lock scheduling remain untested.

The earlier 80-byte game entries remain pending. `RequestMusicTrack` needs
verified playback-state constants before its state comparisons are accepted.
`ResolveLocalizedMenuText` needs the resource offset-table and text encoding
verified before assigning its result type. A straightforward unsigned-index
`IsMenuScreenPresent` probe compiled to 84 bytes against the original 80;
its stack-frame and register allocation remain unresolved. These entries
remain in the size-ordered queue.

### Verified menu-localisation offset table

`LoadMenuLocalization` loads resource seven into the existing movable handle
at `0x80095f5c`. A fresh decode from the hash-verified USA ROM agrees with
the earlier captured resource bytes. Its size is 9,760 bytes. The first
offset is 840, defining 210 four-byte offsets before the text region. Every
offset is even, in bounds, and followed by a contiguous string terminated
by a zero halfword. Calls from `RenderTextEntryDialog` at `0x800dbb88`
pass the accessor's result directly to the recovered wide-string substitution
routines. The source result type is therefore `u16 *`, with a word-offset
array for the binary resource header and byte-based offset addition.

`ResolveLocalizedMenuText` returns null without a lookup when the handle
is zero. Otherwise it resolves the handle once and returns the selected
string without an index or allocation-size check. Source preserves that
behaviour. A native fixture converts only the offset table to host byte
order, then checks all 210 original offsets against eighteen handle patterns.
Those 3,780 cases verify pointer identity, lookup count, unchanged resource
storage, and an unchanged handle. An additional maximal-index request with
a zero handle verifies that the disabled path does not access the table.
All checks pass under undefined-behaviour sanitisation. Nonzero-handle
out-of-range indices and actual font rendering remain untested.

The initial conditional-return candidate had matching length but a different
branch arrangement. An early null return matches the original 80 bytes at
the existing GCC settings. A scratch linking probe initially rejected
assignments without spaces; correcting the script syntax allowed the
candidate comparisons. Ghidra's existing handle now has its unsigned
halfword type and format evidence, and the accessor has its pointer return
and index parameter. Both corrections were read back and the program saved.
Strict matching verifies 186 routines and 7,596 bytes.

The resource also verifies the capacity warning's third label, string
identifier `0x76`, as `IGNORE`. This agrees with the previously recovered
`CONTROLLER_PAK_SAVE_CAPACITY_REJECTED` transition. The MIDI big-endian
word readers remain pending after fresh probes. The 32-bit candidate has
the original 80-byte length but different load scheduling and temporary
registers; the signed 16-bit candidate has the original 48-byte length but
different temporary registers. Their instructions, reference bytes, and
matching checks were preserved.

### Serial-interface raw reads

`__osSiRawReadIo` checks the SI busy helper once and returns minus one
for any nonzero busy result, without accessing either input or output
memory. Otherwise it ORs the device address with the existing `K1BASE`
constant, reads one volatile word into the caller's output, and returns
zero. The `osInitialize` caller reads PIF RAM at physical address
`0x1fc007fc` and retries until this routine succeeds before updating
the control word through the already recovered SI writer. Existing Ghidra
types and parameter storage agree with the two-argument interface and
were preserved.

The complete 80-byte body matches at default IDO MIPS II `-O1` settings.
Strict matching verifies 187 routines and 7,676 bytes. Native checks under
undefined-behaviour sanitisation cover 34 word patterns, five nonzero busy
results, physical and already-uncached addresses, guarded output storage,
and a read-only mapped input page. Busy calls with an unmapped device
address and null output also return without access. All 408 calls pass,
with exactly one busy-helper invocation per call and unchanged input
storage. Actual PIF and SI hardware execution remain untested.

### Results-cell text finalisation

`FinishResultsCellText` calls `EndFontRendering` with the shared graphics
cursor address, captures the updated cursor while advancing it by one
packet, clears the results-cell text-active flag, and writes an RSP
model-view matrix-pop command. `DrawAnimatedResultsCell` sets the flag
after starting and emitting text; that routine and `EndAnimatedResultsRow`
test the flag before closing the previous text batch. The packet words
are `0xbd000000` and zero, consistent with the SDK
[matrix-pop command](https://ultra64.ca/files/documentation/online-manuals/man-v5-1/n64man/gsp/gSPPopMatrix.htm).
Source uses symbolic SDK command and stack constants.

The shared cursor at `0x801689ec` now has its `Gfx *` type in Ghidra.
The flag at `0x8017abd0`, finaliser signature, and font finaliser cursor
parameter were corrected and read back, then the program was saved.
Existing cursor references and its symbol were preserved. A first C
candidate cleared the flag before capturing the cursor and compiled with
different load ordering. The final source preserves the original sequence
and matches all 80 bytes. Strict matching verifies 188 routines and
7,756 bytes.

Native checks under undefined-behaviour sanitisation pass for 192 cases,
varying initial flags, output positions, simulated font packet counts,
and font finaliser cursor redirection. They verify the helper call occurs
before the flag clear, the finaliser uses the updated cursor, exactly one
matrix-pop packet is emitted, and both output blocks retain their guards
and untouched packets. The first fixture compilation rejected an existing
unused callback parameter in another routine in the same source file;
the fixture suppresses that warning and compiles the actual production
file with all assertions retained. Actual RSP matrix-stack execution
remains untested.

### Pending audio-player layout and cents-ratio compiler evidence

The sound and both sequence-player constructors establish an `ALPlayer`
link at zero, client data at four, and callback at eight. `alSynAddPlayer`
sets the sample time at sixteen, and `alAudioFrame` reads and updates that
time while calling the callback. The word at twelve remains unresolved.
Its absence from these consumers does not prove padding. Ghidra's existing
twenty-byte type labels it reserved; that label remains a hypothesis and
has not been imported into source. An SDK header URL was inaccessible.
A broader search returned a header hosted in another game's repository;
that result was excluded and its field definitions were not imported.

`alCents2Ratio` uses exponentiation by squaring with ROM float words
`0x3f8012ef` and `0x3f7fda28` at `0x8004cf98` and `0x8004cf9c`. An IDO
MIPS II `-O2` candidate has the expected arithmetic and registers but
omits an original NOP between multiply instructions, yielding 76 rather
than 80 bytes. MIPS I yields 80 bytes with different scheduling; MIPS III
and `-O1` yield 92 bytes. The driver rejects `-r4300`. GNU assembly of
untouched compiler output, with and without `-O2`, also differs and is
not a production build path. These candidates remain in `.wiswa-ci/`.
No instruction bytes, matching rules, or compiler settings were altered
to accept the unresolved routine.

### Menu-screen presence lookup

`IsMenuScreenPresent` compares a descriptor pointer with each layer's
descriptor and returns one on the first match, otherwise zero. Controller
Pak and results-menu callers test that result before their screen operations.
The loop compares its unsigned index against an unsigned menu-count value.
A negative count therefore permits scanning until an early match, rather
than immediately returning zero. Source preserves that behaviour using
the already complete twelve-byte `MenuScreenLayer` type.

The earlier 84-byte probe used a loop offset plus a relocated indexed
load. Applying the existing frontend `-fforce-addr` option to the menu
unit hoists the layer-array address and produces the original 80 bytes.
Every previously reconstructed function in that unit still matches.
Strict matching verifies 189 routines and 7,836 bytes. Ghidra's previously
undefined signature now has its integer boolean result and descriptor
pointer parameter; the correction was read back and the program saved.

Native checks under undefined-behaviour sanitisation cover 6,561 layer
configurations, all counts from zero through eight, and four descriptor
queries, totalling 236,196 cases. They verify duplicate and null descriptors,
missing descriptors, empty stacks, unchanged counts, and unchanged complete
layer records. Two negative-count checks find a descriptor in the last valid
layer, and a final empty-stack check also passes. A negative-count scan without
a matching descriptor would exceed valid storage and remains untested. Original instructions
and matching checks were preserved.

### Floating-point scale matrix

`guScaleF` calls `guMtxIdentF`, writes the three supplied scales to the
first three diagonal elements, and explicitly restores the final diagonal
element to one. The complete sixteen-float matrix representation and
existing source prototype already cover every accessed element. Ghidra's
four-argument signature was inspected and preserved. The 84-byte body
matches at IDO MIPS II `-O2`; the first `-O1` candidate used repeated matrix
pointer loads and compiled to 100 bytes. `-O3` also matches the standalone
candidate, but the accepted source uses the lower verified setting.

Strict matching verifies 190 routines and 7,920 bytes. Native checks under
undefined-behaviour sanitisation cover 1,024 cases with all combinations
of eight float patterns on three axes. They verify one identity-helper
call, the exact destination pointer, each diagonal bit pattern, a final
diagonal of one, all remaining matrix entries, and allocation guards.
Half the cases use an ordinary identity helper result; half use distinct
sentinels in all elements to verify the exact write set, including the
otherwise redundant final diagonal store. Inputs include signed zero,
unit scales, a subnormal, infinities, and a quiet NaN. Actual RSP matrix
consumption remains untested.

The fixed-point translation wrapper remains pending. Its natural local
matrix candidate compiles to 84 bytes at `-O2` and `-O3`, but the original
uses sixteen more stack bytes and different stack offsets. The `-O1`
candidate compiles to 96 bytes. No unused local storage was added solely
to force the original frame size.

The preceding batched-sprite initializer enables texture perspective,
sets the existing quad flag, and stores its second argument. All inspected
callers pass zero. Its stored argument word currently has only direct
write references in the generated sprite assembly. Alias-based reads
still need investigation before assigning a stronger semantic identifier.
The following interface-mode writer also needs its two render-mode values
decoded into SDK flags; the packet cursor intentionally advances for the
pipe sync but not for the mode packet. Both remain in the size-ordered queue.

### Interface render-mode packets

`WriteInterfaceRenderMode` emits a pipe sync followed by a render-mode packet.
A nonzero argument selects `G_RM_AA_XLU_SURF` and its second-cycle counterpart;
zero selects `G_RM_CLD_SURF` and its second-cycle counterpart. The
[SDK graphics header](https://ultra64.ca/files/documentation/online-manuals/man/header/gbi.htm)
defines the coverage, blending, and mode flags composing both original words.
The cloud-surface mode uses saved coverage. The display-list cursor advances
past the pipe sync but remains on the render-mode packet, so a consecutive
call overwrites the preceding mode packet with its pipe sync. Source preserves
the original cursor behaviour.

Strict matching verifies 191 routines and 8,004 bytes. Native checks under
undefined-behaviour sanitisation exercise 340 calls across zero, all-set,
and individual-bit argument patterns, five cursor positions, and consecutive
calls. Assertions verify both packet words, cursor advancement, overwritten
packets, surrounding guards, and preserved palette and quad globals. Ghidra's
previously undefined signature now has a display-list cursor, integer mode
selector, and void return. The correction was read back and the program saved.
Actual RDP execution remains untested.

### Audio heap allocation

`alHeapDBAlloc` multiplies the element count and size as unsigned 32-bit
values, rounds the product upwards to sixteen bytes with 32-bit wrapping,
and advances the heap cursor only when the proposed end does not exceed
the heap end. An exact-end allocation succeeds. A zero-byte allocation
returns the current cursor when the cursor is within bounds. Debug arguments
are unused, allocated bytes are untouched, and the allocation counter is
unchanged. Inspected callers pass two zero debug arguments followed by a
heap, element count, and element size. The complete sixteen-byte `ALHeap`
type already represents every field. Initialisation and allocation now
share the verified alignment constant without changing initialisation bytes.

The first IDO `-O1` candidate compiled to 104 bytes and failed comparison.
IDO `-O2` produces the original 84 bytes. Strict matching verifies 192
routines and 8,088 bytes. Native checks under undefined-behaviour sanitisation
pass for 218,786 calls covering aligned and unaligned cursors, zero sizes,
exact fits, exhausted heaps, consecutive allocations, wrapped multiplication
and rounding, unused debug arguments, unchanged counters, and storage guards.
Proposed pointer values beyond the backing allocation remain untested.
The fixture suppresses unused-parameter warnings for the original debug
parameters. Ghidra's allocator return type and argument identifiers now
correspond to source; the prototype was read back and the program saved.
Actual audio-driver execution remains untested.

### Raw cartridge word read

`osPiRawReadIo` polls PI status until both DMA-busy and IO-busy bits are
clear. It ORs the boot-provided ROM base, requested device offset, and
uncached segment base before reading one volatile word into the output.
The result is always zero. The
[SDK register header](https://ultra64.ca/files/documentation/online-manuals/man/header/rcp.htm)
defines the PI status address and both busy flags. The other base-word
reader, `osPiRawStartDma`, also ORs the same boot word with a device offset
before writing the cartridge DMA register. Existing Ghidra identification
of the boot word was preserved and its read behaviour documented.

IDO `-O1` produces the original 84 bytes after resolving the base symbol.
Strict matching verifies 193 routines and 8,172 bytes. Native checks under
undefined-behaviour sanitisation pass for 5,783 calls, including every
individual input bit, physical and uncached address forms, overlapping
base and offset bits, unrelated status flags, unchanged input storage,
and guarded output words. Three cases poll DMA-busy, IO-busy, or both
until a separate process clears the busy flags in shared mapped storage.
The cartridge page is read-only throughout each call. Ghidra's existing
two-argument integer signature was inspected and preserved. The global
annotation was read back and the program saved. Real PI hardware timing
and a permanently busy device remain untested.

Earlier 84-byte candidates remain unfinished. The sequence-channel
instrument setter needs complete channel and instrument types. The MIDI
tick converter needs its mixed float/double expression and literal-pool
lowering recovered. Audio bus constructors need verified filter-kind
constants and callback types. Sprite batch argument consumers, translation
stack layout, sound event types, portal endpoint types, roster menu entries,
and the flare pool still require the evidence recorded in earlier entries.

### Fixed-point matrix concatenation wrapper

`guMtxCatL` converts each input matrix to a distinct local float matrix,
concatenates the float matrices into a third local matrix, then converts
the product into the requested fixed-point destination. Both conversions
precede output writes. Inspected callers include a destination equal to
the first input. Each local matrix comprises sixteen floats, matching
the original three 64-byte stack ranges. Existing Ghidra signatures for
the wrapper and conversion and multiplication helpers were inspected;
their argument directions, widths, and void results already correspond
to the instructions and were preserved.

The IDO `-O1` candidate had the correct 88-byte size but different argument
spill scheduling. IDO `-O2` matches every original byte after resolving
helper addresses. Strict matching verifies 194 routines and 8,260 bytes.
Native checks under undefined-behaviour sanitisation pass for 1,280 cases
across every alias partition of the three arguments and 256 input seeds.
Helper spies verify four calls in order, distinct temporary matrices,
all intermediate bit patterns, the final output pointer, unchanged inputs,
and guards. Actual matrix arithmetic in the unreconstructed helpers remains
untested by the wrapper fixture.

Further probing identifies the MIDI tick converter's required intermediate
float conversion for the signed division field. The denominator promotes
that float to double before multiplication by one million; the numerator
multiplies signed ticks and unsigned tempo as floats before promotion.
A standalone IDO `-O2` link reproduces all 84 instruction bytes and the
eight-byte double constant at `0x8004ce50`. The natural literal expression
remains in `.wiswa-ci/seqtickstime-probe.c`, outside accepted source, until
the original literal-pool layout can be integrated and verified through
the production build and matcher. Its first candidate omitted the division
field's float conversion and failed at 80 bytes. No matcher behaviour or
reference bytes were changed for either probe.

### Complete SDK player and virtual-voice types

An accessible [SDK audio header](https://ultra64.ca/files/documentation/online-manuals/man-v5-2/allman52/header/libaudio.htm)
identifies the player word at twelve as a callback time in microseconds
and the virtual-voice word at twelve as a wavetable pointer. These fields
are stored data rather than alignment padding. Player constructors and
the audio scheduler confirm the other player offsets. Voice allocation
clears the wavetable pointer, links a physical voice, and copies priority,
effect bus, and unity-pitch configuration into the documented halfwords.
Voice-start routines read unity pitch with a signed halfword load.
Client storage is a generic pointer, supporting sound and sequence users.

Source now represents every field of the twenty-byte `ALPlayer` and
twenty-eight-byte `ALVoice`, replacing the virtual-voice byte prefix.
IDO compile-time assertions verify both sizes and all member offsets.
The first assertion probe failed because this IDO installation lacks
`stddef.h`; a local offset macro supplies the checks without host headers.
Ghidra's two reserved words now have the verified semantic types, client
storage has its generic pointer type, and unity pitch has its signed type.
Field offsets, sizes, descriptions, and unrelated field annotations were
verified unchanged. The first metadata script failed to compile because
its helper conflicted with an inherited method; renaming the helper
allowed the guarded transaction to succeed. Final layouts were read back
and the program saved. The unused callback-time field's meaning follows
the SDK definition; the inspected XG1 scheduler does not access that word.

### Audio-player insertion

`alSynAddPlayer` selects `OS_IM_NONE`, initialises the player's absolute
sample time from the synthesizer clock, prepends the player, and restores
the exact previous interrupt mask. The mask value one disables the hardware
interrupt levels in the inspected `osSetIntMask` instructions; the
[SDK mask reference](https://ultra64.ca/files/documentation/online-manuals/man-v5-2/allman52/n64man/os/osSetIntMask.htm)
identifies the corresponding operation. The existing function signatures
in Ghidra were inspected and preserved.

IDO `-O2` matches all eighty original bytes. Strict matching verifies 195
routines and 8,340 bytes. Native checks under undefined-behaviour sanitisation
pass for 9,248 insertions, including empty lists, existing heads, self-links,
all individual sample-time and saved-mask bits, unchanged record storage,
and helper-induced clock and head updates before insertion. Spies verify
disable-before-write-before-restore ordering. A further 65,536 priority
updates verify that the complete virtual voice changes only its priority
halfword. Native compilation suppresses unused-parameter warnings for the
existing priority setter. Actual CP0 and audio-driver execution remain
untested.

### Complete sound-state record and deallocation

Sound allocation and event handling account for every field of the
48-byte `ALSoundState`. An embedded 28-byte virtual voice precedes the
sound pointer and priority. A pitch float follows at offset 36, playback
state at 40, volume at 44, pan at 46, and effects mix at 47. Allocation
initialises pitch to one, volume from the sound resource, centred pan,
zero effects mix, and stopped playback. Event handling reads and updates
the same fields before forwarding their values to the corresponding
synthesizer operations. The allocation loop and resource allocation size
both establish the 48-byte stride.

The two bytes after priority are natural alignment before the pitch
float. Source uses alignment rather than a dedicated field, and IDO
compile-time assertions verify every member offset and the full size.
Ghidra's dedicated halfword at 34 was removed, natural alignment enabled,
and all eight semantic fields, their annotations, and total size verified
unchanged. Final layout and the existing deallocator signature were read
back and the program saved. The sound resource remains an incomplete
pointer type; this change does not allocate or stride sound resources.

`alSndpDeallocate` clears the sound pointer only for stopped playback and
invalidates the selected sound identifier only when it matches the released
identifier. Other playback states preserve both records. Original callers
check playback before deallocation. Source preserves the signed halfword
identifier and original absence of bounds checks. The first IDO `-O2`
candidate folded address arithmetic into 76 bytes. Using the neighbouring
getter's pointer-member expression for the state test reproduces all eighty
bytes; the `-O1` candidate still differed at 92 bytes.

Strict matching verifies 196 routines and 8,420 bytes. Native checks under
undefined-behaviour sanitisation pass for 70,772 guarded deallocations,
covering every signed halfword identifier with valid rebased storage,
individual playback-state bits, matching and different selected identifiers,
null and populated sound pointers, and unchanged surrounding records.
Another 1,792 checks exercise all priority byte values across seven sound
slots with the complete state type. Invalid out-of-storage identifiers
and actual sound playback remain untested. Other audio-player layouts
still include unrecovered fields and remain unfinished.

### Complete sound player and shared audio events

The sound-player constructor and event handler establish all fields in
the 84-byte `ALSndPlayer`. Its embedded player, queue, current event,
synthesizer pointer, selected sound, state array, sound count, frame
interval, next delay, and current microsecond time now replace the two
unrecovered byte ranges. The
[SDK audio header](https://ultra64.ca/files/documentation/online-manuals/man-v5-2/allman52/header/libaudio.htm)
confirms the corresponding record and the queue's signed event counter.
The ROM queue constructor initialises that counter to zero.

Sound and sequence events use the common sixteen-byte queue ABI. The
event union now includes the sound-state pointer and typed pitch, volume,
pan, and effects-mix values. Its twelve-byte extent follows the MIDI
duration member, rather than a dedicated trailing reserved word. The tag
is followed by natural alignment. Source event types now use the shared
`ALAudioEvent` identifier; six existing sequence wrappers use verified SDK
event constants instead of numeric tags. Their original bytes still match.
The sound-player event codes for stop and pitch are verified against both
their producers and the ROM dispatch table, targeting `0x800847e0` and
`0x80084914`, respectively.

Ghidra's common event and payload types now correspond to source. The
sound-specific view uses the shared union without dedicated padding
fields. Both queue counters have their signed semantic type. Existing
union members and unrelated record annotations were preserved. Sound
player and queue alignment now match the N64 ABI without shifting fields.
The final layouts and three relevant function signatures were read back
and the program saved. IDO assertions verify every sound-player member,
both event payload extents, the common event, and the queue layout.

### Sound stop and pitch event submission

`alSndpStop` posts a zero-delay stop event for the selected sound state.
`alSndpSetPitch` posts its supplied pitch bits for the same state without
clamping or changing playback. Both match with IDO `-O2`, at 76 and 84
bytes. Strict matching verifies 198 routines and 8,580 bytes.

Native checks under undefined-behaviour sanitisation pass for 1,120
guarded calls across seven valid rebased sound indices, forty float
patterns, both operations, and helper-induced queue and selection changes.
Assertions verify one post, the event tag, state pointer, zero delay,
unchanged pitch bits, preserved storage, and retained helper side effects.
Patterns include signed zero, subnormals, infinities, and NaNs. Existing
sequence regression fixtures also pass for play/stop and 131,082 setter
events, including every volume halfword and channel/priority byte pair.
Two initial native link commands omitted required compilation units;
corrected commands linked and passed without changing assertions. Invalid
sound indices and actual audio scheduling remain untested.

### Main and auxiliary audio-bus construction

`alMainBusNew` and `alAuxBusNew` initialise the common filter with their
respective pull and parameter callbacks, then set an empty source count,
the supplied capacity, and the supplied source-array pointer. They use
filter-kind identifiers seven and six, respectively. The existing complete
`ALBusFilter` represents all 32 bytes. IDO assertions verify its size and
each field offset. The first IDO `-O1` probes compiled to 96 bytes with
repeated bus-pointer reloads. `-O2` reproduces each original 84-byte routine.

Constructor callback addresses distinguish the two previously identical
`AppendAudioBusSource` labels. Source, header declarations, matching entries,
and Ghidra now identify the callbacks as `alMainBusParam` and `alAuxBusParam`.
Their append-source parameter has its verified symbolic constant. Both
constructors use symbolic filter kinds. The callback names and preserved
signatures were read back, annotations verified unchanged, and the program
saved. A fresh capture verifies the original RAM-image hash and refreshes
all 1,166 function entries with the two names. Function boundaries and
instruction bytes were not changed.

Strict matching verifies 200 routines and 8,748 bytes. Native checks under
undefined-behaviour sanitisation pass for 204 guarded constructor calls
and 816 parameter-callback cases. Constructors exercise every individual
capacity bit, null and populated source arrays, both bus kinds, exact
callback pointers, helper-before-field-write ordering, and the actual
common filter initialiser. Callback checks cover parameter bit patterns,
four valid destination slots, and capacities minus one, zero, and one.
Appending still ignores capacity; backing arrays in these checks are
sufficiently large. Full records, source arrays, and guards match expected
writes. Native compilation suppresses unused-parameter warnings for the
uncalled pull-handler spies. Actual RSP mixing and source-array overflow
remain untested.

### Complete sequence-player, channel, and instrument records

The [SDK audio definitions](https://ultra64.ca/files/documentation/online-manuals/man-v5-2/allman52/header/libaudio.htm)
distinguish a 124-byte compressed player from a 136-byte standard MIDI
player. Source now represents both complete records as `ALCSPlayer` and
`ALSeqPlayer`, with typed sequence and oscillator callback pointers.
Compressed-player entry points use the compressed type. Both constructors
establish the shared offsets; the standard constructor additionally clears
the loop markers and count at offsets 124, 128, and 132. Standard event
handling copies loop-event arguments into those same fields. The channel
mask and SDK diagnostic byte replace the former reserved word and part
of a supposed padding range. The remaining two bytes before the current
event follow natural alignment.

The complete sixteen-byte channel record and variable-length instrument
header now have semantic fields. Channel reset writes the effect identifier,
effects mix, pan, volume, priority, sustain, bend range, and pitch ratio.
Instrument fields describe their controller defaults, tremolo and vibrato
configuration, pitch-bend range, and trailing sound-pointer array. The
trailing-array extent is documented; accepted code does not allocate or
stride variable-length instrument records using the minimum header size.

Ghidra now distinguishes the common prefix and both complete player views,
including the standard-only loop fields. Ten inspected function signatures
use the corresponding complete view. Their existing argument register
storage was verified unchanged; the previously undefined standard constructor
now has its two verified pointer arguments and void result. An initial
transaction encountered that undefined prototype and rolled back, as
confirmed by readback. A subsequent script compilation exposed a register-list
API mismatch; correcting the API use allowed the guarded transaction to pass.
Unrelated fields and annotations were preserved. Final layouts were read
back and the program saved. IDO assertions verify both complete player
sizes, every player and channel member offset, and the instrument header.

### Channel instrument assignment

`SetSequenceChannelInstrument` stores the instrument pointer and copies
pan, volume, priority, and signed pitch-bend range into the selected channel.
The MIDI program-change handlers and bank setup call the same helper for
both player forms. The IDO `-O1` candidate repeated index shifts and compiled
to 100 bytes. `-O2` reproduces all 84 original bytes. Strict matching verifies
201 routines and 8,832 bytes.

Native checks under undefined-behaviour sanitisation pass for 464,128
guarded assignments across seven valid rebased indices, controller-value
combinations, every bend halfword, and every controller byte. Assertions
verify the exact write set and unchanged instrument, player, neighbouring
channels, and guards. A zero channel count still permits the write, matching
the original absence of a count check. Existing compressed-player event
fixtures also pass after updating their player declarations to the complete
compressed type. Out-of-storage indices, oscillator execution, and actual
MIDI playback remain untested. Sequence-voice and parameter-update records
still have unrecovered ranges and remain unfinished.

### Complete sequence-voice and sound records

The [SDK voice-state definition](https://ultra64.ca/files/documentation/online-manuals/man-v5-2/allman52/header/libaudio.htm)
and ROM MIDI handlers establish the complete 56-byte sequence voice.
Source now represents its list link, embedded virtual voice, sound pointer,
envelope deadline, base pitch, vibrato ratio, envelope gain, channel, key,
velocity, envelope phase, sustain state, tremolo volume, and oscillator
flags. Sustain-controller handling changes the byte at 53 according to
pedal position and defers or starts note release; key lookup excludes
released sustain states. The note-start path initialises oscillator flags
and updates the modulation fields. Constructor allocation and free-list
linking establish the 56-byte stride.

The sound resource is now a complete sixteen-byte record of envelope,
key-map, and wavetable pointers, sample pan, sample volume, and flags.
Its final byte follows natural alignment. Ghidra's dedicated final padding
byte was removed and both records now have four-byte alignment. All
semantic fields, descriptions, and unrelated annotations were verified
unchanged. The pan function's player view now corresponds to source;
the signature and corrected layouts were read back and the program saved.
IDO assertions verify both sizes and every member offset. Existing native
envelope-delay checks also pass with the complete voice type.

### Sequence-voice pan calculation

`CalculateSequenceVoicePan` adds channel pan and sound pan, subtracts the
SDK centre value, and clamps the result to the left and right limits.
The channel index is an unsigned byte. Source uses verified SDK pan
constants and IDO `-O2` reproduces all 72 original bytes. Strict matching
verifies 202 routines and 8,904 bytes.

Native checks under undefined-behaviour sanitisation pass for 196,608
guarded lookups. Three channel-array permutations cover every unsigned
channel index and every pan-byte pair against a precomputed response
table. Assertions verify the result and unchanged player, complete voice,
sound, channel array, and guards. Backing arrays provide 256 channels;
the original does not inspect the configured channel count. Invalid
backing arrays and actual audio output remain untested.

Smaller unresolved entries remain in the queue. The two bank-adjacent
eight-byte entries at `0x80080010` and `0x80080018` are return/NOP pairs,
but their original API roles remain unresolved. Generated assembly has
no direct calls to either entry, and the captured image has no aligned
address words pointing to either entry. Their existing hook labels remain
hypotheses pending further link-map or indirect-reference evidence.
The 52-byte tempo helper consumes its player in `a0` and tempo in `f12`;
both inspected call sites establish those registers explicitly. Recovering
its original compilation unit and private calling convention remains
necessary before accepting ordinary C with matching argument placement.
Parameter-update records still have an unrecovered payload.

### Complete synthesizer parameter updates

All nine callers of `AllocateSynthParameterUpdate` and the envelope mixer
account for the 28-byte update record. Source now represents the next link,
sample time, message type, signed unity-pitch halfword, and sixteen-byte
payload union. Payload variants describe pitch, pan, effects mix, physical
voice recycling, wavetable starts, volume ramps, and combined start
parameters. Combined starts include pitch, halfword volume, byte pan and
effects mix, ramp duration in samples, and the wavetable pointer. Volume-only
messages widen their volume into a word and use a separate sample-duration
word. These widths follow actual producer stores and consumer loads.

The unity-pitch halfword is stored data used by both start forms, rather
than alignment padding. Message tags from all inspected producers resolve
to the expected eight paths in the mixer dispatch table. Queue insertion
and removal access the shared link and sample-time fields. Driver creation
allocates and links update records at a stride of 28 bytes. No byte range
remains unresolved in the accepted audio header; incomplete pointer targets
still require their separate reconstruction before allocation or access.

Ghidra's generic integer union member now has its pan meaning, with a
separate effects-mix view. Nested start and volume types correspond to
source, and unity pitch has the signed type used by the consumer. Natural
alignment preserves every offset and extent. Existing record annotations
were verified unchanged, final layouts read back, and the program saved.
IDO assertions verify the complete record and every payload member offset.

Strict matching still verifies 202 routines and 8,904 bytes after replacing
the last opaque update range. Native checks under undefined-behaviour
sanitisation pass for 18,432 pool operations across every subset of eight
nodes and eight list rotations. They verify allocation order, empty pools,
link clearing, reverse-order recycling, untouched payload bytes, unchanged
driver fields, and allocation guards. Actual message execution and RSP
mixing remain untested.

### Sound volume, pan, and effects-mix events

`alSndpSetVol`, `alSndpSetPan`, and `alSndpSetFXMix` each post one event
for the selected sound with zero delay. Their payload stores retain signed
halfword volume and unsigned byte pan and effects mix. Source uses named
event tags, verified against the nine-entry sound-player dispatch table at
`0x8004ce60`. Existing Ghidra signatures already describe the proven widths.

IDO `-O3` matches all three 88-byte routines. Initial `-O2` probes had
different argument loads and instruction scheduling. Volume and effects
mix require their state assignment before the value assignment. Strict
matching verifies 205 routines and 9,168 bytes. Native checks under
undefined-behaviour sanitisation pass for 924,672 guarded submissions,
covering every halfword volume, every byte pan and effects mix, seven
rebased sound indices, and helper side effects. Checks verify event tags,
payload widths, state selection, delay, call count, and untouched storage.
Actual queued playback remains untested.

Earlier 88-byte entries remain under investigation. Resource-stream draining
requires an audit of the shared PI completion queue and pending counter
before declaring their complete types. The compressed-sequence variable
length reader receives private arguments in `t2` and `t3`; recovering its
original unit remains necessary before accepting an ordinary C signature.

### Perspective matrix conversion wrapper

`guPerspective` passes five float arguments and the caller's normalisation
pointer to `guPerspectiveF`, then converts the complete temporary matrix
with `guMtxF2L`. Nine direct call sites use the same seven-argument layout.
The instructions and existing Ghidra signatures agree on pointer types,
argument widths, and void returns; no Ghidra correction was necessary.

IDO `-O3` matches all 88 bytes without frame padding or additional locals.
Strict matching verifies 206 routines and 9,256 bytes. Native checks under
undefined-behaviour sanitisation pass for 2,048 guarded helper submissions,
including null normalisation pointers, signed zero, subnormals, infinities,
and quiet NaN payloads. Helper spies verify argument bits, call order,
temporary-matrix identity and contents, destination identity, normalisation
write visibility, and output guards. Perspective arithmetic and actual
RSP matrix use remain untested.

### Resource-stream DMA draining

`DrainResourceStreamTransfers` waits for completion messages while the signed
pending-transfer count is positive. It reloads and decrements the count
after each receive, regardless of the receive return value. GCC's existing
`-fforce-addr` option matches all 88 bytes in a separate stream unit.
Strict matching verifies 207 routines and 9,344 bytes.

All 31 references to the counter at `0x80157a10` belong to resource-stream
DMA, including LZSS, LZHUF, and uncompressed transfers. Source and Ghidra now
use a signed counter with the shared resource-stream meaning. Queue
initialisation at `0x8004de88` and `0x80053a18` supplies the same completion
queue at `0x801676c8`, backed by 32 message slots at `0x8016a5b0`.
Its existing complete `OSMesgQueue` type accounts for all 24 bytes.

Ghidra now has the complete queue type and the drain routine's void return.
The queue comment retains its synchronous-read purpose and adds streaming
use. Surrounding symbols were inspected before the type change; the queue
range has no interior labels. Final types, fields, comments, and signatures
were read back, and the program was saved. The bridge rejected an initial
structure prefix before changing the queue. The accepted name uses the
same prefix as the existing thread-tail record.

Native checks under undefined-behaviour sanitisation pass for 6,216 drain
submissions. They cover non-positive counts, ordinary positive counts,
receive errors, helper changes to the count and queue, exact queue and
message arguments, ignored message contents, and preserved queue storage.
Actual PI DMA and scheduler interleaving remain untested.

### Global interrupt-mask reset

`__osResetGlobalIntMask` disables interrupts, clears requested global-mask
bits except the protected interrupt-enable and level-three bits, and
restores the saved interrupt state. Source uses `SR_IE` and `SR_IBIT3` from
the [SDK register definitions](https://ultra64.ca/files/documentation/online-manuals/man-v5-2/allman52/header/R4300.htm).
The existing Ghidra signature already has the proven unsigned mask and void
return. The inspected PI-manager caller supplies `0x100401`; only its
unprotected bits are cleared.

Default IDO settings match all 88 bytes. Strict matching verifies 208
routines and 9,432 bytes. Native checks under undefined-behaviour
sanitisation pass for 74,248 updates, covering every individual mask bit,
complement masks, deterministic combined masks, saved interrupt values,
helper changes to the global mask, and disable-update-restore ordering.
Actual CPU interrupt handling remains untested.

Earlier 88-byte entries still require further reconstruction. `osMapTLBRdb`
uses handwritten CP0 transfers and a TLB-write instruction. `alSeqNextDelta`
preserves private registers across its variable-length reader call.
Audio microseconds-to-samples conversion loads a double literal from
`0x8004ce98`; original literal-pool placement remains unresolved.
`osViSetYScale` requires the complete next-video-context record before its
scale and state fields can be accepted.

The string-formatting wrapper at `0x800920a4` passes its output callback,
destination, format string, and the address of the first variadic argument
to the formatter. It terminates the output only for non-negative results.
A C89 scratch candidate uses `va_start` and `va_end`; IDO rejects the build
because the installed compiler bundle does not include `stdarg.h`.
Verified variadic header support and a byte comparison remain necessary
before accepting the candidate or changing either formatter signature.

### Complete video contexts and pending display updates

`OSViContext` now describes the complete 48-byte record: state, retrace
interval, framebuffer and mode pointers, control register, event queue and
message, and two scale records. Initialisation clears 96 bytes and selects
records 48 bytes apart. Context swapping copies exactly 48 bytes. Event
registration and retrace delivery account for the queue, message, and
halfword interval. Special-feature updates account for the control word.

Each twelve-byte scale record contains a float factor, halfword subpixel
offset, and packed register value. Vertical context swapping reads the
offset as a halfword and combines it into the register value; horizontal
scaling computes its register value directly. Both axes use the shared
[VI scale-register format](https://ultra64.ca/files/documentation/online-manuals/man/header/rcp.htm).
The horizontal offset member is not accessed separately by the inspected
XG1 routines. Natural alignment places the final word at offset eight.
The former reserved halfword at offset six is unnecessary. IDO assertions
verify every scale and context field offset and both complete sizes.

Ghidra's reserved scale halfword was removed after checking references,
initialisation, field access widths, and context copying. Natural alignment
preserves all known fields, comments, descriptions, and record extents.
Final layouts were read back and the program saved. Existing function
signatures and pending-context pointer types already match the instructions.
The pointed-to video mode remains a separate unreconstructed source type.

`osViSwapBuffer` stores the pending framebuffer and marks the buffer update.
`osViSetYScale` stores its float factor and marks the scale update. Both
disable interrupts before obtaining the pending context and restore the
exact saved state after the writes. Default IDO settings match their 80
and 88 bytes. Strict matching verifies 210 routines and 9,600 bytes.

Native checks under undefined-behaviour sanitisation pass for 524,344
guarded updates, including every halfword state, null and interior buffer
pointers, signed zero, subnormals, infinities, and quiet NaN payloads.
Helper spies verify disable-write-restore ordering, changed pending-context
pointers during interrupt disabling, restore-time changes, exact saved
interrupt values, preserved current-context pointers, all untouched fields,
alignment bytes, and guards. Actual VI register execution and retrace
interleaving remain untested. IDO dependency tracking now includes `vi.h`.

### Variadic formatted-output wrapper and compiler headers

The IDO installer now downloads `stdarg.h` and `sgidefs.h` from pinned
archived SGI headers and verifies their SHA-256 hashes before installation.
The complete installer passed for the compiler archive and both headers.
Headers remain under `.wiswa-ci/`; host builds use host headers. CMake
supplies the IDO include directory and tracks both header dependencies.
Existing installations require another `tools/setup-ido.sh` run.

`FormatStringToBuffer` uses ordinary C89 `va_start` and `va_end`, passes
the resulting argument list to the output formatter, and appends a zero
byte only for a non-negative result. Eight direct call sites establish
buffer and format pointers followed by variadic arguments. The formatter
passes destination, byte span, and count to its writer and uses the returned
pointer for subsequent output. Its argument-list traversal follows word
alignment and forwards the list address to numeric conversion helpers.

Initial `-O1` compilation produced 108 bytes and was rejected. Both `-O2`
and `-O3` match all 88 original bytes; source uses `-O2`. Strict matching
verifies 211 routines and 9,688 bytes without excluding relocations or
altering original boundaries. A disassembly convenience probe could not
import a Python binding for Capstone; direct ELF comparisons established
the match without an additional dependency.

Ghidra now has the wrapper's two fixed parameters, variadic marker, and
signed result, plus the formatter's writer callback, buffer, format, and
argument-list parameters. Callback and argument-list pointer types have
their verified four-byte widths. Existing comments and function bodies
were preserved. An initial register check rejected Ghidra's `a0_lo` alias
and rolled the transaction back. Validation now checks the actual 32-bit
argument aliases, final declarations were read back, and the program saved.

Native checks under undefined-behaviour sanitisation pass for 379,083
guarded variadic submissions. Helper spies verify callback identity, mixed
signed and unsigned words, pointers, doubles, wide integers, trailing
arguments, partial writes, negative results, zero-length output, null
destinations on error, terminator position, unchanged helper results, and
buffer guards. The fixture uses the accepted byte-copy routines. Full
format-string interpretation remains unreconstructed; the checks cover
the wrapper and its argument forwarding rather than formatter internals.

### Standalone animation resource release

`StopStandaloneSceneAnimationPlayback` resolves the playback-state handle,
releases its slot kinds, reloads and frees the state handle, then reads and
frees the animation-data handle. The loader allocates `0xf48` state bytes
and obtains the second handle from loading the selected animation resource.
All handle producers and consumers use halfword stores and unsigned loads.
Four callers discard the stop routine's result. Inspected slot-release
callers also discard that helper's result.

Source uses a genuine incomplete `SceneAnimationState` declaration and
passes its pointer without accessing, allocating, copying, or striding
state objects. The larger state record remains unreconstructed. Its next
investigation is the reset and initialisation routines, the 24 slots with
152-byte strides beginning at offset 24, and the remaining trailing data.
The wrapper does not require a fabricated structure prefix or byte range.

Ghidra's two undefined globals now have their semantic handle identifiers
and unsigned halfword types. Interior bytes were checked for data and
labels before the changes. Stop and slot-release signatures now describe
their verified void results and pointer argument. Ghidra retains a generic
pointer for the unreconstructed state record. Final handle types and
signatures were read back, and the program saved. The initial read-only
script failed because `Data.isUndefined` is unavailable; the corrected
script checked the actual data type and extent before any metadata writes.

The default GCC probe emits 80 bytes and cannot cover the original 88-byte
routine. The boundary diagnostic also covers a section shorter than the
requested comparison; it does not establish an oversized function.
The existing `-fforce-addr` option produces the exact 88-byte match.
Strict matching verifies 212 routines and 9,776 bytes.

Native checks under undefined-behaviour sanitisation pass for 2,097,152
release submissions across every halfword state handle, equal and unequal
data handles, helper mutations, and null and non-null returned pointers.
Checks verify lookup-before-release-before-free ordering, reloaded handles,
both unconditional frees, unchanged state bytes, and preserved handle
values after the helper calls. Actual slot cleanup and resource allocation
remain untested.

### RSP lighting records and corrected gradient hypotheses

The 92-byte routine at `0x8004e420` initialises an RSP `Lights7` block.
The first eight bytes are ambient light; seven sixteen-byte records follow.
Each record has two RGB copies and a signed-byte direction vector. The
former grey interpretation of `0x49` was incorrect: the value is written
to all three direction components. The constant approximates a positive
unit diagonal in the signed-byte normal format.

Source now defines complete `Ambient_t`, `Light_t`, `Ambient`, `Light`, and
`Lights7` records from the [SDK light layout](https://ultra64.ca/files/documentation/online-manuals/man/n64man/gsp/gSPSetLights.html).
Explicit slot padding follows the RSP's four-byte RGB and direction slots.
The SDK alignment unions establish eight-byte ambient and sixteen-byte
directional extents, with eight-byte alignment. No unrecovered byte ranges
are needed. GCC and IDO assertions verify inner sizes, member offsets,
union extents, alignment, and the complete 120-byte light set.

Ghidra's incorrect gradient labels now identify
`InitializeSevenDirectionalLights` and `InitializePairedLightSets`.
`DualGradientEffect` is now `PairedLightingState`, with its two 120-byte
ranges replaced by typed light sets. Ambient interpolation proves that the
word at offset 240 is an ambient-plane cache index, rather than an enable
flag. Point-light selection proves the two per-buffer counts at offsets
248 and 252. Sizes and unrelated field annotations were preserved. False
gradient comments were replaced with the verified lighting behaviour.

The word at offset 244 remains unresolved. Its existing field identifier
is annotated as unverified in Ghidra. A zero constructor store and absent
direct reads do not establish padding. Source retains a genuine incomplete
paired-state declaration; the 72-byte paired initializer remains outside
matched source. The next investigation is embedded-object aliases and
indirect reads or copies of that word before defining the complete record.

Ghidra declarations were read back and saved. Reference capture still
verifies the pinned ROM and decompressed-image hashes, with all 1,166
function boundaries. Generated disassembly now uses the corrected labels.
Default GCC settings match all 92 bytes. Strict matching verifies 213
routines and 9,868 bytes. Native checks under undefined-behaviour
sanitisation pass for 8,704 guarded updates, covering all padding-byte
values, mixed initial data, adjacent light sets, exact colour and direction
writes, and repeated initialisation. Actual RSP lighting remains untested.

### Movable resource free-block statistics

Disassembly of heap initialisation, both allocators, handle release,
compaction, and permanent resource loading establishes the complete
eight-byte free-block header. Its unsigned byte count includes the header;
its next pointer links free extents in address order. Allocations reuse
header storage as payload. No placeholder fields or payload arrays are
required for the header type. N64 compiler assertions verify size,
alignment, and both member offsets.

`GetResourceHeapFreeSpaceStatistics` matches all 92 bytes with default GCC
settings. The first candidate differed in the order of two loads; reversing
the equivalent comparison operands reproduces the original order. A native
check passes 109,760 cases, including empty lists, unsigned overflow,
high-bit sizes, shared output pointers, outputs aliasing block-size fields,
and unchanged links. Ghidra had no recorded callers for this routine.
Instructions establish three unsigned output pointers and no return value.
The verified header, global pointer, and signature were read back and saved
in Ghidra. Strict matching verifies 214 routines and 9,960 bytes.

The earlier combat-sound wrapper remains pending. Its object members at
offsets 584 and 616 and the lifecycle helper's sentinel arguments require
further caller and layout evidence before accepting a complete source
declaration. Whole-game reconstruction and hardware execution remain
unfinished.

### Text code-unit range copying

`CopyTextCodeUnitRange` matches all 92 bytes with default GCC settings.
Instructions establish byte-sized start and end indices, a signed loop
index, and a final zero code unit. Empty and reversed ranges produce an
empty destination without reading the source. Copying proceeds forwards,
including propagation through overlapping source and destination ranges.
Ghidra had no recorded callers; its former zero-parameter signature now
specifies both code-unit pointers and both byte indices. The corrected
signature was read back and saved.

Native checks under undefined-behaviour sanitisation pass 426,112 cases.
Coverage includes every start/end pair in six source/destination placements,
exact whole-buffer writes, and null sources for every empty or reversed
range. Strict matching verifies 215 routines and 10,052 bytes. Hardware
execution and the remaining game routines remain unverified.

### SDK byte checksum and signed division

`__osSumcalc` matches all 92 bytes with default IDO settings. Its three
call sites in `__osPfsRWInode` and `__osBlockSum` verify a byte pointer,
signed byte count, and unsigned sixteen-bit result. Nonpositive counts
return zero without reading data. An initial cast-based candidate produced
88 bytes under IDO `-O1`; `-O0` produced 116 bytes, and `-O2` and `-O3`
produced 124 bytes. The explicit low-sixteen-bit mask reproduces the
original 32-bit reload and mask instructions under `-O1`.

Native checks under undefined-behaviour sanitisation pass 524,805 checksum
cases. Coverage includes every repeated byte value, random data, every
prefix length through 1,024 bytes, checksum wraparound, unchanged source
buffers, and null sources for nonpositive counts including `INT_MIN`.

`__ll_div` matches all 92 bytes in the existing IDO MIPS III arithmetic
unit. Ordinary signed division reproduces the compiler's zero-divisor and
minimum-value overflow traps and its two-register return. The caller at
`0x80093100` forwards two full-width operands and consumes both result
words. Existing Ghidra signatures for both SDK functions already agree
with disassembly. No metadata correction was required. Strict matching
verifies 217 routines and 10,236 bytes. Division traps were verified in
compiled instructions, not executed on N64 hardware.

The 92-byte menu selector remains pending. Ghidra's `MenuEntry` currently
comprises a wholly unrecovered 52-byte range. The selector reads the
terminator word at offset zero and modifies selection bit zero in the
halfword at offset 38. Next inspect entry construction, callbacks, and
rendering to recover every member before accepting array traversal with
the complete record type. No placeholder record was added to source.

### Complete menu-entry storage and selection

Nine menu tables, with 140 nonterminating entries and thirteen callback
targets, establish the 52-byte menu-entry layout. Construction, rendering,
input dispatch, choice cycling, sliders, text entry, and animated artwork
explain every storage range. The former 52-byte unknown array is replaced
by a callback, screen rectangle, typed widget unions, flags, animated
coordinates, and text-scroll position. Widget unions describe actual
overlapping interpretations instead of anonymous numeric parameters.

The final twelve bytes are stored data. Mode and track callbacks write
signed 16.16 X/Y coordinates at offsets 40 and 44. The animation helper
interpolates both coordinates, and artwork rendering converts both to
floating point. The word at offset 48 advances horizontal caption
scrolling; rendering reduces the counter modulo artwork width plus text
width. Zero initial values in the options-menu table did not establish
padding. Choice fading and text-entry scrolling also reuse the halfwords
at offsets 34 and 36. The artwork pointer target remains a genuine
incomplete declaration; the panel layout is still pending, and the new
source neither allocates nor accesses panel objects.

GCC and IDO layout assertions verify all fifteen offsets, union sizes,
record extent, and alignment. Ghidra's existing record identity and size
are preserved with typed members and corrected selection signatures.
The thirteen former zero-parameter callback signatures now describe the
common dispatcher ABI. Dispatchers pass a fifth zero argument, represented
as an unused context pointer. Ghidra members, callback signatures, and
argument storage were read back and saved.

`GetSelectedMenuEntryIndex` matches all 56 bytes and
`SelectMenuEntryByIndex` matches all 92 bytes with default GCC settings.
Pointer traversal and `-fforce-addr` probes produced a different load order;
an explicit initial test and do-loop produced 96 bytes. An ordinary indexed
loop reproduces the selector's original instructions without extra flags.
The selector does not validate a nonnegative index against the terminator.
The query returns the first selected index before the terminator, or minus
one when absent.

Native checks under undefined-behaviour sanitisation pass 70,144 cases.
Coverage includes every initial flag halfword, multiple prior selections,
empty lists, negative indices including `INT_MIN`, sentinel and later
indices within allocated storage, exact writes, and untouched widget data.
Strict matching verifies 219 routines and 10,384 bytes. Hardware execution
and full-game reconstruction remain unfinished.

### Screen focus selection

`FocusMenuScreen` matches all 96 bytes with the existing menu-unit flags.
The first matching descriptor determines the focused index. Absent
descriptors clear focus with `MENU_SCREEN_INDEX_NONE`, the original minus
five sentinel. Screen-stack flag updates and `GetFocusedMenuScreen`
confirm the inactive meaning. Null descriptors still participate in the
search; the function does not special-case null. All five recorded callers
use a single descriptor argument without consuming a result. Ghidra's
former zero-parameter declaration now specifies the verified pointer and
void return; the signature was read back and saved.

Native checks under undefined-behaviour sanitisation pass 27,744 cases.
Coverage includes empty stacks, absent and duplicate descriptors, null
descriptors, varied initial focus values, first-match selection, unchanged
screen-layer data, and focused-screen lookup after each update. Strict
matching verifies 220 routines and 10,480 bytes.

The earlier 96-byte bootstrap-start routine remains pending. Its thread
descriptor at `0x80162ef8` and stack end at `0x801569c0` require verified
storage extents before declaring startup objects. Source currently recovers
only an eight-byte thread prefix; a complete thread context and the stack's
lower bound remain to be established. Hardware startup remains untested.

### Font rendering cleanup

`EndFontRendering` matches all 96 bytes with default GCC settings. The
routine flushes queued glyphs, appends a pipe synchronisation command, and
restores perspective-correct texturing. Existing GBI macros express both
commands with verified hardware constants. The source reloads the display
list cursor after the flush call. Ghidra already had the correct cleanup
signature; the flush helper's former zero-parameter declaration now
specifies a display-list cursor pointer and void return. The corrected
signature was read back and saved.

Native checks under undefined-behaviour sanitisation pass 8,704 cases,
including relocated cursors, a null initial cursor replaced by the flush
helper, exact command words, call order, final advancement, and unchanged
adjacent packets. Strict matching verifies 221 routines and 10,576 bytes.
The flush helper remains unreconstructed; native checks use a controlled
replacement to verify cleanup around its call. Actual RDP execution
remains untested.

### Fixed-point matrix vector-transform wrapper

`guMtxXFML` matches all 96 bytes under IDO `-O2`. The routine converts a
fixed-point matrix into a local 4-by-4 float matrix and forwards three
scalar inputs and three output pointers to `guMtxXFMF`. All five recorded
call sites agree with the seven-argument ABI. Existing Ghidra signatures
for the wrapper and float transform already agree with instructions.

The initial IDO `-O1` candidate differed in argument-load scheduling.
Both `-O2` and `-O3` reproduce the complete function; the unit uses `-O2`
with the other recovered matrix helpers. Native checks under
undefined-behaviour sanitisation pass 6,144 cases with controlled helper
replacements. Coverage includes the complete temporary matrix, conversion
before transformation, unchanged source words, exact scalar bit patterns,
signed zeros, subnormals, infinities, NaNs, aliased output pointers, and
adjacent output guards. The two helper bodies remain unreconstructed;
native forwarding checks do not verify their matrix arithmetic. Strict
matching verifies 222 routines and 10,672 bytes. Hardware execution
remains untested.

### Pending physical-voice recycling

`RecyclePendingPhysicalVoices` matches all 96 bytes with the existing IDO
`-O2` settings for `voicequeue.c`. Each pending link is removed and inserted
immediately after the free-list sentinel. The pending head is reloaded
after each move. The original free-list order is preserved after the
reversed pending list. The audio-frame caller does not consume a return value;
Ghidra already had the correct pointer argument and void return.

Native checks using the recovered `alLink` and `alUnlink` implementations
pass 20,736 cases under undefined-behaviour sanitisation. Coverage includes
empty lists, varied pending/free counts, shuffled node addresses, repeated
calls, exact forward/backward links, unchanged allocated lists, unrelated
synthesizer fields, and adjacent guards.

The first layout fixture incorrectly expected an 80-byte synthesizer and
produced an IDO assertion warning. The existing source and Ghidra record
both describe 76 bytes. Explicit constants extracted from GCC and IDO
objects verify the 76-byte extent, eight-byte links, and list offsets 4,
12, and 20. Corrected assertions compile without warnings. Ghidra's
one-byte alignments were corrected to four bytes, and `lameVoices` now
identifies `pendingVoices`. All 50 snapshotted types retain their sizes,
field offsets, and unrelated annotations. Metadata was read back and saved.
Strict matching verifies 223 routines and 10,768 bytes. Actual audio
playback remains untested.

### Remaining 96-byte arithmetic candidates

`__ull_divremi` remains outside matched source. Instructions sign-extend
the sixteen-bit stack divisor before unsigned 64-bit division and
remainder. Native checks against Python integer arithmetic pass 1,376,235
submissions across all 65,535 nonzero signed divisors, boundary dividends,
and shared output pointers. The natural IDO `-O1` candidate produces 88
bytes rather than 96; strict matching rejects a comparison across the next
function. Explicit conversions do not resolve the two missing register
moves. IDO `-O0` produces 96 different bytes; `-O2` and `-O3` produce 60.
The candidate, fixture, and logs remain in `.wiswa-ci/`. Next compare a
compatible alternate compiler release and original arithmetic-unit layout.
Zero-divisor traps were not executed in native checks.

`CalculateCrossProduct3` also remains outside matched source. The GCC
candidate is 96 bytes with matching double-precision arithmetic, but
output-pointer loads and register allocation differ. Temporary
results, an unused pointer-return hypothesis, normal optimisation levels,
address forcing, and instruction-scheduling probes did not match. IDO
candidates also differ. Next compare compiler and scheduler versions with
the neighbouring double-vector helpers.

Seven call sites and the callee establish six double inputs and three
double-output pointers. The verified declaration is now in `vector.h`.
Ghidra's zero-parameter declaration was corrected. Automatic parameter
placement incorrectly assigned the third double to a general register;
the attempted update was rolled back. Explicit storage now specifies
`f12`, `f14`, four eight-byte stack arguments from offset 16, and three
four-byte output pointers from offset 48. All nine locations were read back
and saved. A follow-up storage audit confirms the existing matrix-transform
signatures also use the correct general registers and stack offsets.

The intervening scene-list update still needs the common scene-object
record recovered. The root allocation is 40 bytes; the current source has
only a sixteen-byte list prefix. The update callback receives the current
and previous nodes, and rendering also accesses the unrecovered header.
The animation reset needs the complete state and 24-slot payload layout
before source allocation or stride operations. Both routines remain
pending until their types are verified. Accepted coverage remains
223 routines and 10,768 bytes; whole-game reconstruction remains unfinished.

## Canonical formatter identity

The variadic wrapper at `0x800920a4` is `sprintf`. Its C definition,
declaration, matching manifest, and saved Ghidra function now use the canonical
identifier instead of `FormatStringToBuffer`. The destination type is `char *`;
C retains the constant format argument. Ghidra rejected `const char *` in its
prototype parser, then accepted the equivalent storage with a `char *` format
argument. Both fixed arguments and the variadic signature were read back.
Reconstruction rules now require exact verified canonical function identifiers
throughout source and Ghidra.

Reference capture and assembly splitting were refreshed against the pinned ROM
and RAM hashes. Strict comparison still verifies all 88 bytes of `sprintf`
and 223 routines totalling 10,768 bytes. The renamed wrapper passed 379,083
sanitised native submissions with mixed variadic arguments, negative helper
results, terminating NUL checks, and surrounding storage guards. The formatter
core was a controlled replacement in the native fixture; its full formatting
behaviour remains unreconstructed. Host compilation also passed.

The adjacent byte-copy and string routines have descriptive aliases consistent
with `memcpy`, `strlen`, and `strchr`. Canonical interface recovery for those
routines, the output callback, and the formatter core remains pending. Further
SDK identities require verification rather than replacement by guessed names.

## Canonical memory and string interfaces

Instruction reads confirm `memcpy` at `0x80092100`, `strlen` at `0x8009212c`,
and `strchr` at `0x80092154`. Their definitions, declarations, matching manifest,
copy callback caller, and saved Ghidra metadata now use canonical identifiers.
`memcpy` uses `void *`, `const void *`, and `size_t`; `strlen` returns `size_t`.
Both types retain their original four-byte N64 representation. Host compilation
also accepts the standard declarations alongside `<string.h>`.

The IDO installer now downloads and verifies `stddef.h` from the same pinned SGI
header revision as `stdarg.h` and `sgidefs.h`. Installer execution verified all
four downloaded checksums and installed the header. CMake tracks the header as
an IDO object dependency. A first comparison used the old function inventory and
failed at `memcpy`; refreshed reference capture resolved the inventory mismatch.
The subsequent strict comparison verifies 223 routines and 10,768 bytes.

A sanitised native fixture passed 12,800,272 checks through function pointers
with compiler built-ins disabled. String tests cover lengths zero through 64,
all byte values, terminating NUL searches, first-match ordering, and search
arguments outside the byte range. Copy tests cover lengths zero through 256,
sixteen alignments, destination guards, source preservation, and return pointers.
Formatting, QA, and host compilation passed. Other SDK aliases remain pending
until their canonical identities are established.

## Complete thread context and bootstrap wrapper

`StartBootstrapThread` at `0x8004dc8c` now matches all 96 original bytes.
It initialises the OS, creates thread ID 1 with priority 10 and the
`BootstrapGameThreads` entry point, then starts the same descriptor. The null
entry argument and stack-end address `0x801569c0` follow the wrapper instructions.
Its caller at `0x8004b970` supplies no arguments and ignores the return value.
The stack-end symbol is an external boundary marker; source does
not allocate a stack or assume its lower bound. The existing BSS descriptor at
`0x80162ef8` also remains externally allocated.

The [SDK thread header](https://jrra.zone/n64/doc/header/os_thread.htm) supplies
the canonical context types and thread interface. XG1 exception save/restore
instructions at `0x8007e6b0` and `0x8007ee24`, the yield path at `0x8007eccc`,
and `osCreateThread` verify the register offsets. `OSThread` is 432 bytes with
eight-byte alignment; its context starts at offset 32 and spans 400 bytes.
All integer register slots, interrupt registers, and sixteen floating-point
register pairs now have real fields instead of an incomplete prefix. Both
GCC and IDO object data verified 67 size, alignment, and offset values.

Ghidra previously had a profiling pointer at offset 28 and a 400-byte context
array. The SDK header omits the pointer, and twelve XG1 kernel instruction
ranges do not access the alleged field. Natural context alignment accounts
for the four-byte gap. Ghidra now has the complete context, register-pair
union, and correctly typed queue links. All 53 context offsets were read back;
18 dependent datatype layouts and their annotations were preserved.

The queue sentinel at `0x8009a5f8` is only eight bytes. Captured words are a null
link and priority -1, immediately followed by separate run and active queue
globals. A separate `OSThreadQueueTail` type preserves its real extent;
message-queue initialisation converts its address to a thread-link pointer.
Ghidra also uses the eight-byte sentinel type. The thread creation callback
type was corrected from `void *` to a function pointer without changing any
argument storage. Prototype-parser limitations required the callback type to
be applied through the Ghidra datatype API. Corrections were read back and saved.

A sanitised bootstrap fixture passed 256 initial memory patterns, checking
call order, all six creation arguments, descriptor identity, and helper writes.
The existing message-queue fixture also passed with the sentinel type. Its
initial native link needed unrelated controller-pak symbols; function-section
garbage collection selected the fixture's actual queue and release paths.
These fixtures use controlled OS replacements and do not execute scheduling
on hardware. Strict comparison verifies 224 routines and 10,864 bytes; whole-game
reconstruction remains unfinished.

## Menu close requests

`RequestMenuScreenClose` at `0x8005e690` matches all 100 bytes with the existing
menu compilation options. Every matching descriptor receives the close-request
flag and a three-frame countdown. The traversal processes duplicate matches
and null descriptors. A repeated request restarts the countdown and preserves
other flags. `AdvanceMenuScreenCloseCountdowns` at `0x8005f0a4` verifies mask 4
and the countdown field; the source uses symbolic constants for both values.
All five callers pass a descriptor and ignore the return value. Ghidra's former
zero-argument signature was corrected to `void RequestMenuScreenClose(void *)`
and saved.

The sanitised native fixture passed 854,016 guarded requests across empty and
populated lists, duplicate and null descriptors, every low sixteen-bit flag
combination, each 32-bit flag position, and restarted countdowns. Matching
descriptors receive exactly the verified changes; other rows and list length
remain intact. Host compilation passed. Strict comparison verifies 225 routines
and 10,964 bytes.

The 100-byte `ramMain` routine explicitly installs a stack pointer, includes
two zero-length clearing loops, and terminates with a `break` instruction after
the loader call. An idiomatic C match remains unresolved; inline assembly is
not an accepted substitute. `PlayRacerSpatialSound` at `0x8005a63c` still needs
the racer fields at offsets `0x604` and `0x6c4` established in the larger record.
Its fixed-point sound scale is `0x10000`, and positions and velocities pass
through to the verified spatial helper. The serial relay's controller-read
request discriminator is 24, initialised at `0x8004e00c` and submitted through
the serial queue by the race loop. Its message-header interface is the next
investigation.

## Serial event relay and original epilogue

`RunSerialEventRelayThread` at `0x8004ddfc` now matches 124 bytes. Ghidra's
former 100-byte boundary omitted an unreachable six-instruction epilogue at
`0x8004de60`. The epilogue restores `ra`, `s1`, `s0`, and the stack before
returning, including its delay slot. The next function starts at `0x8004de78`.
A separate link against the captured image verified every compiled byte through
that boundary before Ghidra was extended. The verifier was not changed.
Reference capture and splitting were refreshed against the pinned hashes;
the strict comparison now includes the original epilogue.

The relay waits on the serial queue with blocking receives. Message type 24
starts a controller read using the same queue; all other message pointers pass
unchanged to the main game event queue with nonblocking sends. Initialisation
at `0x8004e00c` and the race-loop submission at `0x80053d9c` establish the
controller-read discriminator. The
[SDK controller reference](https://jrra.zone/n64/doc/n64man/os/osContStartReadData.htm)
confirms the controller API and queue argument. Return codes from receive,
read initiation, and send are ignored by the original routine.

`GameEventMessageHeader` describes only the common four-byte discriminator.
Payload records remain independent; the relay does not allocate, copy, or stride
using the header. The two 24-byte queues and their creation sites are verified.
GCC object data confirms the header size, field offset, and complete queue layout.
Ghidra now has the header, queue globals, corrected thread signature, and the
controller API signature. Queue alignment was corrected to four bytes while
preserving all 15 affected datatype layouts and annotations. Changes were saved.

A sanitised native fixture processed 262,144 events, including 32,769 controller
reads and 229,375 forwards. Tests cover every low sixteen-bit discriminator,
32-bit bit positions, integer boundaries, repeated requests, negative read and
send results, and failed receives retaining the previous message. Queue and
payload guards are checked between every event. Native OS replacements use a
bounded test stream; serial hardware and actual scheduling remain untested.
Host compilation passed. Strict comparison verifies 226 routines and 11,088
bytes; whole-game reconstruction remains unfinished.

## Stopped sound playback requests

`alSndpPlay` at `0x80084d70` matches all 100 bytes with IDO `-O2`.
The current sound's playback state must equal `AL_STOPPED` before an immediate
play event is submitted. The event has type zero and refers to the selected
48-byte sound-state record. Existing source types describe the complete sound
state, player, event, and queue. The new event discriminator has a symbolic
identifier alongside the recovered stop and control event constants.

The first cached-array candidate differed in the operand order of one address
addition. Removing the cached array produced a larger unmatched function.
Declaration and early-return forms did not resolve the difference. Ordinary
typed pointer arithmetic on the cached array matches every byte without new
compiler options, artificial casts, or register-specific source.

Ghidra's function signature already had one player pointer and a void return.
Its descriptor type used the alias `ALSoundPlayer`; the
[SDK audio-library table](https://jrra.zone/n64/doc/pro-man/pro29/29-03.htm)
confirms canonical `ALSndPlayer`. Ghidra now uses the canonical type, preserving
its identity, 84-byte extent, four-byte alignment, fields, and annotations.
An initial rename audit compared generated pointer descriptions and rolled back
the rename. Comparing pointer target identities verified both affected layouts;
the canonical signature was read back and saved.

A sanitised native fixture passed 476 guarded calls across seven valid array
positions, every playback-state bit, zero and all-ones states, and helper
mutations of the current selection and event queue. Only stopped sounds submit
an event. The fixture verifies queue identity, event type, state pointer, zero
delay, surrounding guards, and unrelated fields. Event scheduling uses a
controlled replacement; audio hardware remains untested. Host compilation
passed. Strict comparison verifies 227 routines and 11,188 bytes; whole-game
reconstruction remains unfinished.
