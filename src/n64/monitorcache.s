/* Flush both cache arrays before returning from the cartridge monitor. */
    .set noreorder
    .set noat

    .equ CACHE_BASE, 0x80000000
    .equ DCACHE_LAST_LINE, 0x1FF0
    .equ ICACHE_LAST_LINE, 0x3FE0
    .equ DCACHE_LINE_SIZE, 0x10
    .equ ICACHE_LINE_SIZE, 0x20
    .equ DCACHE_INDEX_WRITEBACK_INVALIDATE, 0x01
    .equ ICACHE_INDEX_INVALIDATE, 0x00

    .text
    .balign 4
    .globl WritebackInvalidateMonitorDataCache
    .type WritebackInvalidateMonitorDataCache, @function
WritebackInvalidateMonitorDataCache:
    lui        $t0, (CACHE_BASE >> 16)
    addiu      $t1, $t0, DCACHE_LAST_LINE
.Ldcache_loop:
    cache      DCACHE_INDEX_WRITEBACK_INVALIDATE, 0($t0)
    bne        $t0, $t1, .Ldcache_loop
    addiu      $t0, $t0, DCACHE_LINE_SIZE
    jr         $ra
    nop
    .size WritebackInvalidateMonitorDataCache, . - WritebackInvalidateMonitorDataCache

    .globl InvalidateMonitorInstructionCache
    .type InvalidateMonitorInstructionCache, @function
InvalidateMonitorInstructionCache:
    lui        $t0, (CACHE_BASE >> 16)
    addiu      $t1, $t0, ICACHE_LAST_LINE
.Licache_loop:
    cache      ICACHE_INDEX_INVALIDATE, 0($t0)
    bne        $t0, $t1, .Licache_loop
    addiu      $t0, $t0, ICACHE_LINE_SIZE
    jr         $ra
    nop
    .size InvalidateMonitorInstructionCache, . - InvalidateMonitorInstructionCache
