# Progress

The USA release is reconstructed from disassembly with GCC 2.7.2, IDO 5.3, and
GNU assembler 2.9.5.
A green routine matches every original byte after linking all references to verified
addresses. Relocations and register differences are never masked. Routines without
exact matches contribute zero verified bytes.

Implemented functions include exact matches and partial C drafts listed in
`tools/drafts.json`. Drafts remain unfinished and contribute only to implementation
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

| Release         | Compiler                           | Implemented functions | Matching functions | C drafts | Not implemented | Matching code bytes      |
| --------------- | ---------------------------------- | --------------------- | ------------------ | -------- | --------------- | ------------------------ |
| Nintendo 64 USA | GCC 2.7.2 / IDO 5.3 / GNU as 2.9.5 | 1,079/1,167 (92.46%)  | 668/1,167 (57.24%) | 411      | 88              | 178,324/688,844 (25.89%) |

## Nintendo 64

| Measure                        | Count                |
| ------------------------------ | -------------------- |
| Functions in the USA inventory | 1,167                |
| Implemented functions          | 1,079/1,167 (92.46%) |
| Matching functions             | 668/1,167 (57.24%)   |
| Partial C drafts               | 411                  |
| Not implemented                | 88                   |

### By component

Components below follow source locations. Unimplemented routines are not assigned
a component from provisional function identifiers.

| Component         | Implemented functions | Matching functions | Matching code bytes |
| ----------------- | --------------------- | ------------------ | ------------------- |
| Shared game code  | 38                    | 38                 | 6,596               |
| N64 game/platform | 368                   | 368                | 110,708             |
| SDK (shared)      | 24                    | 24                 | 3,592               |
| SDK (N64)         | 238                   | 238                | 57,428              |
| Partial C drafts  | 411                   | 0                  | 0                   |

## Parts

Each part lists routines in a 64 KiB USA address block.

| Part                                                | Address range                | Implemented functions | Matching functions | Matching code bytes    |
| --------------------------------------------------- | ---------------------------- | --------------------- | ------------------ | ---------------------- |
| [n64-usa-80040000.md](progress/n64-usa-80040000.md) | `0x80040000` to `0x80050000` | 36/45 (80.00%)        | 23/45 (51.11%)     | 3,636/19,340 (18.80%)  |
| [n64-usa-80050000.md](progress/n64-usa-80050000.md) | `0x80050000` to `0x80060000` | 128/135 (94.81%)      | 76/135 (56.30%)    | 17,972/59,492 (30.21%) |
| [n64-usa-80060000.md](progress/n64-usa-80060000.md) | `0x80060000` to `0x80070000` | 114/116 (98.28%)      | 71/116 (61.21%)    | 13,072/65,812 (19.86%) |
| [n64-usa-80070000.md](progress/n64-usa-80070000.md) | `0x80070000` to `0x80080000` | 137/163 (84.05%)      | 111/163 (68.10%)   | 25,052/41,180 (60.84%) |
| [n64-usa-80080000.md](progress/n64-usa-80080000.md) | `0x80080000` to `0x80090000` | 221/235 (94.04%)      | 173/235 (73.62%)   | 40,596/65,184 (62.28%) |
| [n64-usa-80090000.md](progress/n64-usa-80090000.md) | `0x80090000` to `0x800a0000` | 49/54 (90.74%)        | 40/54 (74.07%)     | 8,772/19,568 (44.83%)  |
| [n64-usa-800a0000.md](progress/n64-usa-800a0000.md) | `0x800a0000` to `0x800b0000` | 37/45 (82.22%)        | 13/45 (28.89%)     | 6,436/66,412 (9.69%)   |
| [n64-usa-800b0000.md](progress/n64-usa-800b0000.md) | `0x800b0000` to `0x800c0000` | 65/71 (91.55%)        | 26/71 (36.62%)     | 13,980/65,940 (21.20%) |
| [n64-usa-800c0000.md](progress/n64-usa-800c0000.md) | `0x800c0000` to `0x800d0000` | 26/26 (100.00%)       | 13/26 (50.00%)     | 5,536/68,456 (8.09%)   |
| [n64-usa-800d0000.md](progress/n64-usa-800d0000.md) | `0x800d0000` to `0x800e0000` | 62/64 (96.88%)        | 24/64 (37.50%)     | 9,400/61,796 (15.21%)  |
| [n64-usa-800e0000.md](progress/n64-usa-800e0000.md) | `0x800e0000` to `0x800f0000` | 50/51 (98.04%)        | 20/51 (39.22%)     | 5,224/64,652 (8.08%)   |
| [n64-usa-800f0000.md](progress/n64-usa-800f0000.md) | `0x800f0000` to `0x80100000` | 106/112 (94.64%)      | 56/112 (50.00%)    | 20,456/66,580 (30.72%) |
| [n64-usa-80100000.md](progress/n64-usa-80100000.md) | `0x80100000` to `0x80110000` | 48/50 (96.00%)        | 22/50 (44.00%)     | 8,192/24,432 (33.53%)  |
