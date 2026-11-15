/* Flush every indexed line in the eight-KiB R4300 data cache. */
    .set noreorder
    .set noat

    .equ DCACHE_BASE, 0x80000000
    .equ DCACHE_SIZE, 0x2000
    .equ DCACHE_LINE_SIZE, 0x10
    .equ DCACHE_INDEX_WRITEBACK_INVALIDATE, 0x01

    .text
    .balign 4
    .globl osWritebackDCacheAll
    .type osWritebackDCacheAll, @function
osWritebackDCacheAll:
    lui        $t0, (DCACHE_BASE >> 16)
    addiu      $t2, $zero, DCACHE_SIZE
    addu       $t1, $t0, $t2
    addiu      $t1, $t1, -DCACHE_LINE_SIZE
.Lline_loop:
    cache      DCACHE_INDEX_WRITEBACK_INVALIDATE, 0($t0)
    sltu       $at, $t0, $t1
    bnez       $at, .Lline_loop
    addiu      $t0, $t0, DCACHE_LINE_SIZE
    jr         $ra
    nop
    .size osWritebackDCacheAll, . - osWritebackDCacheAll
