/* Restore the saved CP0 Status interrupt-enable bit. */
    .set noreorder
    .set noat

    .text
    .balign 4
    .globl __osRestoreInt_8007EFD0
    .type __osRestoreInt_8007EFD0, @function
__osRestoreInt_8007EFD0:
    mfc0       $t0, $12
    or         $t0, $t0, $a0
    mtc0       $t0, $12
    nop
    nop
    jr         $ra
    nop
    .size __osRestoreInt_8007EFD0, . - __osRestoreInt_8007EFD0
