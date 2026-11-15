/* Write the CPU Compare register. */
    .set noreorder
    .set noat

    .text
    .balign 4
    .globl __osSetCompare
    .type __osSetCompare, @function
__osSetCompare:
    mtc0       $a0, $11
    jr         $ra
    nop
    .size __osSetCompare, . - __osSetCompare
