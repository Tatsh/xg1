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
| Nintendo 64 USA | GCC 2.7.2 / IDO 5.3 / GNU as 2.9.5 | 849/1,167 (72.75%)    | 538/1,167 (46.10%) | 311      | 318             | 147,944/688,844 (21.48%) |

## Nintendo 64

| Measure                        | Count              |
| ------------------------------ | ------------------ |
| Functions in the USA inventory | 1,167              |
| Implemented functions          | 849/1,167 (72.75%) |
| Matching functions             | 538/1,167 (46.10%) |
| Partial C drafts               | 311                |
| Not implemented                | 318                |

### By component

Components below follow source locations. Unimplemented routines are not assigned
a component from provisional function identifiers.

| Component         | Implemented functions | Matching functions | Matching code bytes |
| ----------------- | --------------------- | ------------------ | ------------------- |
| Shared game code  | 32                    | 32                 | 5,276               |
| N64 game/platform | 273                   | 273                | 90,740              |
| SDK (shared)      | 22                    | 22                 | 2,892               |
| SDK (N64)         | 211                   | 211                | 49,036              |
| Partial C drafts  | 311                   | 0                  | 0                   |

## Parts

Each part lists routines in a 64 KiB USA address block.

| Part                                                | Address range                | Implemented functions | Matching functions | Matching code bytes    |
| --------------------------------------------------- | ---------------------------- | --------------------- | ------------------ | ---------------------- |
| [n64-usa-80040000.md](progress/n64-usa-80040000.md) | `0x80040000` to `0x80050000` | 28/45 (62.22%)        | 21/45 (46.67%)     | 3,272/19,340 (16.92%)  |
| [n64-usa-80050000.md](progress/n64-usa-80050000.md) | `0x80050000` to `0x80060000` | 92/135 (68.15%)       | 59/135 (43.70%)    | 14,668/59,492 (24.66%) |
| [n64-usa-80060000.md](progress/n64-usa-80060000.md) | `0x80060000` to `0x80070000` | 89/116 (76.72%)       | 61/116 (52.59%)    | 11,140/65,812 (16.93%) |
| [n64-usa-80070000.md](progress/n64-usa-80070000.md) | `0x80070000` to `0x80080000` | 106/163 (65.03%)      | 87/163 (53.37%)    | 19,408/41,180 (47.13%) |
| [n64-usa-80080000.md](progress/n64-usa-80080000.md) | `0x80080000` to `0x80090000` | 187/235 (79.57%)      | 157/235 (66.81%)   | 35,596/65,184 (54.61%) |
| [n64-usa-80090000.md](progress/n64-usa-80090000.md) | `0x80090000` to `0x800a0000` | 44/54 (81.48%)        | 35/54 (64.81%)     | 7,464/19,568 (38.14%)  |
| [n64-usa-800a0000.md](progress/n64-usa-800a0000.md) | `0x800a0000` to `0x800b0000` | 28/45 (62.22%)        | 7/45 (15.56%)      | 5,372/66,412 (8.09%)   |
| [n64-usa-800b0000.md](progress/n64-usa-800b0000.md) | `0x800b0000` to `0x800c0000` | 50/71 (70.42%)        | 16/71 (22.54%)     | 11,896/65,940 (18.04%) |
| [n64-usa-800c0000.md](progress/n64-usa-800c0000.md) | `0x800c0000` to `0x800d0000` | 19/26 (73.08%)        | 6/26 (23.08%)      | 4,188/68,456 (6.12%)   |
| [n64-usa-800d0000.md](progress/n64-usa-800d0000.md) | `0x800d0000` to `0x800e0000` | 51/64 (79.69%)        | 16/64 (25.00%)     | 7,212/61,796 (11.67%)  |
| [n64-usa-800e0000.md](progress/n64-usa-800e0000.md) | `0x800e0000` to `0x800f0000` | 40/51 (78.43%)        | 13/51 (25.49%)     | 3,248/64,652 (5.02%)   |
| [n64-usa-800f0000.md](progress/n64-usa-800f0000.md) | `0x800f0000` to `0x80100000` | 79/112 (70.54%)       | 42/112 (37.50%)    | 16,996/66,580 (25.53%) |
| [n64-usa-80100000.md](progress/n64-usa-80100000.md) | `0x80100000` to `0x80110000` | 36/50 (72.00%)        | 18/50 (36.00%)     | 7,484/24,432 (30.63%)  |
