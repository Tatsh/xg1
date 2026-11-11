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

Regenerate with the XG1 Ghidra program open on port 8090. The script runs the complete
byte matcher before reading current signatures and reference counts. Decompiler output
is never requested.

```shell
.sbclaude-venv/bin/python .wiswa-ci/progress/progress.py
```

## All releases

| Release         | Compiler                           | Implemented functions | Matching functions | C drafts | Not implemented | Matching code bytes      |
| --------------- | ---------------------------------- | --------------------- | ------------------ | -------- | --------------- | ------------------------ |
| Nintendo 64 USA | GCC 2.7.2 / IDO 5.3 / GNU as 2.9.5 | 905/1,167 (77.55%)    | 563/1,167 (48.24%) | 342      | 262             | 157,044/688,844 (22.80%) |

## Nintendo 64

| Measure                        | Count              |
| ------------------------------ | ------------------ |
| Functions in the USA inventory | 1,167              |
| Implemented functions          | 905/1,167 (77.55%) |
| Matching functions             | 563/1,167 (48.24%) |
| Partial C drafts               | 342                |
| Not implemented                | 262                |

### By component

Components below follow source locations. Unimplemented routines are not assigned
a component from provisional function identifiers.

| Component         | Implemented functions | Matching functions | Matching code bytes |
| ----------------- | --------------------- | ------------------ | ------------------- |
| Shared game code  | 34                    | 34                 | 6,028               |
| N64 game/platform | 283                   | 283                | 94,396              |
| SDK (shared)      | 24                    | 24                 | 3,592               |
| SDK (N64)         | 222                   | 222                | 53,028              |
| Partial C drafts  | 342                   | 0                  | 0                   |

## Parts

Each part lists routines in a 64 KiB USA address block.

| Part                                                | Address range                | Implemented functions | Matching functions | Matching code bytes    |
| --------------------------------------------------- | ---------------------------- | --------------------- | ------------------ | ---------------------- |
| [n64-usa-80040000.md](progress/n64-usa-80040000.md) | `0x80040000` to `0x80050000` | 31/45 (68.89%)        | 21/45 (46.67%)     | 3,272/19,340 (16.92%)  |
| [n64-usa-80050000.md](progress/n64-usa-80050000.md) | `0x80050000` to `0x80060000` | 100/135 (74.07%)      | 62/135 (45.93%)    | 15,788/59,492 (26.54%) |
| [n64-usa-80060000.md](progress/n64-usa-80060000.md) | `0x80060000` to `0x80070000` | 93/116 (80.17%)       | 61/116 (52.59%)    | 11,140/65,812 (16.93%) |
| [n64-usa-80070000.md](progress/n64-usa-80070000.md) | `0x80070000` to `0x80080000` | 112/163 (68.71%)      | 92/163 (56.44%)    | 21,180/41,180 (51.43%) |
| [n64-usa-80080000.md](progress/n64-usa-80080000.md) | `0x80080000` to `0x80090000` | 199/235 (84.68%)      | 165/235 (70.21%)   | 38,516/65,184 (59.09%) |
| [n64-usa-80090000.md](progress/n64-usa-80090000.md) | `0x80090000` to `0x800a0000` | 44/54 (81.48%)        | 35/54 (64.81%)     | 7,464/19,568 (38.14%)  |
| [n64-usa-800a0000.md](progress/n64-usa-800a0000.md) | `0x800a0000` to `0x800b0000` | 28/45 (62.22%)        | 7/45 (15.56%)      | 5,372/66,412 (8.09%)   |
| [n64-usa-800b0000.md](progress/n64-usa-800b0000.md) | `0x800b0000` to `0x800c0000` | 52/71 (73.24%)        | 17/71 (23.94%)     | 12,260/65,940 (18.59%) |
| [n64-usa-800c0000.md](progress/n64-usa-800c0000.md) | `0x800c0000` to `0x800d0000` | 20/26 (76.92%)        | 7/26 (26.92%)      | 4,544/68,456 (6.64%)   |
| [n64-usa-800d0000.md](progress/n64-usa-800d0000.md) | `0x800d0000` to `0x800e0000` | 54/64 (84.38%)        | 18/64 (28.12%)     | 7,932/61,796 (12.84%)  |
| [n64-usa-800e0000.md](progress/n64-usa-800e0000.md) | `0x800e0000` to `0x800f0000` | 44/51 (86.27%)        | 14/51 (27.45%)     | 3,624/64,652 (5.61%)   |
| [n64-usa-800f0000.md](progress/n64-usa-800f0000.md) | `0x800f0000` to `0x80100000` | 89/112 (79.46%)       | 46/112 (41.07%)    | 18,468/66,580 (27.74%) |
| [n64-usa-80100000.md](progress/n64-usa-80100000.md) | `0x80100000` to `0x80110000` | 39/50 (78.00%)        | 18/50 (36.00%)     | 7,484/24,432 (30.63%)  |
