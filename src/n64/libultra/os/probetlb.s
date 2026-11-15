/* Probe the R4300 TLB and restore EntryHi before returning. */
    .set noreorder
    .set noat

    .equ TLB_ASID_MASK, 0xFF
    .equ TLB_VPN2_MASK, -0x2000
    .equ TLB_PAGE_SIZE, 0x2000
    .equ TLB_PROBE_FAILURE, 0x80000000
    .equ TLB_ENTRY_VALID, 2
    .equ TLB_PHYSICAL_PAGE_MASK, 0x3FFFFFC0
    .equ TLB_PHYSICAL_PAGE_SHIFT, 6

    .text
    .balign 4
    .globl __osProbeTLB
    .type __osProbeTLB, @function
__osProbeTLB:
    mfc0       $t0, $10
    andi       $t1, $t0, TLB_ASID_MASK
    addiu      $at, $zero, TLB_VPN2_MASK
    and        $t2, $a0, $at
    or         $t1, $t1, $t2
    mtc0       $t1, $10
    nop
    nop
    nop
    tlbp
    nop
    nop
    mfc0       $t3, $0
    lui        $at, (TLB_PROBE_FAILURE >> 16)
    and        $t3, $t3, $at
    bnez       $t3, .Lprobe_failed
    nop
    tlbr
    nop
    nop
    nop
    mfc0       $t3, $5
    addi       $t3, $t3, TLB_PAGE_SIZE
    srl        $t3, $t3, 1
    and        $t4, $t3, $a0
    bnez       $t4, .Lodd_page
    addi       $t3, $t3, -1
    mfc0       $v0, $2
    b          .Lentry_selected
    nop
.Lodd_page:
    mfc0       $v0, $3
.Lentry_selected:
    andi       $t5, $v0, TLB_ENTRY_VALID
    beqz       $t5, .Lprobe_failed
    nop
    lui        $at, (TLB_PHYSICAL_PAGE_MASK >> 16)
    ori        $at, $at, (TLB_PHYSICAL_PAGE_MASK & 0xFFFF)
    and        $v0, $v0, $at
    sll        $v0, $v0, TLB_PHYSICAL_PAGE_SHIFT
    and        $t5, $a0, $t3
    add        $v0, $v0, $t5
    b          .Lprobe_done
    nop
.Lprobe_failed:
    addiu      $v0, $zero, -1
.Lprobe_done:
    mtc0       $t0, $10
    jr         $ra
    nop
    .size __osProbeTLB, . - __osProbeTLB
