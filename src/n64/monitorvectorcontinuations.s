/* Resume the original exception vector after its five saved instructions. */
    .set noreorder
    .set noat

    .equ GENERAL_EXCEPTION_VECTOR_ADDRESS, 0x80000180
    .equ TLB_EXCEPTION_VECTOR_ADDRESS, 0x80000000
    .equ MONITOR_VECTOR_TEMPLATE_BYTES, 20

    .text
    .balign 4
    .globl ContinueOriginalGeneralExceptionVector
    .type ContinueOriginalGeneralExceptionVector, @function
ContinueOriginalGeneralExceptionVector:
    lui        $k0, %hi(GENERAL_EXCEPTION_VECTOR_ADDRESS + MONITOR_VECTOR_TEMPLATE_BYTES)
    ori        $k0, $k0, %lo(GENERAL_EXCEPTION_VECTOR_ADDRESS + MONITOR_VECTOR_TEMPLATE_BYTES)
    jr         $k0
    nop
    .size ContinueOriginalGeneralExceptionVector, . - ContinueOriginalGeneralExceptionVector

    .globl ContinueOriginalTlbExceptionVector
    .type ContinueOriginalTlbExceptionVector, @function
ContinueOriginalTlbExceptionVector:
    lui        $k0, %hi(TLB_EXCEPTION_VECTOR_ADDRESS + MONITOR_VECTOR_TEMPLATE_BYTES)
    ori        $k0, $k0, %lo(TLB_EXCEPTION_VECTOR_ADDRESS + MONITOR_VECTOR_TEMPLATE_BYTES)
    jr         $k0
    nop
    .size ContinueOriginalTlbExceptionVector, . - ContinueOriginalTlbExceptionVector
