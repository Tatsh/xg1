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
| Nintendo 64 USA | GCC 2.7.2 / IDO 5.3 / GNU as 2.9.5 | 975/1,167 (83.55%)    | 598/1,167 (51.24%) | 377      | 192             | 167,264/688,844 (24.28%) |

## Nintendo 64

| Measure                        | Count              |
| ------------------------------ | ------------------ |
| Functions in the USA inventory | 1,167              |
| Implemented functions          | 975/1,167 (83.55%) |
| Matching functions             | 598/1,167 (51.24%) |
| Partial C drafts               | 377                |
| Not implemented                | 192                |

### By component

Components below follow source locations. Unimplemented routines are not assigned
a component from provisional function identifiers.

| Component         | Implemented functions | Matching functions | Matching code bytes |
| ----------------- | --------------------- | ------------------ | ------------------- |
| Shared game code  | 34                    | 34                 | 6,028               |
| N64 game/platform | 306                   | 306                | 100,888             |
| SDK (shared)      | 24                    | 24                 | 3,592               |
| SDK (N64)         | 234                   | 234                | 56,756              |
| Partial C drafts  | 377                   | 0                  | 0                   |

## Parts

Each part lists routines in a 64 KiB USA address block.

| Part                                                | Address range                | Implemented functions | Matching functions | Matching code bytes    |
| --------------------------------------------------- | ---------------------------- | --------------------- | ------------------ | ---------------------- |
| [n64-usa-80040000.md](progress/n64-usa-80040000.md) | `0x80040000` to `0x80050000` | 34/45 (75.56%)        | 21/45 (46.67%)     | 3,272/19,340 (16.92%)  |
| [n64-usa-80050000.md](progress/n64-usa-80050000.md) | `0x80050000` to `0x80060000` | 101/135 (74.81%)      | 62/135 (45.93%)    | 15,788/59,492 (26.54%) |
| [n64-usa-80060000.md](progress/n64-usa-80060000.md) | `0x80060000` to `0x80070000` | 104/116 (89.66%)      | 65/116 (56.03%)    | 12,236/65,812 (18.59%) |
| [n64-usa-80070000.md](progress/n64-usa-80070000.md) | `0x80070000` to `0x80080000` | 121/163 (74.23%)      | 98/163 (60.12%)    | 22,976/41,180 (55.79%) |
| [n64-usa-80080000.md](progress/n64-usa-80080000.md) | `0x80080000` to `0x80090000` | 214/235 (91.06%)      | 171/235 (72.77%)   | 40,336/65,184 (61.88%) |
| [n64-usa-80090000.md](progress/n64-usa-80090000.md) | `0x80090000` to `0x800a0000` | 47/54 (87.04%)        | 38/54 (70.37%)     | 8,404/19,568 (42.95%)  |
| [n64-usa-800a0000.md](progress/n64-usa-800a0000.md) | `0x800a0000` to `0x800b0000` | 32/45 (71.11%)        | 9/45 (20.00%)      | 5,928/66,412 (8.93%)   |
| [n64-usa-800b0000.md](progress/n64-usa-800b0000.md) | `0x800b0000` to `0x800c0000` | 57/71 (80.28%)        | 19/71 (26.76%)     | 12,856/65,940 (19.50%) |
| [n64-usa-800c0000.md](progress/n64-usa-800c0000.md) | `0x800c0000` to `0x800d0000` | 21/26 (80.77%)        | 8/26 (30.77%)      | 4,788/68,456 (6.99%)   |
| [n64-usa-800d0000.md](progress/n64-usa-800d0000.md) | `0x800d0000` to `0x800e0000` | 58/64 (90.62%)        | 21/64 (32.81%)     | 8,776/61,796 (14.20%)  |
| [n64-usa-800e0000.md](progress/n64-usa-800e0000.md) | `0x800e0000` to `0x800f0000` | 48/51 (94.12%)        | 18/51 (35.29%)     | 4,800/64,652 (7.42%)   |
| [n64-usa-800f0000.md](progress/n64-usa-800f0000.md) | `0x800f0000` to `0x80100000` | 95/112 (84.82%)       | 49/112 (43.75%)    | 19,312/66,580 (29.01%) |
| [n64-usa-80100000.md](progress/n64-usa-80100000.md) | `0x80100000` to `0x80110000` | 43/50 (86.00%)        | 19/50 (38.00%)     | 7,792/24,432 (31.89%)  |
