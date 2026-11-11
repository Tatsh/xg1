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
| Nintendo 64 USA | GCC 2.7.2 / IDO 5.3 / GNU as 2.9.5 | 866/1,167 (74.21%)    | 545/1,167 (46.70%) | 321      | 301             | 150,604/688,844 (21.86%) |

## Nintendo 64

| Measure                        | Count              |
| ------------------------------ | ------------------ |
| Functions in the USA inventory | 1,167              |
| Implemented functions          | 866/1,167 (74.21%) |
| Matching functions             | 545/1,167 (46.70%) |
| Partial C drafts               | 321                |
| Not implemented                | 301                |

### By component

Components below follow source locations. Unimplemented routines are not assigned
a component from provisional function identifiers.

| Component         | Implemented functions | Matching functions | Matching code bytes |
| ----------------- | --------------------- | ------------------ | ------------------- |
| Shared game code  | 33                    | 33                 | 5,656               |
| N64 game/platform | 276                   | 276                | 91,884              |
| SDK (shared)      | 22                    | 22                 | 2,892               |
| SDK (N64)         | 214                   | 214                | 50,172              |
| Partial C drafts  | 321                   | 0                  | 0                   |

## Parts

Each part lists routines in a 64 KiB USA address block.

| Part                                                | Address range                | Implemented functions | Matching functions | Matching code bytes    |
| --------------------------------------------------- | ---------------------------- | --------------------- | ------------------ | ---------------------- |
| [n64-usa-80040000.md](progress/n64-usa-80040000.md) | `0x80040000` to `0x80050000` | 29/45 (64.44%)        | 21/45 (46.67%)     | 3,272/19,340 (16.92%)  |
| [n64-usa-80050000.md](progress/n64-usa-80050000.md) | `0x80050000` to `0x80060000` | 97/135 (71.85%)       | 61/135 (45.19%)    | 15,432/59,492 (25.94%) |
| [n64-usa-80060000.md](progress/n64-usa-80060000.md) | `0x80060000` to `0x80070000` | 90/116 (77.59%)       | 61/116 (52.59%)    | 11,140/65,812 (16.93%) |
| [n64-usa-80070000.md](progress/n64-usa-80070000.md) | `0x80070000` to `0x80080000` | 107/163 (65.64%)      | 88/163 (53.99%)    | 19,784/41,180 (48.04%) |
| [n64-usa-80080000.md](progress/n64-usa-80080000.md) | `0x80080000` to `0x80090000` | 192/235 (81.70%)      | 159/235 (67.66%)   | 36,356/65,184 (55.77%) |
| [n64-usa-80090000.md](progress/n64-usa-80090000.md) | `0x80090000` to `0x800a0000` | 44/54 (81.48%)        | 35/54 (64.81%)     | 7,464/19,568 (38.14%)  |
| [n64-usa-800a0000.md](progress/n64-usa-800a0000.md) | `0x800a0000` to `0x800b0000` | 28/45 (62.22%)        | 7/45 (15.56%)      | 5,372/66,412 (8.09%)   |
| [n64-usa-800b0000.md](progress/n64-usa-800b0000.md) | `0x800b0000` to `0x800c0000` | 50/71 (70.42%)        | 16/71 (22.54%)     | 11,896/65,940 (18.04%) |
| [n64-usa-800c0000.md](progress/n64-usa-800c0000.md) | `0x800c0000` to `0x800d0000` | 19/26 (73.08%)        | 6/26 (23.08%)      | 4,188/68,456 (6.12%)   |
| [n64-usa-800d0000.md](progress/n64-usa-800d0000.md) | `0x800d0000` to `0x800e0000` | 52/64 (81.25%)        | 17/64 (26.56%)     | 7,592/61,796 (12.29%)  |
| [n64-usa-800e0000.md](progress/n64-usa-800e0000.md) | `0x800e0000` to `0x800f0000` | 40/51 (78.43%)        | 13/51 (25.49%)     | 3,248/64,652 (5.02%)   |
| [n64-usa-800f0000.md](progress/n64-usa-800f0000.md) | `0x800f0000` to `0x80100000` | 82/112 (73.21%)       | 43/112 (38.39%)    | 17,376/66,580 (26.10%) |
| [n64-usa-80100000.md](progress/n64-usa-80100000.md) | `0x80100000` to `0x80110000` | 36/50 (72.00%)        | 18/50 (36.00%)     | 7,484/24,432 (30.63%)  |
