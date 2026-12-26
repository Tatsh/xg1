    .set noreorder
    .set noat
    .text
    .balign 4

    /* Read the whole block before writing so overlapping ranges can share a block. */
    .macro copy_blocks step, first, bytes
.L_blocks\@:
    slti       $at, $a2, 32
    bnel       $at, $zero, .L_medium\@
    slti       $at, $a2, 16
    lw         $v0, \first($a0)
    lw         $v1, \first+\step($a0)
    lw         $t0, \first+2*\step($a0)
    lw         $t1, \first+3*\step($a0)
    lw         $t2, \first+4*\step($a0)
    lw         $t3, \first+5*\step($a0)
    lw         $t4, \first+6*\step($a0)
    lw         $t5, \first+7*\step($a0)
    addiu      $a0, $a0, 8*\step
    addiu      $a1, $a1, 8*\step
    addiu      $a2, $a2, -32
    sw         $v0, \first-8*\step($a1)
    sw         $v1, \first-7*\step($a1)
    sw         $t0, \first-6*\step($a1)
    sw         $t1, \first-5*\step($a1)
    sw         $t2, \first-4*\step($a1)
    sw         $t3, \first-3*\step($a1)
    sw         $t4, \first-2*\step($a1)
    b          .L_blocks\@
    sw         $t5, \first-\step($a1)

.L_check_medium\@:
    slti       $at, $a2, 16
.L_medium\@:
    bnel       $at, $zero, .L_word\@
    slti       $at, $a2, 4
    lw         $v0, \first($a0)
    lw         $v1, \first+\step($a0)
    lw         $t0, \first+2*\step($a0)
    lw         $t1, \first+3*\step($a0)
    addiu      $a0, $a0, 4*\step
    addiu      $a1, $a1, 4*\step
    addiu      $a2, $a2, -16
    sw         $v0, \first-4*\step($a1)
    sw         $v1, \first-3*\step($a1)
    sw         $t0, \first-2*\step($a1)
    b          .L_check_medium\@
    sw         $t1, \first-\step($a1)

.L_check_word\@:
    slti       $at, $a2, 4
.L_word\@:
    bne        $at, $zero, \bytes
    nop
    lw         $v0, \first($a0)
    addiu      $a0, $a0, \step
    addiu      $a1, $a1, \step
    addiu      $a2, $a2, -4
    b          .L_check_word\@
    sw         $v0, \first-\step($a1)
    .endm

    .globl bcopy
    .type bcopy, @function
bcopy:
    beq        $a2, $zero, .L_return
    or         $a3, $a1, $zero
    beq        $a0, $a1, .L_return
    slt        $at, $a1, $a0
    bnel       $at, $zero, .L_forward
    slti       $at, $a2, 16
    add        $v0, $a0, $a2
    slt        $at, $a1, $v0
    beql       $at, $zero, .L_forward
    slti       $at, $a2, 16
    b          .L_backward
    slti       $at, $a2, 16

    /* The SDK retained the original fall-through tests after filling branch delay slots. */
    slti       $at, $a2, 16
.L_forward:
    bne        $at, $zero, .L_forward_bytes
    nop
    andi       $v0, $a0, 3
    andi       $v1, $a1, 3
    beq        $v0, $v1, .L_align_start
    nop
.L_forward_bytes:
    beq        $a2, $zero, .L_return
    nop
    addu       $v1, $a0, $a2
.L_forward_byte:
    lb         $v0, 0($a0)
    addiu      $a0, $a0, 1
    addiu      $a1, $a1, 1
    bne        $a0, $v1, .L_forward_byte
    sb         $v0, -1($a1)
.L_return:
    jr         $ra
    or         $v0, $a3, $zero

.L_align_start:
    beq        $v0, $zero, .L_forward_blocks
    li         $at, 1
    beq        $v0, $at, .L_prefix_three
    li         $at, 2
    beql       $v0, $at, .L_prefix_two
    lh         $v0, 0($a0)
    lb         $v0, 0($a0)
    addiu      $a0, $a0, 1
    addiu      $a1, $a1, 1
    addiu      $a2, $a2, -1
    b          .L_forward_blocks
    sb         $v0, -1($a1)
    lh         $v0, 0($a0)
.L_prefix_two:
    addiu      $a0, $a0, 2
    addiu      $a1, $a1, 2
    addiu      $a2, $a2, -2
    b          .L_forward_blocks
    sh         $v0, -2($a1)
.L_prefix_three:
    lb         $v0, 0($a0)
    lh         $v1, 1($a0)
    addiu      $a0, $a0, 3
    addiu      $a1, $a1, 3
    addiu      $a2, $a2, -3
    sb         $v0, -3($a1)
    sh         $v1, -2($a1)
.L_forward_blocks:
    copy_blocks 4, 0, .L_forward_bytes

    /* Higher overlapping destinations need the last byte first. */
    slti       $at, $a2, 16
.L_backward:
    add        $a0, $a0, $a2
    bne        $at, $zero, .L_backward_bytes
    add        $a1, $a1, $a2
    andi       $v0, $a0, 3
    andi       $v1, $a1, 3
    beq        $v0, $v1, .L_align_end
    nop
.L_backward_bytes:
    beq        $a2, $zero, .L_return
    nop
    addiu      $a0, $a0, -1
    addiu      $a1, $a1, -1
    subu       $v1, $a0, $a2
.L_backward_byte:
    lb         $v0, 0($a0)
    addiu      $a0, $a0, -1
    addiu      $a1, $a1, -1
    bne        $a0, $v1, .L_backward_byte
    sb         $v0, 1($a1)
    jr         $ra
    or         $v0, $a3, $zero

.L_align_end:
    beq        $v0, $zero, .L_backward_blocks
    li         $at, 3
    beq        $v0, $at, .L_suffix_three
    li         $at, 2
    beql       $v0, $at, .L_suffix_two
    lh         $v0, -2($a0)
    lb         $v0, -1($a0)
    addiu      $a0, $a0, -1
    addiu      $a1, $a1, -1
    addiu      $a2, $a2, -1
    b          .L_backward_blocks
    sb         $v0, 0($a1)
    lh         $v0, -2($a0)
.L_suffix_two:
    addiu      $a0, $a0, -2
    addiu      $a1, $a1, -2
    addiu      $a2, $a2, -2
    b          .L_backward_blocks
    sh         $v0, 0($a1)
.L_suffix_three:
    lb         $v0, -1($a0)
    lh         $v1, -3($a0)
    addiu      $a0, $a0, -3
    addiu      $a1, $a1, -3
    addiu      $a2, $a2, -3
    sb         $v0, 2($a1)
    sh         $v1, 0($a1)
.L_backward_blocks:
    copy_blocks -4, -4, .L_backward_bytes
    .size bcopy, . - bcopy
