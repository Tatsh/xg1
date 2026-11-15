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
| Nintendo 64 USA | GCC 2.7.2 / IDO 5.3 / GNU as 2.9.5 | 1,057/1,167 (90.57%)  | 652/1,167 (55.87%) | 405      | 110             | 176,604/688,844 (25.64%) |

## Nintendo 64

| Measure                        | Count                |
| ------------------------------ | -------------------- |
| Functions in the USA inventory | 1,167                |
| Implemented functions          | 1,057/1,167 (90.57%) |
| Matching functions             | 652/1,167 (55.87%)   |
| Partial C drafts               | 405                  |
| Not implemented                | 110                  |

### By component

Components below follow source locations. Unimplemented routines are not assigned
a component from provisional function identifiers.

| Component         | Implemented functions | Matching functions | Matching code bytes |
| ----------------- | --------------------- | ------------------ | ------------------- |
| Shared game code  | 36                    | 36                 | 6,372               |
| N64 game/platform | 355                   | 355                | 109,320             |
| SDK (shared)      | 24                    | 24                 | 3,592               |
| SDK (N64)         | 237                   | 237                | 57,320              |
| Partial C drafts  | 405                   | 0                  | 0                   |

## Parts

Each part lists routines in a 64 KiB USA address block.

| Part                                                | Address range                | Implemented functions | Matching functions | Matching code bytes    |
| --------------------------------------------------- | ---------------------------- | --------------------- | ------------------ | ---------------------- |
| [n64-usa-80040000.md](progress/n64-usa-80040000.md) | `0x80040000` to `0x80050000` | 36/45 (80.00%)        | 23/45 (51.11%)     | 3,636/19,340 (18.80%)  |
| [n64-usa-80050000.md](progress/n64-usa-80050000.md) | `0x80050000` to `0x80060000` | 122/135 (90.37%)      | 73/135 (54.07%)    | 17,628/59,492 (29.63%) |
| [n64-usa-80060000.md](progress/n64-usa-80060000.md) | `0x80060000` to `0x80070000` | 112/116 (96.55%)      | 69/116 (59.48%)    | 12,860/65,812 (19.54%) |
| [n64-usa-80070000.md](progress/n64-usa-80070000.md) | `0x80070000` to `0x80080000` | 135/163 (82.82%)      | 109/163 (66.87%)   | 24,840/41,180 (60.32%) |
| [n64-usa-80080000.md](progress/n64-usa-80080000.md) | `0x80080000` to `0x80090000` | 219/235 (93.19%)      | 172/235 (73.19%)   | 40,488/65,184 (62.11%) |
| [n64-usa-80090000.md](progress/n64-usa-80090000.md) | `0x80090000` to `0x800a0000` | 49/54 (90.74%)        | 40/54 (74.07%)     | 8,772/19,568 (44.83%)  |
| [n64-usa-800a0000.md](progress/n64-usa-800a0000.md) | `0x800a0000` to `0x800b0000` | 35/45 (77.78%)        | 11/45 (24.44%)     | 6,232/66,412 (9.38%)   |
| [n64-usa-800b0000.md](progress/n64-usa-800b0000.md) | `0x800b0000` to `0x800c0000` | 63/71 (88.73%)        | 24/71 (33.80%)     | 13,760/65,940 (20.87%) |
| [n64-usa-800c0000.md](progress/n64-usa-800c0000.md) | `0x800c0000` to `0x800d0000` | 25/26 (96.15%)        | 12/26 (46.15%)     | 5,432/68,456 (7.94%)   |
| [n64-usa-800d0000.md](progress/n64-usa-800d0000.md) | `0x800d0000` to `0x800e0000` | 61/64 (95.31%)        | 24/64 (37.50%)     | 9,400/61,796 (15.21%)  |
| [n64-usa-800e0000.md](progress/n64-usa-800e0000.md) | `0x800e0000` to `0x800f0000` | 50/51 (98.04%)        | 20/51 (39.22%)     | 5,224/64,652 (8.08%)   |
| [n64-usa-800f0000.md](progress/n64-usa-800f0000.md) | `0x800f0000` to `0x80100000` | 104/112 (92.86%)      | 55/112 (49.11%)    | 20,356/66,580 (30.57%) |
| [n64-usa-80100000.md](progress/n64-usa-80100000.md) | `0x80100000` to `0x80110000` | 46/50 (92.00%)        | 20/50 (40.00%)     | 7,976/24,432 (32.65%)  |
