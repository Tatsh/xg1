/* Install the development-hardware mapping in the final R4300 TLB entry. */
    .set noreorder
    .set noat

    .equ RDB_TLB_INDEX, 31
    .equ RDB_ENTRY_FLAGS, 0x17
    .equ RDB_ENTRYLO_ODD_INVALID, 1
    .equ RDB_VIRTUAL_BASE, 0xC0000000
    .equ RDB_PHYSICAL_BASE, 0x80000000
    .equ TLB_PHYSICAL_PAGE_SHIFT, 6

    .text
    .balign 4
    .globl osMapTLBRdb
    .type osMapTLBRdb, @function
osMapTLBRdb:
    mfc0       $t0, $10
    addiu      $t1, $zero, RDB_TLB_INDEX
    mtc0       $t1, $0
    mtc0       $zero, $5
    addiu      $t2, $zero, RDB_ENTRY_FLAGS
    lui        $t1, (RDB_VIRTUAL_BASE >> 16)
    mtc0       $t1, $10
    lui        $t1, (RDB_PHYSICAL_BASE >> 16)
    srl        $t3, $t1, TLB_PHYSICAL_PAGE_SHIFT
    or         $t3, $t3, $t2
    mtc0       $t3, $2
    addiu      $t1, $zero, RDB_ENTRYLO_ODD_INVALID
    mtc0       $t1, $3
    nop
    tlbwi
    nop
    nop
    nop
    nop
    mtc0       $t0, $10
    jr         $ra
    nop
    .size osMapTLBRdb, . - osMapTLBRdb
