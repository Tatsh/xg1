/* Cartridge monitor exception entry, context restore, and context save.
 * This monitor owns the interrupted CPU state and must use architectural MIPS
 * instructions; compiler-generated C cannot preserve the complete register set.
 */
    .set noreorder
    .set noat
    /* Doubleword loads and stores save the complete 64-bit registers. */
    .ifdef XG1_GP64
    .set gp=64
    .endif
    .equ TLB_EXCEPTION_VECTOR, 0x80000000
    .equ GENERAL_EXCEPTION_VECTOR, 0x80000180
    .equ PI_STATUS_REGISTER, 0xA4600010
    .equ MONITOR_HOST_COMMAND_REGISTER, 0xB1FFFFF0
    .equ CP0_STATUS_FPU_ENABLE, 0x20000000
    .equ CP0_STATUS_FR, 0x04000000
    .equ ORIGINAL_VECTOR_RETURN_DISTANCE, 0x194
    .equ MONITOR_BREAK_EXCEPTION, 9
    .equ MONITOR_BREAK_CLASS_FIRST, 0x400
    .equ MONITOR_BREAK_CLASS_END, 0x40A
    .equ MONITOR_BREAK_WAIT_ITERATIONS, 100

    .text
    .balign 4
    .globl HandleCartridgeMonitorException
    .type HandleCartridgeMonitorException, @function
HandleCartridgeMonitorException:
    lui        $k0, %hi(g_adCartridgeMonitorContext)
    addiu      $k0, $k0, %lo(g_adCartridgeMonitorContext)
    sd         $at, 0x328($k0)
    sd         $v0, 0x330($k0)
    mfc0       $at, $13
    lw         $v0, 0x338($k0)
    srl        $at, $at, 2
    andi       $at, $at, 0x1F
    beqz       $at, .L80076338
    srlv      $v0, $v0, $at
    andi       $v0, $v0, 0x1
    bnez       $v0, .L80076354
    nop
.L80076328:
    ld         $at, 0x328($k0)
    ld         $v0, 0x330($k0)
    /* Run the saved general vector words that precede their continuation. */
    .ifdef XG1_GP64
    bgez       $zero, g_awOriginalGeneralExceptionVectorWords
    .else
    bgez       $zero, . - ORIGINAL_VECTOR_RETURN_DISTANCE
    .endif
    nop
.L80076338:
    mfc0       $at, $13
    nop
    andi       $at, $at, 0x800
    beqz       $at, .L80076328
    nop
    bgez       $zero, .L8007638C
    nop
.L80076354:
    addiu      $v0, $zero, MONITOR_BREAK_EXCEPTION
    bne        $at, $v0, .L80076384
    nop
    mfc0       $v0, $14
    nop
    lw         $v0, 0x0($v0)
    nop
    srl        $v0, $v0, 6
    addiu      $at, $v0, -MONITOR_BREAK_CLASS_FIRST
    bgez       $at, .L80076554
    nop
.L80076380:
    addiu      $at, $zero, MONITOR_BREAK_EXCEPTION
    /* Records the exception code in $at, then enters the monitor command loop. */
    .globl EnterCartridgeMonitorWithExceptionCode
EnterCartridgeMonitorWithExceptionCode:
.L80076384:
    sb         $at, 0x320($k0)
    sb         $zero, 0x322($k0)
