/* Replace the floating-point control register and return its previous value. */
    .set noreorder
    .set noat

    .text
    .balign 4
    .globl __osSetFpcCsr
    .type __osSetFpcCsr, @function
__osSetFpcCsr:
    cfc1       $v0, $31
    ctc1       $a0, $31
    jr         $ra
    nop
    .size __osSetFpcCsr, . - __osSetFpcCsr
