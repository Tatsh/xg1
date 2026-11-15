/* Set the CPU and RCP interrupt masks and return their previous combined state.
 * CP0 Status access and its hazard spacing require architectural MIPS assembly.
 */
    .set noreorder
    .set noat

    .equ MI_INTR_MASK_REG, 0xA430000C
    .equ CPU_INTERRUPT_MASK, 0xFF01
    .equ RCP_INTERRUPT_MASK, 0x003F0000
    .equ RCP_INTERRUPT_BITS, 0x3F
    .equ GLOBAL_MASK_CLEAR, 0xFFFF00FF

    .text
    .balign 4
    .globl osSetIntMask
    .type osSetIntMask, @function
osSetIntMask:
    mfc0       $t4, $12
    andi       $v0, $t4, CPU_INTERRUPT_MASK
    lui        $t0, %hi(__OSGlobalIntMask)
    addiu      $t0, $t0, %lo(__OSGlobalIntMask)
    lw         $t3, 0($t0)
    addiu      $at, $zero, -1
    xor        $t0, $t3, $at
    andi       $t0, $t0, 0xFF00
    or         $v0, $v0, $t0
    lui        $t2, %hi(MI_INTR_MASK_REG)
    lw         $t2, %lo(MI_INTR_MASK_REG)($t2)
    beqz       $t2, .Lmask_read
    srl        $t1, $t3, 16
    addiu      $at, $zero, -1
    xor        $t1, $t1, $at
    andi       $t1, $t1, RCP_INTERRUPT_BITS
    or         $t2, $t2, $t1
.Lmask_read:
    sll        $t2, $t2, 16
    or         $v0, $v0, $t2
    lui        $at, (RCP_INTERRUPT_MASK >> 16)
    and        $t0, $a0, $at
    and        $t0, $t0, $t3
    srl        $t0, $t0, 15
    lui        $t2, %hi(__osRcpImTable)
    addu       $t2, $t2, $t0
    lhu        $t2, %lo(__osRcpImTable)($t2)
    lui        $at, %hi(MI_INTR_MASK_REG)
    sw         $t2, %lo(MI_INTR_MASK_REG)($at)
    andi       $t0, $a0, CPU_INTERRUPT_MASK
    andi       $t1, $t3, 0xFF00
    and        $t0, $t0, $t1
    lui        $at, (GLOBAL_MASK_CLEAR >> 16)
    ori        $at, $at, (GLOBAL_MASK_CLEAR & 0xFFFF)
    and        $t4, $t4, $at
    or         $t4, $t4, $t0
    mtc0       $t4, $12
    nop
    nop
    jr         $ra
    nop
    .size osSetIntMask, . - osSetIntMask
