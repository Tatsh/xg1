    .set noreorder
    .set noat

    .equ GENERAL_EXCEPTION_VECTOR_ADDRESS, 0x80000180
    .equ TLB_EXCEPTION_VECTOR_ADDRESS, 0x80000000
    .equ MONITOR_VECTOR_TEMPLATE_BYTES, 20
    .equ MONITOR_EXCEPTION_FILTER_MASK, -0x802

    .macro load_address reg, symbol
    lui        \reg, %hi(\symbol)
    addiu      \reg, \reg, %lo(\symbol)
    .endm

    /* The saved instructions run in place before the continuation jumps back to the vector. */
    .macro install_vector kind, vector
    load_address $t0, g_aw\kind\()ExceptionMonitorVectorTemplate
    load_address $t1, g_awOriginal\kind\()ExceptionVectorWords
    li         $t2, \vector
    load_address $t3, g_aw\kind\()ExceptionMonitorVectorTemplate+MONITOR_VECTOR_TEMPLATE_BYTES
.Lcopy_vector\@:
    lw         $t4, 0($t2)
    lw         $t5, 0($t0)
    addiu      $t0, $t0, 4
    sw         $t4, 0($t1)
    addiu      $t1, $t1, 4
    sw         $t5, 0($t2)
    bne        $t0, $t3, .Lcopy_vector\@
    addiu      $t2, $t2, 4
    .endm

    .text
    .balign 4
    .globl InstallCartridgeMonitorExceptionVectors
    .type InstallCartridgeMonitorExceptionVectors, @function
InstallCartridgeMonitorExceptionVectors:
    addi       $sp, $sp, -8
    sw         $ra, 0($sp)
    install_vector General, GENERAL_EXCEPTION_VECTOR_ADDRESS
    install_vector Tlb, TLB_EXCEPTION_VECTOR_ADDRESS
    jal        WritebackInvalidateMonitorDataCache
    nop
    jal        InvalidateMonitorInstructionCache
    nop
    li         $t0, MONITOR_EXCEPTION_FILTER_MASK
    lui        $at, %hi(g_dwCartridgeMonitorExceptionFilter)
    sw         $t0, %lo(g_dwCartridgeMonitorExceptionFilter)($at)
    lw         $ra, 0($sp)
    jr         $ra
    addi       $sp, $sp, 8
    .size InstallCartridgeMonitorExceptionVectors, . - InstallCartridgeMonitorExceptionVectors
