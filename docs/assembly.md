# Assembly audit

The checked-in N64 build uses fifteen assembly source files and two inline breakpoint macros. The
purpose of each use is recorded here so ordinary game and SDK logic stays in C. This audit covers
source under `src/`; generated disassembly under `.wiswa-ci/` is reference material, not build input.

| Source                                  | Reason to retain assembly                                                                                                                                                                                                                                                                                                                                                                                                                                                                  |
| --------------------------------------- | ------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------ |
| `src/n64/startgame.s`                   | `StartGameRuntime` replaces the inherited stack pointer before it can call C, then traps if the bootstrap returns. Its zero-fill loops are ordinary logic, but they share this original entry sequence.                                                                                                                                                                                                                                                                                    |
| `src/n64/libultra/os/probetlb.s`        | `__osProbeTLB` reads and writes CP0 registers and executes `tlbp` and `tlbr` with explicit hazard delays. C has no standard expression for these instructions.                                                                                                                                                                                                                                                                                                                             |
| `src/n64/libultra/os/invaldcache.s`     | `osInvalDCache` executes R4300 cache operations, including writeback of partial boundary lines. C cannot express the `cache` instructions.                                                                                                                                                                                                                                                                                                                                                 |
| `src/n64/libultra/os/invalicache.s`     | `osInvalICache` executes R4300 instruction-cache invalidation for individual or indexed lines. C cannot express the `cache` instructions.                                                                                                                                                                                                                                                                                                                                                  |
| `src/n64/libultra/os/writebackdcache.s` | `osWritebackDCache` executes R4300 data-cache writeback for individual or indexed lines. C cannot express the `cache` instructions.                                                                                                                                                                                                                                                                                                                                                        |
| `src/n64/libultra/os/setintmask.s`      | `osSetIntMask` reads and writes CP0 Status and accesses the RCP interrupt-mask register with an exact hardware hazard sequence. The XG1 ROM comparison verifies all 160 bytes.                                                                                                                                                                                                                                                                                                             |
| `src/n64/monitorexception.s`            | The monitor entry saves and restores interrupted CPU and FPU state, switches stacks, and returns with `eret`. `RestoreOriginalExceptionVectors` copies words and calls cache helpers, but the exception handler branches to labels after its body and enters the restoration path before establishing a normal C call context. Extracting only that helper would change the handler's control flow.                                                                                        |
| `src/n64/libultra/os/exceptasm.s`       | The SDK exception entry, message dispatch, yield, and thread dispatch use CP0, saved registers, and exception return. `send_mesg` uses the handler's private register convention. `__osCleanupThread` is an eight-byte thread-return trampoline with no normal C return path. The queue helpers are ordinary C-expressible logic, but sit inside this original linked exception unit: removing them shifts the handler's internal jump-table targets and breaks its exact byte comparison. |
| `src/n64/breakpoint.h`                  | The two macros emit MIPS `break` instructions at specific monitor codes; the host equivalents raise a trap signal.                                                                                                                                                                                                                                                                                                                                                                         |

`src/n64/rammain.s` is the cartridge bootstrap entry. It installs a stack pointer before calling
the C unpacker; the original zero-fill ranges are empty in this ROM, and the entry traps if the
unpacker returns.

`src/n64/libultra/os/maptlbrdb.s` writes CP0 TLB registers and executes `tlbwi` with the original
hazard spacing. C has no standard operation for those instructions.

`src/n64/bootcache.s` and `src/n64/libultra/os/writebackdcacheall.s` are distinct copies of the
full data-cache writeback loop. Both use the R4300 `cache` instruction. The boot copy runs before
the unpacked SDK image is available, so it cannot call that later copy.

`src/n64/libultra/os/disableint.s` and `src/n64/libultra/os/restoreint.s` read and write CP0 Status
with the original interrupt hazard spacing. `src/n64/monitorcache.s` contains the monitor's two
indexed cache-flush loops. These operations have no ordinary C equivalents; all four functions
match their XG1 ROM bytes.

The queue-helper exception is a layout constraint, not proof that their algorithms require assembly.
A GCC 2.7.2 C probe for `__osPopThread` emits the same four instructions except for one temporary
register. An IDO 5.3 `-O1` probe for `__osEnqueueThread` emits a longer stack-based implementation.
Removing both helpers from `exceptasm.s` made the matching tool report a `.rodata` jump-table
address mismatch at byte `+0x3`. A future C extraction must preserve and verify the exception
unit's linked layout and dispatch targets, as well as compile the queue logic. Probe sources and
command output are in `.wiswa-ci/assembly-audit-20261115.md` and
`.wiswa-ci/assembly-audit-match.log`.

The unused `asm/us/` placeholder directory was removed. The N64 CMake preset currently builds
static libraries, not a runnable ROM; this audit does not establish runtime correctness.
