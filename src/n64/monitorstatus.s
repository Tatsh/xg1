/* Monitor-local CP0 Status accessors used before the SDK copy is available. */
    .set noreorder
    .set noat

    .text
    .balign 4
    .globl __osGetSR_800762DC
    .type __osGetSR_800762DC, @function
__osGetSR_800762DC:
    mfc0       $v0, $12
    jr         $ra
    nop
    .size __osGetSR_800762DC, . - __osGetSR_800762DC

    .globl __osSetSR_800762E8
    .type __osSetSR_800762E8, @function
__osSetSR_800762E8:
    mtc0       $a0, $12
    jr         $ra
    nop
    .size __osSetSR_800762E8, . - __osSetSR_800762E8
