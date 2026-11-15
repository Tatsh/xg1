/* Clear CP0 Status.IE and return its previous value. */
    .set noreorder
    .set noat

    .equ STATUS_INTERRUPT_ENABLE, 1
    .equ STATUS_INTERRUPT_DISABLE_MASK, -2

    .text
    .balign 4
    .globl __osDisableInt_8007EFB0
    .type __osDisableInt_8007EFB0, @function
__osDisableInt_8007EFB0:
    mfc0       $t0, $12
    addiu      $at, $zero, STATUS_INTERRUPT_DISABLE_MASK
    and        $t1, $t0, $at
    mtc0       $t1, $12
    andi       $v0, $t0, STATUS_INTERRUPT_ENABLE
    nop
    jr         $ra
    nop
    .size __osDisableInt_8007EFB0, . - __osDisableInt_8007EFB0
