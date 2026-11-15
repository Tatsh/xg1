/* Instruction templates copied into the live exception vectors. */
    .set noreorder
    .set noat

    .section .rodata.monitorvector_general
    .balign 4
    .globl g_awGeneralExceptionMonitorVectorTemplate
    .type g_awGeneralExceptionMonitorVectorTemplate, @object
g_awGeneralExceptionMonitorVectorTemplate:
    mtc0       $k0, $30
    lui        $k0, %hi(HandleCartridgeMonitorException)
    addiu      $k0, $k0, %lo(HandleCartridgeMonitorException)
    jr         $k0
    nop
    .size g_awGeneralExceptionMonitorVectorTemplate, . - g_awGeneralExceptionMonitorVectorTemplate

    .section .rodata.monitorvector_tlb
    .balign 4
    .globl g_awTlbExceptionMonitorVectorTemplate
    .type g_awTlbExceptionMonitorVectorTemplate, @object
g_awTlbExceptionMonitorVectorTemplate:
    mtc0       $k0, $30
    lui        $k0, %hi(HandleCartridgeMonitorException)
    addiu      $k0, $k0, %lo(HandleCartridgeMonitorException)
    jr         $k0
    nop
    .size g_awTlbExceptionMonitorVectorTemplate, . - g_awTlbExceptionMonitorVectorTemplate
