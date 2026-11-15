/* Set CP0 Status and preserve the original write hazard. */
    .set noreorder
    .set noat

    .text
    .balign 4
    .globl __osSetSR
    .type __osSetSR, @function
__osSetSR:
    mtc0       $a0, $12
    nop
    jr         $ra
    nop
    .size __osSetSR, . - __osSetSR
