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
| Nintendo 64 USA | GCC 2.7.2 / IDO 5.3 / GNU as 2.9.5 | 1,005/1,167 (86.12%)  | 613/1,167 (52.53%) | 392      | 162             | 170,428/688,844 (24.74%) |

## Nintendo 64

| Measure                        | Count                |
| ------------------------------ | -------------------- |
| Functions in the USA inventory | 1,167                |
| Implemented functions          | 1,005/1,167 (86.12%) |
| Matching functions             | 613/1,167 (52.53%)   |
| Partial C drafts               | 392                  |
| Not implemented                | 162                  |

### By component

Components below follow source locations. Unimplemented routines are not assigned
a component from provisional function identifiers.

| Component         | Implemented functions | Matching functions | Matching code bytes |
| ----------------- | --------------------- | ------------------ | ------------------- |
| Shared game code  | 34                    | 34                 | 6,028               |
| N64 game/platform | 320                   | 320                | 103,820             |
| SDK (shared)      | 24                    | 24                 | 3,592               |
| SDK (N64)         | 235                   | 235                | 56,988              |
| Partial C drafts  | 392                   | 0                  | 0                   |

## Parts

Each part lists routines in a 64 KiB USA address block.

| Part                                                | Address range                | Implemented functions | Matching functions | Matching code bytes    |
| --------------------------------------------------- | ---------------------------- | --------------------- | ------------------ | ---------------------- |
| [n64-usa-80040000.md](progress/n64-usa-80040000.md) | `0x80040000` to `0x80050000` | 35/45 (77.78%)        | 22/45 (48.89%)     | 3,464/19,340 (17.91%)  |
| [n64-usa-80050000.md](progress/n64-usa-80050000.md) | `0x80050000` to `0x80060000` | 107/135 (79.26%)      | 64/135 (47.41%)    | 16,188/59,492 (27.21%) |
| [n64-usa-80060000.md](progress/n64-usa-80060000.md) | `0x80060000` to `0x80070000` | 107/116 (92.24%)      | 65/116 (56.03%)    | 12,236/65,812 (18.59%) |
| [n64-usa-80070000.md](progress/n64-usa-80070000.md) | `0x80070000` to `0x80080000` | 125/163 (76.69%)      | 100/163 (61.35%)   | 23,380/41,180 (56.78%) |
| [n64-usa-80080000.md](progress/n64-usa-80080000.md) | `0x80080000` to `0x80090000` | 217/235 (92.34%)      | 171/235 (72.77%)   | 40,336/65,184 (61.88%) |
| [n64-usa-80090000.md](progress/n64-usa-80090000.md) | `0x80090000` to `0x800a0000` | 48/54 (88.89%)        | 39/54 (72.22%)     | 8,636/19,568 (44.13%)  |
| [n64-usa-800a0000.md](progress/n64-usa-800a0000.md) | `0x800a0000` to `0x800b0000` | 33/45 (73.33%)        | 9/45 (20.00%)      | 5,928/66,412 (8.93%)   |
| [n64-usa-800b0000.md](progress/n64-usa-800b0000.md) | `0x800b0000` to `0x800c0000` | 60/71 (84.51%)        | 21/71 (29.58%)     | 13,280/65,940 (20.14%) |
| [n64-usa-800c0000.md](progress/n64-usa-800c0000.md) | `0x800c0000` to `0x800d0000` | 22/26 (84.62%)        | 9/26 (34.62%)      | 4,996/68,456 (7.30%)   |
| [n64-usa-800d0000.md](progress/n64-usa-800d0000.md) | `0x800d0000` to `0x800e0000` | 60/64 (93.75%)        | 23/64 (35.94%)     | 9,232/61,796 (14.94%)  |
| [n64-usa-800e0000.md](progress/n64-usa-800e0000.md) | `0x800e0000` to `0x800f0000` | 50/51 (98.04%)        | 20/51 (39.22%)     | 5,224/64,652 (8.08%)   |
| [n64-usa-800f0000.md](progress/n64-usa-800f0000.md) | `0x800f0000` to `0x80100000` | 97/112 (86.61%)       | 51/112 (45.54%)    | 19,736/66,580 (29.64%) |
| [n64-usa-80100000.md](progress/n64-usa-80100000.md) | `0x80100000` to `0x80110000` | 44/50 (88.00%)        | 19/50 (38.00%)     | 7,792/24,432 (31.89%)  |
