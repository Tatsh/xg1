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
| Nintendo 64 USA | GCC 2.7.2 / IDO 5.3 / GNU as 2.9.5 | 1,031/1,167 (88.35%)  | 630/1,167 (53.98%) | 401      | 136             | 173,392/688,844 (25.17%) |

## Nintendo 64

| Measure                        | Count                |
| ------------------------------ | -------------------- |
| Functions in the USA inventory | 1,167                |
| Implemented functions          | 1,031/1,167 (88.35%) |
| Matching functions             | 630/1,167 (53.98%)   |
| Partial C drafts               | 401                  |
| Not implemented                | 136                  |

### By component

Components below follow source locations. Unimplemented routines are not assigned
a component from provisional function identifiers.

| Component         | Implemented functions | Matching functions | Matching code bytes |
| ----------------- | --------------------- | ------------------ | ------------------- |
| Shared game code  | 36                    | 36                 | 6,372               |
| N64 game/platform | 334                   | 334                | 106,260             |
| SDK (shared)      | 24                    | 24                 | 3,592               |
| SDK (N64)         | 236                   | 236                | 57,168              |
| Partial C drafts  | 401                   | 0                  | 0                   |

## Parts

Each part lists routines in a 64 KiB USA address block.

| Part                                                | Address range                | Implemented functions | Matching functions | Matching code bytes    |
| --------------------------------------------------- | ---------------------------- | --------------------- | ------------------ | ---------------------- |
| [n64-usa-80040000.md](progress/n64-usa-80040000.md) | `0x80040000` to `0x80050000` | 36/45 (80.00%)        | 23/45 (51.11%)     | 3,636/19,340 (18.80%)  |
| [n64-usa-80050000.md](progress/n64-usa-80050000.md) | `0x80050000` to `0x80060000` | 118/135 (87.41%)      | 70/135 (51.85%)    | 17,204/59,492 (28.92%) |
| [n64-usa-80060000.md](progress/n64-usa-80060000.md) | `0x80060000` to `0x80070000` | 110/116 (94.83%)      | 67/116 (57.76%)    | 12,576/65,812 (19.11%) |
| [n64-usa-80070000.md](progress/n64-usa-80070000.md) | `0x80070000` to `0x80080000` | 130/163 (79.75%)      | 104/163 (63.80%)   | 24,104/41,180 (58.53%) |
| [n64-usa-80080000.md](progress/n64-usa-80080000.md) | `0x80080000` to `0x80090000` | 217/235 (92.34%)      | 171/235 (72.77%)   | 40,336/65,184 (61.88%) |
| [n64-usa-80090000.md](progress/n64-usa-80090000.md) | `0x80090000` to `0x800a0000` | 48/54 (88.89%)        | 39/54 (72.22%)     | 8,636/19,568 (44.13%)  |
| [n64-usa-800a0000.md](progress/n64-usa-800a0000.md) | `0x800a0000` to `0x800b0000` | 33/45 (73.33%)        | 9/45 (20.00%)      | 5,928/66,412 (8.93%)   |
| [n64-usa-800b0000.md](progress/n64-usa-800b0000.md) | `0x800b0000` to `0x800c0000` | 61/71 (85.92%)        | 22/71 (30.99%)     | 13,456/65,940 (20.41%) |
| [n64-usa-800c0000.md](progress/n64-usa-800c0000.md) | `0x800c0000` to `0x800d0000` | 22/26 (84.62%)        | 9/26 (34.62%)      | 4,996/68,456 (7.30%)   |
| [n64-usa-800d0000.md](progress/n64-usa-800d0000.md) | `0x800d0000` to `0x800e0000` | 61/64 (95.31%)        | 24/64 (37.50%)     | 9,400/61,796 (15.21%)  |
| [n64-usa-800e0000.md](progress/n64-usa-800e0000.md) | `0x800e0000` to `0x800f0000` | 50/51 (98.04%)        | 20/51 (39.22%)     | 5,224/64,652 (8.08%)   |
| [n64-usa-800f0000.md](progress/n64-usa-800f0000.md) | `0x800f0000` to `0x80100000` | 100/112 (89.29%)      | 52/112 (46.43%)    | 19,920/66,580 (29.92%) |
| [n64-usa-80100000.md](progress/n64-usa-80100000.md) | `0x80100000` to `0x80110000` | 45/50 (90.00%)        | 20/50 (40.00%)     | 7,976/24,432 (32.65%)  |
