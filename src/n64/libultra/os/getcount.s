/* Read the CPU Count register. */
    .set noreorder
    .set noat

    .text
    .balign 4
    .globl osGetCount
    .type osGetCount, @function
osGetCount:
    mfc0       $v0, $9
    jr         $ra
    nop
    .size osGetCount, . - osGetCount
