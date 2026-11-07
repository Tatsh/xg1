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
| Nintendo 64 USA | GCC 2.7.2 / IDO 5.3 | 554/1,166 (47.51%)    | 415/1,166 (35.59%) | 139      | 612             | 72,972/688,712 (10.60%) |

## Nintendo 64

| Measure                        | Count              |
| ------------------------------ | ------------------ |
| Functions in the USA inventory | 1,166              |
| Implemented functions          | 554/1,166 (47.51%) |
| Matching functions             | 415/1,166 (35.59%) |
| Partial C drafts               | 139                |
| Not implemented                | 612                |

### By component

Components below follow source locations. Unimplemented routines are not assigned
a component from provisional function identifiers.

| Component         | Implemented functions | Matching functions | Matching code bytes |
| ----------------- | --------------------- | ------------------ | ------------------- |
| Shared game code  | 24                    | 24                 | 2,056               |
| N64 game/platform | 201                   | 201                | 43,424              |
| SDK (shared)      | 20                    | 20                 | 1,636               |
| SDK (N64)         | 170                   | 170                | 25,856              |
| Partial C drafts  | 139                   | 0                  | 0                   |

## Parts

Each part lists routines in a 64 KiB USA address block.

| Part                                                | Address range                | Implemented functions | Matching functions | Matching code bytes    |
| --------------------------------------------------- | ---------------------------- | --------------------- | ------------------ | ---------------------- |
| [n64-usa-80040000.md](progress/n64-usa-80040000.md) | `0x80040000` to `0x80050000` | 23/45 (51.11%)        | 21/45 (46.67%)     | 3,272/19,288 (16.96%)  |
| [n64-usa-80050000.md](progress/n64-usa-80050000.md) | `0x80050000` to `0x80060000` | 59/135 (43.70%)       | 50/135 (37.04%)    | 9,332/59,440 (15.70%)  |
| [n64-usa-80060000.md](progress/n64-usa-80060000.md) | `0x80060000` to `0x80070000` | 64/116 (55.17%)       | 53/116 (45.69%)    | 6,524/65,812 (9.91%)   |
| [n64-usa-80070000.md](progress/n64-usa-80070000.md) | `0x80070000` to `0x80080000` | 63/163 (38.65%)       | 63/163 (38.65%)    | 7,568/41,180 (18.38%)  |
| [n64-usa-80080000.md](progress/n64-usa-80080000.md) | `0x80080000` to `0x80090000` | 147/235 (62.55%)      | 131/235 (55.74%)   | 19,636/65,184 (30.12%) |
| [n64-usa-80090000.md](progress/n64-usa-80090000.md) | `0x80090000` to `0x800a0000` | 38/54 (70.37%)        | 31/54 (57.41%)     | 4,692/19,540 (24.01%)  |
| [n64-usa-800a0000.md](progress/n64-usa-800a0000.md) | `0x800a0000` to `0x800b0000` | 15/45 (33.33%)        | 2/45 (4.44%)       | 1,840/66,412 (2.77%)   |
| [n64-usa-800b0000.md](progress/n64-usa-800b0000.md) | `0x800b0000` to `0x800c0000` | 26/71 (36.62%)        | 6/71 (8.45%)       | 4,796/65,940 (7.27%)   |
| [n64-usa-800c0000.md](progress/n64-usa-800c0000.md) | `0x800c0000` to `0x800d0000` | 14/26 (53.85%)        | 5/26 (19.23%)      | 3,652/68,456 (5.33%)   |
| [n64-usa-800d0000.md](progress/n64-usa-800d0000.md) | `0x800d0000` to `0x800e0000` | 30/63 (47.62%)        | 10/63 (15.87%)     | 3,152/61,796 (5.10%)   |
| [n64-usa-800e0000.md](progress/n64-usa-800e0000.md) | `0x800e0000` to `0x800f0000` | 24/51 (47.06%)        | 9/51 (17.65%)      | 840/64,652 (1.30%)     |
| [n64-usa-800f0000.md](progress/n64-usa-800f0000.md) | `0x800f0000` to `0x80100000` | 38/112 (33.93%)       | 23/112 (20.54%)    | 5,812/66,580 (8.73%)   |
| [n64-usa-80100000.md](progress/n64-usa-80100000.md) | `0x80100000` to `0x80110000` | 13/50 (26.00%)        | 11/50 (22.00%)     | 1,856/24,432 (7.60%)   |
