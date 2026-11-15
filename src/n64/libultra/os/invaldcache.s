/* Invalidate data cache lines, writing back partial boundary lines first. */
    .set noreorder
    .set noat

    .equ DCACHE_SIZE, 0x2000
    .equ DCACHE_LINE_SIZE, 0x10
    .equ DCACHE_LINE_MASK, 0x0F
    .equ DCACHE_BASE, 0x80000000
    .equ DCACHE_HIT_INVALIDATE, 0x11
    .equ DCACHE_HIT_WRITEBACK_INVALIDATE, 0x15
    .equ DCACHE_INDEX_WRITEBACK_INVALIDATE, 0x01

    .text
    .balign 4
    .globl osInvalDCache
    .type osInvalDCache, @function
osInvalDCache:
    blez       $a1, .Lreturn
    nop
    addiu      $t3, $zero, DCACHE_SIZE
    sltu       $at, $a1, $t3
    beqz       $at, .Lall_lines
    nop
    or         $t0, $a0, $zero
    addu       $t1, $a0, $a1
    sltu       $at, $t0, $t1
    beqz       $at, .Lreturn
    nop
    andi       $t2, $t0, DCACHE_LINE_MASK
    beqz       $t2, .Lend_boundary
    addiu      $t1, $t1, -DCACHE_LINE_SIZE
    subu       $t0, $t0, $t2
    cache      DCACHE_HIT_WRITEBACK_INVALIDATE, 0($t0)
    sltu       $at, $t0, $t1
    beqz       $at, .Lreturn
    nop
    addiu      $t0, $t0, DCACHE_LINE_SIZE
.Lend_boundary:
    andi       $t2, $t1, DCACHE_LINE_MASK
    beqz       $t2, .Lline_loop
    nop
    subu       $t1, $t1, $t2
    cache      DCACHE_HIT_WRITEBACK_INVALIDATE, DCACHE_LINE_SIZE($t1)
    sltu       $at, $t1, $t0
    bnez       $at, .Lreturn
    nop
.Lline_loop:
    cache      DCACHE_HIT_INVALIDATE, 0($t0)
    sltu       $at, $t0, $t1
    bnez       $at, .Lline_loop
    addiu      $t0, $t0, DCACHE_LINE_SIZE
.Lreturn:
    jr         $ra
    nop
.Lall_lines:
    lui        $t0, (DCACHE_BASE >> 16)
    addu       $t1, $t0, $t3
    addiu      $t1, $t1, -DCACHE_LINE_SIZE
.Lall_loop:
    cache      DCACHE_INDEX_WRITEBACK_INVALIDATE, 0($t0)
    sltu       $at, $t0, $t1
    bnez       $at, .Lall_loop
    addiu      $t0, $t0, DCACHE_LINE_SIZE
    jr         $ra
    nop
    .size osInvalDCache, . - osInvalDCache
