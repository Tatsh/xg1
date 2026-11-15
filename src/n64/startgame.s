/* Runtime entry must replace the inherited stack before calling C. */
    .set noreorder
    .set noat

    .equ RUNTIME_STACK_TOP, 0x803FFFF0

    .text
    .balign 4
    .globl StartGameRuntime
    .type StartGameRuntime, @function
StartGameRuntime:
    lui        $sp, (RUNTIME_STACK_TOP >> 16)
    ori        $sp, $sp, (RUNTIME_STACK_TOP & 0xFFFF)

    lui        $t0, %hi(g_abZeroedBssStart)
    addiu      $t0, $t0, %lo(g_abZeroedBssStart)
    lui        $t1, %hi(g_adTrackInfluenceLinks)
    addiu      $t1, $t1, %lo(g_adTrackInfluenceLinks)
    beq        $t0, $t1, .Lfirst_done
    nop
.Lfirst_loop:
    addiu      $t0, $t0, 4
    sltu       $at, $t0, $t1
    bnez       $at, .Lfirst_loop
    sw         $zero, -4($t0)
.Lfirst_done:
    lui        $t0, %hi(g_abZeroedBssStart)
    addiu      $t0, $t0, %lo(g_abZeroedBssStart)
    lui        $t1, %hi(g_abZeroedBssStart)
    addiu      $t1, $t1, %lo(g_abZeroedBssStart)
    beq        $t0, $t1, .Lsecond_done
    nop
.Lsecond_loop:
    addiu      $t0, $t0, 4
    sltu       $at, $t0, $t1
    bnez       $at, .Lsecond_loop
    sw         $zero, -4($t0)
.Lsecond_done:
    lui        $t0, %hi(g_adTrackInfluenceLinks)
    addiu      $t0, $t0, %lo(g_adTrackInfluenceLinks)
    lui        $t1, %hi(g_abZeroedBssEnd)
    addiu      $t1, $t1, %lo(g_abZeroedBssEnd)
    beq        $t0, $t1, .Lthird_done
    nop
.Lthird_loop:
    addiu      $t0, $t0, 4
    sltu       $at, $t0, $t1
    bnez       $at, .Lthird_loop
    sw         $zero, -4($t0)
.Lthird_done:
    lui        $t0, %hi(g_adTrackInfluenceLinks)
    addiu      $t0, $t0, %lo(g_adTrackInfluenceLinks)
    lui        $t1, %hi(g_adTrackInfluenceLinks)
    addiu      $t1, $t1, %lo(g_adTrackInfluenceLinks)
    beq        $t0, $t1, .Lfourth_done
    nop
.Lfourth_loop:
    addiu      $t0, $t0, 4
    sltu       $at, $t0, $t1
    bnez       $at, .Lfourth_loop
    sw         $zero, -4($t0)
.Lfourth_done:
    lui        $t0, %hi(g_RspGraphicsDramStack)
    addiu      $t0, $t0, %lo(g_RspGraphicsDramStack)
    lui        $t1, %hi(g_abDefaultWorkHeap)
    addiu      $t1, $t1, %lo(g_abDefaultWorkHeap)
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
