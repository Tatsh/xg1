/* Runtime entry must replace the inherited stack before calling C. */
    .set noreorder
    .set noat

    .equ RUNTIME_STACK_TOP, 0x803FFFF0
    .equ RUNTIME_BSS_START, 0x801549C0
    .equ RUNTIME_BSS_END, 0x80177768
    .equ RUNTIME_SECOND_BSS_END, 0x801833B0
    .equ RUNTIME_HIGH_BSS_START, 0x80184000
    .equ RUNTIME_HIGH_BSS_END, 0x801A7000

    .text
    .balign 4
    .globl StartGameRuntime
    .type StartGameRuntime, @function
StartGameRuntime:
    lui        $sp, (RUNTIME_STACK_TOP >> 16)
    ori        $sp, $sp, (RUNTIME_STACK_TOP & 0xFFFF)

    lui        $t0, (RUNTIME_BSS_START >> 16)
    addiu      $t0, $t0, (RUNTIME_BSS_START & 0xFFFF)
    lui        $t1, (RUNTIME_BSS_END >> 16)
    addiu      $t1, $t1, (RUNTIME_BSS_END & 0xFFFF)
    beq        $t0, $t1, .Lfirst_done
    nop
.Lfirst_loop:
    addiu      $t0, $t0, 4
    sltu       $at, $t0, $t1
    bnez       $at, .Lfirst_loop
    sw         $zero, -4($t0)
.Lfirst_done:
    lui        $t0, (RUNTIME_BSS_START >> 16)
    addiu      $t0, $t0, (RUNTIME_BSS_START & 0xFFFF)
    lui        $t1, (RUNTIME_BSS_START >> 16)
    addiu      $t1, $t1, (RUNTIME_BSS_START & 0xFFFF)
    beq        $t0, $t1, .Lsecond_done
    nop
.Lsecond_loop:
    addiu      $t0, $t0, 4
    sltu       $at, $t0, $t1
    bnez       $at, .Lsecond_loop
    sw         $zero, -4($t0)
.Lsecond_done:
    lui        $t0, (RUNTIME_BSS_END >> 16)
    addiu      $t0, $t0, (RUNTIME_BSS_END & 0xFFFF)
    lui        $t1, (RUNTIME_SECOND_BSS_END >> 16)
    addiu      $t1, $t1, (RUNTIME_SECOND_BSS_END & 0xFFFF)
    beq        $t0, $t1, .Lthird_done
    nop
.Lthird_loop:
    addiu      $t0, $t0, 4
    sltu       $at, $t0, $t1
    bnez       $at, .Lthird_loop
    sw         $zero, -4($t0)
.Lthird_done:
    lui        $t0, (RUNTIME_BSS_END >> 16)
    addiu      $t0, $t0, (RUNTIME_BSS_END & 0xFFFF)
    lui        $t1, (RUNTIME_BSS_END >> 16)
    addiu      $t1, $t1, (RUNTIME_BSS_END & 0xFFFF)
    beq        $t0, $t1, .Lfourth_done
    nop
.Lfourth_loop:
    addiu      $t0, $t0, 4
    sltu       $at, $t0, $t1
    bnez       $at, .Lfourth_loop
    sw         $zero, -4($t0)
.Lfourth_done:
    lui        $t0, (RUNTIME_HIGH_BSS_START >> 16)
    addiu      $t0, $t0, (RUNTIME_HIGH_BSS_START & 0xFFFF)
    lui        $t1, (RUNTIME_HIGH_BSS_END >> 16)
    addiu      $t1, $t1, (RUNTIME_HIGH_BSS_END & 0xFFFF)
    beq        $t0, $t1, .Lhigh_done
    nop
.Lhigh_loop:
    addiu      $t0, $t0, 4
    sltu       $at, $t0, $t1
    bnez       $at, .Lhigh_loop
    sw         $zero, -4($t0)
.Lhigh_done:
    jal        StartBootstrapThread
    nop
    break      1, 2
    .size StartGameRuntime, . - StartGameRuntime
