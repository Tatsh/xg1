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
| Nintendo 64 USA | GCC 2.7.2 / IDO 5.3 / GNU as 2.9.5 | 1,165/1,165 (100.00%) | 1,100/1,165 (94.42%) | 65       | 0               | 466,148/688,848 (67.67%) |

## Nintendo 64

| Measure                        | Count                 |
| ------------------------------ | --------------------- |
| Functions in the USA inventory | 1,165                 |
| Implemented functions          | 1,165/1,165 (100.00%) |
| Matching functions             | 1,100/1,165 (94.42%)  |
| Partial C drafts               | 65                    |
| Not implemented                | 0                     |

### By component

Components below follow source locations. Unimplemented routines are not assigned
a component from provisional function identifiers.

| Component         | Implemented functions | Matching functions | Matching code bytes |
| ----------------- | --------------------- | ------------------ | ------------------- |
| Shared game code  | 56                    | 56                 | 13,468              |
| N64 game/platform | 695                   | 695                | 364,256             |
| SDK (shared)      | 27                    | 27                 | 4,828               |
| SDK (N64)         | 322                   | 322                | 83,596              |
| Partial C drafts  | 65                    | 0                  | 0                   |

## Parts

Each part lists routines in a 64 KiB USA address block.

| Part                                                | Address range                | Implemented functions | Matching functions | Matching code bytes     |
| --------------------------------------------------- | ---------------------------- | --------------------- | ------------------ | ----------------------- |
| [n64-usa-80040000.md](progress/n64-usa-80040000.md) | `0x80040000` to `0x80050000` | 45/45 (100.00%)       | 43/45 (95.56%)     | 9,468/19,340 (48.96%)   |
| [n64-usa-80050000.md](progress/n64-usa-80050000.md) | `0x80050000` to `0x80060000` | 135/135 (100.00%)     | 127/135 (94.07%)   | 40,556/59,492 (68.17%)  |
| [n64-usa-80060000.md](progress/n64-usa-80060000.md) | `0x80060000` to `0x80070000` | 116/116 (100.00%)     | 111/116 (95.69%)   | 47,920/65,812 (72.81%)  |
| [n64-usa-80070000.md](progress/n64-usa-80070000.md) | `0x80070000` to `0x80080000` | 161/161 (100.00%)     | 161/161 (100.00%)  | 41,140/41,140 (100.00%) |
| [n64-usa-80080000.md](progress/n64-usa-80080000.md) | `0x80080000` to `0x80090000` | 235/235 (100.00%)     | 229/235 (97.45%)   | 57,644/65,228 (88.37%)  |
| [n64-usa-80090000.md](progress/n64-usa-80090000.md) | `0x80090000` to `0x800a0000` | 54/54 (100.00%)       | 54/54 (100.00%)    | 19,568/19,568 (100.00%) |
| [n64-usa-800a0000.md](progress/n64-usa-800a0000.md) | `0x800a0000` to `0x800b0000` | 45/45 (100.00%)       | 36/45 (80.00%)     | 20,436/66,412 (30.77%)  |
| [n64-usa-800b0000.md](progress/n64-usa-800b0000.md) | `0x800b0000` to `0x800c0000` | 71/71 (100.00%)       | 62/71 (87.32%)     | 47,536/65,940 (72.09%)  |
| [n64-usa-800c0000.md](progress/n64-usa-800c0000.md) | `0x800c0000` to `0x800d0000` | 26/26 (100.00%)       | 21/26 (80.77%)     | 16,692/68,456 (24.38%)  |
| [n64-usa-800d0000.md](progress/n64-usa-800d0000.md) | `0x800d0000` to `0x800e0000` | 64/64 (100.00%)       | 58/64 (90.62%)     | 49,420/61,796 (79.97%)  |
| [n64-usa-800e0000.md](progress/n64-usa-800e0000.md) | `0x800e0000` to `0x800f0000` | 51/51 (100.00%)       | 44/51 (86.27%)     | 38,556/64,652 (59.64%)  |
| [n64-usa-800f0000.md](progress/n64-usa-800f0000.md) | `0x800f0000` to `0x80100000` | 112/112 (100.00%)     | 105/112 (93.75%)   | 53,816/66,580 (80.83%)  |
| [n64-usa-80100000.md](progress/n64-usa-80100000.md) | `0x80100000` to `0x80110000` | 50/50 (100.00%)       | 49/50 (98.00%)     | 23,396/24,432 (95.76%)  |
