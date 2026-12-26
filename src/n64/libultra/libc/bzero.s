    .set noreorder
    .set noat
    .text
    .balign 4
    .globl bzero
    .type bzero, @function
bzero:
    slti       $at, $a1, 12
    bne        $at, $zero, .L_bytes
    subu       $v1, $zero, $a0

    /* Clear the prefix up to the next word boundary. */
    andi       $v1, $v1, 3
    beq        $v1, $zero, .L_blocks
    subu       $a1, $a1, $v1
    swl        $zero, 0($a0)
    addu       $a0, $a0, $v1

.L_blocks:
    li         $at, -32
    and        $a3, $a1, $at
    beq        $a3, $zero, .L_words
    subu       $a1, $a1, $a3
    addu       $a3, $a3, $a0
.L_block:
    addiu      $a0, $a0, 32
    sw         $zero, -32($a0)
    sw         $zero, -28($a0)
    sw         $zero, -24($a0)
    sw         $zero, -20($a0)
    sw         $zero, -16($a0)
    sw         $zero, -12($a0)
    sw         $zero, -8($a0)
    bne        $a0, $a3, .L_block
    sw         $zero, -4($a0)

.L_words:
    li         $at, -4
    and        $a3, $a1, $at
    beq        $a3, $zero, .L_bytes
    subu       $a1, $a1, $a3
    addu       $a3, $a3, $a0
.L_word:
    addiu      $a0, $a0, 4
    bne        $a0, $a3, .L_word
    sw         $zero, -4($a0)

.L_bytes:
    blez       $a1, .L_return
    nop
    addu       $a1, $a1, $a0
.L_byte:
    addiu      $a0, $a0, 1
    bne        $a0, $a1, .L_byte
    sb         $zero, -1($a0)
.L_return:
    jr         $ra
    nop
    .size bzero, . - bzero
