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
| Nintendo 64 USA | GCC 2.7.2 / IDO 5.3 / GNU as 2.9.5 | 956/1,167 (81.92%)    | 591/1,167 (50.64%) | 365      | 211             | 165,492/688,844 (24.02%) |

## Nintendo 64

| Measure                        | Count              |
| ------------------------------ | ------------------ |
| Functions in the USA inventory | 1,167              |
| Implemented functions          | 956/1,167 (81.92%) |
| Matching functions             | 591/1,167 (50.64%) |
| Partial C drafts               | 365                |
| Not implemented                | 211                |

### By component

Components below follow source locations. Unimplemented routines are not assigned
a component from provisional function identifiers.

| Component         | Implemented functions | Matching functions | Matching code bytes |
| ----------------- | --------------------- | ------------------ | ------------------- |
| Shared game code  | 34                    | 34                 | 6,028               |
| N64 game/platform | 299                   | 299                | 99,116              |
| SDK (shared)      | 24                    | 24                 | 3,592               |
| SDK (N64)         | 234                   | 234                | 56,756              |
| Partial C drafts  | 365                   | 0                  | 0                   |

## Parts

Each part lists routines in a 64 KiB USA address block.

| Part                                                | Address range                | Implemented functions | Matching functions | Matching code bytes    |
| --------------------------------------------------- | ---------------------------- | --------------------- | ------------------ | ---------------------- |
| [n64-usa-80040000.md](progress/n64-usa-80040000.md) | `0x80040000` to `0x80050000` | 34/45 (75.56%)        | 21/45 (46.67%)     | 3,272/19,340 (16.92%)  |
| [n64-usa-80050000.md](progress/n64-usa-80050000.md) | `0x80050000` to `0x80060000` | 100/135 (74.07%)      | 62/135 (45.93%)    | 15,788/59,492 (26.54%) |
| [n64-usa-80060000.md](progress/n64-usa-80060000.md) | `0x80060000` to `0x80070000` | 99/116 (85.34%)       | 64/116 (55.17%)    | 12,000/65,812 (18.23%) |
| [n64-usa-80070000.md](progress/n64-usa-80070000.md) | `0x80070000` to `0x80080000` | 119/163 (73.01%)      | 97/163 (59.51%)    | 22,712/41,180 (55.15%) |
| [n64-usa-80080000.md](progress/n64-usa-80080000.md) | `0x80080000` to `0x80090000` | 211/235 (89.79%)      | 171/235 (72.77%)   | 40,336/65,184 (61.88%) |
| [n64-usa-80090000.md](progress/n64-usa-80090000.md) | `0x80090000` to `0x800a0000` | 47/54 (87.04%)        | 38/54 (70.37%)     | 8,404/19,568 (42.95%)  |
| [n64-usa-800a0000.md](progress/n64-usa-800a0000.md) | `0x800a0000` to `0x800b0000` | 31/45 (68.89%)        | 9/45 (20.00%)      | 5,928/66,412 (8.93%)   |
| [n64-usa-800b0000.md](progress/n64-usa-800b0000.md) | `0x800b0000` to `0x800c0000` | 57/71 (80.28%)        | 19/71 (26.76%)     | 12,856/65,940 (19.50%) |
| [n64-usa-800c0000.md](progress/n64-usa-800c0000.md) | `0x800c0000` to `0x800d0000` | 20/26 (76.92%)        | 7/26 (26.92%)      | 4,544/68,456 (6.64%)   |
| [n64-usa-800d0000.md](progress/n64-usa-800d0000.md) | `0x800d0000` to `0x800e0000` | 56/64 (87.50%)        | 20/64 (31.25%)     | 8,512/61,796 (13.77%)  |
| [n64-usa-800e0000.md](progress/n64-usa-800e0000.md) | `0x800e0000` to `0x800f0000` | 47/51 (92.16%)        | 17/51 (33.33%)     | 4,544/64,652 (7.03%)   |
| [n64-usa-800f0000.md](progress/n64-usa-800f0000.md) | `0x800f0000` to `0x80100000` | 92/112 (82.14%)       | 47/112 (41.96%)    | 18,804/66,580 (28.24%) |
| [n64-usa-80100000.md](progress/n64-usa-80100000.md) | `0x80100000` to `0x80110000` | 43/50 (86.00%)        | 19/50 (38.00%)     | 7,792/24,432 (31.89%)  |