.L8007638C:
    addiu      $at, $zero, 0x1
    sw         $at, 0x33C($k0)
    ld         $at, 0x328($k0)
    ld         $v0, 0x330($k0)
    sd         $ra, 0xF8($k0)
    jal        SaveCartridgeMonitorCpuContext
    nop
    lui        $sp, %hi(g_abCartridgeMonitorStackTop)
    addiu      $sp, $sp, %lo(g_abCartridgeMonitorStackTop)
    jal        ProcessCartridgeMonitorCommands
    nop
    jal        WritebackInvalidateMonitorDataCache
    nop
    jal        InvalidateMonitorInstructionCache
    nop
    lui        $k0, %hi(g_adCartridgeMonitorContext)
    addiu      $k0, $k0, %lo(g_adCartridgeMonitorContext)
    addiu      $at, $zero, 0x1
    sb         $at, 0x320($k0)
    ld         $t0, 0x108($k0)
    nop
    mthi       $t0
    ld         $t0, 0x100($k0)
    nop
    mtlo       $t0
    ld         $t0, 0x178($k0)
    nop
    mtc0       $t0, $12
    ld         $t0, 0x110($k0)
    nop
    mtc0       $t0, $14
    ld         $t0, 0xD0($k0)
    mtc0       $t0, $30
    ld         $t0, 0x178($k0)
    lui        $t1, (CP0_STATUS_FPU_ENABLE >> 16)
    and        $t1, $t1, $t0
    beqz       $t1, .L800764D0
    nop
    lw         $t0, 0x318($k0)
    nop
    ctc1       $t0, $0
    lw         $t0, 0x31C($k0)
    nop
    ctc1       $t0, $31
    ldc1       $f0, 0x218($k0)
    ldc1       $f2, 0x228($k0)
    ldc1       $f4, 0x238($k0)
    ldc1       $f6, 0x248($k0)
    ldc1       $f8, 0x258($k0)
    ldc1       $f10, 0x268($k0)
    ldc1       $f12, 0x278($k0)
    ldc1       $f14, 0x288($k0)
    ldc1       $f16, 0x298($k0)
    ldc1       $f18, 0x2A8($k0)
    ldc1       $f20, 0x2B8($k0)
    ldc1       $f22, 0x2C8($k0)
    ldc1       $f24, 0x2D8($k0)
    ldc1       $f26, 0x2E8($k0)
    ldc1       $f28, 0x2F8($k0)
    ldc1       $f30, 0x308($k0)
    ld         $t0, 0x178($k0)
    lui        $t1, (CP0_STATUS_FR >> 16)
    and        $t1, $t1, $t0
    beqz       $t1, .L800764D0
    nop
    ldc1       $f1, 0x220($k0)
    ldc1       $f3, 0x230($k0)
    ldc1       $f5, 0x240($k0)
    ldc1       $f7, 0x250($k0)
    ldc1       $f9, 0x260($k0)
    ldc1       $f11, 0x270($k0)
    ldc1       $f13, 0x280($k0)
    ldc1       $f15, 0x290($k0)
    ldc1       $f17, 0x2A0($k0)
    ldc1       $f19, 0x2B0($k0)
    ldc1       $f21, 0x2C0($k0)
    ldc1       $f23, 0x2D0($k0)
    ldc1       $f25, 0x2E0($k0)
    ldc1       $f27, 0x2F0($k0)
    ldc1       $f29, 0x300($k0)
    ldc1       $f31, 0x310($k0)
.L800764D0:
    ld         $at, 0x8($k0)
    ld         $v0, 0x10($k0)
    ld         $v1, 0x18($k0)
    ld         $a0, 0x20($k0)
    ld         $a1, 0x28($k0)
    ld         $a2, 0x30($k0)
    ld         $a3, 0x38($k0)
    ld         $t0, 0x40($k0)
    ld         $t1, 0x48($k0)
    ld         $t2, 0x50($k0)
    ld         $t3, 0x58($k0)
    ld         $t4, 0x60($k0)
    ld         $t5, 0x68($k0)
    ld         $t6, 0x70($k0)
    ld         $t7, 0x78($k0)
    ld         $s0, 0x80($k0)
    ld         $s1, 0x88($k0)
    ld         $s2, 0x90($k0)
    ld         $s3, 0x98($k0)
    ld         $s4, 0xA0($k0)
    ld         $s5, 0xA8($k0)
    ld         $s6, 0xB0($k0)
    ld         $s7, 0xB8($k0)
    ld         $t8, 0xC0($k0)
    ld         $t9, 0xC8($k0)
    ld         $k1, 0xD8($k0)
    ld         $gp, 0xE0($k0)
    ld         $sp, 0xE8($k0)
    ld         $fp, 0xF0($k0)
    ld         $ra, 0xF8($k0)
    sw         $zero, 0x33C($k0)
    mfc0       $k0, $30
    eret
