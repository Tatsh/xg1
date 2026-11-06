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

| Release         | Compiler            | Implemented functions | Matching functions | C drafts | Not implemented | Matching code bytes    |
| --------------- | ------------------- | --------------------- | ------------------ | -------- | --------------- | ---------------------- |
| Nintendo 64 USA | GCC 2.7.2 / IDO 5.3 | 429/1,166 (36.79%)    | 396/1,166 (33.96%) | 33       | 737             | 45,024/688,712 (6.54%) |

## Nintendo 64

| Measure                        | Count              |
| ------------------------------ | ------------------ |
| Functions in the USA inventory | 1,166              |
| Implemented functions          | 429/1,166 (36.79%) |
| Matching functions             | 396/1,166 (33.96%) |
| Partial C drafts               | 33                 |
| Not implemented                | 737                |

### By component

Components below follow source locations. Unimplemented routines are not assigned
a component from provisional function identifiers.

| Component        | Implemented functions | Matching functions | Matching code bytes |
| ---------------- | --------------------- | ------------------ | ------------------- |
| Game code        | 196                   | 196                | 20,796              |
| N64 platform     | 14                    | 14                 | 1,584               |
| SDK (libultra)   | 186                   | 186                | 22,644              |
| Partial C drafts | 33                    | 0                  | 0                   |

## Parts

Each part lists routines in a 64 KiB USA address block.

| Part                                                | Address range                | Implemented functions | Matching functions | Matching code bytes    |
| --------------------------------------------------- | ---------------------------- | --------------------- | ------------------ | ---------------------- |
| [n64-usa-80040000.md](progress/n64-usa-80040000.md) | `0x80040000` to `0x80050000` | 21/45 (46.67%)        | 20/45 (44.44%)     | 1,672/19,288 (8.67%)   |
| [n64-usa-80050000.md](progress/n64-usa-80050000.md) | `0x80050000` to `0x80060000` | 49/135 (36.30%)       | 47/135 (34.81%)    | 4,324/59,440 (7.27%)   |
| [n64-usa-80060000.md](progress/n64-usa-80060000.md) | `0x80060000` to `0x80070000` | 56/116 (48.28%)       | 52/116 (44.83%)    | 4,472/65,812 (6.80%)   |
| [n64-usa-80070000.md](progress/n64-usa-80070000.md) | `0x80070000` to `0x80080000` | 62/163 (38.04%)       | 62/163 (38.04%)    | 6,404/41,180 (15.55%)  |
| [n64-usa-80080000.md](progress/n64-usa-80080000.md) | `0x80080000` to `0x80090000` | 128/235 (54.47%)      | 128/235 (54.47%)   | 16,488/65,184 (25.29%) |
| [n64-usa-80090000.md](progress/n64-usa-80090000.md) | `0x80090000` to `0x800a0000` | 30/54 (55.56%)        | 30/54 (55.56%)     | 2,992/19,540 (15.31%)  |
| [n64-usa-800a0000.md](progress/n64-usa-800a0000.md) | `0x800a0000` to `0x800b0000` | 7/45 (15.56%)         | 1/45 (2.22%)       | 48/66,412 (0.07%)      |
| [n64-usa-800b0000.md](progress/n64-usa-800b0000.md) | `0x800b0000` to `0x800c0000` | 8/71 (11.27%)         | 3/71 (4.23%)       | 264/65,940 (0.40%)     |
| [n64-usa-800c0000.md](progress/n64-usa-800c0000.md) | `0x800c0000` to `0x800d0000` | 9/26 (34.62%)         | 5/26 (19.23%)      | 3,652/68,456 (5.33%)   |
| [n64-usa-800d0000.md](progress/n64-usa-800d0000.md) | `0x800d0000` to `0x800e0000` | 13/63 (20.63%)        | 9/63 (14.29%)      | 1,552/61,796 (2.51%)   |
| [n64-usa-800e0000.md](progress/n64-usa-800e0000.md) | `0x800e0000` to `0x800f0000` | 14/51 (27.45%)        | 9/51 (17.65%)      | 840/64,652 (1.30%)     |
| [n64-usa-800f0000.md](progress/n64-usa-800f0000.md) | `0x800f0000` to `0x80100000` | 22/112 (19.64%)       | 20/112 (17.86%)    | 1,836/66,580 (2.76%)   |
| [n64-usa-80100000.md](progress/n64-usa-80100000.md) | `0x80100000` to `0x80110000` | 10/50 (20.00%)        | 10/50 (20.00%)     | 480/24,432 (1.96%)     |
