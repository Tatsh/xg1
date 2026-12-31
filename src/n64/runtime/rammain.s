/* Cartridge bootstrap entry: establish a stack before calling the unpacker. */
    .set noreorder
    .set noat

    .equ BOOT_STACK_TOP, 0x803FFFF0
    .equ BOOT_FIRST_BSS_BOUNDARY, 0x80000400
    .equ BOOT_SECOND_BSS_BOUNDARY, 0x80001000

    .text
    .balign 4
    .globl ramMain
    .type ramMain, @function
ramMain:
    lui        $sp, (BOOT_STACK_TOP >> 16)
    ori        $sp, $sp, (BOOT_STACK_TOP & 0xFFFF)
    lui        $t0, (BOOT_FIRST_BSS_BOUNDARY >> 16)
    addiu      $t0, $t0, (BOOT_FIRST_BSS_BOUNDARY & 0xFFFF)
    lui        $t1, (BOOT_FIRST_BSS_BOUNDARY >> 16)
    addiu      $t1, $t1, (BOOT_FIRST_BSS_BOUNDARY & 0xFFFF)
    beq        $t0, $t1, .Lfirst_done
    nop
.Lfirst_loop:
    addiu      $t0, $t0, 4
    sltu       $at, $t0, $t1
    bnez       $at, .Lfirst_loop
    sw         $zero, -4($t0)
.Lfirst_done:
    lui        $t0, (BOOT_SECOND_BSS_BOUNDARY >> 16)
    addiu      $t0, $t0, (BOOT_SECOND_BSS_BOUNDARY & 0xFFFF)
    lui        $t1, (BOOT_SECOND_BSS_BOUNDARY >> 16)
    addiu      $t1, $t1, (BOOT_SECOND_BSS_BOUNDARY & 0xFFFF)
    beq        $t0, $t1, .Lsecond_done
    nop
.Lsecond_loop:
    addiu      $t0, $t0, 4
    sltu       $at, $t0, $t1
    bnez       $at, .Lsecond_loop
    sw         $zero, -4($t0)
.Lsecond_done:
    jal        UnpackBootPayloadAndExecute
    nop
    break      1, 2
    .size ramMain, . - ramMain
