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
| Nintendo 64 USA | GCC 2.7.2 / IDO 5.3 | 720/1,166 (61.75%)    | 468/1,166 (40.14%) | 252      | 446             | 115,368/688,844 (16.75%) |

## Nintendo 64

| Measure                        | Count              |
| ------------------------------ | ------------------ |
| Functions in the USA inventory | 1,166              |
| Implemented functions          | 720/1,166 (61.75%) |
| Matching functions             | 468/1,166 (40.14%) |
| Partial C drafts               | 252                |
| Not implemented                | 446                |

### By component

Components below follow source locations. Unimplemented routines are not assigned
a component from provisional function identifiers.

| Component         | Implemented functions | Matching functions | Matching code bytes |
| ----------------- | --------------------- | ------------------ | ------------------- |
| Shared game code  | 26                    | 26                 | 3,328               |
| N64 game/platform | 235                   | 235                | 71,076              |
| SDK (shared)      | 21                    | 21                 | 2,332               |
| SDK (N64)         | 186                   | 186                | 38,632              |
| Partial C drafts  | 252                   | 0                  | 0                   |

## Parts

Each part lists routines in a 64 KiB USA address block.

| Part                                                | Address range                | Implemented functions | Matching functions | Matching code bytes    |
| --------------------------------------------------- | ---------------------------- | --------------------- | ------------------ | ---------------------- |
| [n64-usa-80040000.md](progress/n64-usa-80040000.md) | `0x80040000` to `0x80050000` | 25/45 (55.56%)        | 21/45 (46.67%)     | 3,272/19,340 (16.92%)  |
| [n64-usa-80050000.md](progress/n64-usa-80050000.md) | `0x80050000` to `0x80060000` | 77/135 (57.04%)       | 53/135 (39.26%)    | 11,780/59,492 (19.80%) |
| [n64-usa-80060000.md](progress/n64-usa-80060000.md) | `0x80060000` to `0x80070000` | 78/116 (67.24%)       | 55/116 (47.41%)    | 8,312/65,812 (12.63%)  |
| [n64-usa-80070000.md](progress/n64-usa-80070000.md) | `0x80070000` to `0x80080000` | 79/163 (48.47%)       | 67/163 (41.10%)    | 10,704/41,180 (25.99%) |
| [n64-usa-80080000.md](progress/n64-usa-80080000.md) | `0x80080000` to `0x80090000` | 168/235 (71.49%)      | 143/235 (60.85%)   | 28,840/65,184 (44.24%) |
| [n64-usa-80090000.md](progress/n64-usa-80090000.md) | `0x80090000` to `0x800a0000` | 42/54 (77.78%)        | 33/54 (61.11%)     | 6,524/19,568 (33.34%)  |
| [n64-usa-800a0000.md](progress/n64-usa-800a0000.md) | `0x800a0000` to `0x800b0000` | 24/45 (53.33%)        | 5/45 (11.11%)      | 4,472/66,412 (6.73%)   |
| [n64-usa-800b0000.md](progress/n64-usa-800b0000.md) | `0x800b0000` to `0x800c0000` | 39/71 (54.93%)        | 12/71 (16.90%)     | 9,892/65,940 (15.00%)  |
| [n64-usa-800c0000.md](progress/n64-usa-800c0000.md) | `0x800c0000` to `0x800d0000` | 17/26 (65.38%)        | 5/26 (19.23%)      | 3,652/68,456 (5.33%)   |
| [n64-usa-800d0000.md](progress/n64-usa-800d0000.md) | `0x800d0000` to `0x800e0000` | 45/63 (71.43%)        | 14/63 (22.22%)     | 6,344/61,796 (10.27%)  |
| [n64-usa-800e0000.md](progress/n64-usa-800e0000.md) | `0x800e0000` to `0x800f0000` | 37/51 (72.55%)        | 11/51 (21.57%)     | 2,324/64,652 (3.59%)   |
| [n64-usa-800f0000.md](progress/n64-usa-800f0000.md) | `0x800f0000` to `0x80100000` | 62/112 (55.36%)       | 32/112 (28.57%)    | 12,248/66,580 (18.40%) |
| [n64-usa-80100000.md](progress/n64-usa-80100000.md) | `0x80100000` to `0x80110000` | 27/50 (54.00%)        | 17/50 (34.00%)     | 7,004/24,432 (28.67%)  |
