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
| Nintendo 64 USA | GCC 2.7.2 / IDO 5.3 / GNU as 2.9.5 | 806/1,166 (69.13%)    | 519/1,166 (44.51%) | 287      | 360             | 139,912/688,844 (20.31%) |

## Nintendo 64

| Measure                        | Count              |
| ------------------------------ | ------------------ |
| Functions in the USA inventory | 1,166              |
| Implemented functions          | 806/1,166 (69.13%) |
| Matching functions             | 519/1,166 (44.51%) |
| Partial C drafts               | 287                |
| Not implemented                | 360                |

### By component

Components below follow source locations. Unimplemented routines are not assigned
a component from provisional function identifiers.

| Component         | Implemented functions | Matching functions | Matching code bytes |
| ----------------- | --------------------- | ------------------ | ------------------- |
| Shared game code  | 32                    | 32                 | 5,276               |
| N64 game/platform | 261                   | 261                | 85,648              |
| SDK (shared)      | 22                    | 22                 | 2,892               |
| SDK (N64)         | 204                   | 204                | 46,096              |
| Partial C drafts  | 287                   | 0                  | 0                   |

## Parts

Each part lists routines in a 64 KiB USA address block.

| Part                                                | Address range                | Implemented functions | Matching functions | Matching code bytes    |
| --------------------------------------------------- | ---------------------------- | --------------------- | ------------------ | ---------------------- |
| [n64-usa-80040000.md](progress/n64-usa-80040000.md) | `0x80040000` to `0x80050000` | 26/45 (57.78%)        | 21/45 (46.67%)     | 3,272/19,340 (16.92%)  |
| [n64-usa-80050000.md](progress/n64-usa-80050000.md) | `0x80050000` to `0x80060000` | 88/135 (65.19%)       | 58/135 (42.96%)    | 14,252/59,492 (23.96%) |
| [n64-usa-80060000.md](progress/n64-usa-80060000.md) | `0x80060000` to `0x80070000` | 87/116 (75.00%)       | 59/116 (50.86%)    | 10,304/65,812 (15.66%) |
| [n64-usa-80070000.md](progress/n64-usa-80070000.md) | `0x80070000` to `0x80080000` | 97/163 (59.51%)       | 85/163 (52.15%)    | 18,528/41,180 (44.99%) |
| [n64-usa-80080000.md](progress/n64-usa-80080000.md) | `0x80080000` to `0x80090000` | 178/235 (75.74%)      | 152/235 (64.68%)   | 33,496/65,184 (51.39%) |
| [n64-usa-80090000.md](progress/n64-usa-80090000.md) | `0x80090000` to `0x800a0000` | 43/54 (79.63%)        | 34/54 (62.96%)     | 7,072/19,568 (36.14%)  |
| [n64-usa-800a0000.md](progress/n64-usa-800a0000.md) | `0x800a0000` to `0x800b0000` | 27/45 (60.00%)        | 6/45 (13.33%)      | 4,952/66,412 (7.46%)   |
| [n64-usa-800b0000.md](progress/n64-usa-800b0000.md) | `0x800b0000` to `0x800c0000` | 47/71 (66.20%)        | 14/71 (19.72%)     | 11,016/65,940 (16.71%) |
| [n64-usa-800c0000.md](progress/n64-usa-800c0000.md) | `0x800c0000` to `0x800d0000` | 19/26 (73.08%)        | 6/26 (23.08%)      | 4,188/68,456 (6.12%)   |
| [n64-usa-800d0000.md](progress/n64-usa-800d0000.md) | `0x800d0000` to `0x800e0000` | 50/63 (79.37%)        | 15/63 (23.81%)     | 6,816/61,796 (11.03%)  |
| [n64-usa-800e0000.md](progress/n64-usa-800e0000.md) | `0x800e0000` to `0x800f0000` | 38/51 (74.51%)        | 12/51 (23.53%)     | 2,808/64,652 (4.34%)   |
| [n64-usa-800f0000.md](progress/n64-usa-800f0000.md) | `0x800f0000` to `0x80100000` | 73/112 (65.18%)       | 39/112 (34.82%)    | 15,724/66,580 (23.62%) |
| [n64-usa-80100000.md](progress/n64-usa-80100000.md) | `0x80100000` to `0x80110000` | 33/50 (66.00%)        | 18/50 (36.00%)     | 7,484/24,432 (30.63%)  |
