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
| Nintendo 64 USA | GCC 2.7.2 / IDO 5.3 / GNU as 2.9.5 | 1,112/1,167 (95.29%)  | 699/1,167 (59.90%) | 413      | 55              | 180,900/688,844 (26.26%) |

## Nintendo 64

| Measure                        | Count                |
| ------------------------------ | -------------------- |
| Functions in the USA inventory | 1,167                |
| Implemented functions          | 1,112/1,167 (95.29%) |
| Matching functions             | 699/1,167 (59.90%)   |
| Partial C drafts               | 413                  |
| Not implemented                | 55                   |

### By component

Components below follow source locations. Unimplemented routines are not assigned
a component from provisional function identifiers.

| Component         | Implemented functions | Matching functions | Matching code bytes |
| ----------------- | --------------------- | ------------------ | ------------------- |
| Shared game code  | 39                    | 39                 | 6,692               |
| N64 game/platform | 390                   | 390                | 112,524             |
| SDK (shared)      | 24                    | 24                 | 3,616               |
| SDK (N64)         | 246                   | 246                | 58,068              |
| Partial C drafts  | 413                   | 0                  | 0                   |

## Parts

Each part lists routines in a 64 KiB USA address block.

| Part                                                | Address range                | Implemented functions | Matching functions | Matching code bytes    |
| --------------------------------------------------- | ---------------------------- | --------------------- | ------------------ | ---------------------- |
| [n64-usa-80040000.md](progress/n64-usa-80040000.md) | `0x80040000` to `0x80050000` | 38/45 (84.44%)        | 25/45 (55.56%)     | 3,780/19,340 (19.54%)  |
| [n64-usa-80050000.md](progress/n64-usa-80050000.md) | `0x80050000` to `0x80060000` | 133/135 (98.52%)      | 81/135 (60.00%)    | 18,368/59,492 (30.87%) |
| [n64-usa-80060000.md](progress/n64-usa-80060000.md) | `0x80060000` to `0x80070000` | 115/116 (99.14%)      | 72/116 (62.07%)    | 13,156/65,812 (19.99%) |
| [n64-usa-80070000.md](progress/n64-usa-80070000.md) | `0x80070000` to `0x80080000` | 139/163 (85.28%)      | 113/163 (69.33%)   | 25,248/41,180 (61.31%) |
| [n64-usa-80080000.md](progress/n64-usa-80080000.md) | `0x80080000` to `0x80090000` | 225/235 (95.74%)      | 176/235 (74.89%)   | 40,848/65,184 (62.67%) |
| [n64-usa-80090000.md](progress/n64-usa-80090000.md) | `0x80090000` to `0x800a0000` | 53/54 (98.15%)        | 44/54 (81.48%)     | 9,100/19,568 (46.50%)  |
| [n64-usa-800a0000.md](progress/n64-usa-800a0000.md) | `0x800a0000` to `0x800b0000` | 39/45 (86.67%)        | 15/45 (33.33%)     | 6,580/66,412 (9.91%)   |
| [n64-usa-800b0000.md](progress/n64-usa-800b0000.md) | `0x800b0000` to `0x800c0000` | 69/71 (97.18%)        | 30/71 (42.25%)     | 14,372/65,940 (21.80%) |
| [n64-usa-800c0000.md](progress/n64-usa-800c0000.md) | `0x800c0000` to `0x800d0000` | 26/26 (100.00%)       | 13/26 (50.00%)     | 5,536/68,456 (8.09%)   |
| [n64-usa-800d0000.md](progress/n64-usa-800d0000.md) | `0x800d0000` to `0x800e0000` | 64/64 (100.00%)       | 26/64 (40.62%)     | 9,568/61,796 (15.48%)  |
| [n64-usa-800e0000.md](progress/n64-usa-800e0000.md) | `0x800e0000` to `0x800f0000` | 51/51 (100.00%)       | 21/51 (41.18%)     | 5,296/64,652 (8.19%)   |
| [n64-usa-800f0000.md](progress/n64-usa-800f0000.md) | `0x800f0000` to `0x80100000` | 110/112 (98.21%)      | 59/112 (52.68%)    | 20,704/66,580 (31.10%) |
| [n64-usa-80100000.md](progress/n64-usa-80100000.md) | `0x80100000` to `0x80110000` | 50/50 (100.00%)       | 24/50 (48.00%)     | 8,344/24,432 (34.15%)  |
