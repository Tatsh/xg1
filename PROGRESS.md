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

| Release         | Compiler            | Implemented functions | Matching functions | C drafts | Not implemented | Matching code bytes      |
| --------------- | ------------------- | --------------------- | ------------------ | -------- | --------------- | ------------------------ |
| Nintendo 64 USA | GCC 2.7.2 / IDO 5.3 | 680/1,166 (58.32%)    | 449/1,166 (38.51%) | 231      | 486             | 103,248/688,844 (14.99%) |

## Nintendo 64

| Measure                        | Count              |
| ------------------------------ | ------------------ |
| Functions in the USA inventory | 1,166              |
| Implemented functions          | 680/1,166 (58.32%) |
| Matching functions             | 449/1,166 (38.51%) |
| Partial C drafts               | 231                |
| Not implemented                | 486                |

### By component

Components below follow source locations. Unimplemented routines are not assigned
a component from provisional function identifiers.

| Component         | Implemented functions | Matching functions | Matching code bytes |
| ----------------- | --------------------- | ------------------ | ------------------- |
| Shared game code  | 24                    | 24                 | 2,056               |
| N64 game/platform | 225                   | 225                | 64,672              |
| SDK (shared)      | 20                    | 20                 | 1,636               |
| SDK (N64)         | 180                   | 180                | 34,884              |
| Partial C drafts  | 231                   | 0                  | 0                   |

## Parts

Each part lists routines in a 64 KiB USA address block.

| Part                                                | Address range                | Implemented functions | Matching functions | Matching code bytes    |
| --------------------------------------------------- | ---------------------------- | --------------------- | ------------------ | ---------------------- |
| [n64-usa-80040000.md](progress/n64-usa-80040000.md) | `0x80040000` to `0x80050000` | 25/45 (55.56%)        | 21/45 (46.67%)     | 3,272/19,340 (16.92%)  |
| [n64-usa-80050000.md](progress/n64-usa-80050000.md) | `0x80050000` to `0x80060000` | 72/135 (53.33%)       | 52/135 (38.52%)    | 11,156/59,492 (18.75%) |
| [n64-usa-80060000.md](progress/n64-usa-80060000.md) | `0x80060000` to `0x80070000` | 77/116 (66.38%)       | 55/116 (47.41%)    | 8,312/65,812 (12.63%)  |
| [n64-usa-80070000.md](progress/n64-usa-80070000.md) | `0x80070000` to `0x80080000` | 75/163 (46.01%)       | 65/163 (39.88%)    | 9,356/41,180 (22.72%)  |
| [n64-usa-80080000.md](progress/n64-usa-80080000.md) | `0x80080000` to `0x80090000` | 161/235 (68.51%)      | 139/235 (59.15%)   | 26,408/65,184 (40.51%) |
| [n64-usa-80090000.md](progress/n64-usa-80090000.md) | `0x80090000` to `0x800a0000` | 41/54 (75.93%)        | 32/54 (59.26%)     | 5,860/19,568 (29.95%)  |
| [n64-usa-800a0000.md](progress/n64-usa-800a0000.md) | `0x800a0000` to `0x800b0000` | 22/45 (48.89%)        | 4/45 (8.89%)       | 3,816/66,412 (5.75%)   |
| [n64-usa-800b0000.md](progress/n64-usa-800b0000.md) | `0x800b0000` to `0x800c0000` | 38/71 (53.52%)        | 12/71 (16.90%)     | 9,892/65,940 (15.00%)  |
| [n64-usa-800c0000.md](progress/n64-usa-800c0000.md) | `0x800c0000` to `0x800d0000` | 17/26 (65.38%)        | 5/26 (19.23%)      | 3,652/68,456 (5.33%)   |
| [n64-usa-800d0000.md](progress/n64-usa-800d0000.md) | `0x800d0000` to `0x800e0000` | 42/63 (66.67%)        | 12/63 (19.05%)     | 5,052/61,796 (8.18%)   |
| [n64-usa-800e0000.md](progress/n64-usa-800e0000.md) | `0x800e0000` to `0x800f0000` | 33/51 (64.71%)        | 10/51 (19.61%)     | 1,716/64,652 (2.65%)   |
| [n64-usa-800f0000.md](progress/n64-usa-800f0000.md) | `0x800f0000` to `0x80100000` | 53/112 (47.32%)       | 26/112 (23.21%)    | 8,400/66,580 (12.62%)  |
| [n64-usa-80100000.md](progress/n64-usa-80100000.md) | `0x80100000` to `0x80110000` | 24/50 (48.00%)        | 16/50 (32.00%)     | 6,356/24,432 (26.02%)  |