.L80076554:
    addiu      $at, $v0, -MONITOR_BREAK_CLASS_END
    bgez       $at, .L80076380
    nop
    lui        $at, %hi(jtbl_80076584)
    addiu      $at, $at, %lo(jtbl_80076584)
    addiu      $v0, $v0, -MONITOR_BREAK_CLASS_FIRST
    sll        $v0, $v0, 2
    addu       $v0, $v0, $at
    lw         $v0, 0x0($v0)
    nop
    jr         $v0
    nop
jtbl_80076584:
    .word .L800765A8
    .word .L80076600
    .word .L8007660C
    .word .L80076380
    .word .L80076618
    .word .L80076620
    .word .L800766B0
    .word .L800766BC
    .word .L800766D8
.L800765A8:
    lw         $at, 0x33C($k0)
    nop
    bnez       $at, .L800766E8
    nop
    addiu      $at, $zero, MONITOR_BREAK_WAIT_ITERATIONS
.L800765BC:
    bnez       $at, .L800765BC
    addi      $at, $at, -0x1
    lui        $at, (PI_STATUS_REGISTER >> 16)
    ori        $at, $at, (PI_STATUS_REGISTER & 0xFFFF)
.L800765CC:
    lw         $v0, 0x0($at)
    nop
    andi       $v0, $v0, 0x3
    bnez       $v0, .L800765CC
    nop
    lui        $at, (MONITOR_HOST_COMMAND_REGISTER >> 16)
    ori        $at, $at, (MONITOR_HOST_COMMAND_REGISTER & 0xFFFF)
    lw         $at, 0x0($at)
    nop
    beqz       $at, .L800766E8
    nop
    bgez       $zero, .L8007638C
    nop
.L80076600:
    addiu      $at, $zero, -0x1
    j          .L80076384
    nop
.L8007660C:
    addiu      $at, $zero, -0x1
    j          .L80076384
    nop
.L80076618:
    j          .L80076380
    nop
.L80076620:
    sd         $v1, 0x18($k0)
    sd         $a0, 0x20($k0)
    sd         $ra, 0xF8($k0)
    bal        RestoreOriginalExceptionVectors
    nop
    ld         $ra, 0xF8($k0)
    ld         $a0, 0x20($k0)
    bgez       $zero, .L800766E8
    ld        $v1, 0x18($k0)
    .size HandleCartridgeMonitorException, . - HandleCartridgeMonitorException

    .globl RestoreOriginalExceptionVectors
    .type RestoreOriginalExceptionVectors, @function
RestoreOriginalExceptionVectors:
    lui        $v1, (GENERAL_EXCEPTION_VECTOR >> 16)
    ori        $v1, $v1, (GENERAL_EXCEPTION_VECTOR & 0xFFFF)
    lui        $v0, %hi(g_awOriginalGeneralExceptionVectorWords)
    addiu      $v0, $v0, %lo(g_awOriginalGeneralExceptionVectorWords)
    addi       $a0, $v0, 0x14
.L80076658:
    lw         $at, 0x0($v0)
    addi       $v0, $v0, 0x4
    sw         $at, 0x0($v1)
    addi       $v1, $v1, 0x4
    bne        $v0, $a0, .L80076658
    nop
    lui        $v1, %hi(TLB_EXCEPTION_VECTOR)
    lui        $v0, %hi(g_awOriginalTlbExceptionVectorWords)
    addiu      $v0, $v0, %lo(g_awOriginalTlbExceptionVectorWords)
    addi       $a0, $v0, 0x14
.L80076680:
    lw         $at, 0x0($v0)
    addi       $v0, $v0, 0x4
    sw         $at, %lo(TLB_EXCEPTION_VECTOR)($v1)
    addi       $v1, $v1, 4
    bne        $v0, $a0, .L80076680
    nop
    jal        WritebackInvalidateMonitorDataCache
    nop
    jal        InvalidateMonitorInstructionCache
    nop
    jr         $ra
    nop
    .size RestoreOriginalExceptionVectors, . - RestoreOriginalExceptionVectors

