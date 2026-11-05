# Progress

The USA release is reconstructed from disassembly with GCC 2.7.2 and IDO 5.3.
A green routine matches every original byte after linking all references to verified
addresses. Relocations and register differences are never masked. Unmeasured routines
contribute zero verified bytes. Partial candidate matches are not counted.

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

| Release         | Compiler            | Matching functions | Unmeasured functions | Matching code bytes    |
| --------------- | ------------------- | ------------------ | -------------------- | ---------------------- |
| Nintendo 64 USA | GCC 2.7.2 / IDO 5.3 | 392/1,166 (33.62%) | 774                  | 38,004/688,596 (5.52%) |

## Nintendo 64

| Measure                        | Count |
| ------------------------------ | ----- |
| Functions in the USA inventory | 1,166 |
| Matching functions             | 392   |
| Unmeasured functions           | 774   |

### By component

Components below follow accepted source locations. Unmeasured routines are not assigned
a component from provisional function identifiers.

| Component      | Matching functions | Matching code bytes |
| -------------- | ------------------ | ------------------- |
| Game code      | 193                | 16,360              |
| N64 platform   | 14                 | 1,584               |
| SDK (libultra) | 185                | 20,060              |

## Parts

Each part lists routines in a 64 KiB USA address block.

| Part                                                | Address range                | Matching functions | Matching code bytes    |
| --------------------------------------------------- | ---------------------------- | ------------------ | ---------------------- |
| [n64-usa-80040000.md](progress/n64-usa-80040000.md) | `0x80040000` to `0x80050000` | 20/45 (44.44%)     | 1,672/19,288 (8.67%)   |
| [n64-usa-80050000.md](progress/n64-usa-80050000.md) | `0x80050000` to `0x80060000` | 46/135 (34.07%)    | 3,796/59,324 (6.40%)   |
| [n64-usa-80060000.md](progress/n64-usa-80060000.md) | `0x80060000` to `0x80070000` | 52/116 (44.83%)    | 4,472/65,812 (6.80%)   |
| [n64-usa-80070000.md](progress/n64-usa-80070000.md) | `0x80070000` to `0x80080000` | 62/163 (38.04%)    | 6,404/41,180 (15.55%)  |
| [n64-usa-80080000.md](progress/n64-usa-80080000.md) | `0x80080000` to `0x80090000` | 127/235 (54.04%)   | 13,904/65,184 (21.33%) |
| [n64-usa-80090000.md](progress/n64-usa-80090000.md) | `0x80090000` to `0x800a0000` | 30/54 (55.56%)     | 2,992/19,540 (15.31%)  |
| [n64-usa-800a0000.md](progress/n64-usa-800a0000.md) | `0x800a0000` to `0x800b0000` | 1/45 (2.22%)       | 48/66,412 (0.07%)      |
| [n64-usa-800b0000.md](progress/n64-usa-800b0000.md) | `0x800b0000` to `0x800c0000` | 3/71 (4.23%)       | 264/65,940 (0.40%)     |
| [n64-usa-800c0000.md](progress/n64-usa-800c0000.md) | `0x800c0000` to `0x800d0000` | 4/26 (15.38%)      | 284/68,456 (0.41%)     |
| [n64-usa-800d0000.md](progress/n64-usa-800d0000.md) | `0x800d0000` to `0x800e0000` | 8/63 (12.70%)      | 1,012/61,796 (1.64%)   |
| [n64-usa-800e0000.md](progress/n64-usa-800e0000.md) | `0x800e0000` to `0x800f0000` | 9/51 (17.65%)      | 840/64,652 (1.30%)     |
| [n64-usa-800f0000.md](progress/n64-usa-800f0000.md) | `0x800f0000` to `0x80100000` | 20/112 (17.86%)    | 1,836/66,580 (2.76%)   |
| [n64-usa-80100000.md](progress/n64-usa-80100000.md) | `0x80100000` to `0x80110000` | 10/50 (20.00%)     | 480/24,432 (1.96%)     |
