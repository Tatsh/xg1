/* Each exception vector has an instruction template that the monitor copies into the live vector,
 * the five original vector instructions that the monitor saves in place, and a continuation that
 * resumes the original vector after those instructions. */
    .set noreorder
    .set noat

    .equ GENERAL_EXCEPTION_VECTOR_ADDRESS, 0x80000180
    .equ TLB_EXCEPTION_VECTOR_ADDRESS, 0x80000000
    .equ MONITOR_VECTOR_TEMPLATE_BYTES, 20

    .text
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

    .globl g_awOriginalGeneralExceptionVectorWords
    .type g_awOriginalGeneralExceptionVectorWords, @object
g_awOriginalGeneralExceptionVectorWords:
    .space     MONITOR_VECTOR_TEMPLATE_BYTES
    .size g_awOriginalGeneralExceptionVectorWords, . - g_awOriginalGeneralExceptionVectorWords

    .globl ContinueOriginalGeneralExceptionVector
    .type ContinueOriginalGeneralExceptionVector, @function
ContinueOriginalGeneralExceptionVector:
    lui        $k0, %hi(GENERAL_EXCEPTION_VECTOR_ADDRESS + MONITOR_VECTOR_TEMPLATE_BYTES)
    ori        $k0, $k0, %lo(GENERAL_EXCEPTION_VECTOR_ADDRESS + MONITOR_VECTOR_TEMPLATE_BYTES)
    jr         $k0
    nop
    .size ContinueOriginalGeneralExceptionVector, . - ContinueOriginalGeneralExceptionVector

    .globl g_awTlbExceptionMonitorVectorTemplate
    .type g_awTlbExceptionMonitorVectorTemplate, @object
g_awTlbExceptionMonitorVectorTemplate:
    mtc0       $k0, $30
    lui        $k0, %hi(HandleCartridgeMonitorException)
    addiu      $k0, $k0, %lo(HandleCartridgeMonitorException)
    jr         $k0
    nop
    .size g_awTlbExceptionMonitorVectorTemplate, . - g_awTlbExceptionMonitorVectorTemplate

    .globl g_awOriginalTlbExceptionVectorWords
    .type g_awOriginalTlbExceptionVectorWords, @object
g_awOriginalTlbExceptionVectorWords:
    .space     MONITOR_VECTOR_TEMPLATE_BYTES
    .size g_awOriginalTlbExceptionVectorWords, . - g_awOriginalTlbExceptionVectorWords

    .globl ContinueOriginalTlbExceptionVector
    .type ContinueOriginalTlbExceptionVector, @function
ContinueOriginalTlbExceptionVector:
    lui        $k0, %hi(TLB_EXCEPTION_VECTOR_ADDRESS + MONITOR_VECTOR_TEMPLATE_BYTES)
    ori        $k0, $k0, %lo(TLB_EXCEPTION_VECTOR_ADDRESS + MONITOR_VECTOR_TEMPLATE_BYTES)
    jr         $k0
    nop
    .size ContinueOriginalTlbExceptionVector, . - ContinueOriginalTlbExceptionVector