/* Break classes 0x406 to 0x408 complete here and resume after the break instruction. */
    .globl CompleteCartridgeMonitorBreakRequest
    .type CompleteCartridgeMonitorBreakRequest, @function
CompleteCartridgeMonitorBreakRequest:
.L800766B0:
    sw    $a0, 0x338($k0)
    j     .L800766E8
    nop
.L800766BC:
    mfc0  $at, $14
    nop
    addiu $at, $at, 4
    mtc0  $at, $14
    addiu $at, $zero, 0
    j     EnterCartridgeMonitorWithExceptionCode
    nop
.L800766D8:
    lui   $v0, %hi(InitializeCartridgeHostMonitor)
    addiu $v0, $v0, %lo(InitializeCartridgeHostMonitor)
    j     .L800766E8
    nop
.L800766E8:
    mfc0  $at, $14
    nop
    addiu $at, $at, 4
    mtc0  $at, $14
    ld    $at, 0x328($k0)
    ld    $v0, 0x330($k0)
    mfc0  $k0, $30
    eret
    .size CompleteCartridgeMonitorBreakRequest, . - CompleteCartridgeMonitorBreakRequest

    .globl SaveCartridgeMonitorCpuContext
    .type SaveCartridgeMonitorCpuContext, @function
SaveCartridgeMonitorCpuContext:
    sd         $zero, 0x0($k0)
    sd         $at, 0x8($k0)
    sd         $v0, 0x10($k0)
    sd         $v1, 0x18($k0)
    sd         $a0, 0x20($k0)
    sd         $a1, 0x28($k0)
    sd         $a2, 0x30($k0)
    sd         $a3, 0x38($k0)
    sd         $t0, 0x40($k0)
    sd         $t1, 0x48($k0)
    sd         $t2, 0x50($k0)
    sd         $t3, 0x58($k0)
    sd         $t4, 0x60($k0)
    sd         $t5, 0x68($k0)
    sd         $t6, 0x70($k0)
    sd         $t7, 0x78($k0)
    sd         $s0, 0x80($k0)
    sd         $s1, 0x88($k0)
    sd         $s2, 0x90($k0)
    sd         $s3, 0x98($k0)
    sd         $s4, 0xA0($k0)
    sd         $s5, 0xA8($k0)
    sd         $s6, 0xB0($k0)
    sd         $s7, 0xB8($k0)
    sd         $t8, 0xC0($k0)
    sd         $t9, 0xC8($k0)
    sd         $k1, 0xD8($k0)
    sd         $gp, 0xE0($k0)
    sd         $sp, 0xE8($k0)
    sd         $fp, 0xF0($k0)
    mfc0       $t0, $30
    sd         $t0, 0xD0($k0)
    mflo       $t0
    sd         $t0, 0x100($k0)
    mfhi       $t0
    sd         $t0, 0x108($k0)
    mfc0       $t0, $0
    nop
    sd         $t0, 0x118($k0)
    mfc0       $t0, $1
    nop
    sd         $t0, 0x120($k0)
    mfc0       $t0, $2
    nop
    sd         $t0, 0x128($k0)
    mfc0       $t0, $3
    nop
    sd         $t0, 0x130($k0)
    mfc0       $t0, $4
    nop
    sd         $t0, 0x138($k0)
    mfc0       $t0, $5
    nop
    sd         $t0, 0x140($k0)
    mfc0       $t0, $6
    nop
    sd         $t0, 0x148($k0)
    mfc0       $t0, $7
    nop
    sd         $t0, 0x150($k0)
    mfc0       $t0, $8
    nop
    sd         $t0, 0x158($k0)
    mfc0       $t0, $9
    nop
    sd         $t0, 0x160($k0)
    mfc0       $t0, $10
    nop
    sd         $t0, 0x168($k0)
    mfc0       $t0, $11
    nop
    sd         $t0, 0x170($k0)
    mfc0       $t0, $12
    nop
    sd         $t0, 0x178($k0)
    mfc0       $t0, $13
    nop
    sd         $t0, 0x180($k0)
    mfc0       $t0, $14
    nop
    sd         $t0, 0x188($k0)
    mfc0       $t0, $15
    nop
    sd         $t0, 0x190($k0)
    mfc0       $t0, $16
    nop
    sd         $t0, 0x198($k0)
    mfc0       $t0, $17
    nop
    sd         $t0, 0x1A0($k0)
    mfc0       $t0, $18
    nop
    sd         $t0, 0x1A8($k0)
    mfc0       $t0, $19
    nop
    sd         $t0, 0x1B0($k0)
    mfc0       $t0, $20
    nop
    sd         $t0, 0x1B8($k0)
    mfc0       $t0, $21
    nop
    sd         $t0, 0x1C0($k0)
    mfc0       $t0, $22
    nop
    sd         $t0, 0x1C8($k0)
    mfc0       $t0, $23
    nop
    sd         $t0, 0x1D0($k0)
    mfc0       $t0, $24
    nop
    sd         $t0, 0x1D8($k0)
    mfc0       $t0, $25
    nop
    sd         $t0, 0x1E0($k0)
    mfc0       $t0, $26
    nop
    sd         $t0, 0x1E8($k0)
    mfc0       $t0, $27
    nop
    sd         $t0, 0x1F0($k0)
    mfc0       $t0, $28
    nop
    sd         $t0, 0x1F8($k0)
    mfc0       $t0, $29
    nop
    sd         $t0, 0x200($k0)
    mfc0       $t0, $30
    nop
    sd         $t0, 0x208($k0)
    mfc0       $t0, $31
    nop
    sd         $t0, 0x210($k0)
    ld         $t0, 0x178($k0)
    lui        $t1, (CP0_STATUS_FPU_ENABLE >> 16)
    and        $t1, $t1, $t0
    beqz       $t1, .L800769D8
    nop
    cfc1       $t0, $0
    nop
    sw         $t0, 0x318($k0)
    cfc1       $t0, $31
    nop
    sw         $t0, 0x31C($k0)
    sdc1       $f0, 0x218($k0)
    sdc1       $f2, 0x228($k0)
    sdc1       $f4, 0x238($k0)
    sdc1       $f6, 0x248($k0)
    sdc1       $f8, 0x258($k0)
    sdc1       $f10, 0x268($k0)
    sdc1       $f12, 0x278($k0)
    sdc1       $f14, 0x288($k0)
    sdc1       $f16, 0x298($k0)
    sdc1       $f18, 0x2A8($k0)
    sdc1       $f20, 0x2B8($k0)
    sdc1       $f22, 0x2C8($k0)
    sdc1       $f24, 0x2D8($k0)
    sdc1       $f26, 0x2E8($k0)
    sdc1       $f28, 0x2F8($k0)
    sdc1       $f30, 0x308($k0)
    ld         $t0, 0x178($k0)
    lui        $t1, (CP0_STATUS_FR >> 16)
    and        $t1, $t1, $t0
    beqz       $t1, .L800769D8
    nop
    sdc1       $f1, 0x220($k0)
    sdc1       $f3, 0x230($k0)
    sdc1       $f5, 0x240($k0)
    sdc1       $f7, 0x250($k0)
    sdc1       $f9, 0x260($k0)
    sdc1       $f11, 0x270($k0)
    sdc1       $f13, 0x280($k0)
    sdc1       $f15, 0x290($k0)
    sdc1       $f17, 0x2A0($k0)
    sdc1       $f19, 0x2B0($k0)
    sdc1       $f21, 0x2C0($k0)
    sdc1       $f23, 0x2D0($k0)
    sdc1       $f25, 0x2E0($k0)
    sdc1       $f27, 0x2F0($k0)
    sdc1       $f29, 0x300($k0)
    sdc1       $f31, 0x310($k0)
.L800769D8:
    ld         $t0, 0x178($k0)
    nop
    andi       $t0, $t0, 0x4
    bnez       $t0, .L800769F8
    nop
    ld         $t0, 0x188($k0)
    j          .L80076A00
    nop
.L800769F8:
    ld         $t0, 0x208($k0)
    nop
.L80076A00:
    sd         $t0, 0x110($k0)
    jr         $ra
    nop
    .size SaveCartridgeMonitorCpuContext, . - SaveCartridgeMonitorCpuContext
