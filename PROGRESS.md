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
| Nintendo 64 USA | GCC 2.7.2 / IDO 5.3 | 731/1,166 (62.69%)    | 475/1,166 (40.74%) | 256      | 435             | 119,444/688,844 (17.34%) |

## Nintendo 64

| Measure                        | Count              |
| ------------------------------ | ------------------ |
| Functions in the USA inventory | 1,166              |
| Implemented functions          | 731/1,166 (62.69%) |
| Matching functions             | 475/1,166 (40.74%) |
| Partial C drafts               | 256                |
| Not implemented                | 435                |

### By component

Components below follow source locations. Unimplemented routines are not assigned
a component from provisional function identifiers.

| Component         | Implemented functions | Matching functions | Matching code bytes |
| ----------------- | --------------------- | ------------------ | ------------------- |
| Shared game code  | 26                    | 26                 | 3,328               |
| N64 game/platform | 239                   | 239                | 73,420              |
| SDK (shared)      | 22                    | 22                 | 2,892               |
| SDK (N64)         | 188                   | 188                | 39,804              |
| Partial C drafts  | 256                   | 0                  | 0                   |

## Parts

Each part lists routines in a 64 KiB USA address block.

| Part                                                | Address range                | Implemented functions | Matching functions | Matching code bytes    |
| --------------------------------------------------- | ---------------------------- | --------------------- | ------------------ | ---------------------- |
| [n64-usa-80040000.md](progress/n64-usa-80040000.md) | `0x80040000` to `0x80050000` | 25/45 (55.56%)        | 21/45 (46.67%)     | 3,272/19,340 (16.92%)  |
| [n64-usa-80050000.md](progress/n64-usa-80050000.md) | `0x80050000` to `0x80060000` | 80/135 (59.26%)       | 54/135 (40.00%)    | 12,352/59,492 (20.76%) |
| [n64-usa-80060000.md](progress/n64-usa-80060000.md) | `0x80060000` to `0x80070000` | 79/116 (68.10%)       | 55/116 (47.41%)    | 8,312/65,812 (12.63%)  |
| [n64-usa-80070000.md](progress/n64-usa-80070000.md) | `0x80070000` to `0x80080000` | 82/163 (50.31%)       | 70/163 (42.94%)    | 12,456/41,180 (30.25%) |
| [n64-usa-80080000.md](progress/n64-usa-80080000.md) | `0x80080000` to `0x80090000` | 170/235 (72.34%)      | 145/235 (61.70%)   | 30,012/65,184 (46.04%) |
| [n64-usa-80090000.md](progress/n64-usa-80090000.md) | `0x80090000` to `0x800a0000` | 42/54 (77.78%)        | 33/54 (61.11%)     | 6,524/19,568 (33.34%)  |
| [n64-usa-800a0000.md](progress/n64-usa-800a0000.md) | `0x800a0000` to `0x800b0000` | 24/45 (53.33%)        | 5/45 (11.11%)      | 4,472/66,412 (6.73%)   |
| [n64-usa-800b0000.md](progress/n64-usa-800b0000.md) | `0x800b0000` to `0x800c0000` | 40/71 (56.34%)        | 13/71 (18.31%)     | 10,472/65,940 (15.88%) |
| [n64-usa-800c0000.md](progress/n64-usa-800c0000.md) | `0x800c0000` to `0x800d0000` | 17/26 (65.38%)        | 5/26 (19.23%)      | 3,652/68,456 (5.33%)   |
| [n64-usa-800d0000.md](progress/n64-usa-800d0000.md) | `0x800d0000` to `0x800e0000` | 46/63 (73.02%)        | 14/63 (22.22%)     | 6,344/61,796 (10.27%)  |
| [n64-usa-800e0000.md](progress/n64-usa-800e0000.md) | `0x800e0000` to `0x800f0000` | 37/51 (72.55%)        | 11/51 (21.57%)     | 2,324/64,652 (3.59%)   |
| [n64-usa-800f0000.md](progress/n64-usa-800f0000.md) | `0x800f0000` to `0x80100000` | 62/112 (55.36%)       | 32/112 (28.57%)    | 12,248/66,580 (18.40%) |
| [n64-usa-80100000.md](progress/n64-usa-80100000.md) | `0x80100000` to `0x80110000` | 27/50 (54.00%)        | 17/50 (34.00%)     | 7,004/24,432 (28.67%)  |
