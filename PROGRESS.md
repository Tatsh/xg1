# Progress

The USA release is reconstructed from disassembly with GCC 2.7.2, IDO 5.3, and
GNU assembler 2.9.5.
A green routine matches every original byte after linking all references to verified
addresses. Relocations and register differences are never masked. Routines without
exact matches contribute zero verified bytes.

Implemented functions include exact matches and partial C drafts listed in
`.wiswa-ci/drafts.json`. Drafts remain unfinished and contribute only to implementation
counts, never exact-match totals or verified code bytes.

Counts cover the current function inventory, including SDK routines. The inventory does
not prove that every routine in the ROM has been identified. Matching code bytes count
complete matched routines against the total length of inventoried routines.

Regenerate with the XG1 Ghidra program open on port 8089. The script runs the complete
byte matcher before reading current signatures and reference counts. Decompiler output
is never requested.

```shell
.sbclaude-venv/bin/python .wiswa-ci/progress/progress.py
```

## All releases

| Release         | Compiler                           | Implemented functions | Matching functions   | C drafts | Not implemented | Matching code bytes      |
| --------------- | ---------------------------------- | --------------------- | -------------------- | -------- | --------------- | ------------------------ |
| Nintendo 64 USA | GCC 2.7.2 / IDO 5.3 / GNU as 2.9.5 | 1,165/1,165 (100.00%) | 1,000/1,165 (85.84%) | 165      | 0               | 352,552/688,804 (51.18%) |

## Nintendo 64

| Measure                        | Count                 |
| ------------------------------ | --------------------- |
| Functions in the USA inventory | 1,165                 |
| Implemented functions          | 1,165/1,165 (100.00%) |
| Matching functions             | 1,000/1,165 (85.84%)  |
| Partial C drafts               | 165                   |
| Not implemented                | 0                     |

### By component

Components below follow source locations. Unimplemented routines are not assigned
a component from provisional function identifiers.

| Component         | Implemented functions | Matching functions | Matching code bytes |
| ----------------- | --------------------- | ------------------ | ------------------- |
| Shared game code  | 54                    | 54                 | 12,368              |
| N64 game/platform | 606                   | 606                | 260,920             |
| SDK (shared)      | 26                    | 26                 | 4,380               |
| SDK (N64)         | 314                   | 314                | 74,884              |
| Partial C drafts  | 165                   | 0                  | 0                   |

## Parts

Each part lists routines in a 64 KiB USA address block.

| Part                                                | Address range                | Implemented functions | Matching functions | Matching code bytes    |
| --------------------------------------------------- | ---------------------------- | --------------------- | ------------------ | ---------------------- |
| [n64-usa-80040000.md](progress/n64-usa-80040000.md) | `0x80040000` to `0x80050000` | 45/45 (100.00%)       | 42/45 (93.33%)     | 8,548/19,340 (44.20%)  |
| [n64-usa-80050000.md](progress/n64-usa-80050000.md) | `0x80050000` to `0x80060000` | 135/135 (100.00%)     | 117/135 (86.67%)   | 33,464/59,492 (56.25%) |
| [n64-usa-80060000.md](progress/n64-usa-80060000.md) | `0x80060000` to `0x80070000` | 116/116 (100.00%)     | 100/116 (86.21%)   | 35,676/65,812 (54.21%) |
| [n64-usa-80070000.md](progress/n64-usa-80070000.md) | `0x80070000` to `0x80080000` | 161/161 (100.00%)     | 155/161 (96.27%)   | 36,816/41,140 (89.49%) |
| [n64-usa-80080000.md](progress/n64-usa-80080000.md) | `0x80080000` to `0x80090000` | 235/235 (100.00%)     | 223/235 (94.89%)   | 50,692/65,184 (77.77%) |
| [n64-usa-80090000.md](progress/n64-usa-80090000.md) | `0x80090000` to `0x800a0000` | 54/54 (100.00%)       | 52/54 (96.30%)     | 16,796/19,568 (85.83%) |
| [n64-usa-800a0000.md](progress/n64-usa-800a0000.md) | `0x800a0000` to `0x800b0000` | 45/45 (100.00%)       | 29/45 (64.44%)     | 14,448/66,412 (21.76%) |
| [n64-usa-800b0000.md](progress/n64-usa-800b0000.md) | `0x800b0000` to `0x800c0000` | 71/71 (100.00%)       | 51/71 (71.83%)     | 32,668/65,940 (49.54%) |
| [n64-usa-800c0000.md](progress/n64-usa-800c0000.md) | `0x800c0000` to `0x800d0000` | 26/26 (100.00%)       | 15/26 (57.69%)     | 8,004/68,456 (11.69%)  |
| [n64-usa-800d0000.md](progress/n64-usa-800d0000.md) | `0x800d0000` to `0x800e0000` | 64/64 (100.00%)       | 42/64 (65.62%)     | 25,744/61,796 (41.66%) |
| [n64-usa-800e0000.md](progress/n64-usa-800e0000.md) | `0x800e0000` to `0x800f0000` | 51/51 (100.00%)       | 37/51 (72.55%)     | 30,256/64,652 (46.80%) |
| [n64-usa-800f0000.md](progress/n64-usa-800f0000.md) | `0x800f0000` to `0x80100000` | 112/112 (100.00%)     | 91/112 (81.25%)    | 38,768/66,580 (58.23%) |
| [n64-usa-80100000.md](progress/n64-usa-80100000.md) | `0x80100000` to `0x80110000` | 50/50 (100.00%)       | 46/50 (92.00%)     | 20,672/24,432 (84.61%) |
