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
| Nintendo 64 USA | GCC 2.7.2 / IDO 5.3 / GNU as 2.9.5 | 930/1,167 (79.69%)    | 577/1,167 (49.44%) | 353      | 237             | 161,580/688,844 (23.46%) |

## Nintendo 64

| Measure                        | Count              |
| ------------------------------ | ------------------ |
| Functions in the USA inventory | 1,167              |
| Implemented functions          | 930/1,167 (79.69%) |
| Matching functions             | 577/1,167 (49.44%) |
| Partial C drafts               | 353                |
| Not implemented                | 237                |

### By component

Components below follow source locations. Unimplemented routines are not assigned
a component from provisional function identifiers.

| Component         | Implemented functions | Matching functions | Matching code bytes |
| ----------------- | --------------------- | ------------------ | ------------------- |
| Shared game code  | 34                    | 34                 | 6,028               |
| N64 game/platform | 289                   | 289                | 96,320              |
| SDK (shared)      | 24                    | 24                 | 3,592               |
| SDK (N64)         | 230                   | 230                | 55,640              |
| Partial C drafts  | 353                   | 0                  | 0                   |

## Parts

Each part lists routines in a 64 KiB USA address block.

| Part                                                | Address range                | Implemented functions | Matching functions | Matching code bytes    |
| --------------------------------------------------- | ---------------------------- | --------------------- | ------------------ | ---------------------- |
| [n64-usa-80040000.md](progress/n64-usa-80040000.md) | `0x80040000` to `0x80050000` | 33/45 (73.33%)        | 21/45 (46.67%)     | 3,272/19,340 (16.92%)  |
| [n64-usa-80050000.md](progress/n64-usa-80050000.md) | `0x80050000` to `0x80060000` | 100/135 (74.07%)      | 62/135 (45.93%)    | 15,788/59,492 (26.54%) |
| [n64-usa-80060000.md](progress/n64-usa-80060000.md) | `0x80060000` to `0x80070000` | 95/116 (81.90%)       | 62/116 (53.45%)    | 11,468/65,812 (17.43%) |
| [n64-usa-80070000.md](progress/n64-usa-80070000.md) | `0x80070000` to `0x80080000` | 117/163 (71.78%)      | 95/163 (58.28%)    | 22,148/41,180 (53.78%) |
| [n64-usa-80080000.md](progress/n64-usa-80080000.md) | `0x80080000` to `0x80090000` | 203/235 (86.38%)      | 168/235 (71.49%)   | 39,488/65,184 (60.58%) |
| [n64-usa-80090000.md](progress/n64-usa-80090000.md) | `0x80090000` to `0x800a0000` | 46/54 (85.19%)        | 37/54 (68.52%)     | 8,136/19,568 (41.58%)  |
| [n64-usa-800a0000.md](progress/n64-usa-800a0000.md) | `0x800a0000` to `0x800b0000` | 28/45 (62.22%)        | 7/45 (15.56%)      | 5,372/66,412 (8.09%)   |
| [n64-usa-800b0000.md](progress/n64-usa-800b0000.md) | `0x800b0000` to `0x800c0000` | 53/71 (74.65%)        | 17/71 (23.94%)     | 12,260/65,940 (18.59%) |
| [n64-usa-800c0000.md](progress/n64-usa-800c0000.md) | `0x800c0000` to `0x800d0000` | 20/26 (76.92%)        | 7/26 (26.92%)      | 4,544/68,456 (6.64%)   |
| [n64-usa-800d0000.md](progress/n64-usa-800d0000.md) | `0x800d0000` to `0x800e0000` | 55/64 (85.94%)        | 19/64 (29.69%)     | 8,240/61,796 (13.33%)  |
| [n64-usa-800e0000.md](progress/n64-usa-800e0000.md) | `0x800e0000` to `0x800f0000` | 46/51 (90.20%)        | 16/51 (31.37%)     | 4,268/64,652 (6.60%)   |
| [n64-usa-800f0000.md](progress/n64-usa-800f0000.md) | `0x800f0000` to `0x80100000` | 92/112 (82.14%)       | 47/112 (41.96%)    | 18,804/66,580 (28.24%) |
| [n64-usa-80100000.md](progress/n64-usa-80100000.md) | `0x80100000` to `0x80110000` | 42/50 (84.00%)        | 19/50 (38.00%)     | 7,792/24,432 (31.89%)  |
