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
| Nintendo 64 USA | GCC 2.7.2 / IDO 5.3 | 377/1,166 (32.33%) | 789                  | 34,332/688,576 (4.99%) |

## Nintendo 64

| Measure                        | Count |
| ------------------------------ | ----- |
| Functions in the USA inventory | 1,166 |
| Matching functions             | 377   |
| Unmeasured functions           | 789   |

### By component

Components below follow accepted source locations. Unmeasured routines are not assigned
a component from provisional function identifiers.

| Component      | Matching functions | Matching code bytes |
| -------------- | ------------------ | ------------------- |
| Game code      | 189                | 15,328              |
| N64 platform   | 14                 | 1,584               |
| SDK (libultra) | 174                | 17,420              |

## Parts

Each part lists routines in a 64 KiB USA address block.

| Part                                                | Address range                | Matching functions | Matching code bytes    |
| --------------------------------------------------- | ---------------------------- | ------------------ | ---------------------- |
| [n64-usa-80040000.md](progress/n64-usa-80040000.md) | `0x80040000` to `0x80050000` | 19/45 (42.22%)     | 1,400/19,268 (7.27%)   |
| [n64-usa-80050000.md](progress/n64-usa-80050000.md) | `0x80050000` to `0x80060000` | 46/135 (34.07%)    | 3,796/59,324 (6.40%)   |
| [n64-usa-80060000.md](progress/n64-usa-80060000.md) | `0x80060000` to `0x80070000` | 51/116 (43.97%)    | 4,224/65,812 (6.42%)   |
| [n64-usa-80070000.md](progress/n64-usa-80070000.md) | `0x80070000` to `0x80080000` | 59/163 (36.20%)    | 5,644/41,180 (13.71%)  |
| [n64-usa-80080000.md](progress/n64-usa-80080000.md) | `0x80080000` to `0x80090000` | 121/235 (51.49%)   | 12,404/65,184 (19.03%) |
| [n64-usa-80090000.md](progress/n64-usa-80090000.md) | `0x80090000` to `0x800a0000` | 27/54 (50.00%)     | 2,356/19,540 (12.06%)  |
| [n64-usa-800a0000.md](progress/n64-usa-800a0000.md) | `0x800a0000` to `0x800b0000` | 1/45 (2.22%)       | 48/66,412 (0.07%)      |
| [n64-usa-800b0000.md](progress/n64-usa-800b0000.md) | `0x800b0000` to `0x800c0000` | 3/71 (4.23%)       | 264/65,940 (0.40%)     |
| [n64-usa-800c0000.md](progress/n64-usa-800c0000.md) | `0x800c0000` to `0x800d0000` | 3/26 (11.54%)      | 28/68,456 (0.04%)      |
| [n64-usa-800d0000.md](progress/n64-usa-800d0000.md) | `0x800d0000` to `0x800e0000` | 8/63 (12.70%)      | 1,012/61,796 (1.64%)   |
| [n64-usa-800e0000.md](progress/n64-usa-800e0000.md) | `0x800e0000` to `0x800f0000` | 9/51 (17.65%)      | 840/64,652 (1.30%)     |
| [n64-usa-800f0000.md](progress/n64-usa-800f0000.md) | `0x800f0000` to `0x80100000` | 20/112 (17.86%)    | 1,836/66,580 (2.76%)   |
| [n64-usa-80100000.md](progress/n64-usa-80100000.md) | `0x80100000` to `0x80110000` | 10/50 (20.00%)     | 480/24,432 (1.96%)     |
