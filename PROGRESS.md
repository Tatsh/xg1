# Progress

The USA release is reconstructed from disassembly with GCC 2.7.2 and IDO 5.3.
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

| Release         | Compiler            | Implemented functions | Matching functions | C drafts | Not implemented | Matching code bytes     |
| --------------- | ------------------- | --------------------- | ------------------ | -------- | --------------- | ----------------------- |
| Nintendo 64 USA | GCC 2.7.2 / IDO 5.3 | 616/1,166 (52.83%)    | 434/1,166 (37.22%) | 182      | 550             | 91,648/688,792 (13.31%) |

## Nintendo 64

| Measure                        | Count              |
| ------------------------------ | ------------------ |
| Functions in the USA inventory | 1,166              |
| Implemented functions          | 616/1,166 (52.83%) |
| Matching functions             | 434/1,166 (37.22%) |
| Partial C drafts               | 182                |
| Not implemented                | 550                |

### By component

Components below follow source locations. Unimplemented routines are not assigned
a component from provisional function identifiers.

| Component         | Implemented functions | Matching functions | Matching code bytes |
| ----------------- | --------------------- | ------------------ | ------------------- |
| Shared game code  | 24                    | 24                 | 2,056               |
| N64 game/platform | 214                   | 214                | 56,220              |
| SDK (shared)      | 20                    | 20                 | 1,636               |
| SDK (N64)         | 176                   | 176                | 31,736              |
| Partial C drafts  | 182                   | 0                  | 0                   |

## Parts

Each part lists routines in a 64 KiB USA address block.

| Part                                                | Address range                | Implemented functions | Matching functions | Matching code bytes    |
| --------------------------------------------------- | ---------------------------- | --------------------- | ------------------ | ---------------------- |
| [n64-usa-80040000.md](progress/n64-usa-80040000.md) | `0x80040000` to `0x80050000` | 24/45 (53.33%)        | 21/45 (46.67%)     | 3,272/19,288 (16.96%)  |
| [n64-usa-80050000.md](progress/n64-usa-80050000.md) | `0x80050000` to `0x80060000` | 66/135 (48.89%)       | 51/135 (37.78%)    | 10,404/59,492 (17.49%) |
| [n64-usa-80060000.md](progress/n64-usa-80060000.md) | `0x80060000` to `0x80070000` | 70/116 (60.34%)       | 54/116 (46.55%)    | 7,592/65,812 (11.54%)  |
| [n64-usa-80070000.md](progress/n64-usa-80070000.md) | `0x80070000` to `0x80080000` | 68/163 (41.72%)       | 64/163 (39.26%)    | 8,656/41,180 (21.02%)  |
| [n64-usa-80080000.md](progress/n64-usa-80080000.md) | `0x80080000` to `0x80090000` | 152/235 (64.68%)      | 135/235 (57.45%)   | 23,260/65,184 (35.68%) |
| [n64-usa-80090000.md](progress/n64-usa-80090000.md) | `0x80090000` to `0x800a0000` | 39/54 (72.22%)        | 32/54 (59.26%)     | 5,860/19,568 (29.95%)  |
| [n64-usa-800a0000.md](progress/n64-usa-800a0000.md) | `0x800a0000` to `0x800b0000` | 21/45 (46.67%)        | 4/45 (8.89%)       | 3,816/66,412 (5.75%)   |
| [n64-usa-800b0000.md](progress/n64-usa-800b0000.md) | `0x800b0000` to `0x800c0000` | 32/71 (45.07%)        | 9/71 (12.68%)      | 7,632/65,940 (11.57%)  |
| [n64-usa-800c0000.md](progress/n64-usa-800c0000.md) | `0x800c0000` to `0x800d0000` | 16/26 (61.54%)        | 5/26 (19.23%)      | 3,652/68,456 (5.33%)   |
| [n64-usa-800d0000.md](progress/n64-usa-800d0000.md) | `0x800d0000` to `0x800e0000` | 36/63 (57.14%)        | 12/63 (19.05%)     | 5,052/61,796 (8.18%)   |
| [n64-usa-800e0000.md](progress/n64-usa-800e0000.md) | `0x800e0000` to `0x800f0000` | 27/51 (52.94%)        | 9/51 (17.65%)      | 840/64,652 (1.30%)     |
| [n64-usa-800f0000.md](progress/n64-usa-800f0000.md) | `0x800f0000` to `0x80100000` | 46/112 (41.07%)       | 24/112 (21.43%)    | 6,736/66,580 (10.12%)  |
| [n64-usa-80100000.md](progress/n64-usa-80100000.md) | `0x80100000` to `0x80110000` | 19/50 (38.00%)        | 14/50 (28.00%)     | 4,876/24,432 (19.96%)  |
