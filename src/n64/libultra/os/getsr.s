/* Read the SDK copy of the CPU Status register. */
    .set noreorder
    .set noat

    .text
    .balign 4
    .globl __osGetSR
    .type __osGetSR, @function
__osGetSR:
    mfc0       $v0, $12
    jr         $ra
    nop
    .size __osGetSR, . - __osGetSR
